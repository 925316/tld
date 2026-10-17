#include "pch.h"
#include "backend/commands.hpp"

namespace
{
	void RestoreNeeds()
	{
		if (void* f = comp(&GetFatigue)) write_float(reinterpret_cast<uintptr_t>(f), offsets::current_fatigue, 0.0f);
		if (void* fr = comp(&GetFreezing)) write_float(reinterpret_cast<uintptr_t>(fr), offsets::current_freezing, 0.0f);
		if (void* h = comp(&GetHunger))
		{
			uintptr_t a = reinterpret_cast<uintptr_t>(h);
			write_float(a, offsets::current_calories, read_float(a, offsets::max_calories));
		}
		if (void* t = comp(&GetThirst)) write_float(reinterpret_cast<uintptr_t>(t), offsets::current_thirst, 0.0f);
	}

	// Suppresses the scent indicator through the game's own setter.
	class no_scent : public command
	{
	public:
		no_scent() : command("Needs", "No Scent") {}

		void on_tick() override
		{
			void* inv = comp(&gm_get_inventory);
			if (inv && Inventory_SetSuppressScent) Inventory_SetSuppressScent(inv, true, nullptr);
		}
	};

	REGISTER_COMMAND(no_scent)
	REGISTER_COMMAND_AS(restore_needs_action, action_command, "Needs", "Restore Needs", RestoreNeeds)

	REGISTER_COMMAND_AS(fatigue_rate_scale, float_slider_command, "Needs", "Fatigue Rate Scale", &GetPlayerManager,
		offsets::player_fatigue_rate_scale, 0.0f, 0.0f, 5.0f, "%.2f")
	REGISTER_COMMAND_AS(freezing_rate_scale, float_slider_command, "Needs", "Freezing Rate Scale", &GetPlayerManager,
		offsets::player_freezing_rate_scale, 0.0f, 0.0f, 5.0f, "%.2f")

	REGISTER_COMMAND_AS(set_fatigue, float_slider_command, "Needs", "Set Fatigue", &GetFatigue,
		offsets::current_fatigue, 0.0f, 0.0f, 100.0f, "%.0f")
	REGISTER_COMMAND_AS(set_max_fatigue, float_slider_command, "Needs", "Set Max Fatigue", &GetFatigue,
		offsets::max_fatigue, 100.0f, 10.0f, 500.0f, "%.0f")
	REGISTER_COMMAND_AS(set_freezing, float_slider_command, "Needs", "Set Freezing", &GetFreezing,
		offsets::current_freezing, 0.0f, 0.0f, 100.0f, "%.0f")
	REGISTER_COMMAND_AS(set_max_freezing, float_slider_command, "Needs", "Set Max Freezing", &GetFreezing,
		offsets::max_freezing, 100.0f, 10.0f, 500.0f, "%.0f")
	REGISTER_COMMAND_AS(set_calories, float_slider_command, "Needs", "Set Calories", &GetHunger,
		offsets::current_calories, 2500.0f, 0.0f, 10000.0f, "%.0f")
	REGISTER_COMMAND_AS(set_max_calories, float_slider_command, "Needs", "Set Max Calories", &GetHunger,
		offsets::max_calories, 2500.0f, 100.0f, 20000.0f, "%.0f")
	REGISTER_COMMAND_AS(set_thirst, float_slider_command, "Needs", "Set Thirst", &GetThirst,
		offsets::current_thirst, 0.0f, 0.0f, 100.0f, "%.0f")
	REGISTER_COMMAND_AS(set_max_thirst, float_slider_command, "Needs", "Set Max Thirst", &GetThirst,
		offsets::max_thirst, 100.0f, 10.0f, 500.0f, "%.0f")
}
