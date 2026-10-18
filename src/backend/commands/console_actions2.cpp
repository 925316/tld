#include "stdafx.hpp"
#include "backend/commands.hpp"

// Second batch of built-in developer-console commands: individual feats,
// affliction visual-effect suppression and assorted utility toggles.
namespace
{
	// ---- affliction effect suppression ----
	REGISTER_COMMAND_AS(cmd_afflictions_nofx, console_action_command, "Console", "Suppress All Affliction FX", 0xBAF830)
	REGISTER_COMMAND_AS(cmd_blood_loss_nofx, console_action_command, "Console", "Suppress Blood Loss FX", 0xBB09E0)
	REGISTER_COMMAND_AS(cmd_broken_rib_nofx, console_action_command, "Console", "Suppress Broken Rib FX", 0xBB11D0)
	REGISTER_COMMAND_AS(cmd_burns_nofx, console_action_command, "Console", "Suppress Burns FX", 0xBB1D30)
	REGISTER_COMMAND_AS(cmd_burns_electric_nofx, console_action_command, "Console", "Suppress Electric Burns FX", 0xBB1EB0)
	REGISTER_COMMAND_AS(cmd_cabin_fever_nofx, console_action_command, "Console", "Suppress Cabin Fever FX", 0xBB20F0)
	REGISTER_COMMAND_AS(cmd_dysentery_nofx, console_action_command, "Console", "Suppress Dysentery FX", 0xBB9180)
	REGISTER_COMMAND_AS(cmd_food_poison_nofx, console_action_command, "Console", "Suppress Food Poisoning FX", 0xBBCE90)
	REGISTER_COMMAND_AS(cmd_frostbite_nofx, console_action_command, "Console", "Suppress Frostbite FX", 0xBBD350)
	REGISTER_COMMAND_AS(cmd_hypothermia_nofx, console_action_command, "Console", "Suppress Hypothermia FX", 0xBBF7A0)
	REGISTER_COMMAND_AS(cmd_infection_nofx, console_action_command, "Console", "Suppress Infection FX", 0xBBFEE0)
	REGISTER_COMMAND_AS(cmd_infection_risk_nofx, console_action_command, "Console", "Suppress Infection Risk FX", 0xBC0180)
	REGISTER_COMMAND_AS(cmd_parasites_nofx, console_action_command, "Console", "Suppress Parasites FX", 0xBC4690)
	REGISTER_COMMAND_AS(cmd_sprain_ankle_nofx, console_action_command, "Console", "Suppress Sprained Ankle FX", 0xBCD2A0)
	REGISTER_COMMAND_AS(cmd_sprain_wrist_nofx, console_action_command, "Console", "Suppress Sprained Wrist FX", 0xBCD5F0)
	REGISTER_COMMAND_AS(cmd_suppress_breath_fx, console_action_command, "Console", "Suppress Breath FX", 0xBCE420)

	// ---- utility ----
	REGISTER_COMMAND_AS(cmd_force_gc, console_action_command, "Console", "Force Garbage Collection", 0xBBC830)
	REGISTER_COMMAND_AS(cmd_clear_force_sleep, console_action_command, "Console", "Clear Forced Sleep Length", 0xBB4030)
	REGISTER_COMMAND_AS(cmd_close_ui, console_action_command, "Console", "Close UI", 0xBB4120)
	REGISTER_COMMAND_AS(cmd_snow_shelter, console_action_command, "Console", "Build Snow Shelter", 0xBCBFE0)
	REGISTER_COMMAND_AS(cmd_snow_patch, console_action_command, "Console", "Snow Patch Debug", 0xBCBF30)
	REGISTER_COMMAND_AS(cmd_lighting_preview, console_action_command, "Console", "Lighting Preview", 0xBC0BE0)
}
