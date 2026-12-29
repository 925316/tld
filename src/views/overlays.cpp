#include "stdafx.hpp"
#include "views/overlays.hpp"

#include "game/abi.hpp"
#include "game/scene.hpp"
#include "services/translation.hpp"

namespace views::overlays
{
	void draw()
	{
		// Before the game modules are resolved (or in a host without the game)
		// the camera pointer is still null, so never call it through the table.
		void* camera = get_main_camera ? get_main_camera() : nullptr;
		if (camera)
		{
			ImDrawList* foreground = ImGui::GetForegroundDrawList();
			const ImGuiIO& io = ImGui::GetIO();

			for (const world_marker& marker : world_markers())
			{
				Vector3 screen = world_to_screen(camera, marker.m_world, 0);
				if (screen.z < 0.1f) continue;

				// Unity's y axis points up, ImGui's points down.
				foreground->AddText(ImVec2(screen.x, io.DisplaySize.y - screen.y),
					static_cast<ImU32>(marker.m_color), marker.m_text.c_str());
			}
		}

		for (const overlay_window& window : overlay_windows())
		{
			ImGui::SetNextWindowPos(ImVec2(window.m_x, window.m_y), ImGuiCond_FirstUseEver);
			if (window.m_width > 0.0f)
			{
				ImGui::SetNextWindowSize(ImVec2(window.m_width, 0.0f), ImGuiCond_FirstUseEver);
			}

			// No close button: the command row is the only switch.
			ImGui::Begin(services::translation::tr(window.m_title), nullptr,
				ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoCollapse);

			for (const std::string& row : window.m_rows)
			{
				ImGui::TextUnformatted(row.c_str());
			}

			ImGui::End();
		}
	}
}
