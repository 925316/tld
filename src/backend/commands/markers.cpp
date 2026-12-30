#include "stdafx.hpp"
#include "backend/command.hpp"
#include "game/camera.hpp"
#include "game/abi.hpp"
#include "game/scene.hpp"
#include "game/tracking.hpp"
#include "services/translation.hpp"

namespace
{
	class animal_markers : public command
	{
	public:
		animal_markers() : command("Markers", "Animals") {}

		const char* hint() const override { return "marks tracked animals with type, distance, optional HP and name; hostile animals ignore range"; }

		void on_tick() override
		{
			const Vector3 cam_pos = g_camera.position;

			tracking::ai_list().for_each([&](void* ai)
				{
					Vector3 world_pos = get_world_position(ai);
					bool dead = ai_hp(ai) <= 0.0f;
					if (dead && !m_show_dead) return;

					std::string text = services::translation::tr(ai_sub_type_name(ai_sub_type(ai)));
					text += '\n';
					if (m_show_hp)
					{
						text += std::to_string(static_cast<int>(ai_hp(ai))) + '/' +
							std::to_string(static_cast<int>(ai_max_hp(ai))) + '\n';
					}
					text += format_text("%.1fm", Vector3_Distance(cam_pos, world_pos));
					if (m_show_name)
					{
						System_String* name = ai_display_name(ai);
						if (name)
						{
							text += '\n' + name->to_string();
						}
					}

					// Hostile animals ignore the distance limit.
					if (ai_mode_is_hostile(ai_mode(ai)))
					{
						publish_marker(world_pos, text, marker_color(255, 40, 40));
						return;
					}

					if (Vector3_Distance(cam_pos, world_pos) > m_distance) return;
					publish_marker(world_pos, text, marker_color(255, 100, 100));
				});
		}

		void collect_options(std::vector<command_option>& options) override
		{
			options.push_back(checkbox_option("Show HP", &m_show_hp));
			options.push_back(checkbox_option("Show Name", &m_show_name));
			options.push_back(checkbox_option("Show Dead", &m_show_dead));
			options.push_back(float_slider_option("Animal Marker Distance", &m_distance, 10.0f, 1000.0f, "%.0f m"));
		}

	private:
		bool m_show_hp = true;
		bool m_show_name = true;
		bool m_show_dead = false;
		float m_distance = 250.0f;
	};

	class item_markers : public command
	{
	public:
		item_markers() : command("Markers", "Items") {}

		const char* hint() const override { return "marks nearby tracked items with distance and name; names containing [ are omitted"; }

		void on_tick() override
		{
			if (!get_main_camera()) return;

			const Vector3 cam_pos = g_camera.position;

			tracking::gear_list().for_each([&](void* item)
				{
					Vector3 world_pos = get_gear_item_world_position(item);
					if (world_pos.x == -9999.0f) return;

					float distance = Vector3_Distance(cam_pos, world_pos);
					if (distance > m_distance) return;

					std::string text = "*\n" + format_text("%.1fm", distance);

					System_String* name_str = GearItem_GetName(item);
					if (name_str)
					{
						std::string name = name_str->to_string();
						if (name.find('[') == std::string::npos)
						{
							text += '\n' + name;
						}
					}
					publish_marker(world_pos, text, marker_color(255, 255, 100));
				});
		}

		void collect_options(std::vector<command_option>& options) override
		{
			options.push_back(float_slider_option("Distance", &m_distance, 10.0f, 1000.0f, "%.0f m"));
		}

	private:
		float m_distance = 250.0f;
	};

	REGISTER_COMMAND(animal_markers)
	REGISTER_COMMAND(item_markers)
}
