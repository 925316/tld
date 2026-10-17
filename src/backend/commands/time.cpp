#include "pch.h"
#include "backend/commands.hpp"

namespace
{
	void SaveGameAction()
	{
		if (game_manager_save_game) game_manager_save_game(nullptr);
	}

	void ForceSaveGameAction()
	{
		if (game_manager_force_save_game) game_manager_force_save_game(nullptr);
	}

	REGISTER_COMMAND_AS(save_game, action_command, "Time", "Save Game", SaveGameAction)
	REGISTER_COMMAND_AS(force_save_game, action_command, "Time", "Force Save Game", ForceSaveGameAction)

	REGISTER_COMMAND_AS(time_speed, float_slider_command, "Time", "Time Speed", &gm_get_time_of_day,
		offsets::tod_day_length_scale, 1.0f, 0.0f, 20.0f, "%.2f")
	REGISTER_COMMAND_AS(freeze_time, float_field_command, "Time", "Freeze Time", &gm_get_time_of_day,
		offsets::tod_day_length_scale, 0.0f)
	REGISTER_COMMAND_AS(lock_time_of_day, bool_field_command, "Time", "Lock Time Of Day", &gm_get_time_of_day,
		offsets::tod_locked_tod, true)
	REGISTER_COMMAND_AS(time_speedup_counter, int_slider_command, "Time", "Time Speedup Counter", &gm_get_time_of_day,
		offsets::tod_speedup_counter, 0, 0, 200)
}
