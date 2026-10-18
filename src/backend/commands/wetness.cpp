#include "stdafx.hpp"
#include "backend/commands.hpp"

namespace
{
	class no_wetness : public command
	{
	public:
		no_wetness() : command("Needs", "No Wetness") {}

		void on_tick() override
		{
			void* pm = comp(&get_player_manager);
			if (!pm) return;
			uintptr_t a = reinterpret_cast<uintptr_t>(pm);
			write_float(a, offsets::player_wetness_light_snow, 0.0f);
			write_float(a, offsets::player_wetness_heavy_snow, 0.0f);
			write_float(a, offsets::player_wetness_blizzard, 0.0f);
		}
	};

	REGISTER_COMMAND(no_wetness)

	REGISTER_COMMAND_AS(wetness_light_snow, float_slider_command, "Needs", "Wetness Rate Light Snow",
		&get_player_manager, offsets::player_wetness_light_snow, 0.0f, 0.0f, 20.0f, "%.1f/hr")
	REGISTER_COMMAND_AS(wetness_heavy_snow, float_slider_command, "Needs", "Wetness Rate Heavy Snow",
		&get_player_manager, offsets::player_wetness_heavy_snow, 0.0f, 0.0f, 20.0f, "%.1f/hr")
	REGISTER_COMMAND_AS(wetness_blizzard, float_slider_command, "Needs", "Wetness Rate Blizzard",
		&get_player_manager, offsets::player_wetness_blizzard, 0.0f, 0.0f, 20.0f, "%.1f/hr")
}
