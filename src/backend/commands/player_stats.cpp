#include "pch.h"
#include "backend/commands.hpp"

namespace
{
	// Keeps condition HP pinned to the current max.
	class infinite_hp : public command
	{
	public:
		infinite_hp() : command("Player", "Infinite HP") {}

		void on_tick() override
		{
			void* cond = comp(&GetCondition);
			if (!cond) return;
			uintptr_t c = reinterpret_cast<uintptr_t>(cond);
			write_float(c, offsets::condition_hp, read_float(c, offsets::condition_max_hp));
		}
	};

	class max_hp_slider : public command
	{
	public:
		max_hp_slider() : command("Player", "Set Max HP") {}

		void on_tick() override
		{
			void* cond = comp(&GetCondition);
			if (!cond) return;
			uintptr_t c = reinterpret_cast<uintptr_t>(cond);
			write_float(c, offsets::condition_max_hp, m_maxHp);
			if (read_float(c, offsets::condition_hp) > m_maxHp)
				write_float(c, offsets::condition_hp, m_maxHp);
		}

		void on_menu() override
		{
			ImGui::SliderFloat("Max HP", &m_maxHp, 10.0f, 500.0f, "%.0f");
		}

	private:
		float m_maxHp = 100.0f;
	};

	class condition_percent : public command
	{
	public:
		condition_percent() : command("Player", "Condition % Bonus") {}

		void on_tick() override
		{
			void* pm = comp(&GetPlayerManager);
			if (pm) write_float(reinterpret_cast<uintptr_t>(pm), offsets::player_condition_percent_bonus, m_percent);
		}

		void on_menu() override
		{
			ImGui::SliderFloat("Bonus %", &m_percent, 0.0f, 100.0f, "%.0f%%");
		}

	private:
		float m_percent = 25.0f;
	};

	class condition_per_hour : public command
	{
	public:
		condition_per_hour() : command("Player", "Condition Regen") {}

		void on_tick() override
		{
			void* pm = comp(&GetPlayerManager);
			if (pm) write_float(reinterpret_cast<uintptr_t>(pm), offsets::player_condition_per_hour_bonus, m_perHour);
		}

		void on_menu() override
		{
			ImGui::SliderFloat("HP/hour", &m_perHour, 0.0f, 50.0f, "%.1f");
		}

	private:
		float m_perHour = 10.0f;
	};

	class warmth_bonus : public command
	{
	public:
		warmth_bonus() : command("Player", "Warmth Bonus") {}

		void on_tick() override
		{
			void* pm = comp(&GetPlayerManager);
			if (!pm) return;
			uintptr_t p = reinterpret_cast<uintptr_t>(pm);
			write_float(p, offsets::player_warmth_bonus_from_clothing, m_warmth);
			write_float(p, offsets::player_windproof_bonus_from_clothing, m_windproof);
		}

		void on_menu() override
		{
			ImGui::SliderFloat("Warmth", &m_warmth, 0.0f, 100.0f, "%.0f");
			ImGui::SliderFloat("Windproof", &m_windproof, 0.0f, 100.0f, "%.0f");
		}

	private:
		float m_warmth = 40.0f;
		float m_windproof = 40.0f;
	};

	class restore_all : public command
	{
	public:
		restore_all() : command("Player", "Restore All Condition") {}

		bool is_action() const override { return true; }

		void on_action() override
		{
			if (void* cond = comp(&GetCondition))
			{
				uintptr_t c = reinterpret_cast<uintptr_t>(cond);
				write_float(c, offsets::condition_hp, read_float(c, offsets::condition_max_hp));
			}
			if (void* f = comp(&GetFatigue)) write_float(reinterpret_cast<uintptr_t>(f), offsets::current_fatigue, 0.0f);
			if (void* fr = comp(&GetFreezing)) write_float(reinterpret_cast<uintptr_t>(fr), offsets::current_freezing, 0.0f);
			if (void* h = comp(&GetHunger))
			{
				uintptr_t a = reinterpret_cast<uintptr_t>(h);
				write_float(a, offsets::current_calories, read_float(a, offsets::max_calories));
			}
			if (void* t = comp(&GetThirst)) write_float(reinterpret_cast<uintptr_t>(t), offsets::current_thirst, 0.0f);
		}
	};

	REGISTER_COMMAND(infinite_hp)
	REGISTER_COMMAND(max_hp_slider)
	REGISTER_COMMAND(condition_percent)
	REGISTER_COMMAND(condition_per_hour)
	REGISTER_COMMAND(warmth_bonus)
	REGISTER_COMMAND(restore_all)

	REGISTER_COMMAND_AS(player_invulnerable, bool_field_command, "Player", "Invulnerable", &GetCondition, offsets::invulnerable, true)
	REGISTER_COMMAND_AS(player_never_die, bool_field_command, "Player", "Never Die", &GetCondition, offsets::never_die, true)
	REGISTER_COMMAND_AS(player_hide_damage, bool_field_command, "Player", "Hide Damage Events", &GetCondition, offsets::hide_damage_events, true)
	REGISTER_COMMAND_AS(player_force_uncrouched, bool_field_command, "Player", "Force Uncrouched", &GetCondition, offsets::condition_force_uncrouched, true)
	REGISTER_COMMAND_AS(player_ghost, bool_field_command, "Player", "Ghost Mode", &GetPlayerManager, offsets::ghost_mode, true)
	REGISTER_COMMAND_AS(player_force_ai_flee, bool_field_command, "Player", "Force AI Flee", &GetPlayerManager, offsets::force_ai_flee, true)
	REGISTER_COMMAND_AS(player_disable_speech, bool_field_command, "Player", "Disable All Speech", &GetPlayerManager, offsets::player_disable_all_speech, true)
	REGISTER_COMMAND_AS(player_freeze_movement, bool_field_command, "Player", "Freeze Movement", &GetPlayerManager, offsets::player_freeze_movement, true)
	REGISTER_COMMAND_AS(player_allow_panel, bool_field_command, "Player", "Allow Panel Interaction", &GetPlayerManager, offsets::player_allow_panel_interaction, true)
}
