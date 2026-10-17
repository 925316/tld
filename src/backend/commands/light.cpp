#include "pch.h"
#include "backend/commands.hpp"

namespace
{
	class ambient_light : public command
	{
	public:
		ambient_light() : command("Visual", "Fullbright") {}

		void on_tick() override
		{
			if (RenderSettings_SetAmbientIntensity) RenderSettings_SetAmbientIntensity(m_intensity, nullptr);
		}

		void on_menu() override
		{
			ImGui::SliderFloat("Ambient", &m_intensity, 0.0f, 8.0f, "%.2f");
		}

	private:
		float m_intensity = 3.0f;
	};

	class no_fog : public command
	{
	public:
		no_fog() : command("Visual", "No Fog") {}

		void on_tick() override
		{
			if (RenderSettings_SetFog) RenderSettings_SetFog(false, nullptr);
		}
	};

	class fog_density : public command
	{
	public:
		fog_density() : command("Visual", "Fog Density") {}

		void on_tick() override
		{
			if (RenderSettings_SetFogDensity) RenderSettings_SetFogDensity(m_density, nullptr);
		}

		void on_menu() override
		{
			ImGui::SliderFloat("Density", &m_density, 0.0f, 0.2f, "%.4f");
		}

	private:
		float m_density = 0.0f;
	};

	class fog_start : public command
	{
	public:
		fog_start() : command("Visual", "Fog Start Distance") {}

		void on_tick() override
		{
			if (RenderSettings_SetFogStartDistance) RenderSettings_SetFogStartDistance(m_distance, nullptr);
		}

		void on_menu() override
		{
			ImGui::SliderFloat("Start", &m_distance, 0.0f, 500.0f, "%.0f");
		}

	private:
		float m_distance = 200.0f;
	};

	class fog_end : public command
	{
	public:
		fog_end() : command("Visual", "Fog End Distance") {}

		void on_tick() override
		{
			if (RenderSettings_SetFogEndDistance) RenderSettings_SetFogEndDistance(m_distance, nullptr);
		}

		void on_menu() override
		{
			ImGui::SliderFloat("End", &m_distance, 0.0f, 5000.0f, "%.0f");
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
