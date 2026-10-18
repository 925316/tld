#include "stdafx.hpp"
#include "gui/shell.hpp"

#include "game/camera.hpp"
#include "game/tracking.hpp"
#include "gui/anim.hpp"
#include "gui/draw.hpp"
#include "gui/fonts.hpp"
#include "gui/theme.hpp"
#include "services/translation.hpp"
#include "version.hpp"
#include "views/features.hpp"
#include "views/overlays.hpp"
#include "views/settings.hpp"

namespace
{
	constexpr float k_width = 720.0f;
	constexpr float k_height = 480.0f;
	constexpr float k_tab_bar = 40.0f;
	constexpr float k_status_bar = 26.0f;
	constexpr float k_rounding = 10.0f;
	constexpr float k_padding = 18.0f;

	enum page
	{
		page_features,
		page_overlays,
		page_settings,
		page_count,
	};

	const char* const g_tab_labels[page_count] = { "FEATURES", "OVERLAYS", "SETTINGS" };

	ImVec2 g_position;
	bool g_placed = false;
	bool g_dragging = false;
	bool g_ink_ready = false;
	float g_ink_x = 0.0f;
	float g_ink_width = 0.0f;
	int g_page = page_features;

	// Panel, gradient and the accent hairline along the top edge.
	void draw_panel(ImDrawList* list, const ImVec2& origin, const ImVec2& size)
	{
		const ImVec2 max(origin.x + size.x, origin.y + size.y);

		draw::gradient_panel(list, origin, max, theme::bg_top(), theme::bg_bottom(), k_rounding);
		list->AddRect(origin, max, IM_COL32(255, 255, 255, 20), k_rounding);
		draw::fade_hline(list, origin.x + size.x * 0.12f, origin.x + size.x * 0.88f, origin.y + 1.0f,
			theme::accent(), 1.0f, 24, true);
	}

	// Tabs and theme dots. Returns true when the pointer sits on one of them so
	// that the caller does not start a window drag below the cursor.
	bool draw_tab_bar(ImDrawList* list, const ImVec2& origin, const ImVec2& size,
		float& ink_x, float& ink_width)
	{
		bool over_item = false;

		list->AddRectFilled(origin, ImVec2(origin.x + size.x, origin.y + k_tab_bar),
			IM_COL32(0, 0, 0, 56), k_rounding, ImDrawFlags_RoundCornersTop);
		list->AddLine(ImVec2(origin.x, origin.y + k_tab_bar), ImVec2(origin.x + size.x, origin.y + k_tab_bar),
			theme::line(), 1.0f);

		float x = 12.0f;
		for (int i = 0; i < page_count; ++i)
		{
			fonts::push(fonts::k_tab);

			const char* label = services::translation::tr(g_tab_labels[i]);
			const ImVec2 text_size = ImGui::CalcTextSize(label);
			const float width = text_size.x + 36.0f;

			ImGui::SetCursorPos(ImVec2(x, 0.0f));
			ImGui::PushID(i);
			ImGui::InvisibleButton("##tab", ImVec2(width, k_tab_bar));
			const bool hovered = ImGui::IsItemHovered();
			if (ImGui::IsItemClicked())
			{
				g_page = i;
			}
			ImGui::PopID();

			if (hovered)
			{
				over_item = true;
			}

			const ImU32 color = (g_page == i) ? theme::accent() : (hovered ? theme::text() : theme::dim());
			list->AddText(ImVec2(origin.x + x + (width - text_size.x) * 0.5f,
					origin.y + (k_tab_bar - text_size.y) * 0.5f),
				color, label);

			fonts::pop();

			if (g_page == i)
			{
				ink_x = x;
				ink_width = width;
			}

			x += width;
		}

		// Theme dots, right aligned in the tab bar.
		int count = 0;
		const theme::swatch* swatches = theme::swatches(count);
		constexpr float dot = 11.0f;
		constexpr float gap = 7.0f;

		float dot_x = size.x - 12.0f - (count * dot + (count - 1) * gap);
		for (int i = 0; i < count; ++i)
		{
			ImGui::SetCursorPos(ImVec2(dot_x, (k_tab_bar - dot) * 0.5f));
			ImGui::PushID(100 + i);
			ImGui::InvisibleButton("##theme", ImVec2(dot, dot));
			const bool hovered = ImGui::IsItemHovered();
			if (ImGui::IsItemClicked())
			{
				theme::set_active(i);
			}
			ImGui::PopID();

			if (hovered)
			{
				over_item = true;
			}

			const ImU32 color = IM_COL32(swatches[i].m_red, swatches[i].m_green, swatches[i].m_blue, 255);
			const ImVec2 center(origin.x + dot_x + dot * 0.5f, origin.y + k_tab_bar * 0.5f);
			const bool selected = (theme::active() == i);

			if (selected)
			{
				list->AddCircleFilled(center, dot * 0.5f + 3.0f, draw::with_alpha(color, 0.18f), 16);
				list->AddCircle(center, dot * 0.5f + 2.0f, color, 16, 1.0f);
			}

			list->AddCircleFilled(center, dot * 0.5f, draw::with_alpha(color, selected ? 1.0f : (hovered ? 0.85f : 0.28f)), 16);

			dot_x += dot + gap;
		}

		return over_item;
	}

	void draw_ink(ImDrawList* list, const ImVec2& origin, float target_x, float target_width)
	{
		if (!g_ink_ready)
		{
			g_ink_x = target_x;
			g_ink_width = target_width;
			g_ink_ready = true;
		}
		else
		{
			g_ink_x = anim::approach(g_ink_x, target_x, 16.0f);
			g_ink_width = anim::approach(g_ink_width, target_width, 16.0f);
		}

		const float y = origin.y + k_tab_bar;
		const ImVec2 min(origin.x + g_ink_x, y - 1.0f);
		const ImVec2 max(origin.x + g_ink_x + g_ink_width, y + 1.0f);

		draw::glow_bar(list, min, max, theme::accent(), 1.0f, 5);
		list->AddRectFilled(ImVec2(min.x, y - 2.0f), ImVec2(max.x, y), theme::accent(), 1.0f);
	}

	void draw_status_bar(ImDrawList* list, const ImVec2& origin, const ImVec2& size)
	{
		const float top = origin.y + size.y - k_status_bar;

		list->AddRectFilled(ImVec2(origin.x, top), ImVec2(origin.x + size.x, origin.y + size.y),
			IM_COL32(0, 0, 0, 77), k_rounding, ImDrawFlags_RoundCornersBottom);
		list->AddLine(ImVec2(origin.x, top), ImVec2(origin.x + size.x, top), theme::line(), 1.0f);

		const char* language = services::translation::current_language();
		if (language == nullptr || language[0] == '\0')
		{
			language = "EN";
		}

		char buffer[256];
		snprintf(buffer, sizeof(buffer), "FPS %.0f   |   ANIMALS %zu   |   ITEMS %zu   |   CAM %s   |   %s   |   %s   |   INS TO CLOSE",
			ImGui::GetIO().Framerate,
			tracking::ai_list().size(),
			tracking::gear_list().size(),
			g_camera.valid ? "OK" : "LOST",
			language,
			build_info::sha1);

		fonts::push(fonts::k_heading);
		list->AddText(ImVec2(origin.x + 14.0f, top + (k_status_bar - ImGui::GetFontSize()) * 0.5f),
			theme::dim(), buffer);
		fonts::pop();
	}
}

namespace shell
{
	void draw()
	{
		const ImGuiIO& io = ImGui::GetIO();

		if (!g_placed && io.DisplaySize.x > 0.0f && io.DisplaySize.y > 0.0f)
		{
			g_position = ImVec2((io.DisplaySize.x - k_width) * 0.5f, (io.DisplaySize.y - k_height) * 0.5f);
			g_placed = true;
		}

		// The drag itself is applied before Begin so the window follows the
		// pointer without a one frame lag.
		if (g_dragging && ImGui::IsMouseDown(ImGuiMouseButton_Left))
		{
			g_position.x += io.MouseDelta.x;
			g_position.y += io.MouseDelta.y;
		}
		else
		{
			g_dragging = false;
		}

		g_position.x = std::clamp(g_position.x, 0.0f, std::max(0.0f, io.DisplaySize.x - k_width));
		g_position.y = std::clamp(g_position.y, 0.0f, std::max(0.0f, io.DisplaySize.y - k_height));

		ImGui::SetNextWindowPos(g_position, ImGuiCond_Always);
		ImGui::SetNextWindowSize(ImVec2(k_width, k_height), ImGuiCond_Always);
		ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));

		const ImGuiWindowFlags flags = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
			ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoScrollbar |
			ImGuiWindowFlags_NoScrollWithMouse | ImGuiWindowFlags_NoSavedSettings;

		ImGui::Begin("##menu", nullptr, flags);

		const ImVec2 origin = ImGui::GetWindowPos();
		const ImVec2 size = ImGui::GetWindowSize();
		ImDrawList* list = ImGui::GetWindowDrawList();

		draw_panel(list, origin, size);

		float ink_x = 0.0f;
		float ink_width = 0.0f;
		const bool over_item = draw_tab_bar(list, origin, size, ink_x, ink_width);

		draw_ink(list, origin, ink_x, ink_width);

		// Start dragging from the empty part of the tab bar only.
		const ImVec2 mouse = io.MousePos;
		const bool inside = mouse.x >= origin.x && mouse.x < origin.x + size.x &&
			mouse.y >= origin.y && mouse.y < origin.y + k_tab_bar;

		if (inside && !over_item && ImGui::IsMouseClicked(ImGuiMouseButton_Left))
		{
			g_dragging = true;
		}

		const float content_height = size.y - k_tab_bar - k_status_bar;

		ImGui::SetCursorPos(ImVec2(0.0f, k_tab_bar));
		ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(k_padding, 14.0f));
		ImGui::BeginChild("##content", ImVec2(size.x, content_height), ImGuiChildFlags_AlwaysUseWindowPadding);

		switch (g_page)
		{
		case page_features:
			views::features::draw();
			break;
		case page_overlays:
			views::overlays::draw_page();
			break;
		default:
			views::settings::draw();
			break;
		}

		ImGui::EndChild();
		ImGui::PopStyleVar();

		draw_status_bar(list, origin, size);

		ImGui::End();
		ImGui::PopStyleVar();
	}
}
