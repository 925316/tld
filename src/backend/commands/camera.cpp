#include "stdafx.hpp"
#include "backend/commands.hpp"

namespace
{
	void* FPSCamera()
	{
		void* player = fps_player();
		return player ? read_ptr(reinterpret_cast<uintptr_t>(player), offsets::fps_player_camera) : nullptr;
	}

	class field_of_view : public command
	{
	public:
		bool restores_writes() const override { return true; }

		field_of_view() : command("Camera", "Field of View") {}

		const char* hint() const override { return "sets camera field of view in degrees while enabled"; }

		void on_tick() override
		{
			void* cam = FPSCamera();
			if (!cam) return;
			uintptr_t a = reinterpret_cast<uintptr_t>(cam);
			write_float(a, offsets::camera_rendering_fov, m_fov);
			write_float(a, offsets::camera_unzoomed_fov, m_fov);
		}

		void collect_options(std::vector<command_option>& options) override
		{
			options.push_back(float_slider_option("FOV", &m_fov, 30.0f, 130.0f, "%.0f"));
		}

	private:
		float m_fov = 75.0f;
	};

	class mouse_sensitivity : public command
	{
	public:
		bool restores_writes() const override { return true; }

		mouse_sensitivity() : command("Camera", "Mouse Sensitivity") {}

		const char* hint() const override { return "sets camera mouse sensitivity while enabled"; }

		void on_tick() override
		{
			void* cam = FPSCamera();
			if (cam) write_float(reinterpret_cast<uintptr_t>(cam), offsets::camera_mouse_sensitivity, m_sensitivity);
		}

		void collect_options(std::vector<command_option>& options) override
		{
			options.push_back(float_slider_option("Sensitivity", &m_sensitivity, 0.0f, 5.0f, "%.2f"));
		}

	private:
		float m_sensitivity = 1.0f;
	};

	class near_clip : public command
	{
	public:
		bool restores_writes() const override { return true; }

		near_clip() : command("Camera", "Near Clip Plane") {}

		const char* hint() const override { return "sets camera near clip distance while enabled"; }

		void on_tick() override
		{
			void* cam = FPSCamera();
			if (cam) write_float(reinterpret_cast<uintptr_t>(cam), offsets::camera_near_clip, m_clip);
		}

		void collect_options(std::vector<command_option>& options) override
		{
			options.push_back(float_slider_option("Near", &m_clip, 0.01f, 5.0f, "%.2f"));
		}

	private:
		float m_clip = 0.1f;
	};

	class no_ambient_sway : public command
	{
	public:
		bool restores_writes() const override { return true; }

		no_ambient_sway() : command("Camera", "No Ambient Sway") {}

		const char* hint() const override { return "disables ambient camera sway while enabled"; }

		void on_tick() override
		{
			void* cam = FPSCamera();
			if (cam) write_static_bool(cam, offsets::camera_disable_ambient_sway_static, true);
		}
	};

	class force_zoom : public command
	{
	public:
		bool restores_writes() const override { return true; }

		force_zoom() : command("Camera", "Force Zoom") {}

		const char* hint() const override { return "holds the player in zoom mode while enabled"; }

		void on_tick() override
		{
			void* player = fps_player();
			if (player) write_bool(reinterpret_cast<uintptr_t>(player), offsets::fps_player_in_zoom, true);
		}
	};

	class auto_walk : public command
	{
	public:
		bool restores_writes() const override { return true; }

		auto_walk() : command("Camera", "Auto Walk") {}

		const char* hint() const override { return "holds auto-walk on while enabled"; }

		void on_tick() override
		{
			void* player = fps_player();
			if (player) write_bool(reinterpret_cast<uintptr_t>(player), offsets::fps_player_auto_walking, true);
		}
	};

	REGISTER_COMMAND(field_of_view)
	REGISTER_COMMAND(mouse_sensitivity)
	REGISTER_COMMAND(near_clip)
	REGISTER_COMMAND(no_ambient_sway)
	REGISTER_COMMAND(force_zoom)
	REGISTER_COMMAND(auto_walk)
}
