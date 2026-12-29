#include "stdafx.hpp"
#include "backend/commands.hpp"

namespace
{
	void save_game_action()
	{
		if (game_manager_save_game) game_manager_save_game(nullptr);
	}

	void force_save_game_action()
	{
		if (game_manager_force_save_game) game_manager_force_save_game(nullptr);
	}

	REGISTER_COMMAND_AS(save_game, action_command, "Time", "Save Game", save_game_action,
		"on click, triggers a normal save through the game's save routine")
	REGISTER_COMMAND_AS(force_save_game, action_command, "Time", "Force Save Game", force_save_game_action,
		"on click, triggers the game's forced save routine")

	REGISTER_COMMAND_AS(time_speed, float_slider_command, "Time", "Time Speed", &gm_get_time_of_day,
		offsets::tod_day_length_scale, 1.0f, 0.0f, 20.0f, "%.2f",
		"scales game time speed while enabled; 1.0 is normal")
	REGISTER_COMMAND_AS(freeze_time, float_field_command, "Time", "Freeze Time", &gm_get_time_of_day,
		offsets::tod_day_length_scale, 0.0f,
		"holds the time scale at zero to freeze the clock while enabled")
	REGISTER_COMMAND_AS(lock_time_of_day, bool_field_command, "Time", "Lock Time Of Day", &gm_get_time_of_day,
		offsets::tod_locked_tod, true,
		"locks the current time of day while enabled")
	REGISTER_COMMAND_AS(time_speedup_counter, int_slider_command, "Time", "Debug Time Speedup Counter", &gm_get_time_of_day,
		offsets::tod_speedup_counter, 0, 0, 200,
		"sets the debug time speedup counter while enabled")
}
