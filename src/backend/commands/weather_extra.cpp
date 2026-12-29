#include "stdafx.hpp"
#include "backend/commands.hpp"

namespace
{
	REGISTER_COMMAND_AS(blizzard_degrees_drop, float_slider_command, "Weather", "Blizzard Temperature Drop",
		&gm_get_weather, offsets::weather_blizzard_degrees_drop, 15.0f, 0.0f, 60.0f, "%.1f C",
		"sets the temperature drop in Celsius during blizzards")
	REGISTER_COMMAND_AS(blizzard_change_per_second, float_slider_command, "Weather", "Blizzard Temperature Change/Second",
		&gm_get_weather, offsets::weather_blizzard_change_per_second, 1.0f, 0.0f, 20.0f, "%.2f",
		"sets the blizzard temperature change per second")
	REGISTER_COMMAND_AS(degrees_per_second_low, float_slider_command, "Weather", "Temperature Change/Second (Low)",
		&gm_get_weather, offsets::weather_degrees_per_second_low, 0.1f, 0.0f, 10.0f, "%.3f",
		"sets the low-rate temperature change per second")
	REGISTER_COMMAND_AS(degrees_per_second_medium, float_slider_command, "Weather", "Temperature Change/Second (Medium)",
		&gm_get_weather, offsets::weather_degrees_per_second_medium, 0.2f, 0.0f, 10.0f, "%.3f",
		"sets the medium-rate temperature change per second")
	REGISTER_COMMAND_AS(degrees_per_second_high, float_slider_command, "Weather", "Temperature Change/Second (High)",
		&gm_get_weather, offsets::weather_degrees_per_second_high, 0.4f, 0.0f, 10.0f, "%.3f",
		"sets the high-rate temperature change per second")
	REGISTER_COMMAND_AS(min_wind_blowing_snow, float_slider_command, "Weather", "Min Wind For Blowing Snow",
		&gm_get_weather, offsets::weather_min_wind_for_blowing_snow, 5.0f, 0.0f, 40.0f, "%.1f",
		"sets the minimum wind speed needed for blowing snow")
	REGISTER_COMMAND_AS(blizzard_clothing_damage, float_slider_command, "Weather", "Blizzard Clothing Damage/Hour",
		&gm_get_weather, offsets::weather_clothing_damage_in_blizzard, 0.0f, 0.0f, 20.0f, "%.2f",
		"sets clothing damage per hour during blizzards")
	REGISTER_COMMAND_AS(max_wind_mph, float_slider_command, "Weather", "Max Wind Speed (MPH)",
		&gm_get_wind, offsets::wind_max_mph, 10.0f, 0.0f, 100.0f, "%.0f",
		"sets the maximum wind speed in mph")
}
