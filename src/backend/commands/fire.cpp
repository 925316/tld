#include "stdafx.hpp"
#include "backend/commands.hpp"

namespace
{
	// FireManager keeps a static List<Fire> m_Fires at static offset 0.
	class fires_never_die : public command
	{
	public:
		bool restores_writes() const override { return true; }

		fires_never_die() : command("Fire", "Fires Never Die") {}

		const char* hint() const override { return "marks every existing fire perpetual while enabled"; }

		void on_tick() override
		{
			void* fm = comp(&gm_get_fire_manager);
			if (!fm) return;
			void* statics = static_fields(fm);
			if (!statics) return;

			void* list = read_ptr(reinterpret_cast<uintptr_t>(statics), 0x0);
			if (!list) return;

			void* items = managed_list_items(list);
			int count = managed_list_count(list);
			if (count > 4096) count = 4096;
			for (int i = 0; i < count; ++i)
			{
				if (void* fire = managed_array_at(items, i))
				{
					write_bool(reinterpret_cast<uintptr_t>(fire), offsets::fire_is_perpetual, true);
				}
			}
		}
	};

	REGISTER_COMMAND(fires_never_die)

	REGISTER_COMMAND_AS(fire_always_succeeds, bool_field_command, "Fire", "Fire Always Succeeds",
		&gm_get_fire_manager, offsets::fire_force_start_success, true,
		"forces every fire-start attempt to succeed while enabled")
	REGISTER_COMMAND_AS(instant_fire_start, float_field_command, "Fire", "Instant Fire Start",
		&gm_get_fire_manager, offsets::fire_start_time_seconds, 0.0f,
		"sets the normal fire-start duration to zero seconds while enabled")
	REGISTER_COMMAND_AS(instant_fire_start_wet, float_field_command, "Fire", "Instant Fire Start (Wet)",
		&gm_get_fire_manager, offsets::fire_start_time_seconds_wet, 0.0f,
		"sets the wet fire-start duration to zero seconds while enabled")
	REGISTER_COMMAND_AS(fire_no_wind_blowout, float_field_command, "Fire", "No Wind Blows Out Fire",
		&gm_get_fire_manager, offsets::fire_wind_blows_out, 9999.0f,
		"raises the wind blowout threshold to 9999 while enabled")
	REGISTER_COMMAND_AS(fire_start_any_wind, float_field_command, "Fire", "Fire Startable In Any Wind",
		&gm_get_fire_manager, offsets::fire_wind_starting_impossible, 9999.0f,
		"raises the wind speed that prevents lighting a fire to 9999 while enabled")
	REGISTER_COMMAND_AS(fire_max_duration, float_slider_command, "Fire", "Max Fire Duration (Hours)",
		&gm_get_fire_manager, offsets::fire_max_duration_hours, 12.0f, 0.0f, 240.0f, "%.0f",
		"sets the maximum fire duration in hours with the slider")
	REGISTER_COMMAND_AS(fire_max_heat, float_slider_command, "Fire", "Fire Max Heat Increase",
		&gm_get_fire_manager, offsets::fire_max_heat_increase, 20.0f, 0.0f, 100.0f, "%.0f",
		"sets the maximum heat increase a fire can reach with the slider")
}
