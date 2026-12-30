#include "stdafx.hpp"
#include "backend/commands.hpp"

namespace
{
	class ambient_light : public command
	{
	public:
		ambient_light() : command("Visual", "Fullbright") {}

		const char* hint() const override { return "sets scene ambient light intensity while enabled and restores the original value when disabled"; }

		void on_tick() override
		{
			if (!render_settings_get_ambient_intensity || !render_settings_set_ambient_intensity) return;
			if (!m_saved)
			{
				m_saved = true;
				m_saved_value = render_settings_get_ambient_intensity(nullptr);
			}
			render_settings_set_ambient_intensity(m_intensity, nullptr);
		}

		void on_disable() override { restore(); }
		void on_shutdown() override { restore(); }

		void collect_options(std::vector<command_option>& options) override
		{
			options.push_back(float_slider_option("Ambient Intensity", &m_intensity, 0.0f, 8.0f, "%.2f"));
		}

	private:
		void restore()
		{
			if (!m_saved) return;
			if (render_settings_set_ambient_intensity)
				render_settings_set_ambient_intensity(m_saved_value, nullptr);
			m_saved = false;
		}

		float m_intensity = 3.0f;
		float m_saved_value = 0.0f;
		bool m_saved = false;
	};

	class no_fog : public command
	{
	public:
		no_fog() : command("Visual", "No Fog") {}

		const char* hint() const override { return "turns scene fog off while enabled and restores the original fog flag when disabled"; }

		void on_tick() override
		{
			if (!render_settings_get_fog || !render_settings_set_fog) return;
			if (!m_saved)
			{
				m_saved = true;
				m_saved_value = render_settings_get_fog(nullptr);
			}
			render_settings_set_fog(false, nullptr);
		}

		void on_disable() override { restore(); }
		void on_shutdown() override { restore(); }

	private:
		void restore()
		{
			if (!m_saved) return;
			if (render_settings_set_fog) render_settings_set_fog(m_saved_value, nullptr);
			m_saved = false;
		}

		bool m_saved_value = false;
		bool m_saved = false;
	};

	class fog_density : public command
	{
	public:
		fog_density() : command("Visual", "Fog Density") {}

		const char* hint() const override { return "sets scene fog density while enabled and restores the original value when disabled"; }

		void on_tick() override
		{
			if (!render_settings_get_fog_density || !render_settings_set_fog_density) return;
			if (!m_saved)
			{
				m_saved = true;
				m_saved_value = render_settings_get_fog_density(nullptr);
			}
			render_settings_set_fog_density(m_density, nullptr);
		}

		void on_disable() override { restore(); }
		void on_shutdown() override { restore(); }

		void collect_options(std::vector<command_option>& options) override
		{
			options.push_back(float_slider_option("Density", &m_density, 0.0f, 0.2f, "%.4f"));
		}

	private:
		void restore()
		{
			if (!m_saved) return;
			if (render_settings_set_fog_density)
				render_settings_set_fog_density(m_saved_value, nullptr);
			m_saved = false;
		}

		float m_density = 0.0f;
		float m_saved_value = 0.0f;
		bool m_saved = false;
	};

	class fog_start : public command
	{
	public:
		fog_start() : command("Visual", "Fog Start Distance") {}

		const char* hint() const override { return "sets the distance where fog begins while enabled and restores the original value when disabled"; }

		void on_tick() override
		{
			if (!render_settings_get_fog_start_distance || !render_settings_set_fog_start_distance) return;
			if (!m_saved)
			{
				m_saved = true;
				m_saved_value = render_settings_get_fog_start_distance(nullptr);
			}
			render_settings_set_fog_start_distance(m_distance, nullptr);
		}

		void on_disable() override { restore(); }
		void on_shutdown() override { restore(); }

		void collect_options(std::vector<command_option>& options) override
		{
			options.push_back(float_slider_option("Start", &m_distance, 0.0f, 500.0f, "%.0f"));
		}

	private:
		void restore()
		{
			if (!m_saved) return;
			if (render_settings_set_fog_start_distance)
				render_settings_set_fog_start_distance(m_saved_value, nullptr);
			m_saved = false;
		}

		float m_distance = 200.0f;
		float m_saved_value = 0.0f;
		bool m_saved = false;
	};

	class fog_end : public command
	{
	public:
		fog_end() : command("Visual", "Fog End Distance") {}

		const char* hint() const override { return "sets the distance where fog reaches full density while enabled and restores the original value when disabled"; }

		void on_tick() override
		{
			if (!render_settings_get_fog_end_distance || !render_settings_set_fog_end_distance) return;
			if (!m_saved)
			{
				m_saved = true;
				m_saved_value = render_settings_get_fog_end_distance(nullptr);
			}
			render_settings_set_fog_end_distance(m_distance, nullptr);
		}

		void on_disable() override { restore(); }
		void on_shutdown() override { restore(); }

		void collect_options(std::vector<command_option>& options) override
		{
			options.push_back(float_slider_option("End", &m_distance, 0.0f, 5000.0f, "%.0f"));
		}

	private:
		void restore()
		{
			if (!m_saved) return;
			if (render_settings_set_fog_end_distance)
				render_settings_set_fog_end_distance(m_saved_value, nullptr);
			m_saved = false;
		}

		float m_distance = 2000.0f;
		float m_saved_value = 0.0f;
		bool m_saved = false;
	};

	REGISTER_COMMAND(ambient_light)
	REGISTER_COMMAND(no_fog)
	REGISTER_COMMAND(fog_density)
	REGISTER_COMMAND(fog_start)
	REGISTER_COMMAND(fog_end)
}
