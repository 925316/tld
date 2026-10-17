#include "pch.h"
#include "backend/commands.hpp"

namespace
{
	// FireManager keeps a static List<Fire> m_Fires at static offset 0.
	class fires_never_die : public command
	{
	public:
		fires_never_die() : command("Fire", "Fires Never Die") {}

		void on_tick() override
		{
			void* fm = Comp(&GM_GetFireManager);
			if (!fm) return;
			void* staticFields = StaticFields(fm);
			if (!staticFields) return;

			void* list = ReadPtr(reinterpret_cast<uintptr_t>(staticFields), 0x0);
			if (!list) return;

			void* items = ManagedListItems(list);
			int count = ManagedListCount(list);
			if (count > 4096) count = 4096;
			for (int i = 0; i < count; ++i)
			{
				if (void* fire = ManagedArrayAt(items, i))
				{
					WriteBool(reinterpret_cast<uintptr_t>(fire), Offsets::FireIsPerpetual, true);
				}
			}
		}
	};

	REGISTER_COMMAND(fires_never_die)

	REGISTER_COMMAND_AS(fire_always_succeeds, bool_field_command, "Fire", "Fire Always Succeeds",
		&GM_GetFireManager, Offsets::FireForceStartSuccess, true)
	REGISTER_COMMAND_AS(instant_fire_start, float_field_command, "Fire", "Instant Fire Start",
		&GM_GetFireManager, Offsets::FireStartTimeSeconds, 0.0f)
	REGISTER_COMMAND_AS(instant_fire_start_wet, float_field_command, "Fire", "Instant Fire Start (Wet)",
		&GM_GetFireManager, Offsets::FireStartTimeSecondsWet, 0.0f)
	REGISTER_COMMAND_AS(fire_no_wind_blowout, float_field_command, "Fire", "No Wind Blows Out Fire",
		&GM_GetFireManager, Offsets::FireWindBlowsOut, 9999.0f)
	REGISTER_COMMAND_AS(fire_start_any_wind, float_field_command, "Fire", "Fire Startable In Any Wind",
		&GM_GetFireManager, Offsets::FireWindStartingImpossible, 9999.0f)
	REGISTER_COMMAND_AS(fire_max_duration, float_slider_command, "Fire", "Max Fire Duration (hours)",
		&GM_GetFireManager, Offsets::FireMaxDurationHours, 12.0f, 0.0f, 240.0f, "%.0f")
	REGISTER_COMMAND_AS(fire_max_heat, float_slider_command, "Fire", "Fire Max Heat Increase",
		&GM_GetFireManager, Offsets::FireMaxHeatIncrease, 20.0f, 0.0f, 100.0f, "%.0f")
}
