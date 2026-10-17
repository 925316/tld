#include "pch.h"
#include "backend/commands.hpp"

namespace
{
	REGISTER_COMMAND_AS(blizzard_degrees_drop, float_slider_command, "Weather", "Blizzard Degrees Drop",
		&GM_GetWeather, Offsets::WeatherBlizzardDegreesDrop, 15.0f, 0.0f, 60.0f, "%.1f C")
	REGISTER_COMMAND_AS(blizzard_change_per_second, float_slider_command, "Weather", "Blizzard Change/Second",
		&GM_GetWeather, Offsets::WeatherBlizzardChangePerSecond, 1.0f, 0.0f, 20.0f, "%.2f")
	REGISTER_COMMAND_AS(degrees_per_second_low, float_slider_command, "Weather", "Temp Change/Sec (Low)",
		&GM_GetWeather, Offsets::WeatherDegreesPerSecondLow, 0.1f, 0.0f, 10.0f, "%.3f")
	REGISTER_COMMAND_AS(degrees_per_second_medium, float_slider_command, "Weather", "Temp Change/Sec (Medium)",
		&GM_GetWeather, Offsets::WeatherDegreesPerSecondMedium, 0.2f, 0.0f, 10.0f, "%.3f")
	REGISTER_COMMAND_AS(degrees_per_second_high, float_slider_command, "Weather", "Temp Change/Sec (High)",
		&GM_GetWeather, Offsets::WeatherDegreesPerSecondHigh, 0.4f, 0.0f, 10.0f, "%.3f")
	REGISTER_COMMAND_AS(min_wind_blowing_snow, float_slider_command, "Weather", "Min Wind For Blowing Snow",
		&GM_GetWeather, Offsets::WeatherMinWindForBlowingSnow, 5.0f, 0.0f, 40.0f, "%.1f")
	REGISTER_COMMAND_AS(blizzard_clothing_damage, float_slider_command, "Weather", "Blizzard Clothing Damage/Hour",
		&GM_GetWeather, Offsets::WeatherClothingDamageInBlizzard, 0.0f, 0.0f, 20.0f, "%.2f")
	REGISTER_COMMAND_AS(max_wind_mph, float_slider_command, "Weather", "Max Wind MPH",
		&GM_GetWind, Offsets::WindMaxMPH, 10.0f, 0.0f, 100.0f, "%.0f")
}
