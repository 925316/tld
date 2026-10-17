#include "pch.h"
#include "backend/commands.hpp"
#include "core/camera.h"
#include "core/tracking.h"

namespace
{
	template<typename F>
	void for_each_corpse(F&& func)
	{
		tracking::gear_list().for_each([&](void* gi)
			{
				if (!gi) return;
				void* corpse = read_ptr(reinterpret_cast<uintptr_t>(gi), offsets::gear_body_harvest);
				if (corpse) func(corpse);
			});
	}

	void teleport_to(const Vector3& position)
	{
		void* pm = comp(&get_player_manager);
		if (!pm || !player_manager_teleport_player) return;
		player_manager_teleport_player(pm, position, g_camera.rotation, nullptr);
	}

	class teleport_to_animal : public command
	{
	public:
		teleport_to_animal() : command("World", "Teleport To Nearest Animal") {}

		bool is_action() const override { return true; }

		void on_action() override
		{
			const Vector3 cam_pos = g_camera.position;
			void* best = nullptr;
			float best_distance = 1.0e30f;
			Vector3 best_position{};

			tracking::ai_list().for_each([&](void* ai)
				{
					if (!ai) return;
					Vector3 position = get_world_position(ai);
					float distance = Vector3_Distance(cam_pos, position);
					if (distance < best_distance)
					{
						best_distance = distance;
						best = ai;
						best_position = position;
					}
				});

			if (!best) return;
			best_position.y += 1.5f;
			teleport_to(best_position);
		}
	};

	class teleport_forward : public command
	{
	public:
		teleport_forward() : command("World", "Teleport Forward") {}

		bool is_action() const override { return true; }

		void on_action() override
		{
			Vector3 forward = g_camera.Forward();
			Vector3 position = {
				g_camera.position.x + forward.x * m_distance,
				g_camera.position.y + forward.y * m_distance + 1.0f,
				g_camera.position.z + forward.z * m_distance,
			};
			teleport_to(position);
		}

		void collect_options(std::vector<command_option>& options) override
		{
			options.push_back(float_slider_option("Distance", &m_distance, 1.0f, 500.0f, "%.0f m"));
		}

	private:
		float m_distance = 20.0f;
	};

	class teleport_up : public command
	{
	public:
		teleport_up() : command("World", "Teleport Up") {}

		bool is_action() const override { return true; }

		void on_action() override
		{
			Vector3 position = g_camera.position;
			position.y += 25.0f;
			teleport_to(position);
		}
	};

	class corpses_never_freeze : public command
	{
	public:
		corpses_never_freeze() : command("World", "Corpses Never Freeze") {}

		void on_tick() override
		{
			for_each_corpse([](void* corpse)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(corpse);
					write_bool(a, offsets::corpse_frozen, false);
					write_bool(a, offsets::corpse_allow_freezing, false);
					write_float(a, offsets::corpse_percent_frozen, 0.0f);
				});
		}
	};

	class corpses_never_decay : public command
	{
	public:
		corpses_never_decay() : command("World", "Corpses Never Decay") {}

		void on_tick() override
		{
			for_each_corpse([](void* corpse)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(corpse);
					write_bool(a, offsets::corpse_allow_decay, false);
					write_float(a, offsets::corpse_condition, 1.0f);
				});
		}
	};

	class corpses_fresh : public command
	{
	public:
		corpses_fresh() : command("World", "Corpses 100% Fresh") {}

		void on_tick() override
		{
			for_each_corpse([](void* corpse)
				{
					write_float(reinterpret_cast<uintptr_t>(corpse), offsets::corpse_condition, 1.0f);
				});
		}
	};

	REGISTER_COMMAND(teleport_to_animal)
	REGISTER_COMMAND(teleport_forward)
	REGISTER_COMMAND(teleport_up)
	REGISTER_COMMAND(corpses_never_freeze)
	REGISTER_COMMAND(corpses_never_decay)
	REGISTER_COMMAND(corpses_fresh)
}
