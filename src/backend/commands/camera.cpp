#include "pch.h"
#include "backend/commands.hpp"

namespace
{
	void* FPSPlayer()
	{
		return Comp(&GM_GetVpFPSPlayer);
	}

	void* FPSCamera()
	{
		void* player = FPSPlayer();
		return player ? ReadPtr(reinterpret_cast<uintptr_t>(player), Offsets::FPSPlayerCamera) : nullptr;
	}

	class field_of_view : public command
	{
	public:
		field_of_view() : command("Camera", "Field Of View") {}

		void on_tick() override
		{
			void* cam = FPSCamera();
			if (!cam) return;
			uintptr_t a = reinterpret_cast<uintptr_t>(cam);
			WriteFloat(a, Offsets::CameraRenderingFOV, m_fov);
			WriteFloat(a, Offsets::CameraUnzoomedFOV, m_fov);
		}

		void on_menu() override { ImGui::SliderFloat("FOV", &m_fov, 30.0f, 130.0f, "%.0f"); }

	private:
		float m_fov = 75.0f;
	};

	class mouse_sensitivity : public command
	{
	public:
		mouse_sensitivity() : command("Camera", "Mouse Sensitivity") {}

		void on_tick() override
		{
			void* cam = FPSCamera();
			if (cam) WriteFloat(reinterpret_cast<uintptr_t>(cam), Offsets::CameraMouseSensitivity, m_sensitivity);
		}

		void on_menu() override { ImGui::SliderFloat("Sensitivity", &m_sensitivity, 0.0f, 5.0f, "%.2f"); }

	private:
		float m_sensitivity = 1.0f;
	};

	class near_clip : public command
	{
	public:
		near_clip() : command("Camera", "Near Clip Plane") {}

		void on_tick() override
		{
			void* cam = FPSCamera();
			if (cam) WriteFloat(reinterpret_cast<uintptr_t>(cam), Offsets::CameraNearClip, m_clip);
		}

		void on_menu() override { ImGui::SliderFloat("Near", &m_clip, 0.01f, 5.0f, "%.2f"); }

	private:
		float m_clip = 0.1f;
	};

	class no_ambient_sway : public command
	{
	public:
		no_ambient_sway() : command("Camera", "No Ambient Sway") {}

		void on_tick() override
		{
			void* cam = FPSCamera();
			if (cam) WriteStaticBool(cam, Offsets::CameraDisableAmbientSwayStatic, true);
		}
	};

	class force_zoom : public command
	{
	public:
		force_zoom() : command("Camera", "Force Zoom") {}

		void on_tick() override
		{
			void* player = FPSPlayer();
			if (player) WriteBool(reinterpret_cast<uintptr_t>(player), Offsets::FPSPlayerInZoom, true);
		}
	};

	class auto_walk : public command
	{
	public:
		auto_walk() : command("Camera", "Auto Walk") {}

		void on_tick() override
		{
			void* player = FPSPlayer();
			if (player) WriteBool(reinterpret_cast<uintptr_t>(player), Offsets::FPSPlayerAutoWalking, true);
		}
	};

	REGISTER_COMMAND(field_of_view)
	REGISTER_COMMAND(mouse_sensitivity)
	REGISTER_COMMAND(near_clip)
	REGISTER_COMMAND(no_ambient_sway)
	REGISTER_COMMAND(force_zoom)
	REGISTER_COMMAND(auto_walk)
}
