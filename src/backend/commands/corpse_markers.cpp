#include "stdafx.hpp"
#include "backend/commands.hpp"
#include "game/camera.hpp"
#include "game/scene.hpp"
#include "game/tracking.hpp"
#include "services/translation.hpp"

namespace
{
	class corpse_markers : public command
	{
	public:
		corpse_markers() : command("Markers", "Corpses") {}

		const char* hint() const override { return "marks tracked corpses within range with distance and frozen percentage"; }

		void on_tick() override
		{
			const Vector3 cam_pos = g_camera.position;

			tracking::gear_list().for_each([&](void* gi)
				{
					if (!gi) return;
					void* corpse = read_ptr(reinterpret_cast<uintptr_t>(gi), offsets::gear_body_harvest);
					if (!corpse) return;

					Vector3 world_pos = get_gear_item_world_position(gi);
					if (world_pos.x == -9999.0f) return;

					float distance = Vector3_Distance(cam_pos, world_pos);
					if (distance > m_distance) return;

					publish_marker(world_pos,
						format_text(services::translation::tr("Corpse\n%.1fm\nFrozen %d%%"), distance,
							static_cast<int>(read_float(reinterpret_cast<uintptr_t>(corpse), offsets::corpse_percent_frozen) * 100.0f)),
						marker_color(200, 140, 255));
				});
		}

		void collect_options(std::vector<command_option>& options) override
		{
			options.push_back(float_slider_option("Distance", &m_distance, 10.0f, 1000.0f, "%.0f m"));
		}

	private:
		float m_distance = 300.0f;
	};

	REGISTER_COMMAND(corpse_markers)
}
