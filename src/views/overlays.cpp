#include "stdafx.hpp"
#include "views/overlays.hpp"

#include "game/abi.hpp"
#include "game/camera.hpp"
#include "game/scene.hpp"
#include "services/translation.hpp"

namespace
{
	constexpr float k_project_deg_to_rad = 0.017453292519943295f;

	Vector3 project_world_to_screen(void* camera, const Vector3& world, const ImVec2& display)
	{
		Vector3 screen{};
		if (!is_unity_object_alive(camera) || !g_camera.valid || !get_camera_field_of_view ||
			display.x <= 1.0f || display.y <= 1.0f)
			return screen;

		const float vfov = get_camera_field_of_view(camera, nullptr);
		if (!std::isfinite(vfov) || vfov <= 1.0f || vfov >= 179.0f) return screen;

		const Quaternion q = g_camera.rotation;
		const float xx = q.x * q.x;
		const float yy = q.y * q.y;
		const float zz = q.z * q.z;
		const float xy = q.x * q.y;
		const float xz = q.x * q.z;
		const float yz = q.y * q.z;
		const float wx = q.w * q.x;
		const float wy = q.w * q.y;
		const float wz = q.w * q.z;
		const Vector3 right{ 1.0f - 2.0f * (yy + zz), 2.0f * (xy + wz), 2.0f * (xz - wy) };
		const Vector3 up{ 2.0f * (xy - wz), 1.0f - 2.0f * (xx + zz), 2.0f * (yz + wx) };
		const Vector3 forward{ 2.0f * (xz + wy), 2.0f * (yz - wx), 1.0f - 2.0f * (xx + yy) };

		const Vector3 delta{
			world.x - g_camera.position.x,
			world.y - g_camera.position.y,
			world.z - g_camera.position.z
		};
		const float local_x = delta.x * right.x + delta.y * right.y + delta.z * right.z;
		const float local_y = delta.x * up.x + delta.y * up.y + delta.z * up.z;
		const float local_z = delta.x * forward.x + delta.y * forward.y + delta.z * forward.z;
		screen.z = local_z;
		if (local_z <= 0.1f) return screen;

		const float tan_half = std::tan(vfov * 0.5f * k_project_deg_to_rad);
		const float aspect = display.x / display.y;
		const float ndc_x = local_x / (local_z * tan_half * aspect);
		const float ndc_y = local_y / (local_z * tan_half);
		screen.x = (ndc_x * 0.5f + 0.5f) * display.x;
		screen.y = (ndc_y * 0.5f + 0.5f) * display.y;
		return screen;
	}
}

namespace views::overlays
{
	void draw()
	{
		// Before the game modules are resolved (or in a host without the game)
		// the camera pointer is still null, so never call it through the table.
		void* camera = get_game_camera();
		if (!camera && get_main_camera) camera = get_main_camera();
		ImDrawList* foreground = ImGui::GetForegroundDrawList();
		const ImGuiIO& io = ImGui::GetIO();
		if (camera)
		{
			for (const world_marker& marker : world_markers())
			{
				Vector3 screen = project_world_to_screen(camera, marker.m_world, io.DisplaySize);
				if (!std::isfinite(screen.x) || !std::isfinite(screen.y) || !std::isfinite(screen.z))
					continue;
				if (screen.z < 0.1f) continue;

				// Unity's y axis points up, ImGui's points down.
				foreground->AddText(ImVec2(screen.x, io.DisplaySize.y - screen.y),
					static_cast<ImU32>(marker.m_color), marker.m_text.c_str());
			}
		}

		for (const overlay_circle& circle : overlay_circles())
		{
			const float radius = ImGui::GetIO().DisplaySize.y * 0.5f * circle.m_radius;
			if (radius < 1.0f) continue;

			const ImVec2 center(ImGui::GetIO().DisplaySize.x * circle.m_center_x,
				ImGui::GetIO().DisplaySize.y * circle.m_center_y);
			foreground->AddCircle(center, radius, IM_COL32(0, 0, 0, 115), 96, circle.m_thickness + 2.0f);
			foreground->AddCircle(center, radius, static_cast<ImU32>(circle.m_color), 96, circle.m_thickness);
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
