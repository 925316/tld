#include "stdafx.hpp"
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
			void* wt = comp(&gm_get_weather_transition);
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

	REGISTER_COMMAND_AS(set_temperature, float_slider_command, "Weather", "Set Temperature", &gm_get_weather,
		offsets::weather_current_temperature, 5.0f, -60.0f, 30.0f, "%.1f C")
	REGISTER_COMMAND_AS(set_base_temperature, float_slider_command, "Weather", "Set Base Temperature", &gm_get_weather,
		offsets::weather_base_temperature, 5.0f, -60.0f, 30.0f, "%.1f C")
	REGISTER_COMMAND_AS(set_indoor_temperature, float_slider_command, "Weather", "Set Indoor Temperature", &gm_get_weather,
		offsets::weather_indoor_temperature, 15.0f, -60.0f, 30.0f, "%.1f C")
	REGISTER_COMMAND_AS(lock_temperature, float_slider_command, "Weather", "Lock Temperature", &gm_get_weather,
		offsets::weather_locked_air_temperature, 5.0f, -60.0f, 30.0f, "%.1f C")
	REGISTER_COMMAND_AS(weather_artificial_temp, float_slider_command, "Weather", "Artificial Temp Increase", &gm_get_weather,
		offsets::weather_artificial_temp_increase, 0.0f, 0.0f, 60.0f, "%.1f C")

	REGISTER_COMMAND_AS(no_wind, float_field_command, "Weather", "No Wind", &gm_get_wind, offsets::wind_current_mph, 0.0f)
	REGISTER_COMMAND_AS(set_wind_speed, float_slider_command, "Weather", "Set Wind Speed", &gm_get_wind,
		offsets::wind_current_mph, 0.0f, 0.0f, 80.0f, "%.1f")
	REGISTER_COMMAND_AS(no_wind_chill, float_field_command, "Weather", "No Wind Chill", &gm_get_wind, offsets::wind_chill, 0.0f)
	REGISTER_COMMAND_AS(wind_never_calm, bool_field_command, "Weather", "Wind Never Calm", &gm_get_wind, offsets::wind_never_calm, true)
	REGISTER_COMMAND_AS(wind_artificial_increase, float_slider_command, "Weather", "Artificial Wind Increase", &gm_get_wind,
		offsets::wind_artificial_speed_increase, 0.0f, 0.0f, 60.0f, "%.1f")

	REGISTER_COMMAND_AS(suppress_blizzards, static_bool_field_command, "Weather", "Suppress Blizzards",
		&gm_get_weather_transition, offsets::weather_suppress_blizzards, true)
	REGISTER_COMMAND_AS(weather_time_scalar, static_float_slider_command, "Weather", "Weather Transition Scalar",
		&gm_get_weather_transition, offsets::weather_transition_time_scalar, 1.0f, 0.0f, 20.0f, "%.2f")
	REGISTER_COMMAND_AS(aurora_force_disable, static_bool_field_command, "Weather", "Disable Aurora",
		&gm_get_aurora_manager, offsets::aurora_force_disable, true)
}
