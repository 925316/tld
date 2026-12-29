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
#include "views/sections.hpp"
#include "views/settings.hpp"

#include <vector>

namespace
{
	constexpr float k_tab_bar = 58.0f;
	constexpr float k_sub_tab_bar = 50.0f;
	constexpr float k_status_bar = 36.0f;
	constexpr float k_rounding = 14.0f;
	constexpr float k_padding = 28.0f;
	constexpr float k_search_width = 244.0f;
	constexpr float k_pill_rounding = 9.0f;
	constexpr float k_group_pill = 38.0f;
	constexpr float k_sub_pill = 34.0f;

	ImVec2 g_position;
	float g_width = 1024.0f;
	float g_height = 656.0f;
	bool g_placed = false;
	bool g_dragging = false;
	bool g_group_ready = false;
	float g_group_x = 0.0f;
	float g_group_width = 0.0f;
	bool g_sub_ready = false;
	float g_sub_x = 0.0f;
	float g_sub_width = 0.0f;
	int g_group = 0;
	int g_tab = 0;
	char g_search[128] = "";

	ImVec2 panel_size(const ImGuiIO& io)
	{
		const float width = std::min(std::clamp(io.DisplaySize.x * 0.80f, 980.0f, 1280.0f),
			std::max(640.0f, io.DisplaySize.x - 48.0f));
		const float height = std::min(std::clamp(io.DisplaySize.y * 0.82f, 640.0f, 820.0f),
			std::max(480.0f, io.DisplaySize.y - 48.0f));
		return ImVec2(width, height);
	}

	void draw_pill(ImDrawList* list, const ImVec2& min, const ImVec2& max, float rounding, float strength)
	{
		draw::glow_rect(list, min, max, theme::accent(), rounding, strength, 3);
		list->AddRectFilled(min, max, theme::accent(0.14f), rounding);
		list->AddRect(min, max, theme::accent(0.44f), rounding, 0, 1.2f);
	}

	void draw_panel(ImDrawList* list, const ImVec2& origin, const ImVec2& size)
	{
		const ImVec2 max(origin.x + size.x, origin.y + size.y);

		draw::gradient_panel(list, origin, max, theme::bg_top(), theme::bg_bottom(), k_rounding);
		list->AddRect(origin, max, IM_COL32(255, 255, 255, 22), k_rounding);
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

		const ImVec2 bar_min(origin.x, origin.y);
		const ImVec2 bar_max(origin.x + size.x, origin.y + k_tab_bar);
		list->AddRectFilled(bar_min, bar_max, IM_COL32(0, 0, 0, 54), k_rounding, ImDrawFlags_RoundCornersTop);
		list->AddLine(ImVec2(origin.x, origin.y + k_tab_bar), ImVec2(origin.x + size.x, origin.y + k_tab_bar),
			theme::line(), 1.0f);

		int swatch_count = 0;
		const theme::swatch* swatches = theme::swatches(swatch_count);
		constexpr float dot = 12.0f;
		constexpr float step = 25.0f;
		const float swatch_reserve = swatch_count > 0
			? 26.0f + static_cast<float>(swatch_count - 1) * step + 16.0f
			: 0.0f;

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

		const float tabs_start = 18.0f;
		float tab_gap = 4.0f;
		bool show_swatches = swatch_count > 0;
		float tabs_limit = size.x - (show_swatches ? swatch_reserve : 14.0f);
		float side = 18.0f;
		if (count > 0)
		{
			float fixed = tabs_start + static_cast<float>(count - 1) * tab_gap + text_sum;
			float available_side = (tabs_limit - fixed) / (2.0f * static_cast<float>(count));
			if (available_side < 10.0f && show_swatches)
			{
				show_swatches = false;
				tabs_limit = size.x - 14.0f;
				available_side = (tabs_limit - fixed) / (2.0f * static_cast<float>(count));
			}
			if (available_side < 10.0f)
			{
				tab_gap = 2.0f;
				fixed = tabs_start + static_cast<float>(count - 1) * tab_gap + text_sum;
				available_side = (tabs_limit - fixed) / (2.0f * static_cast<float>(count));
			}
			side = std::clamp(available_side, 4.0f, 18.0f);
		}

		float x = tabs_start;
		for (int i = 0; i < count; ++i)
		{
			tabs[i].width = tabs[i].text.x + side * 2.0f;
			tabs[i].x = x;
			x += tabs[i].width + tab_gap;
		}

		const float pill_y = (k_tab_bar - k_group_pill) * 0.5f - 1.0f;
		const float target_x = tabs[g_group].x;
		const float target_width = tabs[g_group].width;
		if (!g_group_ready)
		{
			g_group_x = target_x;
			g_group_width = target_width;
			g_group_ready = true;
		}
		else
		{
			g_group_x = anim::approach(g_group_x, target_x, 18.0f);
			g_group_width = anim::approach(g_group_width, target_width, 18.0f);
		}

		draw_pill(list, ImVec2(origin.x + g_group_x, origin.y + pill_y),
			ImVec2(origin.x + g_group_x + g_group_width, origin.y + pill_y + k_group_pill),
			k_pill_rounding, 0.38f);

		for (int i = 0; i < count; ++i)
		{
			ImGui::SetCursorPos(ImVec2(tabs[i].x, pill_y - 1.0f));
			ImGui::PushID(200 + i);
			ImGui::InvisibleButton("##group", ImVec2(tabs[i].width, k_group_pill + 2.0f));
			const bool hovered = ImGui::IsItemHovered();
			const bool active = (g_group == i);
			if (ImGui::IsItemClicked())
			{
				g_group = i;
				g_tab = 0;
				g_search[0] = '\0';
				g_sub_ready = false;
			}
			ImGui::PopID();

			if (hovered) over_item = true;

			if (hovered && !active)
			{
				list->AddRectFilled(ImVec2(origin.x + tabs[i].x, origin.y + pill_y),
					ImVec2(origin.x + tabs[i].x + tabs[i].width, origin.y + pill_y + k_group_pill),
					IM_COL32(255, 255, 255, 10), k_pill_rounding);
			}

			const ImU32 color = active ? theme::accent() : (hovered ? theme::text() : theme::dim());
			fonts::push(fonts::k_tab);
			list->AddText(ImVec2(origin.x + tabs[i].x + (tabs[i].width - tabs[i].text.x) * 0.5f,
					origin.y + pill_y + (k_group_pill - tabs[i].text.y) * 0.5f),
				color, tabs[i].label);
			fonts::pop();
		}

		if (show_swatches)
		{
			const float center_y = origin.y + (k_tab_bar - 2.0f) * 0.5f;
			float dot_x = size.x - 26.0f;

			for (int i = swatch_count - 1; i >= 0; --i)
			{
				ImGui::SetCursorPos(ImVec2(dot_x - 6.0f, center_y - origin.y - 14.0f));
				ImGui::PushID(100 + i);
				ImGui::InvisibleButton("##theme", ImVec2(24.0f, 26.0f));
				const bool hovered = ImGui::IsItemHovered();
				if (ImGui::IsItemClicked())
				{
					theme::set_active(i);
				}
				ImGui::PopID();

				if (hovered)
				{
					over_item = true;
					ImGui::SetTooltip("%s", services::translation::tr(swatches[i].m_name));
				}

				const ImU32 color = IM_COL32(swatches[i].m_red, swatches[i].m_green, swatches[i].m_blue, 255);
				const ImVec2 center(origin.x + dot_x, center_y);
				const bool selected = (theme::active() == i);

				if (selected)
				{
					list->AddCircleFilled(center, dot * 0.5f + 4.0f, draw::with_alpha(color, 0.16f), 20);
					list->AddCircle(center, dot * 0.5f + 3.0f, color, 20, 1.4f);
				}

				list->AddCircleFilled(center, dot * 0.5f + (hovered ? 0.8f : 0.0f),
					draw::with_alpha(color, selected ? 1.0f : (hovered ? 0.9f : 0.38f)), 20);

				dot_x -= step;
			}
		}

		return over_item;
	}

	bool draw_sub_bar(ImDrawList* list, const ImVec2& origin, const ImVec2& size,
		const views::sections::group& group)
	{
		bool over_item = false;

		const float top = origin.y + k_tab_bar;
		list->AddLine(ImVec2(origin.x + k_padding, top + k_sub_tab_bar - 0.5f),
			ImVec2(origin.x + size.x - k_padding, top + k_sub_tab_bar - 0.5f), theme::line(), 1.0f);

		const int count = group.m_settings ? views::settings::count() : group.m_count;
		if (count <= 0) return false;
		if (g_tab >= count)
		{
			g_tab = 0;
			g_sub_ready = false;
		}

		const float search_width = group.m_settings ? 0.0f
			: std::clamp(size.x * 0.22f, 150.0f, k_search_width);
		const float limit = size.x - (group.m_settings ? k_padding : k_padding + search_width + 18.0f);
		const float start_x = k_padding - 2.0f;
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

		constexpr float subtab_gap = 4.0f;
		float padding = 34.0f;
		const float room = limit - start_x - static_cast<float>(wanted - 1) * subtab_gap;
		if (wanted > 0 && text_sum + wanted * padding > room)
		{
			padding = std::max(10.0f, (room - text_sum) / static_cast<float>(wanted));
		}

		tab_entry tabs[max_tabs];
		int shown = 0;
		float x = start_x;
		for (int i = 0; i < wanted; ++i)
		{
			const float width = sizes[i].x + padding;
			if (x + width > limit + 0.5f) break;
			tabs[shown].label = labels[i];
			tabs[shown].text = sizes[i];
			tabs[shown].x = x;
			tabs[shown].width = width;
			++shown;
			x += width + subtab_gap;
		}
		if (shown == 0) return over_item;
		if (g_tab >= shown)
		{
			g_tab = 0;
			g_sub_ready = false;
		}

		const float pill_y = top + (k_sub_tab_bar - k_sub_pill) * 0.5f - 1.0f;
		const float target_x = tabs[g_tab].x;
		const float target_width = tabs[g_tab].width;
		if (!g_sub_ready)
		{
			g_sub_x = target_x;
			g_sub_width = target_width;
			g_sub_ready = true;
		}
		else
		{
			g_sub_x = anim::approach(g_sub_x, target_x, 18.0f);
			g_sub_width = anim::approach(g_sub_width, target_width, 18.0f);
		}

		draw_pill(list, ImVec2(origin.x + g_sub_x, pill_y),
			ImVec2(origin.x + g_sub_x + g_sub_width, pill_y + k_sub_pill), k_pill_rounding, 0.3f);

		for (int i = 0; i < shown; ++i)
		{
			ImGui::SetCursorPos(ImVec2(tabs[i].x, pill_y - origin.y - 1.0f));
			ImGui::PushID(300 + i);
			ImGui::InvisibleButton("##subtab", ImVec2(tabs[i].width, k_sub_pill + 2.0f));
			const bool hovered = ImGui::IsItemHovered();
			if (ImGui::IsItemClicked())
			{
				g_tab = i;
				g_search[0] = '\0';
			}
			ImGui::PopID();

			if (hovered) over_item = true;

			const bool active = (g_tab == i);
			if (hovered && !active)
			{
				list->AddRectFilled(ImVec2(origin.x + tabs[i].x, pill_y),
					ImVec2(origin.x + tabs[i].x + tabs[i].width, pill_y + k_sub_pill),
					IM_COL32(255, 255, 255, 10), k_pill_rounding);
			}

			const ImU32 color = active ? theme::accent() : (hovered ? theme::text() : theme::dim());
			fonts::push(fonts::k_tab);
			list->AddText(ImVec2(origin.x + tabs[i].x + (tabs[i].width - tabs[i].text.x) * 0.5f,
					pill_y + (k_sub_pill - tabs[i].text.y) * 0.5f),
				color, tabs[i].label);
			fonts::pop();
		}

		if (!group.m_settings)
		{
			fonts::push(fonts::k_small);
			const float frame_height = ImGui::GetFrameHeight();
			fonts::pop();
			ImGui::SetCursorPos(ImVec2(size.x - k_padding - search_width,
				k_tab_bar + (k_sub_tab_bar - frame_height) * 0.5f - 1.0f));
			fonts::push(fonts::k_small);
			ImGui::SetNextItemWidth(search_width);
			ImGui::InputTextWithHint("##search", services::translation::tr("Search features..."),
				g_search, sizeof(g_search));
			fonts::pop();

			if (ImGui::IsItemHovered() || ImGui::IsItemActive())
			{
				over_item = true;
			}
		}

		return over_item;
	}

	void draw_status_bar(ImDrawList* list, const ImVec2& origin, const ImVec2& size)
	{
		const float top = origin.y + size.y - k_status_bar;

		list->AddRectFilled(ImVec2(origin.x, top), ImVec2(origin.x + size.x, origin.y + size.y),
			IM_COL32(0, 0, 0, 72), k_rounding, ImDrawFlags_RoundCornersBottom);
		list->AddLine(ImVec2(origin.x, top), ImVec2(origin.x + size.x, top), theme::line(), 1.0f);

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

		const float y = top + (k_status_bar - ImGui::GetFontSize()) * 0.5f - 0.5f;
		const ImU32 color = theme::dim();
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
		list->AddText(ImVec2(right - hint_size.x - 20.0f - sha_size.x, y), theme::accent(0.5f), build_info::sha1);

		fonts::pop();
	}
}

namespace shell
{
	void reset()
	{
		g_position = ImVec2();
		g_width = 1024.0f;
		g_height = 656.0f;
		g_placed = false;
		g_dragging = false;
		g_group_ready = false;
		g_group_x = 0.0f;
		g_group_width = 0.0f;
		g_sub_ready = false;
		g_sub_x = 0.0f;
		g_sub_width = 0.0f;
		g_group = 0;
		g_tab = 0;
		g_search[0] = '\0';
	}

	void draw()
	{
		const ImGuiIO& io = ImGui::GetIO();

		const ImVec2 wanted = panel_size(io);
		g_width = wanted.x;
		g_height = wanted.y;

		if (!g_placed && io.DisplaySize.x > 0.0f && io.DisplaySize.y > 0.0f)
		{
			g_position = ImVec2((io.DisplaySize.x - g_width) * 0.5f, (io.DisplaySize.y - g_height) * 0.5f);
			g_placed = true;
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

		g_position.x = std::clamp(g_position.x, 0.0f, std::max(0.0f, io.DisplaySize.x - g_width));
		g_position.y = std::clamp(g_position.y, 0.0f, std::max(0.0f, io.DisplaySize.y - g_height));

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

		if (inside && !over_tabs && !over_sub_tabs && ImGui::IsMouseClicked(ImGuiMouseButton_Left))
		{
			g_dragging = true;
		}

		const float content_y = k_tab_bar + k_sub_tab_bar;
		const float content_height = size.y - content_y - k_status_bar;

		ImGui::SetCursorPos(ImVec2(0.0f, content_y));
		ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(k_padding, 16.0f));
		ImGui::BeginChild("##content", ImVec2(size.x, content_height), ImGuiChildFlags_AlwaysUseWindowPadding,
			ImGuiWindowFlags_None);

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

		ImGui::EndChild();
		ImGui::PopStyleVar();

		draw_status_bar(list, origin, size);

		ImGui::End();
		ImGui::PopStyleVar();
	}
}
