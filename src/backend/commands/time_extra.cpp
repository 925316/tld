#include "pch.h"
#include "backend/commands.hpp"

namespace
{
	REGISTER_COMMAND_AS(day_duration, int_slider_command, "Time", "Day Duration (minutes)",
		&GM_GetTimeOfDay, Offsets::TODDayDurationMinutes, 30, 1, 240)
	REGISTER_COMMAND_AS(night_duration, int_slider_command, "Time", "Night Duration (minutes)",
		&GM_GetTimeOfDay, Offsets::TODNightDurationMinutes, 30, 1, 240)
}
