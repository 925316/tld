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
			void* cond = Comp(&GetCondition);
			if (!cond) return;
			uintptr_t c = reinterpret_cast<uintptr_t>(cond);
			WriteFloat(c, Offsets::ConditionHP, ReadFloat(c, Offsets::ConditionMaxHP));
		}
	};

	class max_hp_slider : public command
	{
	public:
		max_hp_slider() : command("Player", "Set Max HP") {}

		void on_tick() override
		{
			void* cond = Comp(&GetCondition);
			if (!cond) return;
			uintptr_t c = reinterpret_cast<uintptr_t>(cond);
			WriteFloat(c, Offsets::ConditionMaxHP, m_maxHp);
			if (ReadFloat(c, Offsets::ConditionHP) > m_maxHp)
				WriteFloat(c, Offsets::ConditionHP, m_maxHp);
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
			void* pm = Comp(&GetPlayerManager);
			if (pm) WriteFloat(reinterpret_cast<uintptr_t>(pm), Offsets::PlayerConditionPercentBonus, m_percent);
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
			void* pm = Comp(&GetPlayerManager);
			if (pm) WriteFloat(reinterpret_cast<uintptr_t>(pm), Offsets::PlayerConditionPerHourBonus, m_perHour);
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
			void* pm = Comp(&GetPlayerManager);
			if (!pm) return;
			uintptr_t p = reinterpret_cast<uintptr_t>(pm);
			WriteFloat(p, Offsets::PlayerWarmthBonusFromClothing, m_warmth);
			WriteFloat(p, Offsets::PlayerWindproofBonusFromClothing, m_windproof);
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
			if (void* cond = Comp(&GetCondition))
			{
				uintptr_t c = reinterpret_cast<uintptr_t>(cond);
				WriteFloat(c, Offsets::ConditionHP, ReadFloat(c, Offsets::ConditionMaxHP));
			}
			if (void* f = Comp(&GetFatigue)) WriteFloat(reinterpret_cast<uintptr_t>(f), Offsets::CurrentFatigue, 0.0f);
			if (void* fr = Comp(&GetFreezing)) WriteFloat(reinterpret_cast<uintptr_t>(fr), Offsets::CurrentFreezing, 0.0f);
			if (void* h = Comp(&GetHunger))
			{
				uintptr_t a = reinterpret_cast<uintptr_t>(h);
				WriteFloat(a, Offsets::CurrentCalories, ReadFloat(a, Offsets::MaxCalories));
			}
			if (void* t = Comp(&GetThirst)) WriteFloat(reinterpret_cast<uintptr_t>(t), Offsets::CurrentThirst, 0.0f);
		}
	};

	REGISTER_COMMAND(infinite_hp)
	REGISTER_COMMAND(max_hp_slider)
	REGISTER_COMMAND(condition_percent)
	REGISTER_COMMAND(condition_per_hour)
	REGISTER_COMMAND(warmth_bonus)
	REGISTER_COMMAND(restore_all)

	REGISTER_COMMAND_AS(player_invulnerable, bool_field_command, "Player", "Invulnerable", &GetCondition, Offsets::Invulnerable, true)
	REGISTER_COMMAND_AS(player_never_die, bool_field_command, "Player", "Never Die", &GetCondition, Offsets::NeverDie, true)
	REGISTER_COMMAND_AS(player_hide_damage, bool_field_command, "Player", "Hide Damage Events", &GetCondition, Offsets::HideDamageEvents, true)
	REGISTER_COMMAND_AS(player_force_uncrouched, bool_field_command, "Player", "Force Uncrouched", &GetCondition, Offsets::ConditionForceUncrouched, true)
	REGISTER_COMMAND_AS(player_ghost, bool_field_command, "Player", "Ghost Mode", &GetPlayerManager, Offsets::GhostMode, true)
	REGISTER_COMMAND_AS(player_force_ai_flee, bool_field_command, "Player", "Force AI Flee", &GetPlayerManager, Offsets::ForceAIFlee, true)
	REGISTER_COMMAND_AS(player_disable_speech, bool_field_command, "Player", "Disable All Speech", &GetPlayerManager, Offsets::PlayerDisableAllSpeech, true)
	REGISTER_COMMAND_AS(player_freeze_movement, bool_field_command, "Player", "Freeze Movement", &GetPlayerManager, Offsets::PlayerFreezeMovement, true)
	REGISTER_COMMAND_AS(player_allow_panel, bool_field_command, "Player", "Allow Panel Interaction", &GetPlayerManager, Offsets::PlayerAllowPanelInteraction, true)
}
