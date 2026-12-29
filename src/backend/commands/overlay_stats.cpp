#include "stdafx.hpp"
#include "backend/commands.hpp"
#include "game/scene.hpp"
#include "services/translation.hpp"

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

		const char* hint() const override { return "shows a HUD window with HP, fatigue, freezing, calories, thirst, temperature, and wind"; }

		void on_tick() override
		{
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

			overlay_window window;
			window.m_title = "Player Stats";
			window.m_x = 400.0f;
			window.m_y = 20.0f;
			window.m_width = 300.0f;
			auto tr = [](const char* english) { return services::translation::tr(english); };
			window.m_rows.push_back(format_text(tr("HP:        %.1f / %.1f"), hp, max_hp));
			window.m_rows.push_back(format_text(tr("Fatigue:   %.1f"), fatigue));
			window.m_rows.push_back(format_text(tr("Freezing:  %.1f"), freezing));
			window.m_rows.push_back(format_text(tr("Calories:  %.0f / %.0f"), calories, max_calories));
			window.m_rows.push_back(format_text(tr("Thirst:    %.1f"), thirst));
			window.m_rows.push_back(format_text(tr("Temp:      %.1f C"), temperature));
			window.m_rows.push_back(format_text(tr("Wind:      %.1f mph (wind chill %.1f)"), wind, wind_chill));
			overlay_windows().push_back(std::move(window));
		}
	};

	REGISTER_COMMAND(player_stats_hud)
}
