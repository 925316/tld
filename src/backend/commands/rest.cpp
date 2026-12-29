#include "stdafx.hpp"
#include "backend/commands.hpp"

namespace
{
	REGISTER_COMMAND_AS(rest_fatigue_rate, float_slider_command, "Rest", "Sleep Fatigue Recovery",
		&gm_get_rest, offsets::rest_reduce_fatigue_per_hour, 20.0f, 0.0f, 100.0f, "%.1f/hr", "sets how much fatigue is recovered per hour of sleep (0-100/hr)")
	REGISTER_COMMAND_AS(rest_max_hours, int_slider_command, "Rest", "Max Sleep Hours Per Day",
		&gm_get_rest, offsets::rest_max_hours_sleep_per_day, 12, 1, 24, "sets the maximum hours the player may sleep per day (1-24)")
	REGISTER_COMMAND_AS(no_predator_interruption, float_field_command, "Rest", "No Predator Interruption",
		&gm_get_rest, offsets::rest_predator_interruption_chance, 0.0f, "sets the chance a predator interrupts sleep to 0, so rest is not cut short")
	REGISTER_COMMAND_AS(no_shelter_interruption, float_field_command, "Rest", "No Predator Interruption In Snow Shelter",
		&gm_get_rest, offsets::rest_predator_interruption_chance_shelter, 0.0f, "sets the chance a predator interrupts sleep in a snow shelter to 0")
	REGISTER_COMMAND_AS(wake_up_at_full_rest, bool_field_command, "Rest", "Wake Up At Full Rest",
		&gm_get_rest, offsets::rest_wake_up_at_full_rest, true,
		"while enabled, the player wakes automatically once rest is fully restored")
}
