#include "pch.h"
#include "backend/commands.hpp"

namespace
{
	REGISTER_COMMAND_AS(set_condition_hp, float_slider_command, "Player", "Set Condition",
		&GetCondition, offsets::condition_hp, 100.0f, 0.0f, 500.0f, "%.0f")
	REGISTER_COMMAND_AS(set_critical_hp, float_slider_command, "Player", "Set Critical HP",
		&GetCondition, offsets::condition_critical_hp, 10.0f, 0.0f, 100.0f, "%.0f")
	REGISTER_COMMAND_AS(override_blur_level, int_slider_command, "Player", "Override Blur Level",
		&GetCondition, offsets::condition_override_blur_level, 0, 0, 3)
	REGISTER_COMMAND_AS(health_regen_per_day, float_slider_command, "Player", "Health Regen Per Day",
		&GetCondition, 0x34, 100.0f, 0.0f, 1000.0f, "%.0f")
}
