#include "pch.h"
#include "backend/command.hpp"
#include "core/camera.h"
#include "core/game.h"
#include "core/tracking.h"

namespace
{
	void draw_esp_text(ImDrawList* draw, const Vector3& world_pos, const std::string& text, ImU32 color, float max_distance)
	{
		Vector3 screen_pos = world_to_screen(get_main_camera(), world_pos, 0);
		if (screen_pos.z < 0.1f) return;

		if (Vector3_Distance(g_camera.position, world_pos) > max_distance) return;

		ImGuiIO& io = ImGui::GetIO();
		draw->AddText(ImVec2(screen_pos.x, io.DisplaySize.y - screen_pos.y), color, text.c_str());
	}

	class animal_esp : public command
	{
	public:
		animal_esp() : command("ESP", "Animals") {}

		void on_tick() override
		{
			void* camera = get_main_camera();
			if (!camera) return;

			ImDrawList* draw = ImGui::GetForegroundDrawList();
			const Vector3 cam_pos = g_camera.position;

			tracking::ai_list().for_each([&](void* ai)
				{
					Vector3 world_pos = get_world_position(ai);
					bool dead = ai_hp(ai) <= 0.0f;
					if (dead && !m_show_dead) return;

					std::string text = ai_sub_type_name(ai_sub_type(ai));
					text += '\n';
					if (m_show_hp)
					{
						text += std::to_string(static_cast<int>(ai_hp(ai))) + '/' +
							std::to_string(static_cast<int>(ai_max_hp(ai))) + '\n';
					}
					char dist_buf[32];
					sprintf_s(dist_buf, "%.1fm", Vector3_Distance(cam_pos, world_pos));
					text += dist_buf;
					if (m_show_name)
					{
						System_String* name = ai_display_name(ai);
						if (name)
						{
							text += '\n' + name->to_string();
						}
					}

					if (ai_mode_is_hostile(ai_mode(ai)))
					{
						Vector3 screen_pos = world_to_screen(camera, world_pos, 0);
						if (screen_pos.z >= 0.1f)
						{
							ImGuiIO& io = ImGui::GetIO();
							draw->AddText(ImVec2(screen_pos.x, io.DisplaySize.y - screen_pos.y),
								IM_COL32(255, 40, 40, 255), text.c_str());
						}
						return;
					}
					draw_esp_text(draw, world_pos, text, IM_COL32(255, 100, 100, 255), m_distance);
				});
		}

		void collect_options(std::vector<command_option>& options) override
		{
			options.push_back(checkbox_option("Show HP", &m_show_hp));
			options.push_back(checkbox_option("Show Name", &m_show_name));
			options.push_back(checkbox_option("Show Dead", &m_show_dead));
			options.push_back(float_slider_option("Distance", &m_distance, 10.0f, 1000.0f));
		}

	private:
		bool m_show_hp = true;
		bool m_show_name = true;
		bool m_show_dead = false;
		float m_distance = 250.0f;
	};

	class item_esp : public command
	{
	public:
		item_esp() : command("ESP", "Items") {}

		void on_tick() override
		{
			if (!get_main_camera()) return;

			ImDrawList* draw = ImGui::GetForegroundDrawList();
			const Vector3 cam_pos = g_camera.position;

			tracking::gear_list().for_each([&](void* item)
				{
					Vector3 world_pos = get_gear_item_world_position(item);
					if (world_pos.x == -9999.0f) return;

					std::string text = "*\n";
					char dist_buf[32];
					sprintf_s(dist_buf, "%.1fm", Vector3_Distance(cam_pos, world_pos));
					text += dist_buf;

					System_String* name_str = GearItem_GetName(item);
					if (name_str)
					{
						std::string name = name_str->to_string();
						if (name.find('[') == std::string::npos)
						{
							text += '\n' + name;
						}
					}
					draw_esp_text(draw, world_pos, text, IM_COL32(255, 255, 100, 255), m_distance);
				});
		}

		void collect_options(std::vector<command_option>& options) override
		{
			options.push_back(float_slider_option("Distance", &m_distance, 10.0f, 1000.0f));
		}

	private:
		float m_distance = 250.0f;
	};

	REGISTER_COMMAND(animal_esp)
	REGISTER_COMMAND(item_esp)
}
