#include "stdafx.hpp"
#include "backend/commands.hpp"

namespace
{
	REGISTER_COMMAND_AS(no_anxiety, bool_field_command, "Medical", "No Anxiety",
		&gm_get_anxiety, offsets::mental_has_affliction, false,
		"clears anxiety every frame while enabled")
	REGISTER_COMMAND_AS(no_fear, bool_field_command, "Medical", "No Fear",
		&gm_get_fear, offsets::mental_has_affliction, false,
		"clears fear every frame while enabled")
	REGISTER_COMMAND_AS(no_toxic_fog, bool_field_command, "Medical", "No Toxic Fog",
		&gm_get_toxic_fog, offsets::toxic_fog_has_affliction, false,
		"clears the toxic fog affliction every frame while enabled")
	REGISTER_COMMAND_AS(no_toxic_fog_headache, bool_field_command, "Medical", "No Toxic Fog Headache",
		&gm_get_toxic_fog, offsets::toxic_fog_allow_headache, false,
		"prevents toxic fog headaches every frame while enabled")
	REGISTER_COMMAND_AS(anxiety_damage_rate, float_slider_command, "Medical", "Anxiety Damage/Minute",
		&gm_get_anxiety, offsets::mental_health_loss_per_minute, 0.0f, 0.0f, 20.0f, "%.2f",
		"sets anxiety condition loss per minute to the slider amount every frame")
	REGISTER_COMMAND_AS(fear_damage_rate, float_slider_command, "Medical", "Fear Damage/Minute",
		&gm_get_fear, offsets::mental_health_loss_per_minute, 0.0f, 0.0f, 20.0f, "%.2f",
		"sets fear condition loss per minute to the slider amount every frame")
	REGISTER_COMMAND_AS(toxic_fog_damage_rate, float_slider_command, "Medical", "Toxic Fog Damage/Minute",
		&gm_get_toxic_fog, offsets::toxic_fog_health_loss_per_minute, 0.0f, 0.0f, 20.0f, "%.2f",
		"sets toxic fog condition loss per minute to the slider amount every frame")
	REGISTER_COMMAND_AS(willpower_time, float_slider_command, "Medical", "Willpower Time (s)",
		&gm_get_willpower, offsets::willpower_time_remaining_seconds, 1.0e9f, 0.0f, 1.0e9f, "%.0f",
		"sets remaining willpower time to the slider value in seconds every frame")
	REGISTER_COMMAND_AS(willpower_bonus, float_slider_command, "Medical", "Willpower HP Bonus/Second",
		&gm_get_willpower, offsets::willpower_condition_bonus_per_second, 10.0f, 0.0f, 100.0f, "%.1f",
		"sets the willpower HP bonus per second to the slider amount every frame")
	REGISTER_COMMAND_AS(willpower_no_damage, float_field_command, "Medical", "Willpower No Damage",
		&gm_get_willpower, offsets::willpower_condition_damage_scale, 0.0f,
		"sets the willpower condition damage scale to 0 every frame while enabled")
}
