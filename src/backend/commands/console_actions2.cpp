#include "stdafx.hpp"
#include "backend/commands.hpp"

// Second batch of built-in developer-console commands: single afflictions
// started without screen effects (debug actions, not suppression switches),
// plus utility commands.
namespace
{
	// ---- afflictions started with hidden effects ----
	REGISTER_COMMAND_AS(cmd_afflictions_nofx, console_action_command, "Console", "Start All Afflictions Hidden", 0xBD5C40, "debug action: starts every affliction with its screen effects hidden; does not suppress or cure existing afflictions")
	REGISTER_COMMAND_AS(cmd_blood_loss_nofx, console_action_command, "Console", "Start Hidden Blood Loss", 0xBD6DF0, "debug action: starts blood loss with its screen effects hidden; does not suppress or cure existing afflictions")
	REGISTER_COMMAND_AS(cmd_broken_rib_nofx, console_action_command, "Console", "Start Hidden Broken Rib", 0xBD75E0, "debug action: starts a broken rib with its screen effects hidden; does not suppress or cure existing afflictions")
	REGISTER_COMMAND_AS(cmd_burns_nofx, console_action_command, "Console", "Start Hidden Burns", 0xBD8140, "debug action: starts burns with their screen effects hidden; does not suppress or cure existing afflictions")
	REGISTER_COMMAND_AS(cmd_burns_electric_nofx, console_action_command, "Console", "Start Hidden Electric Burns", 0xBD82C0, "debug action: starts electric burns with their screen effects hidden; does not suppress or cure existing afflictions")
	REGISTER_COMMAND_AS(cmd_cabin_fever_nofx, console_action_command, "Console", "Start Hidden Cabin Fever", 0xBD8500, "debug action: starts cabin fever with its screen effects hidden; does not suppress or cure existing afflictions")
	REGISTER_COMMAND_AS(cmd_dysentery_nofx, console_action_command, "Console", "Start Hidden Dysentery", 0xBDF680, "debug action: starts dysentery with its screen effects hidden; does not suppress or cure existing afflictions")
	REGISTER_COMMAND_AS(cmd_food_poison_nofx, console_action_command, "Console", "Start Hidden Food Poisoning", 0xBE3580, "debug action: starts food poisoning with its screen effects hidden; does not suppress or cure existing afflictions")
	REGISTER_COMMAND_AS(cmd_frostbite_nofx, console_action_command, "Console", "Start Hidden Frostbite", 0xBE3A40, "debug action: starts frostbite with its screen effects hidden; does not suppress or cure existing afflictions")
	REGISTER_COMMAND_AS(cmd_hypothermia_nofx, console_action_command, "Console", "Start Hidden Hypothermia", 0xBE5D10, "debug action: starts hypothermia with its screen effects hidden; does not suppress or cure existing afflictions")
	REGISTER_COMMAND_AS(cmd_infection_nofx, console_action_command, "Console", "Start Hidden Infection", 0xBE6450, "debug action: starts infection with its screen effects hidden; does not suppress or cure existing afflictions")
	REGISTER_COMMAND_AS(cmd_infection_risk_nofx, console_action_command, "Console", "Start Hidden Infection Risk", 0xBE66F0, "debug action: starts infection risk with its screen effects hidden; does not suppress or cure existing afflictions")
	REGISTER_COMMAND_AS(cmd_parasites_nofx, console_action_command, "Console", "Start Hidden Intestinal Parasites", 0xBEADE0, "debug action: starts intestinal parasites with their screen effects hidden; does not suppress or cure existing afflictions")
	REGISTER_COMMAND_AS(cmd_sprain_ankle_nofx, console_action_command, "Console", "Start Hidden Sprained Ankle", 0xBF3EC0, "debug action: starts a sprained ankle with its screen effects hidden; does not suppress or cure existing afflictions")
	REGISTER_COMMAND_AS(cmd_sprain_wrist_nofx, console_action_command, "Console", "Start Hidden Sprained Wrist", 0xBF4210, "debug action: starts a sprained wrist with its screen effects hidden; does not suppress or cure existing afflictions")
	REGISTER_COMMAND_AS(cmd_suppress_breath_fx, console_toggle_command, "Console", "Suppress Breath Effects", 0xBF4D40, "toggles hiding visible breath effects through the game's console cheat")

	// ---- utility ----
	REGISTER_COMMAND_AS(cmd_force_gc, console_action_command, "Console", "Force Garbage Collection", 0xBE2F20, "runs the game's force_gc console command to trigger a full garbage collection")
	REGISTER_COMMAND_AS(cmd_clear_force_sleep, console_action_command, "Console", "Clear Forced Sleep Length", 0xBDA530, "clears the forced sleep length set by force_sleep_length")
	REGISTER_COMMAND_AS(cmd_close_ui, console_action_command, "Console", "Close UI", 0xBDA620, "runs the game's close_ui console command to dismiss the active in-game UI panel")
	REGISTER_COMMAND_AS(cmd_snow_shelter, console_toggle_command, "Console", "Toggle Snow Shelter Lock", 0xBF2C00, "toggles the SnowShelterManager lock flag through the game's snowshelter console command")
	REGISTER_COMMAND_AS(cmd_snow_patch, console_toggle_command, "Console", "Toggle Snow Patches", 0xBF2B50, "toggles the SnowPatchManager active flag through the game's snowpatch console command")
}
