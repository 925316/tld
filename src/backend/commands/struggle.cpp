#include "pch.h"
#include "backend/commands.hpp"

namespace
{
	// Zeroes every damage scalar applied to the player during a struggle.
	class no_struggle_damage : public command
	{
	public:
		no_struggle_damage() : command("Combat", "No Struggle Damage") {}

		void on_tick() override
		{
			void* s = Comp(&GM_GetPlayerStruggle);
			if (!s) return;
			uintptr_t a = reinterpret_cast<uintptr_t>(s);
			WriteFloat(a, Offsets::StruggleBearConditionLoss, 0.0f);
			WriteFloat(a, Offsets::StruggleMooseConditionLoss, 0.0f);
			WriteFloat(a, Offsets::StruggleWolfDamagePerSecond, 0.0f);
			WriteFloat(a, Offsets::StruggleCougarDamagePerSecond, 0.0f);
			WriteFloat(a, Offsets::StruggleWolfClothingDamageMin, 0.0f);
			WriteFloat(a, Offsets::StruggleWolfClothingDamageMax, 0.0f);
			WriteFloat(a, Offsets::StruggleBearClothingDamageMin, 0.0f);
			WriteFloat(a, Offsets::StruggleBearClothingDamageMax, 0.0f);
			WriteFloat(a, Offsets::StruggleCougarClothingDamageMin, 0.0f);
			WriteFloat(a, Offsets::StruggleCougarClothingDamageMax, 0.0f);
		}
	};

	class no_knockout : public command
	{
	public:
		no_knockout() : command("Combat", "No Struggle Knockout") {}

		void on_tick() override
		{
			void* s = Comp(&GM_GetPlayerStruggle);
			if (!s) return;
			uintptr_t a = reinterpret_cast<uintptr_t>(s);
			WriteFloat(a, Offsets::StruggleStunnedAfterBear, 0.0f);
			WriteFloat(a, Offsets::StruggleStunnedAfterWolf, 0.0f);
			WriteFloat(a, Offsets::StruggleStunnedAfterCougar, 0.0f);
		}
	};

	REGISTER_COMMAND(no_struggle_damage)
	REGISTER_COMMAND(no_knockout)

	REGISTER_COMMAND_AS(predator_flees_on_hit, float_field_command, "Combat", "Predator Flees On Hit",
		&GM_GetPlayerStruggle, Offsets::StruggleFleeChanceOnHit, 1.0f)
	REGISTER_COMMAND_AS(predator_flees_on_shot, float_field_command, "Combat", "Predator Flees On Shot",
		&GM_GetPlayerStruggle, Offsets::StruggleFleeChanceOnShot, 1.0f)
	REGISTER_COMMAND_AS(disable_struggle_system, bool_field_command, "Combat", "Disable Struggle System",
		&GM_GetPlayerStruggle, Offsets::StruggleSystemEnabled, false)
	REGISTER_COMMAND_AS(struggle_bear_condition_loss, float_slider_command, "Combat", "Bear Attack Condition Loss %",
		&GM_GetPlayerStruggle, Offsets::StruggleBearConditionLoss, 0.0f, 0.0f, 100.0f, "%.0f%%")
	REGISTER_COMMAND_AS(struggle_wolf_damage, float_slider_command, "Combat", "Wolf Damage/Second",
		&GM_GetPlayerStruggle, Offsets::StruggleWolfDamagePerSecond, 0.0f, 0.0f, 100.0f, "%.1f")
}
