#include "pch.h"
#include "backend/commands.hpp"

namespace
{
	void RestoreNeeds()
	{
		if (void* f = Comp(&GetFatigue)) WriteFloat(reinterpret_cast<uintptr_t>(f), Offsets::CurrentFatigue, 0.0f);
		if (void* fr = Comp(&GetFreezing)) WriteFloat(reinterpret_cast<uintptr_t>(fr), Offsets::CurrentFreezing, 0.0f);
		if (void* h = Comp(&GetHunger))
		{
			uintptr_t a = reinterpret_cast<uintptr_t>(h);
			WriteFloat(a, Offsets::CurrentCalories, ReadFloat(a, Offsets::MaxCalories));
		}
		if (void* t = Comp(&GetThirst)) WriteFloat(reinterpret_cast<uintptr_t>(t), Offsets::CurrentThirst, 0.0f);
	}

	// Suppresses the scent indicator through the game's own setter.
	class no_scent : public command
	{
	public:
		no_scent() : command("Needs", "No Scent") {}

		void on_tick() override
		{
			void* inv = Comp(&GM_GetInventory);
			if (inv && Inventory_SetSuppressScent) Inventory_SetSuppressScent(inv, true, nullptr);
		}
	};

	REGISTER_COMMAND(no_scent)
	REGISTER_COMMAND_AS(restore_needs_action, action_command, "Needs", "Restore Needs", RestoreNeeds)

	REGISTER_COMMAND_AS(fatigue_rate_scale, float_slider_command, "Needs", "Fatigue Rate Scale", &GetPlayerManager,
		Offsets::PlayerFatigueRateScale, 0.0f, 0.0f, 5.0f, "%.2f")
	REGISTER_COMMAND_AS(freezing_rate_scale, float_slider_command, "Needs", "Freezing Rate Scale", &GetPlayerManager,
		Offsets::PlayerFreezingRateScale, 0.0f, 0.0f, 5.0f, "%.2f")

	REGISTER_COMMAND_AS(set_fatigue, float_slider_command, "Needs", "Set Fatigue", &GetFatigue,
		Offsets::CurrentFatigue, 0.0f, 0.0f, 100.0f, "%.0f")
	REGISTER_COMMAND_AS(set_max_fatigue, float_slider_command, "Needs", "Set Max Fatigue", &GetFatigue,
		Offsets::MaxFatigue, 100.0f, 10.0f, 500.0f, "%.0f")
	REGISTER_COMMAND_AS(set_freezing, float_slider_command, "Needs", "Set Freezing", &GetFreezing,
		Offsets::CurrentFreezing, 0.0f, 0.0f, 100.0f, "%.0f")
	REGISTER_COMMAND_AS(set_max_freezing, float_slider_command, "Needs", "Set Max Freezing", &GetFreezing,
		Offsets::MaxFreezing, 100.0f, 10.0f, 500.0f, "%.0f")
	REGISTER_COMMAND_AS(set_calories, float_slider_command, "Needs", "Set Calories", &GetHunger,
		Offsets::CurrentCalories, 2500.0f, 0.0f, 10000.0f, "%.0f")
	REGISTER_COMMAND_AS(set_max_calories, float_slider_command, "Needs", "Set Max Calories", &GetHunger,
		Offsets::MaxCalories, 2500.0f, 100.0f, 20000.0f, "%.0f")
	REGISTER_COMMAND_AS(set_thirst, float_slider_command, "Needs", "Set Thirst", &GetThirst,
		Offsets::CurrentThirst, 0.0f, 0.0f, 100.0f, "%.0f")
	REGISTER_COMMAND_AS(set_max_thirst, float_slider_command, "Needs", "Set Max Thirst", &GetThirst,
		Offsets::MaxThirst, 100.0f, 10.0f, 500.0f, "%.0f")
}
