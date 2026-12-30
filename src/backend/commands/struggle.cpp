#include "stdafx.hpp"
#include "backend/commands.hpp"

namespace
{
	// Zeroes every damage scalar applied to the player during a struggle.
	class no_struggle_damage : public command
	{
	public:
		bool restores_writes() const override { return true; }

		no_struggle_damage() : command("Combat", "No Struggle Damage") {}

		void on_tick() override
		{
			void* s = comp(&gm_get_player_struggle);
			if (!s) return;
			uintptr_t a = reinterpret_cast<uintptr_t>(s);
			write_float(a, offsets::struggle_bear_condition_loss, 0.0f);
			write_float(a, offsets::struggle_moose_condition_loss, 0.0f);
			write_float(a, offsets::struggle_wolf_damage_per_second, 0.0f);
			write_float(a, offsets::struggle_cougar_damage_per_second, 0.0f);
			write_float(a, offsets::struggle_wolf_clothing_damage_min, 0.0f);
			write_float(a, offsets::struggle_wolf_clothing_damage_max, 0.0f);
			write_float(a, offsets::struggle_bear_clothing_damage_min, 0.0f);
			write_float(a, offsets::struggle_bear_clothing_damage_max, 0.0f);
			write_float(a, offsets::struggle_cougar_clothing_damage_min, 0.0f);
			write_float(a, offsets::struggle_cougar_clothing_damage_max, 0.0f);
		}

		const char* hint() const override { return "zeroes condition loss and clothing damage from wolf, bear, moose, and cougar struggles"; }
	};

	class no_knockout : public command
	{
	public:
		bool restores_writes() const override { return true; }

		no_knockout() : command("Combat", "No Struggle Knockout") {}

		void on_tick() override
		{
			void* s = comp(&gm_get_player_struggle);
			if (!s) return;
			uintptr_t a = reinterpret_cast<uintptr_t>(s);
			write_float(a, offsets::struggle_stunned_after_bear, 0.0f);
			write_float(a, offsets::struggle_stunned_after_wolf, 0.0f);
			write_float(a, offsets::struggle_stunned_after_cougar, 0.0f);
		}

		const char* hint() const override { return "removes the stun after wolf, bear, and cougar struggles"; }
	};

	REGISTER_COMMAND(no_struggle_damage)
	REGISTER_COMMAND(no_knockout)

	REGISTER_COMMAND_AS(predator_flees_on_hit, float_field_command, "Combat", "Predator Flees On Hit",
		&gm_get_player_struggle, offsets::struggle_flee_chance_on_hit, 1.0f,
		"sets the chance a predator flees when hit in a struggle to 100%")
	REGISTER_COMMAND_AS(predator_flees_on_shot, float_field_command, "Combat", "Predator Flees On Shot",
		&gm_get_player_struggle, offsets::struggle_flee_chance_on_shot, 1.0f,
		"sets the chance a predator flees when shot in a struggle to 100%")
	REGISTER_COMMAND_AS(disable_struggle_system, bool_field_command, "Combat", "Disable Struggle System",
		&gm_get_player_struggle, offsets::struggle_system_enabled, false,
		"disables predator struggles entirely")
	REGISTER_COMMAND_AS(struggle_bear_condition_loss, float_slider_command, "Combat", "Bear Attack Condition Loss",
		&gm_get_player_struggle, offsets::struggle_bear_condition_loss, 0.0f, 0.0f, 100.0f, "%.0f%%",
		"sets condition lost during a bear struggle; 0 removes the loss")
	REGISTER_COMMAND_AS(struggle_wolf_damage, float_slider_command, "Combat", "Wolf Damage/Second",
		&gm_get_player_struggle, offsets::struggle_wolf_damage_per_second, 0.0f, 0.0f, 100.0f, "%.1f",
		"sets damage per second taken during a wolf struggle")
}
