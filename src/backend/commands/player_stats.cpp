#include "stdafx.hpp"
#include "backend/commands.hpp"

namespace
{
	// Keeps condition HP pinned to the current max.
	class infinite_hp : public command
	{
	public:
		infinite_hp() : command("Player", "Infinite HP") {}

		const char* hint() const override { return "keeps condition HP pinned to max every frame while enabled"; }

		void on_tick() override
		{
			void* cond = comp(&get_condition);
			if (!cond) return;
			uintptr_t c = reinterpret_cast<uintptr_t>(cond);
			write_float(c, offsets::condition_hp, read_float(c, offsets::condition_max_hp));
		}
	};

	class max_hp_slider : public command
	{
	public:
		bool restores_writes() const override { return true; }

		max_hp_slider() : command("Player", "Set Max HP") {}

		const char* hint() const override { return "sets max condition HP to the slider amount every frame and clamps current HP"; }

		void on_tick() override
		{
			void* cond = comp(&get_condition);
			if (!cond) return;
			uintptr_t c = reinterpret_cast<uintptr_t>(cond);
			write_float(c, offsets::condition_max_hp, m_max_hp);
			if (read_float(c, offsets::condition_hp) > m_max_hp)
				write_float(c, offsets::condition_hp, m_max_hp);
		}

		void collect_options(std::vector<command_option>& options) override
		{
			options.push_back(float_slider_option("Max HP", &m_max_hp, 10.0f, 500.0f, "%.0f"));
		}

	private:
		float m_max_hp = 100.0f;
	};

	class condition_percent : public command
	{
	public:
		bool restores_writes() const override { return true; }

		condition_percent() : command("Player", "Condition Bonus %") {}

		const char* hint() const override { return "sets the condition bonus percentage to the slider amount every frame"; }

		void on_tick() override
		{
			void* pm = comp(&get_player_manager);
			if (pm) write_float(reinterpret_cast<uintptr_t>(pm), offsets::player_condition_percent_bonus, m_percent);
		}

		void collect_options(std::vector<command_option>& options) override
		{
			options.push_back(float_slider_option("Bonus %", &m_percent, 0.0f, 100.0f, "%.0f%%"));
		}

	private:
		float m_percent = 25.0f;
	};

	class condition_per_hour : public command
	{
	public:
		bool restores_writes() const override { return true; }

		condition_per_hour() : command("Player", "Condition Regen") {}

		const char* hint() const override { return "sets condition regeneration bonus per hour to the slider amount every frame"; }

		void on_tick() override
		{
			void* pm = comp(&get_player_manager);
			if (pm) write_float(reinterpret_cast<uintptr_t>(pm), offsets::player_condition_per_hour_bonus, m_per_hour);
		}

		void collect_options(std::vector<command_option>& options) override
		{
			options.push_back(float_slider_option("HP/hour", &m_per_hour, 0.0f, 50.0f, "%.1f"));
		}

	private:
		float m_per_hour = 10.0f;
	};

	class warmth_bonus : public command
	{
	public:
		bool restores_writes() const override { return true; }

		warmth_bonus() : command("Player", "Warmth & Windproof Bonus") {}

		const char* hint() const override { return "overrides clothing warmth and windproof bonuses with the slider values every frame"; }

		void on_tick() override
		{
			void* pm = comp(&get_player_manager);
			if (!pm) return;
			uintptr_t p = reinterpret_cast<uintptr_t>(pm);
			write_float(p, offsets::player_warmth_bonus_from_clothing, m_warmth);
			write_float(p, offsets::player_windproof_bonus_from_clothing, m_windproof);
		}

		void collect_options(std::vector<command_option>& options) override
		{
			options.push_back(float_slider_option("Warmth Bonus", &m_warmth, 0.0f, 100.0f, "%.0f"));
			options.push_back(float_slider_option("Windproof Bonus", &m_windproof, 0.0f, 100.0f, "%.0f"));
		}

	private:
		float m_warmth = 40.0f;
		float m_windproof = 40.0f;
	};

	class restore_all : public command
	{
	public:
		restore_all() : command("Player", "Restore Condition & Needs") {}

		const char* hint() const override { return "one click: restores condition to max, clears fatigue, freezing and thirst, and fills calories"; }

		bool is_action() const override { return true; }

		void on_action() override
		{
			if (void* cond = comp(&get_condition))
			{
				uintptr_t c = reinterpret_cast<uintptr_t>(cond);
				write_float(c, offsets::condition_hp, read_float(c, offsets::condition_max_hp));
			}
			if (void* f = comp(&get_fatigue)) write_float(reinterpret_cast<uintptr_t>(f), offsets::current_fatigue, 0.0f);
			if (void* fr = comp(&get_freezing)) write_float(reinterpret_cast<uintptr_t>(fr), offsets::current_freezing, 0.0f);
			if (void* h = comp(&get_hunger))
			{
				uintptr_t a = reinterpret_cast<uintptr_t>(h);
				write_float(a, offsets::current_calories, read_float(a, offsets::max_calories));
			}
			if (void* t = comp(&get_thirst)) write_float(reinterpret_cast<uintptr_t>(t), offsets::current_thirst, 0.0f);
		}
	};

	REGISTER_COMMAND(infinite_hp)
	REGISTER_COMMAND(max_hp_slider)
	REGISTER_COMMAND(condition_percent)
	REGISTER_COMMAND(condition_per_hour)
	REGISTER_COMMAND(warmth_bonus)
	REGISTER_COMMAND(restore_all)

	REGISTER_COMMAND_AS(player_invulnerable, bool_field_command, "Player", "Invulnerable", &get_condition, offsets::invulnerable, true,
		"marks the player invulnerable so damage is ignored while enabled")
	REGISTER_COMMAND_AS(player_never_die, bool_field_command, "Player", "Never Die", &get_condition, offsets::never_die, true,
		"prevents the player from dying while enabled")
	REGISTER_COMMAND_AS(player_hide_damage, bool_field_command, "Player", "Hide Damage Events", &get_condition, offsets::hide_damage_events, true,
		"turns on the hide damage events flag every frame while enabled")
	REGISTER_COMMAND_AS(player_force_uncrouched, bool_field_command, "Player", "Force Uncrouch", &get_condition, offsets::condition_force_uncrouched, true,
		"forces the player to stand uncrouched every frame while enabled")
	REGISTER_COMMAND_AS(player_ghost, bool_field_command, "Player", "Ghost Mode", &get_player_manager, offsets::ghost_mode, true,
		"turns on the player manager ghost mode flag every frame while enabled")
	REGISTER_COMMAND_AS(player_force_ai_flee, bool_field_command, "Player", "Force AI to Flee", &get_player_manager, offsets::force_ai_flee, true,
		"sets the force AI to flee flag every frame while enabled")
	REGISTER_COMMAND_AS(player_disable_speech, bool_field_command, "Player", "Disable All Speech", &get_player_manager, offsets::player_disable_all_speech, true,
		"disables all player speech while enabled")
	REGISTER_COMMAND_AS(player_freeze_movement, bool_field_command, "Player", "Freeze Movement", &get_player_manager, offsets::player_freeze_movement, true,
		"stops player movement by setting the freeze movement flag while enabled")
	REGISTER_COMMAND_AS(player_allow_panel, bool_field_command, "Player", "Allow Panel Interaction", &get_player_manager, offsets::player_allow_panel_interaction, true,
		"allows interacting with panels while enabled")
}
