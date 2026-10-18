#include "stdafx.hpp"
#include "backend/commands.hpp"

namespace
{
	REGISTER_COMMAND_AS(no_sprain_moving, float_field_command, "Movement", "No Sprain While Moving",
		&gm_get_sprains, offsets::sprain_chance_moving_wrist, 0.0f)
	REGISTER_COMMAND_AS(no_sprain_slope, float_field_command, "Movement", "No Sprain On Slopes",
		&gm_get_sprains, offsets::sprain_base_chance_slope, 0.0f)
	REGISTER_COMMAND_AS(no_sprain_encumbered, float_field_command, "Movement", "No Sprain When Encumbered",
		&gm_get_sprains, offsets::sprain_chance_encumbered, 0.0f)
	REGISTER_COMMAND_AS(no_sprain_exhausted, float_field_command, "Movement", "No Sprain When Exhausted",
		&gm_get_sprains, offsets::sprain_chance_exhausted, 0.0f)
	REGISTER_COMMAND_AS(no_sprain_sprinting, float_field_command, "Movement", "No Sprain When Sprinting",
		&gm_get_sprains, offsets::sprain_chance_sprinting, 0.0f)
}
