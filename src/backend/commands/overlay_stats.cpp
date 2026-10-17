#include "pch.h"
#include "backend/commands.hpp"

namespace
{
	float read_component_float(game_component_getter* getter, uintptr_t offset)
	{
		void* obj = comp(getter);
		return obj ? read_float(reinterpret_cast<uintptr_t>(obj), offset) : 0.0f;
	}

	class player_stats_hud : public command
	{
	public:
		player_stats_hud() : command("Overlay", "Player Stats HUD") {}

		void on_tick() override
		{
			if (!m_visible) return;

			ImGui::SetNextWindowPos(ImVec2(400, 20), ImGuiCond_FirstUseEver);
			ImGui::SetNextWindowSize(ImVec2(300, 0), ImGuiCond_FirstUseEver);
			ImGui::Begin("Player Stats", &m_visible, ImGuiWindowFlags_AlwaysAutoResize);

			float hp = read_component_float(&get_condition, offsets::condition_hp);
			float max_hp = read_component_float(&get_condition, offsets::condition_max_hp);
			float fatigue = read_component_float(&get_fatigue, offsets::current_fatigue);
			float freezing = read_component_float(&get_freezing, offsets::current_freezing);
			float calories = read_component_float(&get_hunger, offsets::current_calories);
			float max_calories = read_component_float(&get_hunger, offsets::max_calories);
			float thirst = read_component_float(&get_thirst, offsets::current_thirst);
			float temperature = read_component_float(&gm_get_weather, offsets::weather_current_temperature);
			float wind = read_component_float(&gm_get_wind, offsets::wind_current_mph);
			float wind_chill = read_component_float(&gm_get_wind, offsets::wind_chill);

			ImGui::Text("HP:        %.1f / %.1f", hp, max_hp);
			ImGui::Text("Fatigue:   %.1f", fatigue);
			ImGui::Text("Freezing:  %.1f", freezing);
			ImGui::Text("Calories:  %.0f / %.0f", calories, max_calories);
			ImGui::Text("Thirst:    %.1f", thirst);
			ImGui::Text("Temp:      %.1f C", temperature);
			ImGui::Text("Wind:      %.1f mph (chill %.1f)", wind, wind_chill);

			ImGui::End();
		}

	private:
		bool m_visible = true;
	};

	REGISTER_COMMAND(player_stats_hud)
}
