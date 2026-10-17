#include "pch.h"
#include "backend/commands.hpp"

namespace
{
	float component_float(game_component_getter* getter, uintptr_t offset)
	{
		void* obj = comp(getter);
		return obj ? read_float(reinterpret_cast<uintptr_t>(obj), offset) : 0.0f;
	}

	class game_stats_overlay : public command
	{
	public:
		game_stats_overlay() : command("Overlay", "Game Stats") {}

		void on_tick() override
		{
			if (!m_visible) return;

			ImGui::SetNextWindowPos(ImVec2(400, 220), ImGuiCond_FirstUseEver);
			ImGui::Begin("Game Stats", &m_visible, ImGuiWindowFlags_AlwaysAutoResize);

			ImGui::Text("Calories burned: %.0f", component_float(&gm_get_player_game_stats, 0x20));
			ImGui::Text("Calories eaten:  %.0f", component_float(&gm_get_player_game_stats, 0x24));
			ImGui::Text("Body temp hi/lo: %.1f / %.1f", component_float(&gm_get_player_game_stats, 0x28), component_float(&gm_get_player_game_stats, 0x2C));
			ImGui::Text("Dist day/night:  %.0f / %.0f m", component_float(&gm_get_player_game_stats, 0x30), component_float(&gm_get_player_game_stats, 0x34));
			ImGui::Text("Condition +/-:   %.1f / %.1f", component_float(&gm_get_player_game_stats, 0x38), component_float(&gm_get_player_game_stats, 0x3C));
			ImGui::Text("Calories today:  %.0f", component_float(&gm_get_player_game_stats, 0x40));

			ImGui::End();
		}

	private:
		bool m_visible = true;
	};

	REGISTER_COMMAND(game_stats_overlay)
}
