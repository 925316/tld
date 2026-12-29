#include "stdafx.hpp"
#include "backend/commands.hpp"

// Second batch of built-in developer-console commands: individual feats,
// affliction visual-effect suppression and assorted utility toggles.
namespace
{
	// ---- affliction effect suppression ----
	REGISTER_COMMAND_AS(cmd_afflictions_nofx, console_action_command, "Console", "Suppress All Affliction FX", 0xBD5C40)
	REGISTER_COMMAND_AS(cmd_blood_loss_nofx, console_action_command, "Console", "Suppress Blood Loss FX", 0xBD6DF0)
	REGISTER_COMMAND_AS(cmd_broken_rib_nofx, console_action_command, "Console", "Suppress Broken Rib FX", 0xBD75E0)
	REGISTER_COMMAND_AS(cmd_burns_nofx, console_action_command, "Console", "Suppress Burns FX", 0xBD8140)
	REGISTER_COMMAND_AS(cmd_burns_electric_nofx, console_action_command, "Console", "Suppress Electric Burns FX", 0xBD82C0)
	REGISTER_COMMAND_AS(cmd_cabin_fever_nofx, console_action_command, "Console", "Suppress Cabin Fever FX", 0xBD8500)
	REGISTER_COMMAND_AS(cmd_dysentery_nofx, console_action_command, "Console", "Suppress Dysentery FX", 0xBDF680)
	REGISTER_COMMAND_AS(cmd_food_poison_nofx, console_action_command, "Console", "Suppress Food Poisoning FX", 0xBE3580)
	REGISTER_COMMAND_AS(cmd_frostbite_nofx, console_action_command, "Console", "Suppress Frostbite FX", 0xBE3A40)
	REGISTER_COMMAND_AS(cmd_hypothermia_nofx, console_action_command, "Console", "Suppress Hypothermia FX", 0xBE5D10)
	REGISTER_COMMAND_AS(cmd_infection_nofx, console_action_command, "Console", "Suppress Infection FX", 0xBE6450)
	REGISTER_COMMAND_AS(cmd_infection_risk_nofx, console_action_command, "Console", "Suppress Infection Risk FX", 0xBE66F0)
	REGISTER_COMMAND_AS(cmd_parasites_nofx, console_action_command, "Console", "Suppress Parasites FX", 0xBEADE0)
	REGISTER_COMMAND_AS(cmd_sprain_ankle_nofx, console_action_command, "Console", "Suppress Sprained Ankle FX", 0xBF3EC0)
	REGISTER_COMMAND_AS(cmd_sprain_wrist_nofx, console_action_command, "Console", "Suppress Sprained Wrist FX", 0xBF4210)
	REGISTER_COMMAND_AS(cmd_suppress_breath_fx, console_action_command, "Console", "Suppress Breath FX", 0xBF4D40)

	// ---- utility ----
	REGISTER_COMMAND_AS(cmd_force_gc, console_action_command, "Console", "Force Garbage Collection", 0xBE2F20)
	REGISTER_COMMAND_AS(cmd_clear_force_sleep, console_action_command, "Console", "Clear Forced Sleep Length", 0xBDA530)
	REGISTER_COMMAND_AS(cmd_close_ui, console_action_command, "Console", "Close UI", 0xBDA620)
	REGISTER_COMMAND_AS(cmd_snow_shelter, console_action_command, "Console", "Build Snow Shelter", 0xBF2C00)
	REGISTER_COMMAND_AS(cmd_snow_patch, console_action_command, "Console", "Snow Patch Debug", 0xBF2B50)
	REGISTER_COMMAND_AS(cmd_lighting_preview, console_action_command, "Console", "Lighting Preview", 0xBE7150)
}
