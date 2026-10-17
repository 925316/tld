#include "pch.h"
#include "backend/commands.hpp"

namespace
{
	REGISTER_COMMAND_AS(rest_fatigue_rate, float_slider_command, "Rest", "Sleep Rest Rate",
		&GM_GetRest, Offsets::RestReduceFatiguePerHour, 20.0f, 0.0f, 100.0f, "%.1f/hr")
	REGISTER_COMMAND_AS(rest_max_hours, int_slider_command, "Rest", "Max Sleep Hours Per Day",
		&GM_GetRest, Offsets::RestMaxHoursSleepPerDay, 12, 1, 24)
	REGISTER_COMMAND_AS(no_predator_interruption, float_field_command, "Rest", "No Predator Interruption",
		&GM_GetRest, Offsets::RestPredatorInterruptionChance, 0.0f)
	REGISTER_COMMAND_AS(no_shelter_interruption, float_field_command, "Rest", "No Interruption In Snow Shelter",
		&GM_GetRest, Offsets::RestPredatorInterruptionChanceShelter, 0.0f)
	REGISTER_COMMAND_AS(wake_up_at_full_rest, bool_field_command, "Rest", "Wake Up At Full Rest",
		&GM_GetRest, Offsets::RestWakeUpAtFullRest, true)
}
