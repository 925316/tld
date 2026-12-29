#include "stdafx.hpp"
#include "backend/commands.hpp"

// Wrappers around the game's built-in developer console commands
// (ConsoleManager.CONSOLE_*). These are toggles/actions that take no
// arguments, so they can be invoked directly by RVA.
namespace
{
	// ---- player / movement ----
	REGISTER_COMMAND_AS(cmd_god, console_action_command, "Console", "God", 0xBE51F0, "toggles god mode, immediately curing afflictions and adding never-die and unlimited sprint")
	REGISTER_COMMAND_AS(cmd_ghost, console_action_command, "Console", "Ghost", 0xBE50E0, "toggles ghost mode so wildlife no longer notices you")
	REGISTER_COMMAND_AS(cmd_never_die, console_action_command, "Console", "Never Die", 0xBE9790, "toggles never-die mode so afflictions and damage cannot kill you")
	REGISTER_COMMAND_AS(cmd_invulnerable, console_action_command, "Console", "Invulnerable", 0xBE6990, "toggles invulnerability, locking condition at 100% without curing afflictions")
	REGISTER_COMMAND_AS(cmd_fly, console_action_command, "Console", "Fly", 0xBE5500, "toggles fly mode; WASD moves, E rises, Q descends, Space lands")
	REGISTER_COMMAND_AS(cmd_unlimited_sprint, console_action_command, "Console", "Unlimited Sprint", 0xBF76D0, "toggles unlimited sprint until entering a building or reaching 0% fatigue")
	REGISTER_COMMAND_AS(cmd_lock_player, console_action_command, "Console", "Lock Player", 0xBE7810, "toggles locking the player in place so movement is disabled")
	REGISTER_COMMAND_AS(cmd_lock_camera, console_action_command, "Console", "Lock Camera", 0xBE55D0, "toggles lock camera mode, fixing the camera in place")
	REGISTER_COMMAND_AS(cmd_force_crouch, console_action_command, "Console", "Force Crouch", 0xBE18C0, "toggles forced crouching so you cannot stand up")
	REGISTER_COMMAND_AS(cmd_force_walk, console_action_command, "Console", "Force Walk", 0xBE2A20, "toggles forced walking so you cannot run or sprint")
	REGISTER_COMMAND_AS(cmd_force_limp, console_action_command, "Console", "Force Limp", 0xBE1A30, "toggles forced limping so you cannot run")
	REGISTER_COMMAND_AS(cmd_force_limp_slow, console_action_command, "Console", "Force Slow Limp", 0xBE1B20, "toggles forced slow limping, preventing running and slowing movement")
	REGISTER_COMMAND_AS(cmd_force_no_sprain, console_action_command, "Console", "Force No Random Sprain", 0xBE2660, "toggles immunity to random sprains")
	REGISTER_COMMAND_AS(cmd_force_no_sprain_wrist, console_action_command, "Console", "Force No Wrist Sprain", 0xBE2940, "toggles immunity to wrist sprains")
	REGISTER_COMMAND_AS(cmd_force_mobility, console_action_command, "Console", "Force Mobility Reduction", 0xBE31B0, "toggles forced mobility reduction, slowing the player's movement")
	REGISTER_COMMAND_AS(cmd_well_fed, console_action_command, "Console", "Well Fed", 0xBF87D0, "grants the Well Fed buff, normally earned by staying fed for three days")
	REGISTER_COMMAND_AS(cmd_lamp_infinite, console_action_command, "Console", "Lamp Infinite Fuel", 0xBE6CB0, "toggles infinite fuel for the currently equipped storm lantern")
	REGISTER_COMMAND_AS(cmd_tough_clothes, console_action_command, "Console", "Tough Clothes", 0xBED3E0, "adds and equips a set of very durable clothing items")
	REGISTER_COMMAND_AS(cmd_cheat_death, console_action_command, "Console", "Cheat Death", 0xBD9E30, "applies the Cheat Death affliction and its condition penalties")
	REGISTER_COMMAND_AS(cmd_cheat_death_cure, console_action_command, "Console", "Cheat Death Cure", 0xBD9F20, "runs the game's console command to clear the Cheat Death affliction")

	// ---- affliction cures ----
	REGISTER_COMMAND_AS(cmd_afflictions_cure, console_action_command, "Console", "Cure All Afflictions", 0xBD57E0, "runs the game's console command to clear all afflictions")
	REGISTER_COMMAND_AS(cmd_blood_loss_cure, console_action_command, "Console", "Cure Blood Loss", 0xBD6CB0, "runs the game's console command to clear blood loss")
	REGISTER_COMMAND_AS(cmd_broken_rib_cure, console_action_command, "Console", "Cure Broken Rib", 0xBD7470, "runs the game's console command to clear a broken rib")
	REGISTER_COMMAND_AS(cmd_burns_cure, console_action_command, "Console", "Cure Burns", 0xBD80E0, "runs the game's console command to clear burns")
	REGISTER_COMMAND_AS(cmd_burns_electric_cure, console_action_command, "Console", "Cure Electric Burns", 0xBD8260, "runs the game's console command to clear electric burns")
	REGISTER_COMMAND_AS(cmd_cabin_fever_cure, console_action_command, "Console", "Cure Cabin Fever", 0xBD8450, "runs the game's console command to clear cabin fever")
	REGISTER_COMMAND_AS(cmd_chem_hazard_cure, console_action_command, "Console", "Cure Chemical Poisoning", 0xBD9FE0, "runs the game's console command to clear chemical poisoning")
	REGISTER_COMMAND_AS(cmd_dysentery_cure, console_action_command, "Console", "Cure Dysentery", 0xBDF620, "runs the game's console command to clear dysentery")
	REGISTER_COMMAND_AS(cmd_food_poison_cure, console_action_command, "Console", "Cure Food Poisoning", 0xBE3520, "runs the game's console command to clear food poisoning")
	REGISTER_COMMAND_AS(cmd_frostbite_cure, console_action_command, "Console", "Cure Frostbite", 0xBE39E0, "runs the game's console command to clear frostbite")
	REGISTER_COMMAND_AS(cmd_hypothermia_cure, console_action_command, "Console", "Cure Hypothermia", 0xBE5CB0, "runs the game's console command to clear hypothermia")
	REGISTER_COMMAND_AS(cmd_infection_cure, console_action_command, "Console", "Cure Infection", 0xBE63F0, "runs the game's console command to clear infection")
	REGISTER_COMMAND_AS(cmd_infection_risk_cure, console_action_command, "Console", "Cure Infection Risk", 0xBE6690, "runs the game's console command to clear infection risk")
	REGISTER_COMMAND_AS(cmd_parasites_cure, console_action_command, "Console", "Cure Intestinal Parasites", 0xBEACC0, "runs the game's console command to clear intestinal parasites")
	REGISTER_COMMAND_AS(cmd_lacerations_cure, console_action_command, "Console", "Cure Severe Lacerations", 0xBF0A60, "runs the game's console command to clear severe lacerations")
	REGISTER_COMMAND_AS(cmd_sour_stomach_cure, console_action_command, "Console", "Cure Sour Stomach", 0xBF2AF0, "runs the game's console command to clear sour stomach")
	REGISTER_COMMAND_AS(cmd_sprain_ankle_cure, console_action_command, "Console", "Cure Sprained Ankle", 0xBF3E60, "runs the game's console command to clear a sprained ankle")
	REGISTER_COMMAND_AS(cmd_sprain_wrist_cure, console_action_command, "Console", "Cure Sprained Wrist", 0xBF41B0, "runs the game's console command to clear a sprained wrist")
	REGISTER_COMMAND_AS(cmd_unsettled_sleep_cure, console_action_command, "Console", "Cure Unsettled Sleep", 0xBF7820, "runs the game's console command to clear unsettled sleep")
	REGISTER_COMMAND_AS(cmd_weak_constitution_cure, console_action_command, "Console", "Cure Weak Constitution", 0xBF86B0, "runs the game's console command to clear weak constitution")
	REGISTER_COMMAND_AS(cmd_weak_joints_cure, console_action_command, "Console", "Cure Weak Joints", 0xBF8770, "runs the game's console command to clear weak joints")
	REGISTER_COMMAND_AS(cmd_poor_circulation_cure, console_action_command, "Console", "Cure Poor Circulation", 0xBEBF50, "runs the game's console command to clear poor circulation")
	REGISTER_COMMAND_AS(cmd_diminished_state_cure, console_action_command, "Console", "Cure Diminished State", 0xBDE7A0, "runs the game's console command to clear diminished state")
	REGISTER_COMMAND_AS(cmd_suppress_frostbite, console_action_command, "Console", "Suppress Frostbite", 0xBF4F80, "toggles suppression of frostbite affliction effects")
	REGISTER_COMMAND_AS(cmd_suppress_hypothermia, console_action_command, "Console", "Suppress Hypothermia", 0xBF4E20, "toggles suppression of hypothermia affliction effects")
	REGISTER_COMMAND_AS(cmd_inhibit_toxic_headache, console_action_command, "Console", "Inhibit Toxic Fog Headache", 0xBE67B0, "toggles suppression of the toxic fog headache affliction")

	// ---- weather / time ----
	REGISTER_COMMAND_AS(cmd_suppress_blizzards, console_action_command, "Console", "Suppress Blizzards", 0xBF0AC0, "toggles suppression of blizzards")
	REGISTER_COMMAND_AS(cmd_force_aurora, console_action_command, "Console", "Force Aurora", 0xBE0ED0, "sets the time to midnight and starts an aurora that ramps up over time")
	REGISTER_COMMAND_AS(cmd_force_aurora_immediate, console_action_command, "Console", "Force Aurora Immediately", 0xBE1000, "starts an aurora immediately without the gradual ramp-up")
	REGISTER_COMMAND_AS(cmd_force_electrostatic_fog, console_action_command, "Console", "Force Electrostatic Fog", 0xBE0DD0, "forces electrostatic fog weather")
	REGISTER_COMMAND_AS(cmd_next_weather, console_action_command, "Console", "Next Weather", 0xBE9560, "advances to the next weather in the current weather set")
	REGISTER_COMMAND_AS(cmd_next_weather_set, console_action_command, "Console", "Next Weather Set", 0xBE9720, "advances to the next weather set")
	REGISTER_COMMAND_AS(cmd_turbo_weather, console_action_command, "Console", "Turbo Weather", 0xBF71D0, "runs the turbo weather command, which speeds up weather transitions")
	REGISTER_COMMAND_AS(cmd_random_weather, console_action_command, "Console", "Random Weather", 0xBEC590, "sets and locks a random weather, which may include toxic fog")
	REGISTER_COMMAND_AS(cmd_reload_weather_override, console_action_command, "Console", "Reload Weather Override", 0xBD4240, "reloads the scene weather override data used by the current region")
	REGISTER_COMMAND_AS(cmd_time_accelerate, console_action_command, "Console", "Accelerate Time", 0xBF6D40, "runs the time accelerate command to fast-forward several minutes")
	REGISTER_COMMAND_AS(cmd_pass_time, console_action_command, "Console", "Pass Time", 0xBEAA10, "runs the pass time command to skip hours like the radial menu")

	// ---- world ----
	REGISTER_COMMAND_AS(cmd_save, console_action_command, "Console", "Save Game", 0xBEDEE0, "saves the current game")
	REGISTER_COMMAND_AS(cmd_auto_save, console_action_command, "Console", "Auto Save", 0xBD6060, "sets the legacy autosave interval in minutes; has no effect in current builds")
	REGISTER_COMMAND_AS(cmd_clear_junk, console_action_command, "Console", "Clear Junk", 0xBDA5B0, "runs the clear junk command to remove junk from the current location")
	REGISTER_COMMAND_AS(cmd_hide_watermark, console_action_command, "Console", "Hide Test Watermark", 0xBE5990, "hides the test build watermark overlay")
	REGISTER_COMMAND_AS(cmd_map_gps, console_action_command, "Console", "Map GPS", 0xBFAE30, "toggles showing your current location on the map")

	// ---- animals / AI ----
	REGISTER_COMMAND_AS(cmd_kill_all_animals, console_action_command, "Console", "Kill All Animals", 0xBF9520, "kills all animals in the current region")
	REGISTER_COMMAND_AS(cmd_disable_ai, console_action_command, "Console", "Disable AI", 0xBDAD40, "toggles wildlife AI off")
	REGISTER_COMMAND_AS(cmd_npc_invulnerable, console_action_command, "Console", "NPC Invulnerable", 0xBEA4E0, "toggles invulnerability for NPCs so they take no damage")
	REGISTER_COMMAND_AS(cmd_npc_disable_conditions, console_action_command, "Console", "NPC Disable Conditions", 0xBE9D30, "toggles disabling conditions and afflictions on NPCs")
	REGISTER_COMMAND_AS(cmd_force_howl, console_action_command, "Console", "Force Wolf Howl", 0xBE2C10, "forces wolves to howl")
	REGISTER_COMMAND_AS(cmd_struggle_partner_flee, console_action_command, "Console", "Make Struggle Partner Flee", 0xBE8C30, "ends the current struggle and makes the attacking animal flee")
	REGISTER_COMMAND_AS(cmd_carrion_stagger, console_action_command, "Console", "Carrion Stagger", 0xBD8B20, "toggles staggered updates for carrion objects to spread the per-frame load")

	// ---- items ----
	REGISTER_COMMAND_AS(cmd_buffs_lose_all, console_action_command, "Console", "Remove All Buffs", 0xBD7F90, "removes all active buffs such as Well Fed and Warming")
	REGISTER_COMMAND_AS(cmd_gear_lost_and_found, console_action_command, "Console", "Add Lost and Found Gear", 0xBD4800, "adds the lost-and-found gear to your inventory")
	REGISTER_COMMAND_AS(cmd_drop_scatter_in_hands, console_action_command, "Console", "Drop Held Item Scattered", 0xBF6980, "drops the item in your hands on the ground some distance away")
	REGISTER_COMMAND_AS(cmd_stow_item, console_action_command, "Console", "Stow Held Item", 0xBF6CE0, "stows the item currently held in your hands")
	REGISTER_COMMAND_AS(cmd_unequip_immediate, console_action_command, "Console", "Unequip Immediately", 0xBF75D0, "immediately unequips your currently equipped item")
	REGISTER_COMMAND_AS(cmd_fire_starting_success, console_action_command, "Console", "Force Fire Start Success", 0xBE2E40, "toggles guaranteed success when starting a fire")
	REGISTER_COMMAND_AS(cmd_force_no_jam, console_action_command, "Console", "Force No Jam", 0xBE2840, "toggles the rifle and revolver never jamming")
	REGISTER_COMMAND_AS(cmd_force_jam, console_action_command, "Console", "Force Jam", 0xBE2740, "forces the rifle or revolver to jam")

	// ---- camera / render ----
	REGISTER_COMMAND_AS(cmd_disable_ambient_sway, console_action_command, "Console", "Disable Ambient Sway", 0xBF6790, "disables the subtle ambient swaying of the camera")
	REGISTER_COMMAND_AS(cmd_disable_aim_sway, console_action_command, "Console", "Disable Aim Sway", 0xBF6460, "disables weapon sway while aiming")
	REGISTER_COMMAND_AS(cmd_disable_aim_shake, console_action_command, "Console", "Disable Aim Shake", 0xBF6670, "disables aim shake caused by freezing")
	REGISTER_COMMAND_AS(cmd_disable_aim_stamina, console_action_command, "Console", "Disable Aim Stamina", 0xBF6550, "stops aiming the rifle from draining stamina")
	REGISTER_COMMAND_AS(cmd_disable_aim_breath, console_action_command, "Console", "Disable Aim Breath", 0xBF6340, "prevents panting from affecting your aim after sprinting")
	REGISTER_COMMAND_AS(cmd_disable_aim_dof, console_action_command, "Console", "Disable Aim Depth of Field", 0xBF6BC0, "disables the depth-of-field blur while aiming")
	REGISTER_COMMAND_AS(cmd_show_fps, console_action_command, "Console", "Show FPS", 0xBF1860, "toggles the on-screen frames-per-second counter")
	REGISTER_COMMAND_AS(cmd_show_coords, console_action_command, "Console", "Show Coordinates", 0xBF1360, "toggles the on-screen player coordinates display")
	REGISTER_COMMAND_AS(cmd_show_calories, console_action_command, "Console", "Show Calories", 0xBF1280, "toggles the on-screen calories display")
	REGISTER_COMMAND_AS(cmd_show_temperature, console_action_command, "Console", "Show Temperature", 0xBF1D90, "toggles the on-screen temperature display")
	REGISTER_COMMAND_AS(cmd_show_days_survived, console_action_command, "Console", "Show Days Survived", 0xBF16F0, "toggles the on-screen days survived display")
	REGISTER_COMMAND_AS(cmd_farclip, console_action_command, "Console", "Far Clip Distance", 0xBDFCA0, "sets the camera's far clip distance in meters")
	REGISTER_COMMAND_AS(cmd_vsync, console_action_command, "Console", "Toggle VSync", 0xBF7B60, "toggles vertical sync")
}
