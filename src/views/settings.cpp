#include "stdafx.hpp"
#include "views/settings.hpp"

#include "game/camera.hpp"
#include "game/scene.hpp"
#include "game/tracking.hpp"
#include "gui/draw.hpp"
#include "gui/fonts.hpp"
#include "gui/theme.hpp"
#include "gui/widgets.hpp"
#include "services/lifecycle.hpp"
#include "services/translation.hpp"
#include "version.hpp"
#include "views/language.hpp"

namespace
{
	constexpr int k_tab_language = 0;
	constexpr int k_tab_appearance = 1;
	constexpr int k_tab_debug = 2;
	constexpr int k_tab_count = 3;
	constexpr float k_column_gap = 36.0f;

	void draw_appearance()
	{
		const float available = ImGui::GetContentRegionAvail().x;
		widgets::section(services::translation::tr("Accent color"));

		int swatch_count = 0;
		const theme::swatch* swatches = theme::swatches(swatch_count);
		if (swatch_count <= 0 || available <= 1.0f) return;

		const float gap = 10.0f;
		const int columns = available >= 420.0f ? 3 : (available >= 260.0f ? 2 : 1);
		const float tile_width = (available - static_cast<float>(columns - 1) * gap) /
			static_cast<float>(columns);
		constexpr float tile_height = 48.0f;
		const ImVec2 start = ImGui::GetCursorScreenPos();
		ImDrawList* list = ImGui::GetWindowDrawList();
		fonts::push(fonts::k_label);
		const float text_height = ImGui::GetTextLineHeight();
		fonts::pop();

		for (int i = 0; i < swatch_count; ++i)
		{
			const int row = i / columns;
			const int column = i % columns;
			const ImVec2 rect_min(start.x + static_cast<float>(column) * (tile_width + gap),
				start.y + static_cast<float>(row) * (tile_height + gap));
			const ImVec2 rect_max(rect_min.x + tile_width, rect_min.y + tile_height);

			ImGui::PushID(400 + i);
			ImGui::SetCursorScreenPos(rect_min);
			const bool pressed = ImGui::InvisibleButton("##swatch",
				ImVec2(std::max(1.0f, tile_width), tile_height));
			const bool hovered = ImGui::IsItemHovered();
			const bool held = ImGui::IsItemActive();
			const bool focused = ImGui::IsItemFocused() && ImGui::GetIO().NavVisible;
			if (pressed)
			{
				theme::set_active(i);
			}
			const bool selected = (theme::active() == i);
			ImGui::PopID();

			ImU32 background = theme::surface();
			if (held) background = theme::pressed();
			else if (hovered || selected) background = theme::raised();
			list->AddRectFilled(rect_min, rect_max, background, 6.0f);
			if (focused)
			{
				list->AddRect(ImVec2(rect_min.x - 2.0f, rect_min.y - 2.0f),
					ImVec2(rect_max.x + 2.0f, rect_max.y + 2.0f), theme::ice(), 8.0f, 0, 2.0f);
			}

			const float center_y = rect_min.y + tile_height * 0.5f;
			const ImVec2 dot_center(rect_min.x + 24.0f, center_y);
			const ImU32 dot_color = IM_COL32(swatches[i].m_red, swatches[i].m_green,
				swatches[i].m_blue, 255);
			if (selected)
			{
				list->AddCircle(dot_center, 11.0f, theme::ice(0.90f), 28, 2.0f);
			}
			list->AddCircleFilled(dot_center, 6.5f, draw::with_alpha(dot_color,
				(selected || hovered) ? 1.0f : 0.86f), 24);

			const char* name = services::translation::tr(swatches[i].m_name);
			fonts::push(fonts::k_label);
			list->AddText(ImVec2(rect_min.x + 46.0f, rect_min.y + (tile_height - text_height) * 0.5f),
				(selected || hovered) ? theme::text() : theme::dim(), name);
			fonts::pop();

			if (selected)
			{
				const float check_x = rect_max.x - 26.0f;
				const float check_y = center_y + 0.5f;
				list->AddLine(ImVec2(check_x - 6.0f, check_y), ImVec2(check_x - 1.5f, check_y + 4.5f),
					theme::ice(), 2.0f);
				list->AddLine(ImVec2(check_x - 1.5f, check_y + 4.5f), ImVec2(check_x + 6.5f, check_y - 4.5f),
					theme::ice(), 2.0f);
			}

			if (hovered) ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
		}

		const int rows = (swatch_count + columns - 1) / columns;
		const float total_height = static_cast<float>(rows) * tile_height +
			static_cast<float>(std::max(0, rows - 1)) * gap;
		ImGui::SetCursorScreenPos(ImVec2(start.x, start.y + total_height));
		ImGui::Dummy(ImVec2(1.0f, 0.0f));
	}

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
		if (index == k_tab_language) return services::translation::tr("LANGUAGE");
		if (index == k_tab_appearance) return services::translation::tr("APPEARANCE");
		return services::translation::tr("DEBUG");
	}

	void draw(int index)
	{
		if (index == k_tab_language)
		{
			views::language::draw();
			return;
		}

		if (index == k_tab_appearance)
		{
			draw_appearance();
			return;
		}

		draw_debug();
	}
}
