#include "stdafx.hpp"
#include "backend/commands.hpp"

namespace
{
	REGISTER_COMMAND_AS(set_condition_hp, float_slider_command, "Player", "Set Condition",
		&get_condition, offsets::condition_hp, 100.0f, 0.0f, 500.0f, "%.0f",
		"sets condition HP to the slider amount every frame while enabled")
	REGISTER_COMMAND_AS(set_critical_hp, float_slider_command, "Player", "Set Critical HP",
		&get_condition, offsets::condition_critical_hp, 10.0f, 0.0f, 100.0f, "%.0f",
		"sets the critical HP threshold to the slider amount every frame while enabled")
	REGISTER_COMMAND_AS(override_blur_level, int_slider_command, "Player", "Override Blur Level",
		&get_condition, offsets::condition_override_blur_level, 0, 0, 3,
		"sets the condition blur override level to the slider value every frame")
	REGISTER_COMMAND_AS(health_regen_per_day, float_slider_command, "Player", "Health Regen Per Day",
		&get_condition, 0x34, 100.0f, 0.0f, 1000.0f, "%.0f",
		"sets daily health regen to the slider amount every frame while enabled")
}
