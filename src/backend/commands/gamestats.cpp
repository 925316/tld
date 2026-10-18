#include "stdafx.hpp"
#include "backend/commands.hpp"
#include "game/scene.hpp"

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

			overlay_window window;
			window.m_title = "Game Stats";
			window.m_open = &m_visible;
			window.m_x = 400.0f;
			window.m_y = 220.0f;
			window.m_rows.push_back(format_text("Calories burned: %.0f", component_float(&gm_get_player_game_stats, 0x20)));
			window.m_rows.push_back(format_text("Calories eaten:  %.0f", component_float(&gm_get_player_game_stats, 0x24)));
			window.m_rows.push_back(format_text("Body temp hi/lo: %.1f / %.1f",
				component_float(&gm_get_player_game_stats, 0x28), component_float(&gm_get_player_game_stats, 0x2C)));
			window.m_rows.push_back(format_text("Dist day/night:  %.0f / %.0f m",
				component_float(&gm_get_player_game_stats, 0x30), component_float(&gm_get_player_game_stats, 0x34)));
			window.m_rows.push_back(format_text("Condition +/-:   %.1f / %.1f",
				component_float(&gm_get_player_game_stats, 0x38), component_float(&gm_get_player_game_stats, 0x3C)));
			window.m_rows.push_back(format_text("Calories today:  %.0f", component_float(&gm_get_player_game_stats, 0x40)));
			overlay_windows().push_back(std::move(window));
		}

	private:
		bool m_visible = true;
	};

	REGISTER_COMMAND(game_stats_overlay)
}
