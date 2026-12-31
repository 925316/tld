#include "stdafx.hpp"
#include "gui/shell.hpp"

#include "backend/command.hpp"
#include "game/camera.hpp"
#include "game/tracking.hpp"
#include "gui/anim.hpp"
#include "gui/draw.hpp"
#include "gui/fonts.hpp"
#include "gui/theme.hpp"
#include "services/hotkeys.hpp"
#include "services/translation.hpp"
#include "version.hpp"
#include "views/features.hpp"
#include "views/overlays.hpp"
#include "views/sections.hpp"
#include "views/settings.hpp"

#include <vector>

namespace
{
	constexpr float k_tab_bar = 56.0f;
	constexpr float k_sub_tab_bar = 44.0f;
	constexpr float k_status_bar = 34.0f;
	constexpr float k_rounding = 10.0f;
	constexpr float k_padding = 28.0f;
	constexpr float k_page_title_size = 21.0f;
	constexpr float k_search_width = 244.0f;
	constexpr float k_search_height = 32.0f;
	constexpr float k_hotkey_button_height = 32.0f;
	constexpr float k_hotkey_button_min = 72.0f;
	constexpr float k_hotkey_chip_width = 58.0f;
	constexpr float k_hotkey_chip_height = 26.0f;
	constexpr float k_hotkey_row_height = 32.0f;
	constexpr float k_hotkey_panel_width = 380.0f;
	constexpr float k_hotkey_panel_max_height = 430.0f;
	constexpr float k_hotkey_panel_pad_x = 16.0f;
	constexpr float k_hotkey_panel_pad_y = 14.0f;
	constexpr float k_hotkey_panel_title_gap = 8.0f;
	constexpr float k_hotkey_row_gap = 4.0f;
	constexpr float k_hotkey_gap = 8.0f;
	constexpr float k_sub_pill_height = 32.0f;
	constexpr float k_tick_width = 18.0f;
	constexpr float k_tick_height = 2.0f;
	constexpr float k_screen_margin = 16.0f;
	constexpr float k_scrollbar_width = 4.0f;
	constexpr float k_scrollbar_x_offset = 16.0f;
	constexpr float k_scrollbar_min_thumb = 28.0f;

	ImVec2 g_position;
	ImVec2 g_last_display;
	float g_pending_scroll = -1.0f;
	bool g_scroll_dragging = false;
	float g_width = 920.0f;
	float g_height = 656.0f;
	bool g_placed = false;
	bool g_dragging = false;
	bool g_group_ready = false;
	float g_group_x = 0.0f;
	int g_group = 0;
	int g_tab = 0;
	char g_search[128] = "";
	bool g_hotkeys_open = false;
	bool g_hotkey_button_hovered = false;
	ImVec2 g_hotkey_anchor;

	ImVec2 panel_size(const ImGuiIO& io)
	{
		const float width = std::min(std::clamp(io.DisplaySize.x * 0.72f, 880.0f, 1120.0f),
			std::max(1.0f, io.DisplaySize.x - 2.0f * k_screen_margin));
		const float height = std::min(std::clamp(io.DisplaySize.y * 0.82f, 640.0f, 820.0f),
			std::max(1.0f, io.DisplaySize.y - 2.0f * k_screen_margin));
		return ImVec2(width, height);
	}

	void draw_panel(ImDrawList* list, const ImVec2& origin, const ImVec2& size)
	{
		const ImVec2 max(origin.x + size.x, origin.y + size.y);

		draw::gradient_panel(list, origin, max, theme::bg_top(), theme::bg_bottom(), k_rounding);
		list->AddLine(ImVec2(origin.x + k_rounding, origin.y + 0.5f),
			ImVec2(max.x - k_rounding, origin.y + 0.5f), IM_COL32(255, 255, 255, 16), 1.0f);
	}

	struct tab_entry
	{
		const char* label;
		ImVec2 text;
		float x;
		float width;
	};

	bool draw_group_bar(ImDrawList* list, const ImVec2& origin, const ImVec2& size)
	{
		bool over_item = false;

		int count = 0;
		const views::sections::group* groups = views::sections::list(count);
		if (count <= 0) return false;
		if (g_group >= count)
		{
			g_group = 0;
			g_group_ready = false;
		}

		std::vector<tab_entry> tabs(count);
		float text_sum = 0.0f;
		fonts::push(fonts::k_tab);
		for (int i = 0; i < count; ++i)
		{
			tabs[i].label = services::translation::tr(groups[i].m_label);
			tabs[i].text = ImGui::CalcTextSize(tabs[i].label);
			text_sum += tabs[i].text.x;
		}
		fonts::pop();

		const float tabs_start = k_padding;
		float tab_gap = 8.0f;
		const float available = size.x - 2.0f * tabs_start;
		float side = 12.0f;
		if (count > 0)
		{
			float room = available - text_sum - static_cast<float>(count - 1) * tab_gap;
			if (room < static_cast<float>(count) * 12.0f)
			{
				tab_gap = 2.0f;
				room = available - text_sum - static_cast<float>(count - 1) * tab_gap;
			}
			side = std::clamp(room / (2.0f * static_cast<float>(count)), 0.0f, 12.0f);
		}

		float x = tabs_start;
		for (int i = 0; i < count; ++i)
		{
			tabs[i].width = tabs[i].text.x + side * 2.0f;
			tabs[i].x = x;
			x += tabs[i].width + tab_gap;
		}

		const float target_x = tabs[g_group].x + tabs[g_group].width * 0.5f - k_tick_width * 0.5f;
		if (!g_group_ready)
		{
			g_group_x = target_x;
			g_group_ready = true;
		}
		else
		{
			g_group_x = anim::approach(g_group_x, target_x, 18.0f);
		}
		const float tick_y = origin.y + k_tab_bar - 13.0f;
		list->AddRectFilled(ImVec2(origin.x + g_group_x, tick_y),
			ImVec2(origin.x + g_group_x + k_tick_width, tick_y + k_tick_height),
			theme::accent(), k_tick_height * 0.5f);

		const float hit_y = 8.0f;
		const float hit_height = k_tab_bar - 12.0f;
		for (int i = 0; i < count; ++i)
		{
			ImGui::SetCursorPos(ImVec2(tabs[i].x, hit_y));
			ImGui::PushID(200 + i);
			ImGui::InvisibleButton("##group", ImVec2(tabs[i].width, hit_height));
			const bool hovered = ImGui::IsItemHovered();
			const bool active = (g_group == i);
			if (ImGui::IsItemClicked())
			{
				g_group = i;
				g_tab = 0;
				g_search[0] = '\0';
			}
			ImGui::PopID();

			if (hovered) over_item = true;

			if (hovered && !active)
			{
				list->AddRectFilled(ImVec2(origin.x + tabs[i].x, origin.y + hit_y),
					ImVec2(origin.x + tabs[i].x + tabs[i].width, origin.y + k_tab_bar - 8.0f),
					IM_COL32(255, 255, 255, 8), 6.0f);
			}

			const ImU32 color = active ? theme::text() : (hovered ? theme::text() : theme::dim());
			fonts::push(fonts::k_tab);
			list->AddText(ImVec2(origin.x + tabs[i].x + (tabs[i].width - tabs[i].text.x) * 0.5f,
					origin.y + (k_tab_bar - 8.0f - tabs[i].text.y) * 0.5f + 1.0f),
				color, tabs[i].label);
			fonts::pop();
		}

		return over_item;
	}

	void draw_hotkey_chip(command* target, float x, float y)
	{
		const bool binding = services::hotkeys::is_binding(target);
		const int key = target->toggle_key();
		const bool bound = key != 0 || binding;
		const char* text = binding ? "..." : (key != 0 ? services::hotkeys::key_name(key)
			: services::translation::tr("Bind"));

		ImGui::SetCursorScreenPos(ImVec2(x, y));
		ImGui::PushID("hotkey_chip");
		fonts::push(fonts::k_small);
		const ImVec2 text_size = ImGui::CalcTextSize(text);
		fonts::pop();

		const ImVec2 origin = ImGui::GetCursorScreenPos();
		ImGui::InvisibleButton("##chip", ImVec2(k_hotkey_chip_width, k_hotkey_chip_height));
		const bool hovered = ImGui::IsItemHovered();
		const ImVec2 max(origin.x + k_hotkey_chip_width, origin.y + k_hotkey_chip_height);
		ImDrawList* list = ImGui::GetWindowDrawList();
		ImU32 fill = bound ? (hovered ? theme::accent(0.28f) : theme::accent(0.16f))
			: (hovered ? theme::raised() : theme::surface());
		list->AddRectFilled(origin, max, fill, 6.0f);

		fonts::push(fonts::k_small);
		list->AddText(ImVec2(origin.x + (k_hotkey_chip_width - text_size.x) * 0.5f,
				origin.y + (k_hotkey_chip_height - text_size.y) * 0.5f),
			bound || hovered ? theme::text() : theme::dim(), text);
		fonts::pop();

		if (ImGui::IsItemClicked(ImGuiMouseButton_Left))
		{
			services::hotkeys::begin_bind(target);
		}
		else if (ImGui::IsItemClicked(ImGuiMouseButton_Right))
		{
			target->set_toggle_key(0);
		}
		ImGui::PopID();
	}

	void draw_hotkeys_panel()
	{
		std::vector<command*> bound;
		for (command* target : registry::commands())
		{
			if (target == nullptr || target->is_action()) continue;
			if (target->toggle_key() == 0 && !services::hotkeys::is_binding(target)) continue;
			bound.push_back(target);
		}

		const ImVec2 display = ImGui::GetIO().DisplaySize;
		fonts::push(fonts::k_label);
		const float title_height = ImGui::GetTextLineHeight();
		fonts::pop();
		fonts::push(fonts::k_small);
		const float small_line_height = ImGui::GetTextLineHeight();
		fonts::pop();

		const int count = static_cast<int>(bound.size());
		const float rows_height = count == 0 ? small_line_height
			: static_cast<float>(count) * k_hotkey_row_height +
			static_cast<float>(count - 1) * k_hotkey_row_gap;
		const float width = std::min(k_hotkey_panel_width, std::max(240.0f, display.x - 48.0f));
		const float max_height = std::min(k_hotkey_panel_max_height,
			std::max(120.0f, display.y - 48.0f));
		const float height = std::min(2.0f * k_hotkey_panel_pad_y + title_height +
			k_hotkey_panel_title_gap + rows_height, max_height);

		const float panel_x = std::clamp(g_hotkey_anchor.x - width, 8.0f,
			std::max(8.0f, display.x - width - 8.0f));
		const float panel_y = std::clamp(g_hotkey_anchor.y, 8.0f,
			std::max(8.0f, display.y - height - 8.0f));

		ImGui::SetNextWindowPos(ImVec2(panel_x, panel_y), ImGuiCond_Always);
		ImGui::SetNextWindowSize(ImVec2(width, height), ImGuiCond_Always);
		ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding,
			ImVec2(k_hotkey_panel_pad_x, k_hotkey_panel_pad_y));
		ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0.0f, 0.0f));
		ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 10.0f);
		ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
		ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.055f, 0.078f, 0.098f, 1.0f));
		ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.0f, 0.0f, 0.0f, 0.0f));

		const ImGuiWindowFlags panel_flags = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
			ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoScrollbar |
			ImGuiWindowFlags_NoScrollWithMouse | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoNav;
		if (!ImGui::Begin("##hotkeys_panel", nullptr, panel_flags))
		{
			ImGui::End();
			ImGui::PopStyleColor(2);
			ImGui::PopStyleVar(4);
			return;
		}

		const bool panel_hovered = ImGui::IsWindowHovered(ImGuiHoveredFlags_ChildWindows);
		const ImVec2 window_pos = ImGui::GetWindowPos();
		const ImVec2 window_size = ImGui::GetWindowSize();
		ImGui::GetWindowDrawList()->AddLine(ImVec2(window_pos.x + 12.0f, window_pos.y + 0.5f),
			ImVec2(window_pos.x + window_size.x - 12.0f, window_pos.y + 0.5f),
			IM_COL32(255, 255, 255, 20), 1.0f);

		fonts::push(fonts::k_label);
		ImGui::PushStyleColor(ImGuiCol_Text, theme::vec4(theme::text()));
		ImGui::TextUnformatted(services::translation::tr("Hotkeys"));
		ImGui::PopStyleColor();
		fonts::pop();
		ImGui::Dummy(ImVec2(0.0f, k_hotkey_panel_title_gap));

		if (count == 0)
		{
			fonts::push(fonts::k_small);
			ImGui::PushStyleColor(ImGuiCol_Text, theme::vec4(theme::muted()));
			ImGui::TextUnformatted(services::translation::tr("No bound hotkeys."));
			ImGui::PopStyleColor();
			fonts::pop();
		}
		else
		{
			const float list_height = height - 2.0f * k_hotkey_panel_pad_y - title_height -
				k_hotkey_panel_title_gap;
			ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
			if (ImGui::BeginChild("##hotkey_list", ImVec2(0.0f, list_height), ImGuiChildFlags_None,
				ImGuiWindowFlags_NoSavedSettings))
			{
				ImDrawList* list = ImGui::GetWindowDrawList();
				for (int i = 0; i < count; ++i)
				{
					command* target = bound[static_cast<size_t>(i)];
					const char* name = services::translation::tr(target->name());
					const float row_width = ImGui::GetContentRegionAvail().x;
					const ImVec2 row_min = ImGui::GetCursorScreenPos();
					const ImVec2 row_max(row_min.x + row_width, row_min.y + k_hotkey_row_height);
					const bool row_hovered = ImGui::IsWindowHovered(ImGuiHoveredFlags_ChildWindows) &&
						ImGui::IsMouseHoveringRect(row_min, row_max, true);

					ImGui::PushID(target);
					ImGui::SetCursorScreenPos(row_min);
					ImGui::Dummy(ImVec2(std::max(1.0f, row_width), k_hotkey_row_height));
					if (row_hovered)
						list->AddRectFilled(row_min, row_max, theme::raised(), 6.0f);

					const float chip_x = row_max.x - k_hotkey_chip_width;
					fonts::push(fonts::k_small);
					const float text_y = row_min.y +
						(k_hotkey_row_height - ImGui::GetTextLineHeight()) * 0.5f;
					list->PushClipRect(ImVec2(row_min.x + 8.0f, row_min.y),
						ImVec2(std::max(row_min.x + 8.0f, chip_x - 8.0f), row_max.y), true);
					list->AddText(ImVec2(row_min.x + 8.0f, text_y),
						row_hovered ? theme::text() : theme::dim(), name);
					list->PopClipRect();
					fonts::pop();

					draw_hotkey_chip(target, chip_x,
						row_min.y + (k_hotkey_row_height - k_hotkey_chip_height) * 0.5f);

					const float next_y = row_min.y + k_hotkey_row_height +
						(i + 1 < count ? k_hotkey_row_gap : 0.0f);
					ImGui::SetCursorScreenPos(ImVec2(row_min.x, next_y));
					ImGui::Dummy(ImVec2(0.0f, 0.0f));
					ImGui::PopID();
				}
			}
			ImGui::EndChild();
			ImGui::PopStyleVar();
		}

		ImGui::End();
		ImGui::PopStyleColor(2);
		ImGui::PopStyleVar(4);
		if (!panel_hovered && !g_hotkey_button_hovered) g_hotkeys_open = false;
	}

	bool draw_sub_bar(ImDrawList* list, const ImVec2& origin, const ImVec2& size,
		const views::sections::group& group)
	{
		bool over_item = false;

		const float top = origin.y + k_tab_bar;
		const int count = group.m_settings ? views::settings::count() : group.m_count;
		if (count <= 0) return false;
		if (g_tab >= count)
		{
			g_tab = 0;
		}

		const bool has_search = !group.m_settings;
		const bool single_page = (count == 1);
		const float search_width = has_search ? std::clamp(size.x * 0.22f, 150.0f, k_search_width) : 0.0f;
		const char* hotkey_label = services::translation::tr("Hotkeys");
		fonts::push(fonts::k_small);
		const float hotkey_text_width = ImGui::CalcTextSize(hotkey_label).x;
		fonts::pop();
		const float hotkey_width = std::max(k_hotkey_button_min, hotkey_text_width + 28.0f);
		const float right_reserve = hotkey_width + (has_search ? search_width + k_hotkey_gap : 0.0f);

		if (single_page)
		{
			const char* title = group.m_settings ? views::settings::label(0)
				: services::translation::tr(group.m_categories[0]);
			fonts::push(k_page_title_size);
			const float title_height = ImGui::GetTextLineHeight();
			list->AddText(ImVec2(origin.x + k_padding,
					top + (k_sub_tab_bar - title_height) * 0.5f - 1.0f), theme::text(), title);
			fonts::pop();
		}
		else
		{
			const float limit = size.x - k_padding - right_reserve - 12.0f;
			const float start_x = k_padding;
			constexpr int max_tabs = 16;
			const int wanted = std::min(count, max_tabs);

			std::vector<const char*> labels(wanted);
			std::vector<ImVec2> sizes(wanted);
			float text_sum = 0.0f;
			fonts::push(fonts::k_tab);
			for (int i = 0; i < wanted; ++i)
			{
				labels[i] = group.m_settings ? views::settings::label(i)
					: services::translation::tr(group.m_categories[i]);
				sizes[i] = ImGui::CalcTextSize(labels[i]);
				text_sum += sizes[i].x;
			}
			fonts::pop();

			constexpr float subtab_gap = 6.0f;
			float padding = 14.0f;
			const float room = limit - start_x - static_cast<float>(wanted - 1) * subtab_gap;
			if (wanted > 0 && text_sum + wanted * 2.0f * padding > room)
			{
				padding = std::max(6.0f, (room - text_sum) / (2.0f * static_cast<float>(wanted)));
			}

			tab_entry tabs[max_tabs];
			int shown = 0;
			float x = start_x;
			for (int i = 0; i < wanted; ++i)
			{
				const float width = sizes[i].x + 2.0f * padding;
				if (x + width > limit + 0.5f) break;
				tabs[shown].label = labels[i];
				tabs[shown].text = sizes[i];
				tabs[shown].x = x;
				tabs[shown].width = width;
				++shown;
				x += width + subtab_gap;
			}
			if (shown > 0)
			{
				if (g_tab >= shown) g_tab = 0;
				const float pill_y = top + (k_sub_tab_bar - k_sub_pill_height) * 0.5f;
				for (int i = 0; i < shown; ++i)
				{
					ImGui::SetCursorPos(ImVec2(tabs[i].x, pill_y - origin.y));
					ImGui::PushID(300 + i);
					ImGui::InvisibleButton("##subtab", ImVec2(tabs[i].width, k_sub_pill_height));
					const bool hovered = ImGui::IsItemHovered();
					if (ImGui::IsItemClicked())
					{
						g_tab = i;
						g_search[0] = '\0';
					}
					ImGui::PopID();

					if (hovered) over_item = true;

					const bool active = (g_tab == i);
					const ImVec2 rect_min(origin.x + tabs[i].x, pill_y);
					const ImVec2 rect_max(rect_min.x + tabs[i].width, pill_y + k_sub_pill_height);
					if (active)
					{
						list->AddRectFilled(rect_min, rect_max, theme::raised(), 6.0f);
					}
					else if (hovered)
					{
						list->AddRectFilled(rect_min, rect_max, IM_COL32(255, 255, 255, 8), 6.0f);
					}

					const ImU32 color = active ? theme::text() : (hovered ? theme::text() : theme::dim());
					fonts::push(fonts::k_tab);
					list->AddText(ImVec2(rect_min.x + (tabs[i].width - tabs[i].text.x) * 0.5f,
							pill_y + (k_sub_pill_height - tabs[i].text.y) * 0.5f),
						color, tabs[i].label);
					fonts::pop();
				}
			}
		}

		const float hotkey_x = has_search
			? size.x - k_padding - search_width - k_hotkey_gap - hotkey_width
			: size.x - k_padding - hotkey_width;
		const float hotkey_y = top - origin.y + (k_sub_tab_bar - k_hotkey_button_height) * 0.5f;
		ImGui::SetCursorPos(ImVec2(hotkey_x, hotkey_y));
		ImGui::PushID("hotkey_manager");
		ImGui::InvisibleButton("##hotkeys", ImVec2(hotkey_width, k_hotkey_button_height));
		const bool hotkey_hovered = ImGui::IsItemHovered();
		const bool hotkey_held = ImGui::IsItemActive();
		ImGui::PopID();
		fonts::push(fonts::k_small);
		if (hotkey_hovered || hotkey_held)
		{
			list->AddRectFilled(ImVec2(origin.x + hotkey_x, origin.y + hotkey_y),
				ImVec2(origin.x + hotkey_x + hotkey_width, origin.y + hotkey_y + k_hotkey_button_height),
				hotkey_held ? theme::pressed() : theme::surface(), 6.0f);
		}
		const ImVec2 hotkey_size = ImGui::CalcTextSize(hotkey_label);
		list->AddText(ImVec2(origin.x + hotkey_x + (hotkey_width - hotkey_size.x) * 0.5f,
				origin.y + hotkey_y + (k_hotkey_button_height - hotkey_size.y) * 0.5f),
			(hotkey_hovered || hotkey_held) ? theme::text() : theme::dim(), hotkey_label);
		fonts::pop();

		if (hotkey_hovered)
		{
			over_item = true;
			ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
		}
		g_hotkey_button_hovered = hotkey_hovered;
		g_hotkey_anchor = ImVec2(origin.x + hotkey_x + hotkey_width,
			origin.y + hotkey_y + k_hotkey_button_height);

		if (has_search)
		{
			const float search_x = size.x - k_padding - search_width;
			const float search_y = top - origin.y + (k_sub_tab_bar - k_search_height) * 0.5f;
			const ImVec2 trough_min(origin.x + search_x, origin.y + search_y);
			const ImVec2 trough_max(trough_min.x + search_width, trough_min.y + k_search_height);
			list->AddRectFilled(trough_min, trough_max, theme::trough(), 6.0f);

			ImGui::SetCursorPos(ImVec2(search_x, search_y));
			fonts::push(fonts::k_small);
			ImGui::SetNextItemWidth(search_width);
			ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(10.0f, 8.0f));
			ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 6.0f);
			ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 0.0f);
			ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(0.0f, 0.0f, 0.0f, 0.0f));
			ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, ImVec4(1.0f, 1.0f, 1.0f, 0.035f));
			ImGui::PushStyleColor(ImGuiCol_FrameBgActive, ImVec4(0.0f, 0.0f, 0.0f, 0.0f));
			ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.0f, 0.0f, 0.0f, 0.0f));
			ImGui::PushStyleColor(ImGuiCol_TextDisabled, theme::vec4(theme::muted()));
			ImGui::InputTextWithHint("##search", services::translation::tr("Search features..."),
				g_search, sizeof(g_search));
			const bool search_active = ImGui::IsItemActive();
			const bool search_hovered = ImGui::IsItemHovered();
			ImGui::PopStyleColor(5);
			ImGui::PopStyleVar(3);
			fonts::pop();
			if (search_active)
			{
				list->AddRect(ImVec2(trough_min.x - 1.0f, trough_min.y - 1.0f),
					ImVec2(trough_max.x + 1.0f, trough_max.y + 1.0f), theme::ice(0.85f), 7.0f, 0, 2.0f);
			}
			if (search_hovered || search_active) over_item = true;
		}

		return over_item;
	}

	void draw_status_bar(ImDrawList* list, const ImVec2& origin, const ImVec2& size)
	{
		const float top = origin.y + size.y - k_status_bar;
		const std::string language = services::translation::current_language();

		char fps[48];
		char animals[96];
		char items[96];
		char camera[96];
		snprintf(fps, sizeof(fps), "FPS %.0f", ImGui::GetIO().Framerate);
		snprintf(animals, sizeof(animals), "%s %zu", services::translation::tr("ANIMALS"), tracking::ai_list().size());
		snprintf(items, sizeof(items), "%s %zu", services::translation::tr("ITEMS"), tracking::gear_list().size());
		snprintf(camera, sizeof(camera), "%s %s", services::translation::tr("CAM"),
			g_camera.valid ? services::translation::tr("OK") : services::translation::tr("LOST"));

		fonts::push(fonts::k_small);

		const float y = top + (k_status_bar - ImGui::GetFontSize()) * 0.5f - 1.0f;
		const ImU32 color = theme::muted();
		float x = origin.x + k_padding;

		const char* left[] = { fps, animals, items, camera };
		for (const char* text : left)
		{
			list->AddText(ImVec2(x, y), color, text);
			x += ImGui::CalcTextSize(text).x + 28.0f;
		}
		if (!language.empty())
		{
			list->AddText(ImVec2(x, y), color, language.c_str());
		}

		const char* hint_text = services::translation::tr("INS TO CLOSE");
		const ImVec2 hint_size = ImGui::CalcTextSize(hint_text);
		const ImVec2 sha_size = ImGui::CalcTextSize(build_info::sha1);
		const float right = origin.x + size.x - k_padding;
		list->AddText(ImVec2(right - hint_size.x, y), color, hint_text);
		list->AddText(ImVec2(right - hint_size.x - 20.0f - sha_size.x, y), color, build_info::sha1);

		fonts::pop();
	}
}

namespace shell
{
	void reset()
	{
		g_position = ImVec2();
		g_last_display = ImVec2();
		g_pending_scroll = -1.0f;
		g_scroll_dragging = false;
		g_width = 920.0f;
		g_height = 656.0f;
		g_placed = false;
		g_dragging = false;
		g_group_ready = false;
		g_group_x = 0.0f;
		g_group = 0;
		g_tab = 0;
		g_search[0] = '\0';
		g_hotkeys_open = false;
		g_hotkey_button_hovered = false;
		g_hotkey_anchor = ImVec2();
	}

	void draw()
	{
		const ImGuiIO& io = ImGui::GetIO();
		g_hotkey_button_hovered = false;

		const ImVec2 wanted = panel_size(io);
		g_width = wanted.x;
		g_height = wanted.y;

		if (io.DisplaySize.x > 0.0f && io.DisplaySize.y > 0.0f &&
			(!g_placed || io.DisplaySize.x != g_last_display.x || io.DisplaySize.y != g_last_display.y))
		{
			g_position = ImVec2((io.DisplaySize.x - g_width) * 0.5f, (io.DisplaySize.y - g_height) * 0.5f);
			g_last_display = io.DisplaySize;
			g_placed = true;
			g_dragging = false;
		}

		if (g_dragging && ImGui::IsMouseDown(ImGuiMouseButton_Left))
		{
			g_position.x += io.MouseDelta.x;
			g_position.y += io.MouseDelta.y;
		}
		else
		{
			g_dragging = false;
		}

		const float edge_x = std::min(8.0f, std::max(0.0f, (io.DisplaySize.x - g_width) * 0.5f));
		const float edge_y = std::min(8.0f, std::max(0.0f, (io.DisplaySize.y - g_height) * 0.5f));
		g_position.x = std::clamp(g_position.x, edge_x, std::max(edge_x, io.DisplaySize.x - g_width - edge_x));
		g_position.y = std::clamp(g_position.y, edge_y, std::max(edge_y, io.DisplaySize.y - g_height - edge_y));

		ImGui::SetNextWindowPos(g_position, ImGuiCond_Always);
		ImGui::SetNextWindowSize(ImVec2(g_width, g_height), ImGuiCond_Always);
		ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));

		const ImGuiWindowFlags flags = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
			ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoScrollbar |
			ImGuiWindowFlags_NoScrollWithMouse | ImGuiWindowFlags_NoSavedSettings;

		ImGui::Begin("##menu", nullptr, flags);

		const ImVec2 origin = ImGui::GetWindowPos();
		const ImVec2 size = ImGui::GetWindowSize();
		ImDrawList* list = ImGui::GetWindowDrawList();

		draw_panel(list, origin, size);

		int group_count = 0;
		const views::sections::group* groups = views::sections::list(group_count);
		if (g_group >= group_count)
		{
			g_group = 0;
		}

		const views::sections::group& group = groups[g_group];

		const bool over_tabs = draw_group_bar(list, origin, size);
		const bool over_sub_tabs = draw_sub_bar(list, origin, size, group);

		const ImVec2 mouse = io.MousePos;
		const bool inside = mouse.x >= origin.x && mouse.x < origin.x + size.x &&
			mouse.y >= origin.y && mouse.y < origin.y + k_tab_bar + k_sub_tab_bar;
		const bool popup_open = ImGui::IsPopupOpen("",
			ImGuiPopupFlags_AnyPopupId | ImGuiPopupFlags_AnyPopupLevel);

		if (inside && !over_tabs && !over_sub_tabs && !popup_open &&
			ImGui::IsMouseClicked(ImGuiMouseButton_Left))
		{
			g_dragging = true;
		}

		const float content_y = k_tab_bar + k_sub_tab_bar;
		const float content_height = size.y - content_y - k_status_bar;

		ImGui::SetCursorPos(ImVec2(0.0f, content_y));
		ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(k_padding, 20.0f));
		ImGui::PushStyleVar(ImGuiStyleVar_ScrollbarSize, 0.0f);
		ImGui::BeginChild("##content", ImVec2(size.x, content_height), ImGuiChildFlags_AlwaysUseWindowPadding,
			ImGuiWindowFlags_None);

		if (g_pending_scroll >= 0.0f)
		{
			ImGui::SetScrollY(g_pending_scroll);
			g_pending_scroll = -1.0f;
		}

		if (group.m_settings)
		{
			views::settings::draw(g_tab);
		}
		else if (g_search[0] != '\0')
		{
			views::features::draw_search(g_search);
		}
		else if (group.m_count > 0 && group.m_categories != nullptr)
		{
			views::features::draw_page(group.m_categories[g_tab]);
		}

		ImGui::Dummy(ImVec2(0.0f, 12.0f));
		const float scroll_y = ImGui::GetScrollY();
		const float scroll_max = ImGui::GetScrollMaxY();
		const float scroll_window_height = ImGui::GetWindowHeight();
		ImGui::EndChild();
		ImGui::PopStyleVar(2);

		draw_status_bar(list, origin, size);

		const float track_top = origin.y + content_y + 6.0f;
		const float track_height = std::max(1.0f, content_height - 12.0f);
		const float bar_x = origin.x + size.x - k_scrollbar_x_offset;
		if (scroll_max > 0.0f && scroll_window_height > 0.0f)
		{
			const float visible_fraction = std::clamp(
				scroll_window_height / (scroll_window_height + scroll_max), 0.0f, 1.0f);
			const float thumb_height = std::min(track_height,
				std::max(k_scrollbar_min_thumb, track_height * visible_fraction));
			const float thumb_range = std::max(1.0f, track_height - thumb_height);
			const float thumb_y = track_top + (scroll_y / scroll_max) * thumb_range;
			const ImVec2 hit_min(bar_x - 8.0f, track_top - 4.0f);
			const ImVec2 hit_max(bar_x + k_scrollbar_width + 8.0f, track_top + track_height + 4.0f);
			const bool bar_hovered = !popup_open &&
				ImGui::IsWindowHovered(ImGuiHoveredFlags_ChildWindows) &&
				ImGui::IsMouseHoveringRect(hit_min, hit_max, false);
			if (bar_hovered && ImGui::IsMouseClicked(ImGuiMouseButton_Left)) g_scroll_dragging = true;
			if (g_scroll_dragging)
			{
				if (!ImGui::IsMouseDown(ImGuiMouseButton_Left))
				{
					g_scroll_dragging = false;
				}
				else
				{
					const float grab_top = std::clamp(io.MousePos.y - thumb_height * 0.5f,
						track_top, track_top + thumb_range);
					g_pending_scroll = std::clamp(
						((grab_top - track_top) / thumb_range) * scroll_max, 0.0f, scroll_max);
				}
			}
			if (bar_hovered) ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
			const ImU32 thumb_color = g_scroll_dragging ? theme::ice(0.55f)
				: (bar_hovered ? IM_COL32(255, 255, 255, 60) : IM_COL32(255, 255, 255, 34));
			list->AddRectFilled(ImVec2(bar_x, thumb_y), ImVec2(bar_x + k_scrollbar_width, thumb_y + thumb_height),
				thumb_color, k_scrollbar_width * 0.5f);
		}
		else
		{
			g_scroll_dragging = false;
		}

		ImGui::End();
		ImGui::PopStyleVar();

		if (g_hotkey_button_hovered) g_hotkeys_open = true;
		if (g_hotkeys_open) draw_hotkeys_panel();
	}
}
