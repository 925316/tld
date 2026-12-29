#include "stdafx.hpp"
#include "backend/commands.hpp"

namespace
{
	REGISTER_COMMAND_AS(no_headache, clear_lists_command, "Medical", "No Headache",
		&gm_get_headache, { offsets::headache_instances },
		"clears headache instances every frame while enabled")
	REGISTER_COMMAND_AS(no_sprain_pain, clear_lists_command, "Medical", "No Sprain Pain",
		&gm_get_sprain_pain, { offsets::sprain_pain_instances },
		"clears sprain pain instances every frame while enabled")
	REGISTER_COMMAND_AS(no_toxicity, float_field_command, "Medical", "No Chemical Poisoning",
		&gm_get_chemical_poisoning, offsets::chem_poison_toxicity, 0.0f,
		"sets chemical poisoning toxicity to 0 every frame while enabled")
	REGISTER_COMMAND_AS(no_starvation_damage, float_field_command, "Medical", "No Starving Damage Rate",
		&get_condition, 0x38, 0.0f,
		"sets the starving condition damage rate to 0 every frame while enabled")
	REGISTER_COMMAND_AS(no_dehydration_damage, float_field_command, "Medical", "No Dehydration Damage Rate",
		&get_condition, 0x3C, 0.0f,
		"sets the dehydration damage rate to 0 every frame while enabled")
	REGISTER_COMMAND_AS(no_exhaustion_damage, float_field_command, "Medical", "No Exhaustion Damage Rate",
		&get_condition, 0x40, 0.0f,
		"sets the exhaustion damage rate to 0 every frame while enabled")
	REGISTER_COMMAND_AS(no_freezing_damage, float_field_command, "Medical", "No Freezing Damage Rate",
		&get_condition, 0x44, 0.0f,
		"sets the freezing damage rate to 0 every frame while enabled")
	REGISTER_COMMAND_AS(no_health_regen, float_field_command, "Medical", "Max Health Regen/Day",
		&get_condition, 0x34, 100.0f,
		"sets maximum daily health regen to 100 every frame while enabled")
}
