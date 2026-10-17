#include "pch.h"
#include "backend/commands.hpp"
#include "core/camera.h"
#include "core/tracking.h"

namespace
{
	void draw_label(ImDrawList* draw, const Vector3& world_pos, const std::string& text, ImU32 color)
	{
		Vector3 screen = world_to_screen(get_main_camera(), world_pos, 0);
		if (screen.z < 0.1f) return;
		ImGuiIO& io = ImGui::GetIO();
		draw->AddText(ImVec2(screen.x, io.DisplaySize.y - screen.y), color, text.c_str());
	}

	class corpse_esp : public command
	{
	public:
		corpse_esp() : command("ESP", "Corpses") {}

		void on_tick() override
		{
			void* camera = get_main_camera();
			if (!camera) return;

			ImDrawList* draw = ImGui::GetForegroundDrawList();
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

					char buffer[96];
					snprintf(buffer, sizeof(buffer), "Corpse\n%.1fm\nfrozen %d%%",
						distance,
						static_cast<int>(read_float(reinterpret_cast<uintptr_t>(corpse), offsets::corpse_percent_frozen) * 100.0f));

					draw_label(draw, world_pos, buffer, IM_COL32(200, 140, 255, 255));
				});
		}

		void collect_options(std::vector<command_option>& options) override
		{
			options.push_back(float_slider_option("Distance", &m_distance, 10.0f, 1000.0f));
		}

	private:
		float m_distance = 300.0f;
	};

	REGISTER_COMMAND(corpse_esp)
}
