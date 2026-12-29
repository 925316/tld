#include "stdafx.hpp"
#include "backend/commands.hpp"

namespace
{
	REGISTER_COMMAND_AS(day_duration, int_slider_command, "Time", "Day Duration (minutes)",
		&gm_get_time_of_day, offsets::tod_day_duration_minutes, 30, 1, 240,
		"sets the daytime duration in minutes while enabled")
	REGISTER_COMMAND_AS(night_duration, int_slider_command, "Time", "Night Duration (minutes)",
		&gm_get_time_of_day, offsets::tod_night_duration_minutes, 30, 1, 240,
		"sets the nighttime duration in minutes while enabled")
}
