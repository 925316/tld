#include "stdafx.hpp"
#include "views/overlays.hpp"

#include "game/abi.hpp"
#include "game/camera.hpp"
#include "game/scene.hpp"
#include "gui/widgets.hpp"
#include "services/translation.hpp"

namespace views::overlays
{
	void draw()
	{
		void* camera = get_main_camera();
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

			ImGui::Begin(services::translation::tr(window.m_title), window.m_open, ImGuiWindowFlags_AlwaysAutoResize);
			for (const std::string& row : window.m_rows)
			{
				ImGui::TextUnformatted(row.c_str());
			}
			ImGui::End();
		}
	}

	void draw_page()
	{
		widgets::section(services::translation::tr("OVERLAY WINDOWS"));

		if (overlay_windows().empty())
		{
			ImGui::TextDisabled("%s", services::translation::tr("No overlay window is published right now."));
		}
		else
		{
			for (const overlay_window& window : overlay_windows())
			{
				if (window.m_open == nullptr) continue;

				widgets::checkbox(services::translation::tr(window.m_title), window.m_open);
			}
		}

		widgets::section(services::translation::tr("WORLD MARKERS"));

		char count[64];
		snprintf(count, sizeof(count), "%zu", world_markers().size());
		ImGui::TextUnformatted(count);

		widgets::section(services::translation::tr("CAMERA"));

		if (g_camera.valid)
		{
			char line[192];
			snprintf(line, sizeof(line), "pos %.1f %.1f %.1f", g_camera.position.x,
				g_camera.position.y, g_camera.position.z);
			ImGui::TextUnformatted(line);

			snprintf(line, sizeof(line), "rot %.2f %.2f %.2f %.2f", g_camera.rotation.x,
				g_camera.rotation.y, g_camera.rotation.z, g_camera.rotation.w);
			ImGui::TextUnformatted(line);
		}
		else
		{
			ImGui::TextDisabled("%s", services::translation::tr("Player not loaded yet."));
		}
	}
}
