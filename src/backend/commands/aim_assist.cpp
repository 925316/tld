#include "stdafx.hpp"
#include "backend/command.hpp"
#include "game/camera.hpp"
#include "game/abi.hpp"
#include "game/tracking.hpp"

namespace
{
	class aim_assist : public command
	{
	public:
		aim_assist() : command("Combat", "Aim Assist", VK_F6) {}

		void on_tick() override
		{
			if (!g_camera.valid || !get_ai_eye_pos || !set_camera_angle) return;

			void* fps_cam = get_vp_fps_camera(nullptr);
			if (!fps_cam) return;

			const Vector3 cam_pos = g_camera.position;
			const Vector3 cam_fwd = g_camera.forward();
			const float min_dot = std::cosf(m_fov * 3.14159265f / 180.0f);

			void* best = nullptr;
			float best_dot = min_dot;
			tracking::ai_list().for_each([&](void* ai)
				{
					if (ai_hp(ai) <= 0.0f) return;

					Vector3 eye = get_ai_eye_pos(ai, nullptr);
					Vector3 dir = { eye.x - cam_pos.x, eye.y - cam_pos.y, eye.z - cam_pos.z };
					float len = std::sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
					if (len < 1.0f || len > m_range) return;

					float dot = (dir.x * cam_fwd.x + dir.y * cam_fwd.y + dir.z * cam_fwd.z) / len;
					if (dot > best_dot)
					{
						best_dot = dot;
						best = ai;
					}
				});

			if (!best) return;

			Vector3 eye = get_ai_eye_pos(best, nullptr);
			Vector3 dir = { eye.x - cam_pos.x, eye.y - cam_pos.y, eye.z - cam_pos.z };
			float len = std::sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
			if (len < 0.01f) return;

			// vp_FPSCamera pitch: positive = down
			float target_yaw = std::atan2f(dir.x, dir.z) * 57.2957795f;
			float target_pitch = -std::asinf(dir.y / len) * 57.2957795f;

			float cur_yaw = std::atan2f(cam_fwd.x, cam_fwd.z) * 57.2957795f;
			float cur_pitch = -std::asinf(cam_fwd.y) * 57.2957795f;

			float dyaw = target_yaw - cur_yaw;
			while (dyaw > 180.0f) dyaw -= 360.0f;
			while (dyaw < -180.0f) dyaw += 360.0f;

			set_camera_angle(fps_cam, cur_yaw + dyaw * m_smoothing, cur_pitch + (target_pitch - cur_pitch) * m_smoothing, nullptr);
		}

		void collect_options(std::vector<command_option>& options) override
		{
			options.push_back(float_slider_option("Aim Assist FOV", &m_fov, 1.0f, 45.0f, "%.0f deg"));
			options.push_back(float_slider_option("Aim Assist Max Distance", &m_range, 20.0f, 500.0f, "%.0f m"));
			options.push_back(float_slider_option("Aim Assist Tracking Speed", &m_smoothing, 0.05f, 1.0f, "%.2f"));
		}

		const char* hint() const override { return "steers the camera toward the living animal closest to your crosshair within the FOV and range"; }

	private:
		float m_fov = 10.0f;
		float m_range = 200.0f;
		float m_smoothing = 0.35f;
	};

	REGISTER_COMMAND(aim_assist)
}
