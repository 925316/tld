#include "stdafx.hpp"
#include "backend/commands.hpp"

// Second batch of built-in developer-console commands: individual feats,
// affliction visual-effect suppression and assorted utility toggles.
namespace
{
	// ---- affliction effect suppression ----
	REGISTER_COMMAND_AS(cmd_afflictions_nofx, console_action_command, "Console", "Suppress All Affliction Effects", 0xBD5C40, "toggles the game's afflictions_nofx console cheat, hiding all affliction screen effects")
	REGISTER_COMMAND_AS(cmd_blood_loss_nofx, console_action_command, "Console", "Suppress Blood Loss Effects", 0xBD6DF0, "toggles the game's blood_loss_nofx console cheat, hiding blood loss screen effects")
	REGISTER_COMMAND_AS(cmd_broken_rib_nofx, console_action_command, "Console", "Suppress Broken Rib Effects", 0xBD75E0, "toggles the game's brokenrib_nofx console cheat, hiding broken rib screen effects")
	REGISTER_COMMAND_AS(cmd_burns_nofx, console_action_command, "Console", "Suppress Burn Effects", 0xBD8140, "toggles the game's burns_nofx console cheat, hiding burn screen effects")
	REGISTER_COMMAND_AS(cmd_burns_electric_nofx, console_action_command, "Console", "Suppress Electric Burn Effects", 0xBD82C0, "toggles the game's burns_electric_nofx console cheat, hiding electric burn effects")
	REGISTER_COMMAND_AS(cmd_cabin_fever_nofx, console_action_command, "Console", "Suppress Cabin Fever Effects", 0xBD8500, "toggles the game's cabinfever_nofx console cheat, hiding cabin fever screen effects")
	REGISTER_COMMAND_AS(cmd_dysentery_nofx, console_action_command, "Console", "Suppress Dysentery Effects", 0xBDF680, "toggles the game's dysentery_nofx console cheat, hiding dysentery screen effects")
	REGISTER_COMMAND_AS(cmd_food_poison_nofx, console_action_command, "Console", "Suppress Food Poisoning Effects", 0xBE3580, "toggles the game's food_poison_nofx console cheat, hiding food poisoning screen effects")
	REGISTER_COMMAND_AS(cmd_frostbite_nofx, console_action_command, "Console", "Suppress Frostbite Effects", 0xBE3A40, "toggles the game's frostbite_nofx console cheat, hiding frostbite screen effects")
	REGISTER_COMMAND_AS(cmd_hypothermia_nofx, console_action_command, "Console", "Suppress Hypothermia Effects", 0xBE5D10, "toggles the game's hypothermia_nofx console cheat, hiding hypothermia screen effects")
	REGISTER_COMMAND_AS(cmd_infection_nofx, console_action_command, "Console", "Suppress Infection Effects", 0xBE6450, "toggles the game's infection_nofx console cheat, hiding infection screen effects")
	REGISTER_COMMAND_AS(cmd_infection_risk_nofx, console_action_command, "Console", "Suppress Infection Risk Effects", 0xBE66F0, "toggles the game's infection_risk_nofx console cheat, hiding infection risk screen effects")
	REGISTER_COMMAND_AS(cmd_parasites_nofx, console_action_command, "Console", "Suppress Intestinal Parasite Effects", 0xBEADE0, "toggles the game's parasites_nofx console cheat, hiding intestinal parasite effects")
	REGISTER_COMMAND_AS(cmd_sprain_ankle_nofx, console_action_command, "Console", "Suppress Sprained Ankle Effects", 0xBF3EC0, "toggles the game's sprain_ankle_nofx console cheat, hiding sprained ankle effects")
	REGISTER_COMMAND_AS(cmd_sprain_wrist_nofx, console_action_command, "Console", "Suppress Sprained Wrist Effects", 0xBF4210, "toggles the game's sprain_wrist_nofx console cheat, hiding sprained wrist effects")
	REGISTER_COMMAND_AS(cmd_suppress_breath_fx, console_action_command, "Console", "Suppress Breath Effects", 0xBF4D40, "toggles the game's suppress_breath_fx console cheat, hiding visible breath effects")

	// ---- utility ----
	REGISTER_COMMAND_AS(cmd_force_gc, console_action_command, "Console", "Force Garbage Collection", 0xBE2F20, "runs the game's force_gc console command to trigger a full garbage collection")
	REGISTER_COMMAND_AS(cmd_clear_force_sleep, console_action_command, "Console", "Clear Forced Sleep Length", 0xBDA530, "runs clear_force_sleep_length to clear the forced sleep length set by force_sleep_length")
	REGISTER_COMMAND_AS(cmd_close_ui, console_action_command, "Console", "Close UI", 0xBDA620, "runs the game's close_ui console command to dismiss the active in-game UI panel")
	REGISTER_COMMAND_AS(cmd_snow_shelter, console_action_command, "Console", "Build Snow Shelter", 0xBF2C00, "runs the game's snowshelter console command to build a snow shelter at the player")
	REGISTER_COMMAND_AS(cmd_snow_patch, console_action_command, "Console", "Snow Patch Debug", 0xBF2B50, "runs the game's snowpatch console command to toggle snow patch debug visualization")
	REGISTER_COMMAND_AS(cmd_lighting_preview, console_action_command, "Console", "Lighting Preview", 0xBE7150, "runs the game's lighting_preview console command to toggle the lighting preview mode")
}
