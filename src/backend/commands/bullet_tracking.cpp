#include "stdafx.hpp"
#include "backend/command.hpp"
#include "game/abi.hpp"
#include "game/camera.hpp"
#include "game/scene.hpp"
#include "game/tracking.hpp"
#include "game/weapon_projectile.hpp"
#include "hooking/hook.hpp"

#include <atomic>
#include <limits>

namespace
{
	constexpr int k_fallback_los_mask = 0x100C1B41;
	constexpr float k_deg_to_rad = 0.017453292519943295f;

	using camera_late_update_fn = void(__fastcall*)(void*, void*);
	camera_late_update_fn g_late_update_original = nullptr;

	class bullet_tracking;
	bullet_tracking* g_bullet_feature = nullptr;

	void __fastcall hk_camera_late_update(void* self, void* method);

	class bullet_tracking : public command
	{
	public:
		bullet_tracking() : command("Combat", "Bullet Tracking", VK_F6)
		{
			g_bullet_feature = this;
		}

		void on_startup(uintptr_t) override
		{
			g_bullet_feature = this;
			if (!g_late_update_original)
			{
				install_hook(rva::vp_fps_camera_late_update, hk_camera_late_update,
					reinterpret_cast<void**>(&g_late_update_original), "vp_FPSCamera.LateUpdate");
			}
		}

		void on_disable() override
		{
			reset_fire_state();
			m_state_aiming.store(false, std::memory_order_relaxed);
			m_state_locked.store(false, std::memory_order_relaxed);
		}

		void on_shutdown() override
		{
			if (g_bullet_feature == this) g_bullet_feature = nullptr;
			g_late_update_original = nullptr;
			reset_fire_state();
			m_state_aiming.store(false, std::memory_order_relaxed);
			m_state_locked.store(false, std::memory_order_relaxed);
		}

		void on_tick() override
		{
			const float vfov = m_state_vfov.load(std::memory_order_relaxed);
			if (!std::isfinite(vfov) || vfov <= 1.0f || vfov >= 179.0f) return;

			const float fov = tracking_fov();
			const float radius = std::tan(fov * k_deg_to_rad) /
				std::tan(vfov * 0.5f * k_deg_to_rad);
			if (!std::isfinite(radius) || radius <= 0.0f) return;

			const bool aiming = m_state_aiming.load(std::memory_order_relaxed);
			const bool locked = m_state_locked.load(std::memory_order_relaxed);

			overlay_circle circle;
			circle.m_radius = radius;
			if (locked && aiming)
			{
				circle.m_color = marker_color(52, 224, 138, 255);
				circle.m_thickness = 2.5f;
			}
			else if (aiming)
			{
				circle.m_color = marker_color(240, 162, 74, 235);
				circle.m_thickness = 2.0f;
			}
			else
			{
				circle.m_color = marker_color(222, 233, 238, 105);
				circle.m_thickness = 1.5f;
			}
			overlay_circles().push_back(circle);
		}

		void on_camera_late_update(void* fps_cam)
		{
			if (!is_enabled())
			{
				reset_fire_state();
				m_state_aiming.store(false, std::memory_order_relaxed);
				m_state_locked.store(false, std::memory_order_relaxed);
				return;
			}
			if (!fps_cam || !g_game_ready || !get_vp_fps_camera) return;
			if (get_vp_fps_camera(nullptr) != fps_cam) return;

			if (get_camera_field_of_view)
			{
				void* camera_object = read_ptr(reinterpret_cast<uintptr_t>(fps_cam), offsets::camera_in_fps);
				if (is_unity_object_alive(camera_object))
				{
					const float vfov = get_camera_field_of_view(camera_object, nullptr);
					if (std::isfinite(vfov) && vfov > 1.0f && vfov < 179.0f)
						m_state_vfov.store(vfov, std::memory_order_relaxed);
				}
			}

			bool aiming = false;
			if (is_aiming && get_player_animation)
			{
				void* animation = get_player_animation();
				aiming = is_unity_object_alive(animation) && is_aiming(animation, nullptr);
			}
			m_state_aiming.store(aiming, std::memory_order_relaxed);

			if (!aiming)
			{
				m_state_locked.store(false, std::memory_order_relaxed);
				return;
			}

			camera_state cam;
			if (!read_camera_state(fps_cam, cam) || !cam.valid)
			{
				m_state_locked.store(false, std::memory_order_relaxed);
				return;
			}
			if (!get_ai_eye_pos || !get_los_mask || !linecast)
			{
				m_state_locked.store(false, std::memory_order_relaxed);
				return;
			}

			const float fov = tracking_fov();
			const float cos_limit = std::cos(fov * k_deg_to_rad);
			Vector3 forward = cam.forward();
			const float forward_length = std::sqrt(forward.x * forward.x + forward.y * forward.y + forward.z * forward.z);
			if (forward_length > 0.0001f)
			{
				forward.x /= forward_length;
				forward.y /= forward_length;
				forward.z /= forward_length;
			}

			const float max_range = std::isfinite(m_range) ? std::clamp(m_range, 5.0f, 1000.0f) : 200.0f;
			void* best = nullptr;
			Vector3 best_eye{ 0.0f, 0.0f, 0.0f };
			float best_dist = std::numeric_limits<float>::max();

			tracking::ai_list().for_each([&](void* ai)
				{
					if (!ai || ai_hp(ai) <= 0.0f) return;
					if (read_bool(reinterpret_cast<uintptr_t>(ai), offsets::ai_invulnerable)) return;

					const Vector3 eye = get_ai_eye_pos(ai, nullptr);
					const float dx = eye.x - cam.position.x;
					const float dy = eye.y - cam.position.y;
					const float dz = eye.z - cam.position.z;
					const float dist = std::sqrt(dx * dx + dy * dy + dz * dz);
					if (dist <= 0.3f || dist > max_range || dist >= best_dist) return;

					const float dot = (dx * forward.x + dy * forward.y + dz * forward.z) / dist;
					if (dot < cos_limit) return;

					int mask = get_los_mask(ai, nullptr);
					if (mask == 0) mask = k_fallback_los_mask;
					if (linecast(cam.position, eye, mask, 1, nullptr)) return;

					best = ai;
					best_eye = eye;
					best_dist = dist;
				});

			if (!best)
			{
				m_state_locked.store(false, std::memory_order_relaxed);
				return;
			}

			m_state_locked.store(true, std::memory_order_relaxed);

			const ULONGLONG now = GetTickCount64();
			if (!fire_ready(now)) return;
			if (m_last_failed_attempt_ms != 0 && now - m_last_failed_attempt_ms < 250) return;

			const float height = std::isfinite(m_spawn_height) ? std::clamp(m_spawn_height, 0.2f, 10.0f) : 1.5f;
			const int spawned_kind = weapon_projectile::spawn_overhead(best_eye, height);
			const bool spawned = spawned_kind != 0;
			if (spawned)
			{
				m_has_shot = true;
				m_last_shot_ms = now;
				m_last_failed_attempt_ms = 0;
			}
			else
			{
				m_last_failed_attempt_ms = now;
			}
		}

		void collect_options(std::vector<command_option>& options) override
		{
			options.push_back(float_slider_option("Bullet Tracking FOV", &m_fov, 1.0f, 45.0f, "%.0f deg"));
			options.push_back(float_slider_option("Bullet Tracking Max Distance", &m_range, 20.0f, 500.0f, "%.0f m"));
			options.push_back(float_slider_option("Bullet Tracking Fire Interval", &m_interval, 0.25f, 5.0f, "%.2f s"));
			options.push_back(float_slider_option("Bullet Tracking Spawn Height", &m_spawn_height, 0.5f, 5.0f, "%.1f m"));
		}

		const char* hint() const override
		{
			return "while aiming, fires a native bullet, flare or arrow down from above the nearest living animal inside the circle with clear line of sight";
		}

	private:
		float tracking_fov() const
		{
			return std::isfinite(m_fov) ? std::clamp(m_fov, 1.0f, 45.0f) : 20.0f;
		}

		bool fire_ready(ULONGLONG now) const
		{
			if (!m_has_shot) return true;
			const float interval = std::isfinite(m_interval) ? std::clamp(m_interval, 0.25f, 10.0f) : 0.6f;
			const ULONGLONG interval_ms = static_cast<ULONGLONG>(interval * 1000.0f);
			return now - m_last_shot_ms >= interval_ms;
		}

		void reset_fire_state()
		{
			m_has_shot = false;
			m_last_shot_ms = 0;
			m_last_failed_attempt_ms = 0;
		}

		float m_fov = 20.0f;
		float m_range = 200.0f;
		float m_interval = 0.6f;
		float m_spawn_height = 1.5f;
		ULONGLONG m_last_shot_ms = 0;
		ULONGLONG m_last_failed_attempt_ms = 0;
		bool m_has_shot = false;
		std::atomic<bool> m_state_aiming{ false };
		std::atomic<bool> m_state_locked{ false };
		std::atomic<float> m_state_vfov{ 0.0f };
	};

	void __fastcall hk_camera_late_update(void* self, void* method)
	{
		hook_scope scope;
		camera_late_update_fn original = g_late_update_original;
		if (original) original(self, method);
		if (g_bullet_feature) g_bullet_feature->on_camera_late_update(self);
	}

	REGISTER_COMMAND(bullet_tracking)
}
