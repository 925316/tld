#include "pch.h"
#include "backend/commands.hpp"

namespace
{
	REGISTER_COMMAND_AS(no_sprain_moving, float_field_command, "Movement", "No Sprain While Moving",
		&GM_GetSprains, Offsets::SprainChanceMovingWrist, 0.0f)
	REGISTER_COMMAND_AS(no_sprain_slope, float_field_command, "Movement", "No Sprain On Slopes",
		&GM_GetSprains, Offsets::SprainBaseChanceSlope, 0.0f)
	REGISTER_COMMAND_AS(no_sprain_encumbered, float_field_command, "Movement", "No Sprain When Encumbered",
		&GM_GetSprains, Offsets::SprainChanceEncumbered, 0.0f)
	REGISTER_COMMAND_AS(no_sprain_exhausted, float_field_command, "Movement", "No Sprain When Exhausted",
		&GM_GetSprains, Offsets::SprainChanceExhausted, 0.0f)
	REGISTER_COMMAND_AS(no_sprain_sprinting, float_field_command, "Movement", "No Sprain When Sprinting",
		&GM_GetSprains, Offsets::SprainChanceSprinting, 0.0f)
}
