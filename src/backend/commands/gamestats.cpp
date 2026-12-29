#include "stdafx.hpp"
#include "backend/commands.hpp"
#include "game/scene.hpp"
#include "services/translation.hpp"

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

		const char* hint() const override { return "shows a window with calories, body temperature, distance, and condition statistics"; }

		void on_tick() override
		{
			overlay_window window;
			window.m_title = "Game Stats";
			window.m_x = 400.0f;
			window.m_y = 220.0f;
			auto tr = [](const char* english) { return services::translation::tr(english); };
			window.m_rows.push_back(format_text(tr("Calories burned: %.0f"), component_float(&gm_get_player_game_stats, 0x20)));
			window.m_rows.push_back(format_text(tr("Calories eaten: %.0f"), component_float(&gm_get_player_game_stats, 0x24)));
			window.m_rows.push_back(format_text(tr("Body temp high/low: %.1f / %.1f"),
				component_float(&gm_get_player_game_stats, 0x28), component_float(&gm_get_player_game_stats, 0x2C)));
			window.m_rows.push_back(format_text(tr("Distance day/night: %.0f / %.0f m"),
				component_float(&gm_get_player_game_stats, 0x30), component_float(&gm_get_player_game_stats, 0x34)));
			window.m_rows.push_back(format_text(tr("Condition gain/loss: %.1f / %.1f"),
				component_float(&gm_get_player_game_stats, 0x38), component_float(&gm_get_player_game_stats, 0x3C)));
			window.m_rows.push_back(format_text(tr("Calories today: %.0f"), component_float(&gm_get_player_game_stats, 0x40)));
			overlay_windows().push_back(std::move(window));
		}
	};

	REGISTER_COMMAND(game_stats_overlay)
}
