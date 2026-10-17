#include "pch.h"
#include "backend/commands.hpp"

namespace
{
	class set_weather_stage : public command
	{
	public:
		set_weather_stage(const char* name, int stage)
			: command("Weather", name)
			, m_stage(stage)
		{
		}

		bool is_action() const override { return true; }

		void on_action() override
		{
			void* wt = Comp(&GM_GetWeatherTransition);
			if (wt && WeatherTransition_SetStage) WeatherTransition_SetStage(wt, m_stage, nullptr);
		}

	private:
		int m_stage;
	};

	REGISTER_COMMAND_AS(weather_clear, set_weather_stage, "Set Clear", 4)
	REGISTER_COMMAND_AS(weather_cloudy, set_weather_stage, "Set Cloudy", 5)
	REGISTER_COMMAND_AS(weather_partly_cloudy, set_weather_stage, "Set Partly Cloudy", 3)
	REGISTER_COMMAND_AS(weather_light_snow, set_weather_stage, "Set Light Snow", 1)
	REGISTER_COMMAND_AS(weather_heavy_snow, set_weather_stage, "Set Heavy Snow", 2)
	REGISTER_COMMAND_AS(weather_blizzard, set_weather_stage, "Set Blizzard", 7)
	REGISTER_COMMAND_AS(weather_light_fog, set_weather_stage, "Set Light Fog", 6)
	REGISTER_COMMAND_AS(weather_dense_fog, set_weather_stage, "Set Dense Fog", 0)
	REGISTER_COMMAND_AS(weather_clear_aurora, set_weather_stage, "Set Clear Aurora", 8)
	REGISTER_COMMAND_AS(weather_toxic_fog, set_weather_stage, "Set Toxic Fog", 9)
	REGISTER_COMMAND_AS(weather_electrostatic_fog, set_weather_stage, "Set Electrostatic Fog", 10)

	REGISTER_COMMAND_AS(set_temperature, float_slider_command, "Weather", "Set Temperature", &GM_GetWeather,
		Offsets::WeatherCurrentTemperature, 5.0f, -60.0f, 30.0f, "%.1f C")
	REGISTER_COMMAND_AS(set_base_temperature, float_slider_command, "Weather", "Set Base Temperature", &GM_GetWeather,
		Offsets::WeatherBaseTemperature, 5.0f, -60.0f, 30.0f, "%.1f C")
	REGISTER_COMMAND_AS(set_indoor_temperature, float_slider_command, "Weather", "Set Indoor Temperature", &GM_GetWeather,
		Offsets::WeatherIndoorTemperature, 15.0f, -60.0f, 30.0f, "%.1f C")
	REGISTER_COMMAND_AS(lock_temperature, float_slider_command, "Weather", "Lock Temperature", &GM_GetWeather,
		Offsets::WeatherLockedAirTemperature, 5.0f, -60.0f, 30.0f, "%.1f C")
	REGISTER_COMMAND_AS(weather_artificial_temp, float_slider_command, "Weather", "Artificial Temp Increase", &GM_GetWeather,
		Offsets::WeatherArtificialTempIncrease, 0.0f, 0.0f, 60.0f, "%.1f C")

	REGISTER_COMMAND_AS(no_wind, float_field_command, "Weather", "No Wind", &GM_GetWind, Offsets::WindCurrentMPH, 0.0f)
	REGISTER_COMMAND_AS(set_wind_speed, float_slider_command, "Weather", "Set Wind Speed", &GM_GetWind,
		Offsets::WindCurrentMPH, 0.0f, 0.0f, 80.0f, "%.1f")
	REGISTER_COMMAND_AS(no_wind_chill, float_field_command, "Weather", "No Wind Chill", &GM_GetWind, Offsets::WindChill, 0.0f)
	REGISTER_COMMAND_AS(wind_never_calm, bool_field_command, "Weather", "Wind Never Calm", &GM_GetWind, Offsets::WindNeverCalm, true)
	REGISTER_COMMAND_AS(wind_artificial_increase, float_slider_command, "Weather", "Artificial Wind Increase", &GM_GetWind,
		Offsets::WindArtificialSpeedIncrease, 0.0f, 0.0f, 60.0f, "%.1f")

	REGISTER_COMMAND_AS(suppress_blizzards, static_bool_field_command, "Weather", "Suppress Blizzards",
		&GM_GetWeatherTransition, Offsets::WeatherSuppressBlizzards, true)
	REGISTER_COMMAND_AS(weather_time_scalar, static_float_slider_command, "Weather", "Weather Transition Scalar",
		&GM_GetWeatherTransition, Offsets::WeatherTransitionTimeScalar, 1.0f, 0.0f, 20.0f, "%.2f")
	REGISTER_COMMAND_AS(aurora_force_disable, static_bool_field_command, "Weather", "Disable Aurora",
		&GM_GetAuroraManager, Offsets::AuroraForceDisable, true)
}
