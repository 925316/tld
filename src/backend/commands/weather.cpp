#include "stdafx.hpp"
#include "backend/commands.hpp"

namespace
{
	class set_weather_stage : public command
	{
	public:
		set_weather_stage(const char* name, int stage, const char* hint = nullptr)
			: command("Weather", name, 0, hint)
			, m_stage(stage)
		{
		}

		bool is_action() const override { return true; }

		void on_action() override
		{
			void* wt = comp(&gm_get_weather_transition);
			if (wt && WeatherTransition_SetStage) WeatherTransition_SetStage(wt, m_stage, nullptr);
		}

	private:
		int m_stage;
	};

	REGISTER_COMMAND_AS(weather_clear, set_weather_stage, "Set Clear", 4,
		"on click, sets the weather stage to clear")
	REGISTER_COMMAND_AS(weather_cloudy, set_weather_stage, "Set Cloudy", 5,
		"on click, sets the weather stage to cloudy")
	REGISTER_COMMAND_AS(weather_partly_cloudy, set_weather_stage, "Set Partly Cloudy", 3,
		"on click, sets the weather stage to partly cloudy")
	REGISTER_COMMAND_AS(weather_light_snow, set_weather_stage, "Set Light Snow", 1,
		"on click, sets the weather stage to light snow")
	REGISTER_COMMAND_AS(weather_heavy_snow, set_weather_stage, "Set Heavy Snow", 2,
		"on click, sets the weather stage to heavy snow")
	REGISTER_COMMAND_AS(weather_blizzard, set_weather_stage, "Set Blizzard", 7,
		"on click, sets the weather stage to blizzard")
	REGISTER_COMMAND_AS(weather_light_fog, set_weather_stage, "Set Light Fog", 6,
		"on click, sets the weather stage to light fog")
	REGISTER_COMMAND_AS(weather_dense_fog, set_weather_stage, "Set Dense Fog", 0,
		"on click, sets the weather stage to dense fog")
	REGISTER_COMMAND_AS(weather_clear_aurora, set_weather_stage, "Set Clear Aurora", 8,
		"on click, sets the weather stage to clear aurora")
	REGISTER_COMMAND_AS(weather_toxic_fog, set_weather_stage, "Set Toxic Fog", 9,
		"on click, sets the weather stage to toxic fog")
	REGISTER_COMMAND_AS(weather_electrostatic_fog, set_weather_stage, "Set Electrostatic Fog", 10,
		"on click, sets the weather stage to electrostatic fog")

	REGISTER_COMMAND_AS(set_temperature, float_slider_command, "Weather", "Set Temperature", &gm_get_weather,
		offsets::weather_current_temperature, 5.0f, -60.0f, 30.0f, "%.1f C",
		"sets current air temperature while enabled")
	REGISTER_COMMAND_AS(set_base_temperature, float_slider_command, "Weather", "Set Base Temperature", &gm_get_weather,
		offsets::weather_base_temperature, 5.0f, -60.0f, 30.0f, "%.1f C",
		"sets base air temperature while enabled")
	REGISTER_COMMAND_AS(set_indoor_temperature, float_slider_command, "Weather", "Set Indoor Temperature", &gm_get_weather,
		offsets::weather_indoor_temperature, 15.0f, -60.0f, 30.0f, "%.1f C",
		"sets indoor temperature while enabled")
	REGISTER_COMMAND_AS(lock_temperature, float_slider_command, "Weather", "Lock Air Temperature", &gm_get_weather,
		offsets::weather_locked_air_temperature, 5.0f, -60.0f, 30.0f, "%.1f C",
		"sets the locked air temperature while enabled")
	REGISTER_COMMAND_AS(weather_artificial_temp, float_slider_command, "Weather", "Artificial Temperature Increase", &gm_get_weather,
		offsets::weather_artificial_temp_increase, 0.0f, 0.0f, 60.0f, "%.1f C",
		"adds an artificial temperature increase while enabled")

	REGISTER_COMMAND_AS(no_wind, float_field_command, "Weather", "No Wind", &gm_get_wind, offsets::wind_current_mph, 0.0f,
		"holds current wind speed at zero while enabled")
	REGISTER_COMMAND_AS(set_wind_speed, float_slider_command, "Weather", "Set Wind Speed (MPH)", &gm_get_wind,
		offsets::wind_current_mph, 0.0f, 0.0f, 80.0f, "%.1f",
		"sets current wind speed in mph while enabled")
	REGISTER_COMMAND_AS(no_wind_chill, float_field_command, "Weather", "No Wind Chill", &gm_get_wind, offsets::wind_chill, 0.0f,
		"sets wind chill to zero while enabled")
	REGISTER_COMMAND_AS(wind_never_calm, bool_field_command, "Weather", "Wind Never Calm", &gm_get_wind, offsets::wind_never_calm, true,
		"prevents wind from becoming calm while enabled")
	REGISTER_COMMAND_AS(wind_artificial_increase, float_slider_command, "Weather", "Artificial Wind Speed Increase (MPH)", &gm_get_wind,
		offsets::wind_artificial_speed_increase, 0.0f, 0.0f, 60.0f, "%.1f",
		"adds an artificial wind speed increase in mph while enabled")

	REGISTER_COMMAND_AS(suppress_blizzards, static_bool_field_command, "Weather", "Suppress Blizzards",
		&gm_get_weather_transition, offsets::weather_suppress_blizzards, true,
		"suppresses blizzards while enabled")
	REGISTER_COMMAND_AS(weather_time_scalar, static_float_slider_command, "Weather", "Weather Transition Scalar",
		&gm_get_weather_transition, offsets::weather_transition_time_scalar, 1.0f, 0.0f, 20.0f, "%.2f",
		"sets the weather transition time scalar; 1.0 is normal")
	REGISTER_COMMAND_AS(aurora_force_disable, static_bool_field_command, "Weather", "Disable Aurora",
		&gm_get_aurora_manager, offsets::aurora_force_disable, true,
		"forces the aurora off while enabled")
}
