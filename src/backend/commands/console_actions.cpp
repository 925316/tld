#include "stdafx.hpp"
#include "backend/commands.hpp"

// Wrappers around the game's built-in developer console commands
// (ConsoleManager.CONSOLE_*). These are toggles/actions that take no
// arguments, so they can be invoked directly by RVA.
namespace
{
	// ---- player / movement ----
	REGISTER_COMMAND_AS(cmd_god, console_action_command, "Console", "God", 0xBBEB00)
	REGISTER_COMMAND_AS(cmd_ghost, console_action_command, "Console", "Ghost", 0xBBE9F0)
	REGISTER_COMMAND_AS(cmd_never_die, console_action_command, "Console", "Never Die", 0xBC3060)
	REGISTER_COMMAND_AS(cmd_invulnerable, console_action_command, "Console", "Invulnerable", 0xBC0420)
	REGISTER_COMMAND_AS(cmd_fly, console_action_command, "Console", "Fly", 0xBBEE10)
	REGISTER_COMMAND_AS(cmd_unlimited_sprint, console_action_command, "Console", "Unlimited Sprint", 0xBD0DB0)
	REGISTER_COMMAND_AS(cmd_lock_player, console_action_command, "Console", "Lock Player", 0xBC12A0)
	REGISTER_COMMAND_AS(cmd_lock_camera, console_action_command, "Console", "Lock Camera", 0xBBEEE0)
	REGISTER_COMMAND_AS(cmd_force_crouch, console_action_command, "Console", "Force Crouch", 0xBBB1D0)
	REGISTER_COMMAND_AS(cmd_force_walk, console_action_command, "Console", "Force Walk", 0xBBC330)
	REGISTER_COMMAND_AS(cmd_force_limp, console_action_command, "Console", "Force Limp", 0xBBB340)
	REGISTER_COMMAND_AS(cmd_force_limp_slow, console_action_command, "Console", "Force Limp Slow", 0xBBB430)
	REGISTER_COMMAND_AS(cmd_force_no_sprain, console_action_command, "Console", "Force No Random Sprain", 0xBBBF70)
	REGISTER_COMMAND_AS(cmd_force_no_sprain_wrist, console_action_command, "Console", "Force No Sprain Wrist", 0xBBC250)
	REGISTER_COMMAND_AS(cmd_force_mobility, console_action_command, "Console", "Force Mobility Reduction", 0xBBCAC0)
	REGISTER_COMMAND_AS(cmd_well_fed, console_action_command, "Console", "Well Fed", 0xBD1EB0)
	REGISTER_COMMAND_AS(cmd_lamp_infinite, console_action_command, "Console", "Lamp Infinite", 0xBC0740)
	REGISTER_COMMAND_AS(cmd_tough_clothes, console_action_command, "Console", "Tough Clothes", 0xBC6BC0)
	REGISTER_COMMAND_AS(cmd_cheat_death, console_action_command, "Console", "Cheat Death", 0xBB3930)
	REGISTER_COMMAND_AS(cmd_cheat_death_cure, console_action_command, "Console", "Cheat Death Cure", 0xBB3A20)

	// ---- affliction cures ----
	REGISTER_COMMAND_AS(cmd_afflictions_cure, console_action_command, "Console", "Cure All Afflictions", 0xBAF3D0)
	REGISTER_COMMAND_AS(cmd_blood_loss_cure, console_action_command, "Console", "Cure Blood Loss", 0xBB08A0)
	REGISTER_COMMAND_AS(cmd_broken_rib_cure, console_action_command, "Console", "Cure Broken Rib", 0xBB1060)
	REGISTER_COMMAND_AS(cmd_burns_cure, console_action_command, "Console", "Cure Burns", 0xBB1CD0)
	REGISTER_COMMAND_AS(cmd_burns_electric_cure, console_action_command, "Console", "Cure Electric Burns", 0xBB1E50)
	REGISTER_COMMAND_AS(cmd_cabin_fever_cure, console_action_command, "Console", "Cure Cabin Fever", 0xBB2040)
	REGISTER_COMMAND_AS(cmd_chem_hazard_cure, console_action_command, "Console", "Cure Chemical Poisoning", 0xBB3AE0)
	REGISTER_COMMAND_AS(cmd_dysentery_cure, console_action_command, "Console", "Cure Dysentery", 0xBB9120)
	REGISTER_COMMAND_AS(cmd_food_poison_cure, console_action_command, "Console", "Cure Food Poisoning", 0xBBCE30)
	REGISTER_COMMAND_AS(cmd_frostbite_cure, console_action_command, "Console", "Cure Frostbite", 0xBBD2F0)
	REGISTER_COMMAND_AS(cmd_hypothermia_cure, console_action_command, "Console", "Cure Hypothermia", 0xBBF740)
	REGISTER_COMMAND_AS(cmd_infection_cure, console_action_command, "Console", "Cure Infection", 0xBBFE80)
	REGISTER_COMMAND_AS(cmd_infection_risk_cure, console_action_command, "Console", "Cure Infection Risk", 0xBC0120)
	REGISTER_COMMAND_AS(cmd_parasites_cure, console_action_command, "Console", "Cure Intestinal Parasites", 0xBC4570)
	REGISTER_COMMAND_AS(cmd_lacerations_cure, console_action_command, "Console", "Cure Severe Lacerations", 0xBCA1B0)
	REGISTER_COMMAND_AS(cmd_sour_stomach_cure, console_action_command, "Console", "Cure Sour Stomach", 0xBCBED0)
	REGISTER_COMMAND_AS(cmd_sprain_ankle_cure, console_action_command, "Console", "Cure Sprained Ankle", 0xBCD240)
	REGISTER_COMMAND_AS(cmd_sprain_wrist_cure, console_action_command, "Console", "Cure Sprained Wrist", 0xBCD590)
	REGISTER_COMMAND_AS(cmd_unsettled_sleep_cure, console_action_command, "Console", "Cure Unsettled Sleep", 0xBD0F00)
	REGISTER_COMMAND_AS(cmd_weak_constitution_cure, console_action_command, "Console", "Cure Weak Constitution", 0xBD1D90)
	REGISTER_COMMAND_AS(cmd_weak_joints_cure, console_action_command, "Console", "Cure Weak Joints", 0xBD1E50)
	REGISTER_COMMAND_AS(cmd_poor_circulation_cure, console_action_command, "Console", "Cure Poor Circulation", 0xBC5730)
	REGISTER_COMMAND_AS(cmd_diminished_state_cure, console_action_command, "Console", "Cure Diminished State", 0xBB82A0)
	REGISTER_COMMAND_AS(cmd_suppress_frostbite, console_action_command, "Console", "Suppress Frostbite", 0xBCE660)
	REGISTER_COMMAND_AS(cmd_suppress_hypothermia, console_action_command, "Console", "Suppress Hypothermia", 0xBCE500)
	REGISTER_COMMAND_AS(cmd_inhibit_toxic_headache, console_action_command, "Console", "Inhibit Toxic Fog Headache", 0xBC0240)

	// ---- weather / time ----
	REGISTER_COMMAND_AS(cmd_suppress_blizzards, console_action_command, "Console", "Suppress Blizzards", 0xBCA210)
	REGISTER_COMMAND_AS(cmd_force_aurora, console_action_command, "Console", "Force Aurora", 0xBBA7E0)
	REGISTER_COMMAND_AS(cmd_force_aurora_immediate, console_action_command, "Console", "Force Aurora Immediate", 0xBBA910)
	REGISTER_COMMAND_AS(cmd_force_electrostatic_fog, console_action_command, "Console", "Force Electrostatic Fog", 0xBBA6E0)
	REGISTER_COMMAND_AS(cmd_next_weather, console_action_command, "Console", "Next Weather", 0xBC2E30)
	REGISTER_COMMAND_AS(cmd_next_weather_set, console_action_command, "Console", "Next Weather Set", 0xBC2FF0)
	REGISTER_COMMAND_AS(cmd_turbo_weather, console_action_command, "Console", "Turbo Weather", 0xBD08B0)
	REGISTER_COMMAND_AS(cmd_random_weather, console_action_command, "Console", "Random Weather", 0xBC5D70)
	REGISTER_COMMAND_AS(cmd_reload_weather_override, console_action_command, "Console", "Reload Weather Override", 0xBADE30)
	REGISTER_COMMAND_AS(cmd_time_accelerate, console_action_command, "Console", "Accelerate Time", 0xBD0420)
	REGISTER_COMMAND_AS(cmd_pass_time, console_action_command, "Console", "Pass Time", 0xBC42C0)

	// ---- world ----
	REGISTER_COMMAND_AS(cmd_save, console_action_command, "Console", "Save Game", 0xBC76C0)
	REGISTER_COMMAND_AS(cmd_auto_save, console_action_command, "Console", "Auto Save", 0xBBFC50)
	REGISTER_COMMAND_AS(cmd_clear_junk, console_action_command, "Console", "Clear Junk", 0xBB40B0)
	REGISTER_COMMAND_AS(cmd_hide_watermark, console_action_command, "Console", "Hide Test Watermark", 0xBBF2A0)
	REGISTER_COMMAND_AS(cmd_map_gps, console_action_command, "Console", "Map GPS", 0xBD4460)

	// ---- animals / AI ----
	REGISTER_COMMAND_AS(cmd_kill_all_animals, console_action_command, "Console", "Kill All Animals", 0xBD2C80)
	REGISTER_COMMAND_AS(cmd_disable_ai, console_action_command, "Console", "Disable AI", 0xBB4840)
	REGISTER_COMMAND_AS(cmd_npc_invulnerable, console_action_command, "Console", "NPC Invulnerable", 0xBC3DB0)
	REGISTER_COMMAND_AS(cmd_npc_disable_conditions, console_action_command, "Console", "NPC Disable Conditions", 0xBC3600)
	REGISTER_COMMAND_AS(cmd_force_howl, console_action_command, "Console", "Force Wolf Howl", 0xBBC520)
	REGISTER_COMMAND_AS(cmd_struggle_partner_flee, console_action_command, "Console", "Make Struggle Partner Flee", 0xBC2500)
	REGISTER_COMMAND_AS(cmd_carrion_stagger, console_action_command, "Console", "Carrion Stagger", 0xBB2710)

	// ---- items ----
	REGISTER_COMMAND_AS(cmd_buffs_lose_all, console_action_command, "Console", "Remove All Buffs", 0xBB1B80)
	REGISTER_COMMAND_AS(cmd_gear_lost_and_found, console_action_command, "Console", "Add Lost And Found Gear", 0xBAE3F0)
	REGISTER_COMMAND_AS(cmd_drop_scatter_in_hands, console_action_command, "Console", "Drop Scatter Item In Hands", 0xBD0060)
	REGISTER_COMMAND_AS(cmd_stow_item, console_action_command, "Console", "Stow Item In Hands", 0xBD03C0)
	REGISTER_COMMAND_AS(cmd_unequip_immediate, console_action_command, "Console", "Unequip Immediately", 0xBD0CB0)
	REGISTER_COMMAND_AS(cmd_fire_starting_success, console_action_command, "Console", "Force Fire Start Success", 0xBBC750)
	REGISTER_COMMAND_AS(cmd_force_no_jam, console_action_command, "Console", "Force No Jam", 0xBBC150)
	REGISTER_COMMAND_AS(cmd_force_jam, console_action_command, "Console", "Force Jam", 0xBBC050)

	// ---- camera / render ----
	REGISTER_COMMAND_AS(cmd_disable_ambient_sway, console_action_command, "Console", "Disable Ambient Sway", 0xBCFE70)
	REGISTER_COMMAND_AS(cmd_disable_aim_sway, console_action_command, "Console", "Disable Aim Sway", 0xBCFB40)
	REGISTER_COMMAND_AS(cmd_disable_aim_shake, console_action_command, "Console", "Disable Aim Shake", 0xBCFD50)
	REGISTER_COMMAND_AS(cmd_disable_aim_stamina, console_action_command, "Console", "Disable Aim Stamina", 0xBCFC30)
	REGISTER_COMMAND_AS(cmd_disable_aim_breath, console_action_command, "Console", "Disable Aim Breath", 0xBCFA20)
	REGISTER_COMMAND_AS(cmd_disable_aim_dof, console_action_command, "Console", "Disable Aim Depth Of Field", 0xBD02A0)
	REGISTER_COMMAND_AS(cmd_show_fps, console_action_command, "Console", "Show FPS", 0xBCAD20)
	REGISTER_COMMAND_AS(cmd_show_coords, console_action_command, "Console", "Show Coordinates", 0xBCA820)
	REGISTER_COMMAND_AS(cmd_show_calories, console_action_command, "Console", "Show Calories", 0xBCA740)
	REGISTER_COMMAND_AS(cmd_show_temperature, console_action_command, "Console", "Show Temperature", 0xBCB250)
	REGISTER_COMMAND_AS(cmd_show_days_survived, console_action_command, "Console", "Show Days Survived", 0xBCABB0)
	REGISTER_COMMAND_AS(cmd_farclip, console_action_command, "Console", "Far Clip", 0xBB95B0)
	REGISTER_COMMAND_AS(cmd_vsync, console_action_command, "Console", "Toggle VSync", 0xBD1240)
}
