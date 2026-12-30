#include "stdafx.hpp"
#include "backend/commands.hpp"

namespace
{
	class no_wetness : public command
	{
	public:
		bool restores_writes() const override { return true; }

		no_wetness() : command("Needs", "No Wetness") {}

		const char* hint() const override { return "while enabled, zeroes wetness gain from snow and blizzards; existing wetness stays"; }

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

	REGISTER_COMMAND_AS(wetness_light_snow, float_slider_command, "Needs", "Light Snow Wetness Rate",
		&get_player_manager, offsets::player_wetness_light_snow, 0.0f, 0.0f, 20.0f, "%.1f/hr", "sets the wetness gained per hour in light snow (0-20/hr)")
	REGISTER_COMMAND_AS(wetness_heavy_snow, float_slider_command, "Needs", "Heavy Snow Wetness Rate",
		&get_player_manager, offsets::player_wetness_heavy_snow, 0.0f, 0.0f, 20.0f, "%.1f/hr", "sets the wetness gained per hour in heavy snow (0-20/hr)")
	REGISTER_COMMAND_AS(wetness_blizzard, float_slider_command, "Needs", "Blizzard Wetness Rate",
		&get_player_manager, offsets::player_wetness_blizzard, 0.0f, 0.0f, 20.0f, "%.1f/hr", "sets the wetness gained per hour during blizzards (0-20/hr)")
}
