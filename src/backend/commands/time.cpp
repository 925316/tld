#include "pch.h"
#include "backend/commands.hpp"

namespace
{
	void SaveGameAction()
	{
		if (GameManager_SaveGame) GameManager_SaveGame(nullptr);
	}

	void ForceSaveGameAction()
	{
		if (GameManager_ForceSaveGame) GameManager_ForceSaveGame(nullptr);
	}

	REGISTER_COMMAND_AS(save_game, action_command, "Time", "Save Game", SaveGameAction)
	REGISTER_COMMAND_AS(force_save_game, action_command, "Time", "Force Save Game", ForceSaveGameAction)

	REGISTER_COMMAND_AS(time_speed, float_slider_command, "Time", "Time Speed", &GM_GetTimeOfDay,
		Offsets::TODDayLengthScale, 1.0f, 0.0f, 20.0f, "%.2f")
	REGISTER_COMMAND_AS(freeze_time, float_field_command, "Time", "Freeze Time", &GM_GetTimeOfDay,
		Offsets::TODDayLengthScale, 0.0f)
	REGISTER_COMMAND_AS(lock_time_of_day, bool_field_command, "Time", "Lock Time Of Day", &GM_GetTimeOfDay,
		Offsets::TODLockedTOD, true)
	REGISTER_COMMAND_AS(time_speedup_counter, int_slider_command, "Time", "Time Speedup Counter", &GM_GetTimeOfDay,
		Offsets::TODSpeedupCounter, 0, 0, 200)
}
