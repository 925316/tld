#include "stdafx.hpp"
#include "views/settings.hpp"

#include "game/camera.hpp"
#include "game/scene.hpp"
#include "game/tracking.hpp"
#include "gui/theme.hpp"
#include "gui/widgets.hpp"
#include "services/lifecycle.hpp"
#include "services/translation.hpp"
#include "version.hpp"
#include "views/language.hpp"

namespace
{
	constexpr int k_tab_language = 0;
	constexpr int k_tab_debug = 1;
	constexpr int k_tab_count = 2;
	constexpr float k_column_gap = 36.0f;

	void draw_camera(float width)
	{
		widgets::section(services::translation::tr("CAMERA"));

		if (!g_camera.valid)
		{
			widgets::hint(services::translation::tr("Player not loaded yet."));
			return;
		}

		char line[192];

		snprintf(line, sizeof(line), "%.1f  %.1f  %.1f", g_camera.position.x,
			g_camera.position.y, g_camera.position.z);
		widgets::key_value(services::translation::tr("pos"), line, width);

		snprintf(line, sizeof(line), "%.2f  %.2f  %.2f  %.2f", g_camera.rotation.x,
			g_camera.rotation.y, g_camera.rotation.z, g_camera.rotation.w);
		widgets::key_value(services::translation::tr("rot"), line, width);
	}

	void draw_scene(float width)
	{
		widgets::section(services::translation::tr("SCENE"));

		char line[32];

		snprintf(line, sizeof(line), "%zu", tracking::ai_list().size());
		widgets::key_value(services::translation::tr("animals"), line, width);

		snprintf(line, sizeof(line), "%zu", tracking::gear_list().size());
		widgets::key_value(services::translation::tr("items"), line, width);

		snprintf(line, sizeof(line), "%zu", world_markers().size());
		widgets::key_value(services::translation::tr("markers"), line, width);
	}

	void draw_menu_and_build(float width)
	{
		widgets::section(services::translation::tr("MENU"));
		widgets::hint(services::translation::tr("Press Insert to close the menu."));
		if (widgets::button(services::translation::tr("Unload DLL"), false, 190.0f))
		{
			lifecycle::request_unload();
		}
		if (ImGui::IsItemHovered())
		{
			ImGui::SetTooltip("%s", services::translation::tr(
				"removes the overlay, restores hooks and unloads the DLL from this game process"));
		}

		int swatch_count = 0;
		const theme::swatch* swatches = theme::swatches(swatch_count);
		const int active = theme::active();
		if (active >= 0 && active < swatch_count)
		{
			widgets::key_value(services::translation::tr("Theme:"),
				services::translation::tr(swatches[active].m_name), width);
		}

		widgets::section(services::translation::tr("BUILD"));
		widgets::key_value(services::translation::tr("sha"), build_info::sha1, width);
		widgets::key_value(services::translation::tr("branch"), build_info::branch, width);
		widgets::key_value(services::translation::tr("date"), build_info::date, width);
		widgets::key_value(services::translation::tr("subject"), build_info::subject, width);
	}

	void draw_debug()
	{
		const float available = ImGui::GetContentRegionAvail().x;
		const bool two_columns = available >= 680.0f;

		if (!two_columns)
		{
			draw_menu_and_build(0.0f);
			draw_scene(0.0f);
			draw_camera(0.0f);
			return;
		}

		const float column = (available - k_column_gap) * 0.5f;
		const float start_x = ImGui::GetCursorPosX();
		const float start_y = ImGui::GetCursorPosY();

		ImGui::BeginGroup();
		draw_menu_and_build(column);
		ImGui::EndGroup();
		const float left_bottom = ImGui::GetCursorPosY();

		ImGui::SameLine();
		ImGui::SetCursorPos(ImVec2(start_x + column + k_column_gap, start_y));
		ImGui::BeginGroup();
		draw_scene(column);
		draw_camera(column);
		ImGui::EndGroup();
		const float right_bottom = ImGui::GetCursorPosY();

		ImGui::SetCursorPosY(std::max(left_bottom, right_bottom));
		ImGui::Dummy(ImVec2(0.0f, 0.0f));
	}
}

namespace views::settings
{
	int count()
	{
		return k_tab_count;
	}

	const char* label(int index)
	{
		return services::translation::tr(index == k_tab_language ? "LANGUAGE" : "DEBUG");
	}

	void draw(int index)
	{
		if (index == k_tab_language)
		{
			views::language::draw();
			return;
		}

		draw_debug();
	}
}
