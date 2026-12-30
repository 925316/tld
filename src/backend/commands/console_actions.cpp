#include "stdafx.hpp"
#include "backend/commands.hpp"

// Wrappers around the game's built-in developer console commands
// (ConsoleManager.CONSOLE_*). Real boolean toggles are registered as
// stateful commands driven by their underlying fields or by paired
// console invocations; one-shot debug actions stay actions.
namespace
{
	class fly_mode_command : public command
	{
	public:
		fly_mode_command() : command("Console", "Fly") {}

		const char* hint() const override { return "enters fly mode while enabled and exits it when disabled"; }

		void on_enable() override
		{
			if (m_active || !g_game_assembly_base) return;
			if (fly_state() == 0) invoke_console(0xBE5500);
			m_active = true;
		}

		void on_disable() override { restore(); }
		void on_shutdown() override { restore(); }

	private:
		static int fly_state()
		{
			if (!g_game_assembly_base) return -1;
			void* klass = *reinterpret_cast<void**>(g_game_assembly_base + 0x51BD608);
			if (!klass) return -1;
			void* fields = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(klass) + 0xB8);
			if (!fields) return -1;
			return *reinterpret_cast<int*>(fields);
		}

		static void invoke_console(uintptr_t rva)
		{
			using console_fn = void (*)(void*);
			reinterpret_cast<console_fn>(g_game_assembly_base + rva)(nullptr);
		}

		void restore()
		{
			if (!m_active) return;
			if (fly_state() == 1) invoke_console(0xBE5500);
			m_active = false;
		}

		bool m_active = false;
	};

	// ---- player / movement ----
	REGISTER_COMMAND_AS(cmd_god, console_toggle_command, "Console", "God", 0xBE51F0, "toggles god mode, curing afflictions and enabling never-die and unlimited sprint when turned on")
	REGISTER_COMMAND_AS(cmd_ghost, bool_field_command, "Console", "Ghost", &get_player_manager, offsets::ghost_mode, true, "keeps ghost mode on so wildlife no longer notices you while enabled")
	REGISTER_COMMAND_AS(cmd_never_die, bool_field_command, "Console", "Never Die", &get_condition, offsets::never_die, true, "keeps the condition never-die flag on while enabled so afflictions and damage cannot kill you")
	REGISTER_COMMAND_AS(cmd_invulnerable, bool_field_command, "Console", "Invulnerable", &get_condition, offsets::invulnerable, true, "keeps the condition invulnerable flag on while enabled, locking condition at 100% without curing afflictions")
	REGISTER_COMMAND(fly_mode_command)
	REGISTER_COMMAND_AS(cmd_unlimited_sprint, static_bool_field_command, "Console", "Unlimited Sprint", &gm_get_player_movement, offsets::player_movement_unlimited_sprint, true, "keeps the player movement unlimited-sprint flag on while enabled")
	REGISTER_COMMAND_AS(cmd_lock_player, bool_field_command, "Console", "Lock Player", &get_player_manager, offsets::player_freeze_movement, true, "keeps the player frozen in place while enabled so movement is disabled")
	REGISTER_COMMAND_AS(cmd_force_crouch, int_field_command, "Console", "Force Crouch", &gm_get_player_movement, offsets::player_forced_movement, 1, "keeps forced movement set to crouch while enabled so you cannot stand up")
	REGISTER_COMMAND_AS(cmd_force_walk, int_field_command, "Console", "Force Walk", &gm_get_player_movement, offsets::player_forced_movement, 2, "keeps forced movement set to walk while enabled so you cannot run or sprint")
	REGISTER_COMMAND_AS(cmd_force_limp, int_field_command, "Console", "Force Limp", &gm_get_player_movement, offsets::player_forced_movement, 3, "keeps forced movement set to limp while enabled so you cannot run")
	REGISTER_COMMAND_AS(cmd_force_limp_slow, int_field_command, "Console", "Force Slow Limp", &gm_get_player_movement, offsets::player_forced_movement, 4, "keeps forced movement set to slow limp while enabled, preventing running and slowing movement")
	REGISTER_COMMAND_AS(cmd_force_no_sprain, bool_field_command, "Console", "Force No Random Sprain", &gm_get_player_movement, offsets::player_force_no_random_sprain, true, "keeps the no-random-sprain flag on while enabled")
	REGISTER_COMMAND_AS(cmd_force_no_sprain_wrist, bool_field_command, "Console", "Force No Wrist Sprain", &gm_get_sprained_wrist, offsets::sprained_wrist_no_sprain_forced, true, "keeps the no-wrist-sprain flag on while enabled")
	REGISTER_COMMAND_AS(cmd_force_mobility, static_float_slider_command, "Console", "Forced Mobility Reduction", &gm_get_player_movement,
		offsets::player_movement_forced_mobility_reduction, 0.5f, 0.0f, 1.0f, "%.2f",
		"sets PlayerMovement.m_ForcedMobilityReduction while enabled (0.00 to 1.00)")
	REGISTER_COMMAND_AS(cmd_well_fed, console_action_command, "Console", "Well Fed", 0xBF87D0, "grants the Well Fed buff, normally earned by staying fed for three days")
	REGISTER_COMMAND_AS(cmd_lamp_infinite, console_toggle_command, "Console", "Lamp Infinite Fuel", 0xBE6CB0, "toggles infinite fuel for storm lanterns")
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
	REGISTER_COMMAND_AS(cmd_suppress_frostbite, bool_field_command, "Console", "Suppress Frostbite", &gm_get_frostbite, offsets::frostbite_suppress, true, "keeps frostbite suppression enabled while this switch is on")
	REGISTER_COMMAND_AS(cmd_suppress_hypothermia, bool_field_command, "Console", "Suppress Hypothermia", &gm_get_hypothermia, offsets::hypothermia_suppress, true, "keeps hypothermia suppression enabled while this switch is on")
	REGISTER_COMMAND_AS(cmd_inhibit_toxic_headache, bool_field_command, "Console", "Inhibit Toxic Fog Headache", &gm_get_toxic_fog, offsets::toxic_fog_allow_headache, false, "keeps the toxic fog headache permission off while this switch is on")

	// ---- weather / time ----
	REGISTER_COMMAND_AS(cmd_suppress_blizzards, static_bool_field_command, "Console", "Suppress Blizzards", &gm_get_weather_transition, offsets::weather_suppress_blizzards, true, "keeps the blizzard suppression static flag on while enabled")
	REGISTER_COMMAND_AS(cmd_force_aurora, console_action_command, "Console", "Force Aurora", 0xBE0ED0, "sets the time to midnight and starts an aurora that ramps up over time")
	REGISTER_COMMAND_AS(cmd_force_aurora_immediate, console_action_command, "Console", "Force Aurora Immediately", 0xBE1000, "starts an aurora immediately without the gradual ramp-up")
	REGISTER_COMMAND_AS(cmd_force_electrostatic_fog, console_action_command, "Console", "Force Electrostatic Fog", 0xBE0DD0, "forces electrostatic fog weather")
	REGISTER_COMMAND_AS(cmd_next_weather, console_action_command, "Console", "Next Weather", 0xBE9560, "advances to the next weather in the current weather set")
	REGISTER_COMMAND_AS(cmd_next_weather_set, console_action_command, "Console", "Next Weather Set", 0xBE9720, "advances to the next weather set")
	REGISTER_COMMAND_AS(cmd_random_weather, console_action_command, "Console", "Random Weather", 0xBEC590, "sets and locks a random weather, which may include toxic fog")
	REGISTER_COMMAND_AS(cmd_reload_weather_override, console_action_command, "Console", "Reload Weather Override", 0xBD4240, "reloads the scene weather override data used by the current region")

	// ---- world ----
	REGISTER_COMMAND_AS(cmd_save, console_action_command, "Console", "Save Game", 0xBEDEE0, "saves the current game")
	REGISTER_COMMAND_AS(cmd_clear_junk, console_action_command, "Console", "Clear Junk", 0xBDA5B0, "runs the clear junk command to remove junk from the current location")
	REGISTER_COMMAND_AS(cmd_hide_watermark, console_toggle_command, "Console", "Hide Test Watermark", 0xBE5990, "toggles hiding the test build watermark overlay")
	REGISTER_COMMAND_AS(cmd_map_gps, console_toggle_command, "Console", "Map GPS", 0xBFAE30, "toggles showing your current location on the map")

	// ---- animals / AI ----
	REGISTER_COMMAND_AS(cmd_kill_all_animals, console_action_command, "Console", "Kill All Animals", 0xBF9520, "kills all animals in the current region")
	REGISTER_COMMAND_AS(cmd_disable_ai, console_toggle_command, "Console", "Disable AI", 0xBDAD40, "toggles wildlife AI off and back on")
	REGISTER_COMMAND_AS(cmd_npc_invulnerable, console_toggle_command, "Console", "NPC Invulnerable", 0xBEA4E0, "toggles invulnerability for NPCs so they take no damage")
	REGISTER_COMMAND_AS(cmd_npc_disable_conditions, console_toggle_command, "Console", "NPC Disable Conditions", 0xBE9D30, "toggles disabling conditions and afflictions on NPCs")
	REGISTER_COMMAND_AS(cmd_force_howl, console_action_command, "Console", "Force Wolf Howl", 0xBE2C10, "forces wolves to howl")
	REGISTER_COMMAND_AS(cmd_struggle_partner_flee, console_action_command, "Console", "Make Struggle Partner Flee", 0xBE8C30, "ends the current struggle and makes the attacking animal flee")
	REGISTER_COMMAND_AS(cmd_carrion_stagger, console_toggle_command, "Console", "Carrion Stagger", 0xBD8B20, "toggles staggered updates for carrion objects to spread the per-frame load")

	// ---- items ----
	REGISTER_COMMAND_AS(cmd_buffs_lose_all, console_action_command, "Console", "Remove All Buffs", 0xBD7F90, "removes all active buffs such as Well Fed and Warming")
	REGISTER_COMMAND_AS(cmd_drop_scatter_in_hands, console_action_command, "Console", "Drop Held Item Scattered", 0xBF6980, "drops the item in your hands on the ground some distance away")
	REGISTER_COMMAND_AS(cmd_stow_item, console_action_command, "Console", "Stow Held Item", 0xBF6CE0, "stows the item currently held in your hands")
	REGISTER_COMMAND_AS(cmd_unequip_immediate, console_action_command, "Console", "Unequip Immediately", 0xBF75D0, "immediately unequips your currently equipped item")
	REGISTER_COMMAND_AS(cmd_fire_starting_success, console_toggle_command, "Console", "Force Fire Start Success", 0xBE2E40, "toggles guaranteed success when starting a fire")
	REGISTER_COMMAND_AS(cmd_force_no_jam, console_toggle_command, "Console", "Force No Jam", 0xBE2840, "toggles the rifle and revolver never jamming")
	REGISTER_COMMAND_AS(cmd_force_jam, console_toggle_command, "Console", "Force Jam", 0xBE2740, "toggles forcing the rifle or revolver to jam")

	// ---- camera / render ----
	REGISTER_COMMAND_AS(cmd_disable_ambient_sway, console_toggle_command, "Console", "Disable Ambient Sway", 0xBF6790, "toggles disabling the subtle ambient swaying of the camera")
	REGISTER_COMMAND_AS(cmd_disable_aim_sway, console_toggle_command, "Console", "Disable Aim Sway", 0xBF6460, "toggles disabling weapon sway while aiming")
	REGISTER_COMMAND_AS(cmd_disable_aim_shake, console_toggle_command, "Console", "Disable Aim Shake", 0xBF6670, "toggles disabling aim shake caused by freezing")
	REGISTER_COMMAND_AS(cmd_disable_aim_stamina, console_toggle_command, "Console", "Disable Aim Stamina", 0xBF6550, "toggles stopping aim from draining stamina")
	REGISTER_COMMAND_AS(cmd_disable_aim_breath, console_toggle_command, "Console", "Disable Aim Breath", 0xBF6340, "toggles preventing panting from affecting your aim after sprinting")
	REGISTER_COMMAND_AS(cmd_disable_aim_dof, console_toggle_command, "Console", "Disable Aim Depth of Field", 0xBF6BC0, "toggles disabling the depth-of-field blur while aiming")
	REGISTER_COMMAND_AS(cmd_show_fps, console_toggle_command, "Console", "Show FPS", 0xBF1860, "toggles the on-screen frames-per-second counter")
	REGISTER_COMMAND_AS(cmd_show_coords, console_toggle_command, "Console", "Show Coordinates", 0xBF1360, "toggles the on-screen player coordinates display")
	REGISTER_COMMAND_AS(cmd_show_calories, console_toggle_command, "Console", "Show Calories", 0xBF1280, "toggles the on-screen calories display")
	REGISTER_COMMAND_AS(cmd_show_temperature, console_toggle_command, "Console", "Show Temperature", 0xBF1D90, "toggles the on-screen temperature display")
	REGISTER_COMMAND_AS(cmd_show_days_survived, console_toggle_command, "Console", "Show Days Survived", 0xBF16F0, "toggles the on-screen days survived display")
	REGISTER_COMMAND_AS(cmd_vsync, console_toggle_command, "Console", "Toggle VSync", 0xBF7B60, "toggles vertical sync")
}
