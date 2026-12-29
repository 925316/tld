#include "stdafx.hpp"
#include "backend/commands.hpp"

namespace
{
	class ambient_light : public command
	{
	public:
		ambient_light() : command("Visual", "Fullbright") {}

		const char* hint() const override { return "sets scene ambient light intensity while enabled"; }

		void on_tick() override
		{
			if (render_settings_set_ambient_intensity) render_settings_set_ambient_intensity(m_intensity, nullptr);
		}

		void collect_options(std::vector<command_option>& options) override
		{
			options.push_back(float_slider_option("Ambient Intensity", &m_intensity, 0.0f, 8.0f, "%.2f"));
		}

	private:
		float m_intensity = 3.0f;
	};

	class no_fog : public command
	{
	public:
		no_fog() : command("Visual", "No Fog") {}

		const char* hint() const override { return "turns scene fog off while enabled"; }

		void on_tick() override
		{
			if (render_settings_set_fog) render_settings_set_fog(false, nullptr);
		}
	};

	class fog_density : public command
	{
	public:
		fog_density() : command("Visual", "Fog Density") {}

		const char* hint() const override { return "sets scene fog density with the slider while enabled"; }

		void on_tick() override
		{
			if (render_settings_set_fog_density) render_settings_set_fog_density(m_density, nullptr);
		}

		void collect_options(std::vector<command_option>& options) override
		{
			options.push_back(float_slider_option("Density", &m_density, 0.0f, 0.2f, "%.4f"));
		}

	private:
		float m_density = 0.0f;
	};

	class fog_start : public command
	{
	public:
		fog_start() : command("Visual", "Fog Start Distance") {}

		const char* hint() const override { return "sets the distance where fog begins while enabled"; }

		void on_tick() override
		{
			if (render_settings_set_fog_start_distance) render_settings_set_fog_start_distance(m_distance, nullptr);
		}

		void collect_options(std::vector<command_option>& options) override
		{
			options.push_back(float_slider_option("Start", &m_distance, 0.0f, 500.0f, "%.0f"));
		}

	private:
		float m_distance = 200.0f;
	};

	class fog_end : public command
	{
	public:
		fog_end() : command("Visual", "Fog End Distance") {}

		const char* hint() const override { return "sets the distance where fog reaches full density while enabled"; }

		void on_tick() override
		{
			if (render_settings_set_fog_end_distance) render_settings_set_fog_end_distance(m_distance, nullptr);
		}

		void collect_options(std::vector<command_option>& options) override
		{
			options.push_back(float_slider_option("End", &m_distance, 0.0f, 5000.0f, "%.0f"));
		}

	private:
		float m_distance = 2000.0f;
	};

	REGISTER_COMMAND(ambient_light)
	REGISTER_COMMAND(no_fog)
	REGISTER_COMMAND(fog_density)
	REGISTER_COMMAND(fog_start)
	REGISTER_COMMAND(fog_end)
}
