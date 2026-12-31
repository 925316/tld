#include "stdafx.hpp"
#include "gui/widgets.hpp"

#include "backend/command.hpp"
#include "gui/draw.hpp"
#include "gui/fonts.hpp"
#include "gui/theme.hpp"
#include "services/hotkeys.hpp"
#include "services/translation.hpp"

#include <cmath>
#include <cstdio>
#include <cstring>

namespace
{
	constexpr float k_tooltip_delay = 0.28f;

	constexpr float k_tile_radius = 6.0f;
	constexpr float k_tile_pad_x = 12.0f;
	constexpr float k_tile_pad_y = 9.0f;
	constexpr float k_tile_min_height = 40.0f;
	constexpr float k_switch_w = 28.0f;
	constexpr float k_switch_h = 16.0f;
	constexpr float k_knob = 12.0f;
	constexpr float k_switch_gap = 10.0f;

	constexpr float k_grid_gap_x = 10.0f;
	constexpr float k_grid_gap_y = 8.0f;
	constexpr float k_grid_min_tile = 184.0f;
	constexpr float k_grid_max_tile = 280.0f;
	constexpr int k_grid_max_columns = 4;
	constexpr float k_grid_block_gap = 20.0f;

	constexpr float k_control_two_column_min = 700.0f;
	constexpr float k_control_column_gap = 24.0f;
	constexpr float k_control_row_gap = 10.0f;

	constexpr float k_row_pad_top = 4.0f;
	constexpr float k_row_pad_bottom = 4.0f;
	constexpr float k_field_band = 36.0f;
	constexpr float k_value_reserve = 72.0f;
	constexpr float k_value_gap = 10.0f;
	constexpr float k_track_h = 4.0f;
	constexpr float k_thumb_w = 4.0f;
	constexpr float k_thumb_h = 16.0f;

	constexpr float k_chip_pad_x = 10.0f;
	constexpr float k_chip_gap = 8.0f;
	constexpr float k_chip_row_gap = 8.0f;
	constexpr float k_chip_min_height = 36.0f;
	constexpr float k_group_chip_gap = 6.0f;

	constexpr float k_section_top_gap = 20.0f;
	constexpr float k_section_bottom_gap = 10.0f;

	const command* g_hover_row = nullptr;
	float g_hover_since = 0.0f;

	struct font_metrics
	{
		float label_line_height = 0.0f;
		float small_line_height = 0.0f;
	};

	struct text_line
	{
		const char* begin = nullptr;
		const char* end = nullptr;
	};

	enum class option_kind
	{
		boolean,
		float_slider,
		int_slider,
		text,
	};

	struct layout_option
	{
		command_option value;
		const char* text = nullptr;
		option_kind kind = option_kind::boolean;
		float label_width = 0.0f;
	};

	struct layout_item
	{
		command* target = nullptr;
		const char* title = nullptr;
		const char* note = nullptr;
		const char* suffix = nullptr;
		bool action = false;
		float title_width = 0.0f;
		float suffix_width = 0.0f;
		std::vector<layout_option> options;
	};

	struct control_entry
	{
		command* target = nullptr;
		const char* title = nullptr;
		const char* note = nullptr;
		bool action = false;
		bool block = false;
		bool has_field = false;
		layout_option field;
		std::vector<layout_option> pills;
		std::vector<layout_option> fields;
	};

	struct grid_row
	{
		std::vector<int> indices;
		float height = k_tile_min_height;
	};

	struct bool_chip_layout
	{
		size_t index = 0;
		std::vector<text_line> lines;
		float width = 0.0f;
		float height = 0.0f;
		float x = 0.0f;
		float y = 0.0f;
	};

	struct slider_item_state
	{
		bool active = false;
		bool hovered = false;
		bool changed = false;
	};

	option_kind kind_of(const command_option& option)
	{
		if (option.m_bool_value != nullptr) return option_kind::boolean;
		if (option.m_float_value != nullptr) return option_kind::float_slider;
		if (option.m_int_value != nullptr) return option_kind::int_slider;
		return option_kind::text;
	}

	ImVec2 measure_text(float size, const char* text)
	{
		fonts::push(size);
		const ImVec2 result = ImGui::CalcTextSize(text != nullptr ? text : "");
		fonts::pop();
		return result;
	}

	const char* next_utf8_char(const char* text, const char* end)
	{
		if (text >= end) return end;
		++text;
		while (text < end && (static_cast<unsigned char>(*text) & 0xC0) == 0x80) ++text;
		return text;
	}

	std::vector<text_line> wrap_text_lines(ImFont* font, float size, const char* text, float width)
	{
		std::vector<text_line> lines;
		if (text == nullptr || text[0] == '\0')
		{
			lines.push_back({ text, text });
			return lines;
		}

		const char* end = text + std::strlen(text);
		const char* cursor = text;
		while (cursor < end)
		{
			const char* line_end = font->CalcWordWrapPosition(size, cursor, end, std::max(1.0f, width));
			if (line_end <= cursor) line_end = next_utf8_char(cursor, end);
			lines.push_back({ cursor, line_end });
			cursor = line_end;
			while (cursor < end && (*cursor == ' ' || *cursor == '\t' || *cursor == '\r' || *cursor == '\n'))
				++cursor;
		}
		if (lines.empty()) lines.push_back({ text, text });
		return lines;
	}

	int wrap_line_count(float size, const char* text, float width)
	{
		fonts::push(size);
		const int count = static_cast<int>(
			wrap_text_lines(ImGui::GetFont(), ImGui::GetFontSize(), text, width).size());
		fonts::pop();
		return count;
	}

	font_metrics measure_font_metrics()
	{
		font_metrics metrics;
		fonts::push(fonts::k_label);
		metrics.label_line_height = ImGui::GetTextLineHeight();
		fonts::pop();
		fonts::push(fonts::k_small);
		metrics.small_line_height = ImGui::GetTextLineHeight();
		fonts::pop();
		return metrics;
	}

	void draw_text_lines(ImDrawList* list, ImFont* font, float font_size,
		const std::vector<text_line>& lines, float x, float y, float line_height, float line_gap,
		ImU32 color, bool centered, float center_width)
	{
		for (const text_line& line : lines)
		{
			const float line_width = font->CalcTextSizeA(font_size, 100000.0f, 0.0f,
				line.begin, line.end).x;
			const float draw_x = centered ? x + (center_width - line_width) * 0.5f : x;
			list->AddText(font, font_size, ImVec2(draw_x, y), color, line.begin, line.end);
			y += line_height + line_gap;
		}
	}

	void draw_tooltip(const char* detail)
	{
		if (detail == nullptr || detail[0] == '\0') return;

		ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(12.0f, 9.0f));
		ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 8.0f);
		ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
		ImGui::PushStyleColor(ImGuiCol_PopupBg, ImVec4(0.063f, 0.086f, 0.106f, 0.985f));
		ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.0f, 0.0f, 0.0f, 0.0f));
		ImGui::PushStyleColor(ImGuiCol_Text, theme::vec4(draw::with_alpha(theme::text(), 0.94f)));

		if (ImGui::BeginTooltip())
		{
			fonts::push(fonts::k_small);
			ImGui::TextUnformatted(detail);
			fonts::pop();

			ImGui::EndTooltip();
		}

		ImGui::PopStyleColor(3);
		ImGui::PopStyleVar(3);
	}

	void update_row_tooltip(const command* target, const char* note, bool hovered)
	{
		if (hovered && !ImGui::IsAnyItemActive())
		{
			const float now = static_cast<float>(ImGui::GetTime());
			if (g_hover_row != target)
			{
				g_hover_row = target;
				g_hover_since = now;
			}
			else if (now - g_hover_since >= k_tooltip_delay)
			{
				draw_tooltip(note);
			}
		}
		else if (g_hover_row == target)
		{
			g_hover_row = nullptr;
		}
	}

	void draw_focus_ring(ImDrawList* list, const ImVec2& min, const ImVec2& max, float rounding)
	{
		list->AddRect(ImVec2(min.x - 2.0f, min.y - 2.0f), ImVec2(max.x + 2.0f, max.y + 2.0f),
			theme::ice(), rounding + 2.0f, 0, 2.0f);
	}

	void draw_state_tile(ImDrawList* list, const ImVec2& min, const ImVec2& max, bool on,
		bool hovered, bool held, bool focused)
	{
		ImU32 base = theme::surface();
		if (held) base = theme::pressed();
		else if (hovered) base = theme::raised();
		list->AddRectFilled(min, max, base, k_tile_radius);
		if (on)
		{
			const float tint = held ? 0.16f : (hovered ? 0.11f : 0.12f);
			list->AddRectFilled(min, max, theme::accent(tint), k_tile_radius);
		}
		if (focused) draw_focus_ring(list, min, max, k_tile_radius);
	}

	void draw_mini_switch(ImDrawList* list, float x, float center_y, bool on, bool hovered)
	{
		const ImVec2 min(x, center_y - k_switch_h * 0.5f);
		const ImVec2 max(x + k_switch_w, center_y + k_switch_h * 0.5f);
		const ImU32 track = on ? theme::accent()
			: (hovered ? IM_COL32(45, 60, 70, 255) : theme::track());
		list->AddRectFilled(min, max, track, k_switch_h * 0.5f);

		const float knob_x = on ? max.x - 2.0f - k_knob * 0.5f : min.x + 2.0f + k_knob * 0.5f;
		const ImU32 knob_color = on ? theme::text() : (hovered ? theme::text() : theme::dim());
		list->AddCircleFilled(ImVec2(knob_x, center_y), k_knob * 0.5f, knob_color, 20);
	}

	float toggle_text_width(float width)
	{
		return std::max(1.0f, width - 2.0f * k_tile_pad_x - k_switch_w - k_switch_gap);
	}

	float action_text_width(float width)
	{
		return std::max(1.0f, width - 2.0f * k_tile_pad_x);
	}

	float toggle_strip_height(const char* title, float width, const font_metrics& fm)
	{
		const int lines = wrap_line_count(fonts::k_label, title != nullptr ? title : "",
			toggle_text_width(width));
		const float content = static_cast<float>(lines) * fm.label_line_height +
			static_cast<float>(std::max(0, lines - 1)) * 2.0f;
		return std::max(k_tile_min_height, content + 2.0f * k_tile_pad_y);
	}

	float action_tile_height(const char* title, float width, const font_metrics& fm)
	{
		const int lines = wrap_line_count(fonts::k_label, title != nullptr ? title : "",
			action_text_width(width));
		const float content = static_cast<float>(lines) * fm.label_line_height +
			static_cast<float>(std::max(0, lines - 1)) * 2.0f;
		return std::max(k_tile_min_height, content + 2.0f * k_tile_pad_y);
	}

	float grid_cell_height(const layout_item& item, float width, const font_metrics& fm)
	{
		const float text_width = item.action ? action_text_width(width) : toggle_text_width(width);
		const int title_lines = wrap_line_count(fonts::k_label, item.title, text_width);
		const int suffix_lines = item.suffix != nullptr
			? wrap_line_count(fonts::k_small, item.suffix, text_width) : 0;
		float content = static_cast<float>(title_lines) * fm.label_line_height +
			static_cast<float>(std::max(0, title_lines - 1)) * 2.0f;
		if (suffix_lines > 0)
		{
			content += 2.0f + static_cast<float>(suffix_lines) * fm.small_line_height +
				static_cast<float>(suffix_lines - 1) * 2.0f;
		}
		return std::max(k_tile_min_height, content + 2.0f * k_tile_pad_y);
	}

	int choose_grid_columns(const std::vector<layout_item>& items, const std::vector<int>& order,
		float available)
	{
		float widest = 0.0f;
		for (int index : order)
		{
			const layout_item& item = items[static_cast<size_t>(index)];
			widest = std::max(widest, item.title_width);
			if (item.suffix != nullptr) widest = std::max(widest, item.suffix_width);
		}
		const float desired = std::clamp(
			widest + 2.0f * k_tile_pad_x + k_switch_gap + k_switch_w,
			k_grid_min_tile, k_grid_max_tile);
		const int columns = static_cast<int>(std::floor(
			(available + k_grid_gap_x) / (desired + k_grid_gap_x)));
		return std::clamp(columns, 1, k_grid_max_columns);
	}

	std::vector<grid_row> build_grid_rows(const std::vector<layout_item>& items,
		const std::vector<int>& order, int columns, float tile_width, const font_metrics& fm)
	{
		std::vector<grid_row> rows;
		const size_t count = order.size();
		if (count == 0) return rows;

		const size_t per_row = static_cast<size_t>(std::max(1, columns));
		for (size_t begin = 0; begin < count; begin += per_row)
		{
			grid_row row;
			const size_t end = std::min(count, begin + per_row);
			for (size_t position = begin; position < end; ++position)
			{
				const int index = order[position];
				row.indices.push_back(index);
				row.height = std::max(row.height, grid_cell_height(items[static_cast<size_t>(index)],
					tile_width, fm));
			}
			rows.push_back(std::move(row));
		}
		return rows;
	}

	struct toggle_result
	{
		bool hovered = false;
	};

	toggle_result draw_toggle_tile(ImDrawList* list, command* target, const char* title,
		const char* suffix, float x, float y, float width, float height, const font_metrics& fm)
	{
		const ImVec2 rect_min(x, y);
		const ImVec2 rect_max(x + width, y + height);

		ImGui::PushID(target);
		ImGui::SetCursorScreenPos(rect_min);
		const bool pressed = ImGui::InvisibleButton("##toggle", ImVec2(std::max(1.0f, width), height));
		const bool hovered = ImGui::IsItemHovered();
		const bool held = ImGui::IsItemActive();
		const bool focused = ImGui::IsItemFocused() && ImGui::GetIO().NavVisible;
		bool& enabled = target->is_enabled();
		if (pressed) enabled = !enabled;
		if (ImGui::IsItemClicked(ImGuiMouseButton_Right))
			services::hotkeys::begin_bind(target);
		ImGui::PopID();

		draw_state_tile(list, rect_min, rect_max, enabled, hovered, held, focused);

		const float text_width = toggle_text_width(width);
		fonts::push(fonts::k_label);
		ImFont* label_font = ImGui::GetFont();
		const float label_size = ImGui::GetFontSize();
		const std::vector<text_line> lines = wrap_text_lines(label_font, label_size,
			title != nullptr ? title : "", text_width);
		fonts::pop();

		std::vector<text_line> suffix_lines;
		ImFont* small_font = nullptr;
		float small_size = 0.0f;
		if (suffix != nullptr)
		{
			fonts::push(fonts::k_small);
			small_font = ImGui::GetFont();
			small_size = ImGui::GetFontSize();
			suffix_lines = wrap_text_lines(small_font, small_size, suffix, text_width);
			fonts::pop();
		}

		const int title_count = static_cast<int>(lines.size());
		const int suffix_count = static_cast<int>(suffix_lines.size());
		float content_height = static_cast<float>(title_count) * fm.label_line_height +
			static_cast<float>(std::max(0, title_count - 1)) * 2.0f;
		if (suffix_count > 0)
		{
			content_height += 2.0f + static_cast<float>(suffix_count) * fm.small_line_height +
				static_cast<float>(suffix_count - 1) * 2.0f;
		}

		float text_y = y + (height - content_height) * 0.5f;
		const ImU32 text_color = (enabled || hovered) ? theme::text() : theme::dim();
		draw_text_lines(list, label_font, label_size, lines, x + k_tile_pad_x, text_y,
			fm.label_line_height, 2.0f, text_color, false, 0.0f);
		if (suffix_count > 0)
		{
			text_y += static_cast<float>(title_count) * fm.label_line_height +
				static_cast<float>(std::max(0, title_count - 1)) * 2.0f + 2.0f;
			draw_text_lines(list, small_font, small_size, suffix_lines, x + k_tile_pad_x, text_y,
				fm.small_line_height, 2.0f, theme::dim(), false, 0.0f);
		}

		const float switch_x = x + width - k_tile_pad_x - k_switch_w;
		draw_mini_switch(list, switch_x, y + height * 0.5f, enabled, hovered);
		if (hovered) ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
		return { hovered };
	}

	bool draw_action_tile(ImDrawList* list, command* target, const char* title, const char* suffix,
		float x, float y, float width, float height, const font_metrics& fm)
	{
		const ImVec2 rect_min(x, y);
		const ImVec2 rect_max(x + width, y + height);

		ImGui::PushID(target);
		ImGui::SetCursorScreenPos(rect_min);
		const bool pressed = ImGui::InvisibleButton("##action", ImVec2(std::max(1.0f, width), height));
		const bool hovered = ImGui::IsItemHovered();
		const bool held = ImGui::IsItemActive();
		const bool focused = ImGui::IsItemFocused() && ImGui::GetIO().NavVisible;
		ImGui::PopID();

		const ImU32 background = held ? theme::pressed() : (hovered ? theme::raised() : theme::surface());
		list->AddRectFilled(rect_min, rect_max, background, k_tile_radius);
		if (focused) draw_focus_ring(list, rect_min, rect_max, k_tile_radius);

		const float text_width = action_text_width(width);
		fonts::push(fonts::k_label);
		ImFont* label_font = ImGui::GetFont();
		const float label_size = ImGui::GetFontSize();
		const std::vector<text_line> title_lines = wrap_text_lines(label_font, label_size,
			title != nullptr ? title : "", text_width);
		fonts::pop();

		std::vector<text_line> suffix_lines;
		ImFont* small_font = nullptr;
		float small_size = 0.0f;
		if (suffix != nullptr)
		{
			fonts::push(fonts::k_small);
			small_font = ImGui::GetFont();
			small_size = ImGui::GetFontSize();
			suffix_lines = wrap_text_lines(small_font, small_size, suffix, text_width);
			fonts::pop();
		}

		const int title_count = static_cast<int>(title_lines.size());
		const int suffix_count = static_cast<int>(suffix_lines.size());
		float content_height = static_cast<float>(title_count) * fm.label_line_height +
			static_cast<float>(std::max(0, title_count - 1)) * 2.0f;
		if (suffix_count > 0)
		{
			content_height += 2.0f + static_cast<float>(suffix_count) * fm.small_line_height +
				static_cast<float>(suffix_count - 1) * 2.0f;
		}

		float text_y = y + (height - content_height) * 0.5f;
		const ImU32 text_color = hovered ? theme::text() : draw::with_alpha(theme::text(), 0.92f);
		draw_text_lines(list, label_font, label_size, title_lines, x + k_tile_pad_x, text_y,
			fm.label_line_height, 2.0f, text_color, true, text_width);
		if (suffix_count > 0)
		{
			text_y += static_cast<float>(title_count) * fm.label_line_height +
				static_cast<float>(std::max(0, title_count - 1)) * 2.0f + 2.0f;
			draw_text_lines(list, small_font, small_size, suffix_lines, x + k_tile_pad_x, text_y,
				fm.small_line_height, 2.0f, theme::dim(), true, text_width);
		}

		if (pressed) registry::request_action(target);
		if (hovered) ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
		return hovered;
	}

	void format_value(const layout_option& option, char* buffer, size_t size)
	{
		buffer[0] = '\0';
		if (option.kind == option_kind::float_slider)
		{
			const char* format = option.value.m_format != nullptr ? option.value.m_format : "%.2f";
			snprintf(buffer, size, format, static_cast<double>(*option.value.m_float_value));
		}
		else if (option.kind == option_kind::int_slider)
		{
			snprintf(buffer, size, "%d", *option.value.m_int_value);
		}
	}

	float slider_ratio(const layout_option& option)
	{
		const float low = option.value.m_min_value;
		const float high = option.value.m_max_value;
		float ratio = 0.0f;
		if (high > low)
		{
			if (option.kind == option_kind::float_slider)
				ratio = (*option.value.m_float_value - low) / (high - low);
			else if (option.kind == option_kind::int_slider)
				ratio = (static_cast<float>(*option.value.m_int_value) - low) / (high - low);
		}
		return std::clamp(ratio, 0.0f, 1.0f);
	}

	float slider_thumb_x(const layout_option& option, float x, float width, float ratio)
	{
		constexpr float inset = 2.0f;
		const float slider_sz = std::max(0.0f, width - 2.0f * inset);
		float grab = 0.0f;
		if (option.kind == option_kind::int_slider)
		{
			const float range = option.value.m_max_value - option.value.m_min_value;
			if (range >= 0.0f) grab = std::max(slider_sz / (range + 1.0f), 0.0f);
			grab = std::min(grab, slider_sz);
		}
		const float usable_min = x + inset + grab * 0.5f;
		const float usable_max = x + width - inset - grab * 0.5f;
		return usable_min + (usable_max - usable_min) * ratio;
	}

	slider_item_state draw_slider_item(layout_option& option, float x, float y, float width)
	{
		slider_item_state state;
		fonts::push(fonts::k_small);
		ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(10.0f, 10.0f));
		ImGui::PushStyleVar(ImGuiStyleVar_GrabMinSize, 0.0f);
		ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 0.0f);
		ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(0.0f, 0.0f, 0.0f, 0.0f));
		ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, ImVec4(0.0f, 0.0f, 0.0f, 0.0f));
		ImGui::PushStyleColor(ImGuiCol_FrameBgActive, ImVec4(0.0f, 0.0f, 0.0f, 0.0f));
		ImGui::PushStyleColor(ImGuiCol_SliderGrab, ImVec4(0.0f, 0.0f, 0.0f, 0.0f));
		ImGui::PushStyleColor(ImGuiCol_SliderGrabActive, ImVec4(0.0f, 0.0f, 0.0f, 0.0f));
		ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.0f, 0.0f, 0.0f, 0.0f));
		ImGui::PushStyleColor(ImGuiCol_NavCursor, ImVec4(0.0f, 0.0f, 0.0f, 0.0f));
		ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.0f, 0.0f, 0.0f, 0.0f));
		ImGui::PushItemFlag(ImGuiItemFlags_NoNav, true);
		ImGui::SetCursorScreenPos(ImVec2(x, y));
		ImGui::SetNextItemWidth(width);
		if (option.kind == option_kind::float_slider)
		{
			state.changed = ImGui::SliderFloat("##value", option.value.m_float_value,
				option.value.m_min_value, option.value.m_max_value, option.value.m_format,
				ImGuiSliderFlags_NoInput);
		}
		else
		{
			state.changed = ImGui::SliderInt("##value", option.value.m_int_value,
				static_cast<int>(option.value.m_min_value),
				static_cast<int>(option.value.m_max_value), "%d",
				ImGuiSliderFlags_NoInput);
		}
		state.active = ImGui::IsItemActive();
		state.hovered = ImGui::IsItemHovered();
		ImGui::PopItemFlag();
		ImGui::PopStyleColor(8);
		ImGui::PopStyleVar(3);
		fonts::pop();
		return state;
	}

	void draw_slider_visual(ImDrawList* list, float x, float center_y, float width, float thumb_x,
		bool active, bool hovered)
	{
		const float x0 = x + 2.0f;
		const float x1 = x + width - 2.0f;
		if (x1 <= x0) return;

		const float half = k_track_h * 0.5f;
		list->AddRectFilled(ImVec2(x0, center_y - half), ImVec2(x1, center_y + half),
			theme::track(), half);
		const float fill_x = std::clamp(thumb_x, x0, x1);
		if (fill_x > x0 + 0.5f)
		{
			list->AddRectFilled(ImVec2(x0, center_y - half), ImVec2(fill_x, center_y + half),
				theme::ice(), half);
		}

		const float thumb_h = (active || hovered) ? k_thumb_h : k_thumb_h - 2.0f;
		list->AddRectFilled(ImVec2(thumb_x - k_thumb_w * 0.5f, center_y - thumb_h * 0.5f),
			ImVec2(thumb_x + k_thumb_w * 0.5f, center_y + thumb_h * 0.5f),
			theme::accent(), k_thumb_w * 0.5f);
	}

	float field_label_width(const layout_option& option, float width, bool with_toggle)
	{
		const float inset = with_toggle ? k_switch_w + k_switch_gap : 0.0f;
		if (option.kind == option_kind::float_slider || option.kind == option_kind::int_slider)
			return std::max(48.0f, width - k_value_reserve - k_value_gap - inset);
		return std::max(48.0f, width - inset);
	}

	float field_top_height(const layout_option& option, const char* label, float width,
		const font_metrics& fm, bool with_toggle)
	{
		const float label_width = field_label_width(option, width, with_toggle);
		const int lines = wrap_line_count(fonts::k_label, label != nullptr ? label : "", label_width);
		const float label_height = static_cast<float>(lines) * fm.label_line_height +
			static_cast<float>(std::max(0, lines - 1)) * 2.0f;
		float top_height = label_height;
		if (option.kind == option_kind::float_slider || option.kind == option_kind::int_slider)
		{
			fonts::push(fonts::k_small);
			top_height = std::max(top_height, ImGui::GetTextLineHeight());
			fonts::pop();
		}
		if (with_toggle) top_height = std::max(top_height, k_switch_h);
		return top_height;
	}

	float field_row_height(const layout_option& option, const char* label, float width,
		const font_metrics& fm, bool with_toggle)
	{
		return k_row_pad_top + field_top_height(option, label, width, fm, with_toggle) + k_field_band +
			k_row_pad_bottom;
	}

	void apply_field_keys(layout_option& option, bool active, bool hovered, bool row_hovered)
	{
		if (option.kind != option_kind::float_slider && option.kind != option_kind::int_slider) return;
		if (!(active || hovered || row_hovered)) return;
		if (!active && ImGui::IsAnyItemActive()) return;

		const bool decrease = ImGui::IsKeyPressed(ImGuiKey_LeftArrow, true) ||
			ImGui::IsKeyPressed(ImGuiKey_DownArrow, true);
		const bool increase = ImGui::IsKeyPressed(ImGuiKey_RightArrow, true) ||
			ImGui::IsKeyPressed(ImGuiKey_UpArrow, true);
		if (decrease == increase) return;

		const int direction = increase ? 1 : -1;
		if (option.kind == option_kind::float_slider)
		{
			const char* format = option.value.m_format != nullptr ? option.value.m_format : "%.2f";
			const char* dot = std::strchr(format, '.');
			int decimals = 0;
			if (dot != nullptr)
			{
				for (const char* p = dot + 1; *p >= '0' && *p <= '9'; ++p)
					decimals = decimals * 10 + (*p - '0');
			}
			const float step = std::pow(10.0f, -static_cast<float>(decimals));
			float& value = *option.value.m_float_value;
			value = std::round(value / step + static_cast<float>(direction)) * step;
			value = std::clamp(value, option.value.m_min_value, option.value.m_max_value);
			return;
		}

		int& value = *option.value.m_int_value;
		value = std::clamp(value + direction, static_cast<int>(option.value.m_min_value),
			static_cast<int>(option.value.m_max_value));
	}

	bool draw_field_row(layout_option& option, const char* label, float x, float y, float width,
		const font_metrics& fm, command* target)
	{
		ImDrawList* list = ImGui::GetWindowDrawList();
		const bool with_toggle = target != nullptr;
		const float height = field_row_height(option, label, width, fm, with_toggle);
		const ImVec2 row_min(x, y);
		const ImVec2 row_max(x + width, y + height);
		const bool row_hovered = ImGui::IsMouseHoveringRect(row_min, row_max, true);
		if (row_hovered)
		{
			list->AddRectFilled(ImVec2(x - 8.0f, y), ImVec2(x + width + 8.0f, y + height),
				theme::surface(), 8.0f);
		}

		const float top = y + k_row_pad_top;
		const float label_width = field_label_width(option, width, with_toggle);
		fonts::push(fonts::k_label);
		ImFont* label_font = ImGui::GetFont();
		const float label_size = ImGui::GetFontSize();
		const std::vector<text_line> lines = wrap_text_lines(label_font, label_size,
			label != nullptr ? label : "", label_width);
		fonts::pop();
		const int label_count = static_cast<int>(lines.size());
		const float label_height = static_cast<float>(label_count) * fm.label_line_height +
			static_cast<float>(std::max(0, label_count - 1)) * 2.0f;

		const bool slider = option.kind == option_kind::float_slider ||
			option.kind == option_kind::int_slider;
		const float top_height = field_top_height(option, label, width, fm, with_toggle);
		const float band_y = top + top_height;
		const float center_y = band_y + k_field_band * 0.5f;

		bool toggle_hovered = false;
		bool enabled = true;
		if (with_toggle)
		{
			const float hit_width = slider ? std::max(k_switch_w, width - k_value_reserve) : width;
			ImGui::SetCursorScreenPos(ImVec2(x, top));
			const bool pressed = ImGui::InvisibleButton("##field_toggle",
				ImVec2(std::max(1.0f, hit_width), std::max(1.0f, top_height)));
			toggle_hovered = ImGui::IsItemHovered();
			const bool focused = ImGui::IsItemFocused() && ImGui::GetIO().NavVisible;
			if (pressed) target->is_enabled() = !target->is_enabled();
			if (ImGui::IsItemClicked(ImGuiMouseButton_Right))
				services::hotkeys::begin_bind(target);
			enabled = target->is_enabled();
			draw_mini_switch(list, x, top + std::max(fm.label_line_height, k_switch_h) * 0.5f,
				enabled, toggle_hovered);
			if (focused)
				draw_focus_ring(list, ImVec2(x, top), ImVec2(x + k_switch_w, top + k_switch_h),
					k_switch_h * 0.5f);
		}

		bool changed = false;
		bool active = false;
		bool hovered = false;
		if (slider)
		{
			const slider_item_state state = draw_slider_item(option, x, band_y, width);
			changed = state.changed;
			active = state.active;
			hovered = state.hovered;
		}
		else if (option.kind == option_kind::text)
		{
			fonts::push(fonts::k_small);
			ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(12.0f, 10.0f));
			ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 6.0f);
			ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 0.0f);
			ImGui::PushStyleColor(ImGuiCol_FrameBg, theme::vec4(theme::surface()));
			ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, theme::vec4(theme::raised()));
			ImGui::PushStyleColor(ImGuiCol_FrameBgActive, theme::vec4(theme::raised()));
			ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.0f, 0.0f, 0.0f, 0.0f));
			ImGui::PushStyleColor(ImGuiCol_TextDisabled, theme::vec4(theme::muted()));
			ImGui::SetCursorScreenPos(ImVec2(x, band_y));
			ImGui::SetNextItemWidth(width);
			changed = ImGui::InputText("##value", option.value.m_text_buffer, option.value.m_text_size);
			active = ImGui::IsItemActive();
			hovered = ImGui::IsItemHovered();
			ImGui::PopStyleColor(5);
			ImGui::PopStyleVar(3);
			fonts::pop();
			if (active)
			{
				list->AddRect(ImVec2(x - 1.0f, band_y - 1.0f),
					ImVec2(x + width + 1.0f, band_y + k_field_band + 1.0f),
					theme::ice(0.85f), 7.0f, 0, 2.0f);
			}
		}

		const float label_x = x + (with_toggle ? k_switch_w + k_switch_gap : 0.0f);
		const ImU32 label_color = with_toggle
			? ((enabled || toggle_hovered) ? theme::text() : theme::dim())
			: theme::text();
		draw_text_lines(list, label_font, label_size, lines, label_x, top, fm.label_line_height, 2.0f,
			label_color, false, 0.0f);

		if (slider)
		{
			const float ratio = slider_ratio(option);
			const float thumb_x = slider_thumb_x(option, x, width, ratio);
			draw_slider_visual(list, x, center_y, width, thumb_x, active, hovered);

			char value_text[64];
			format_value(option, value_text, sizeof(value_text));
			const ImVec2 value_size = measure_text(fonts::k_small, value_text);
			fonts::push(fonts::k_small);
			list->AddText(ImVec2(x + width - value_size.x,
					top + (fm.label_line_height - value_size.y) * 0.5f),
				theme::ice(), value_text);
			fonts::pop();
		}

		if (toggle_hovered) ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
		apply_field_keys(option, active, hovered, row_hovered);
		return changed;
	}

	std::vector<bool_chip_layout> layout_bool_chips(const std::vector<layout_option>& pills,
		float width, const font_metrics& fm, float& out_height)
	{
		std::vector<bool_chip_layout> chips;
		out_height = 0.0f;
		if (pills.empty()) return chips;

		const float text_max = std::max(40.0f,
			width - 2.0f * k_chip_pad_x - k_chip_gap - k_switch_w);
		fonts::push(fonts::k_small);
		ImFont* font = ImGui::GetFont();
		const float font_size = ImGui::GetFontSize();
		const float line_height = ImGui::GetTextLineHeight();

		float cursor_x = 0.0f;
		float cursor_y = 0.0f;
		float line_height_max = 0.0f;
		for (size_t i = 0; i < pills.size(); ++i)
		{
			bool_chip_layout chip;
			chip.index = i;
			const char* text = pills[i].text != nullptr ? pills[i].text : "";
			chip.lines = wrap_text_lines(font, font_size, text, text_max);
			float max_line_width = 0.0f;
			for (const text_line& line : chip.lines)
			{
				max_line_width = std::max(max_line_width, font->CalcTextSizeA(font_size, 100000.0f,
					0.0f, line.begin, line.end).x);
			}
			const int line_count = static_cast<int>(chip.lines.size());
			const float content_height = static_cast<float>(line_count) * line_height +
				static_cast<float>(std::max(0, line_count - 1)) * 2.0f;
			chip.width = std::min(width,
				max_line_width + 2.0f * k_chip_pad_x + k_chip_gap + k_switch_w);
			chip.height = std::max(k_chip_min_height, content_height + 2.0f * k_tile_pad_y);

			if (cursor_x > 0.0f && cursor_x + chip.width > width + 0.5f)
			{
				cursor_x = 0.0f;
				cursor_y += line_height_max + k_chip_row_gap;
				line_height_max = 0.0f;
			}
			chip.x = cursor_x;
			chip.y = cursor_y;
			cursor_x += chip.width + k_chip_gap;
			line_height_max = std::max(line_height_max, chip.height);
			chips.push_back(std::move(chip));
		}
		fonts::pop();
		out_height = cursor_y + line_height_max;
		return chips;
	}

	const char* entry_field_label(const control_entry& entry, const layout_option& option)
	{
		const bool named = option.text != nullptr && option.text[0] != '\0';
		return named ? option.text : entry.title;
	}

	bool has_value_fields(const control_entry& entry);
	float field_grid_height(const control_entry& entry, float width, const font_metrics& fm);

	float toggle_block_height(const control_entry& entry, float width, const font_metrics& fm)
	{
		float height = toggle_strip_height(entry.title, width, fm);
		if (!entry.pills.empty())
		{
			float chips_height = 0.0f;
			layout_bool_chips(entry.pills, width, fm, chips_height);
			height += k_group_chip_gap + chips_height;
		}
		const float fields_height = field_grid_height(entry, width, fm);
		if (fields_height > 0.0f) height += k_group_chip_gap + fields_height;
		return height;
	}

	bool has_value_fields(const control_entry& entry)
	{
		for (const layout_option& option : entry.fields)
		{
			if (option.kind != option_kind::boolean) return true;
		}
		return false;
	}

	int field_grid_columns(const control_entry& entry, float width)
	{
		int count = 0;
		for (const layout_option& option : entry.fields)
		{
			if (option.kind == option_kind::boolean) continue;
			++count;
		}
		return count > 1 && width >= k_control_two_column_min ? 2 : 1;
	}

	float field_grid_height(const control_entry& entry, float width, const font_metrics& fm)
	{
		if (!has_value_fields(entry)) return 0.0f;
		const int columns = field_grid_columns(entry, width);
		const float track = (width - static_cast<float>(columns - 1) * k_control_column_gap) /
			static_cast<float>(columns);
		float height = 0.0f;
		float row_height = 0.0f;
		int column = 0;
		for (const layout_option& option : entry.fields)
		{
			if (option.kind == option_kind::boolean) continue;
			row_height = std::max(row_height,
				field_row_height(option, entry_field_label(entry, option), track, fm, false));
			if (++column < columns) continue;
			if (height > 0.0f) height += k_group_chip_gap;
			height += row_height;
			row_height = 0.0f;
			column = 0;
		}
		if (column > 0)
		{
			if (height > 0.0f) height += k_group_chip_gap;
			height += row_height;
		}
		return height;
	}

	void draw_field_grid(control_entry& entry, float x, float y, float width, const font_metrics& fm)
	{
		if (!has_value_fields(entry)) return;
		const int columns = field_grid_columns(entry, width);
		const float track = (width - static_cast<float>(columns - 1) * k_control_column_gap) /
			static_cast<float>(columns);
		float row_y = y;
		float row_height = 0.0f;
		int column = 0;
		for (size_t i = 0; i < entry.fields.size(); ++i)
		{
			layout_option& option = entry.fields[i];
			if (option.kind == option_kind::boolean) continue;
			const char* label = entry_field_label(entry, option);
			const float field_height = field_row_height(option, label, track, fm, false);
			row_height = std::max(row_height, field_height);
			const float field_x = x + static_cast<float>(column) * (track + k_control_column_gap);
			ImGui::PushID(static_cast<int>(i));
			draw_field_row(option, label, field_x, row_y, track, fm, nullptr);
			ImGui::PopID();
			if (++column < columns) continue;
			row_y += row_height + k_group_chip_gap;
			row_height = 0.0f;
			column = 0;
		}
	}

	float action_entry_height(const control_entry& entry, float width, const font_metrics& fm)
	{
		float height = action_tile_height(entry.title, width, fm);
		const float fields_height = field_grid_height(entry, width, fm);
		if (fields_height > 0.0f) height += k_group_chip_gap + fields_height;
		return height;
	}

	float control_entry_height(const control_entry& entry, float width, const font_metrics& fm)
	{
		if (entry.action) return action_entry_height(entry, width, fm);
		if (entry.block) return toggle_block_height(entry, width, fm);
		if (entry.has_field) return field_row_height(entry.field, entry.title, width, fm, true);
		return 0.0f;
	}

	bool control_entry_full_width(const control_entry& entry)
	{
		return entry.block || (entry.action && has_value_fields(entry));
	}

	void draw_bool_chip(const layout_option& pill, const bool_chip_layout& chip, float x, float y,
		const font_metrics& fm)
	{
		ImDrawList* list = ImGui::GetWindowDrawList();
		const ImVec2 rect_min(x + chip.x, y + chip.y);
		const ImVec2 rect_max(rect_min.x + chip.width, rect_min.y + chip.height);

		ImGui::PushID(static_cast<int>(chip.index));
		ImGui::SetCursorScreenPos(rect_min);
		const bool pressed = ImGui::InvisibleButton("##chip", ImVec2(std::max(1.0f, chip.width), chip.height));
		const bool hovered = ImGui::IsItemHovered();
		const bool held = ImGui::IsItemActive();
		const bool focused = ImGui::IsItemFocused() && ImGui::GetIO().NavVisible;
		bool& on = *pill.value.m_bool_value;
		if (pressed) on = !on;
		ImGui::PopID();

		draw_state_tile(list, rect_min, rect_max, on, hovered, held, focused);

		fonts::push(fonts::k_small);
		ImFont* font = ImGui::GetFont();
		const float font_size = ImGui::GetFontSize();
		const int line_count = static_cast<int>(chip.lines.size());
		const float content_height = static_cast<float>(line_count) * fm.small_line_height +
			static_cast<float>(std::max(0, line_count - 1)) * 2.0f;
		const ImU32 color = (on || hovered) ? theme::text() : theme::dim();
		draw_text_lines(list, font, font_size, chip.lines, rect_min.x + k_chip_pad_x,
			rect_min.y + (chip.height - content_height) * 0.5f, fm.small_line_height, 2.0f,
			color, false, 0.0f);
		fonts::pop();

		draw_mini_switch(list, rect_max.x - k_chip_pad_x - k_switch_w,
			rect_min.y + chip.height * 0.5f, on, hovered);
		if (hovered) ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
	}

	void draw_control_entry(control_entry& entry, float x, float y, float width, float height,
		const font_metrics& fm)
	{
		ImDrawList* list = ImGui::GetWindowDrawList();
		const ImVec2 rect_min(x, y);
		const ImVec2 rect_max(x + width, y + height);
		const bool hovered = ImGui::IsMouseHoveringRect(rect_min, rect_max, true);

		if (entry.action)
		{
			float cursor_y = y;
			const float button_height = action_tile_height(entry.title, width, fm);
			draw_action_tile(list, entry.target, entry.title, nullptr, x, cursor_y, width,
				button_height, fm);
			cursor_y += button_height;
			if (has_value_fields(entry))
			{
				cursor_y += k_group_chip_gap;
				draw_field_grid(entry, x, cursor_y, width, fm);
			}
			update_row_tooltip(entry.target, entry.note, hovered);
			return;
		}

		if (entry.block)
		{
			float cursor_y = y;
			const float strip_height = toggle_strip_height(entry.title, width, fm);
			draw_toggle_tile(list, entry.target, entry.title, nullptr, x, cursor_y, width,
				strip_height, fm);
			cursor_y += strip_height;
			if (!entry.pills.empty())
			{
				cursor_y += k_group_chip_gap;
				float chips_height = 0.0f;
				const std::vector<bool_chip_layout> chips = layout_bool_chips(entry.pills, width, fm,
					chips_height);
				for (const bool_chip_layout& chip : chips)
					draw_bool_chip(entry.pills[chip.index], chip, x, cursor_y, fm);
				cursor_y += chips_height;
			}
			if (has_value_fields(entry))
			{
				cursor_y += k_group_chip_gap;
				draw_field_grid(entry, x, cursor_y, width, fm);
			}
			update_row_tooltip(entry.target, entry.note, hovered);
			return;
		}

		if (entry.has_field)
		{
			draw_field_row(entry.field, entry.title, x, y, width, fm, entry.target);
			update_row_tooltip(entry.target, entry.note, hovered);
		}
	}

	std::vector<layout_item> measure_items(const std::vector<command*>& source, bool tag_category)
	{
		std::vector<layout_item> items;
		items.reserve(source.size());

		for (command* target : source)
		{
			if (target == nullptr) continue;

			layout_item item;
			item.target = target;
			item.action = target->is_action();
			item.title = services::translation::tr(target->name());
			item.note = target->hint();
			if (item.note != nullptr) item.note = services::translation::tr(item.note);
			item.suffix = tag_category ? services::translation::tr(target->category()) : nullptr;

			item.title_width = measure_text(fonts::k_label, item.title).x;
			if (item.suffix != nullptr)
				item.suffix_width = measure_text(fonts::k_small, item.suffix).x;

			std::vector<command_option> raw;
			target->collect_options(raw);
			item.options.reserve(raw.size());
			for (const command_option& option : raw)
			{
				layout_option laid;
				laid.value = option;
				laid.kind = kind_of(option);
				laid.text = services::translation::tr(option.m_label != nullptr ? option.m_label : "");
				laid.label_width = measure_text(fonts::k_small, laid.text).x;
				item.options.push_back(laid);
			}

			items.push_back(std::move(item));
		}
		return items;
	}

	void append_field_row(std::vector<control_entry>& entries, const layout_item& item,
		const char* title, const layout_option& option)
	{
		control_entry entry;
		entry.target = item.target;
		entry.title = title;
		entry.note = item.note;
		entry.has_field = true;
		entry.field = option;
		entries.push_back(std::move(entry));
	}

	void build_control_entries(const std::vector<layout_item>& items, const std::vector<int>& order,
		std::vector<control_entry>& entries)
	{
		for (int index : order)
		{
			const layout_item& item = items[static_cast<size_t>(index)];
			if (item.action)
			{
				control_entry entry;
				entry.target = item.target;
				entry.title = item.title;
				entry.note = item.note;
				entry.action = true;
				entry.fields = item.options;
				entries.push_back(std::move(entry));
				continue;
			}

			std::vector<const layout_option*> booleans;
			std::vector<const layout_option*> values;
			for (const layout_option& option : item.options)
			{
				if (option.kind == option_kind::boolean) booleans.push_back(&option);
				else values.push_back(&option);
			}

			if (booleans.empty() && values.size() == 1)
			{
				append_field_row(entries, item, item.title, *values[0]);
				continue;
			}

			if (booleans.empty() && values.empty()) continue;

			control_entry block;
			block.target = item.target;
			block.title = item.title;
			block.note = item.note;
			block.block = true;
			for (const layout_option* option : booleans)
				block.pills.push_back(*option);
			for (const layout_option* option : values)
				block.fields.push_back(*option);
			entries.push_back(std::move(block));
		}
	}

	bool slider_float_internal(const char* label, float* value, float min_value, float max_value,
		const char* format, float label_width, float widget_width)
	{
		(void)label_width;
		const float available = ImGui::GetContentRegionAvail().x;
		const float width = widget_width > 0.0f && widget_width < available ? widget_width : available;
		const ImVec2 position = ImGui::GetCursorScreenPos();
		const font_metrics fm = measure_font_metrics();

		layout_option option;
		option.value.m_label = label;
		option.value.m_float_value = value;
		option.value.m_min_value = min_value;
		option.value.m_max_value = max_value;
		option.value.m_format = format;
		option.kind = option_kind::float_slider;
		option.text = label;

		const float height = field_row_height(option, label, width, fm, false);
		ImGui::PushID(label);
		const bool changed = draw_field_row(option, label, position.x, position.y, width, fm, nullptr);
		ImGui::PopID();
		ImGui::SetCursorScreenPos(ImVec2(position.x, position.y + height));
		ImGui::Dummy(ImVec2(1.0f, 0.0f));
		return changed;
	}

	bool slider_int_internal(const char* label, int* value, int min_value, int max_value,
		float label_width, float widget_width)
	{
		(void)label_width;
		const float available = ImGui::GetContentRegionAvail().x;
		const float width = widget_width > 0.0f && widget_width < available ? widget_width : available;
		const ImVec2 position = ImGui::GetCursorScreenPos();
		const font_metrics fm = measure_font_metrics();

		layout_option option;
		option.value.m_label = label;
		option.value.m_int_value = value;
		option.value.m_min_value = static_cast<float>(min_value);
		option.value.m_max_value = static_cast<float>(max_value);
		option.kind = option_kind::int_slider;
		option.text = label;

		const float height = field_row_height(option, label, width, fm, false);
		ImGui::PushID(label);
		const bool changed = draw_field_row(option, label, position.x, position.y, width, fm, nullptr);
		ImGui::PopID();
		ImGui::SetCursorScreenPos(ImVec2(position.x, position.y + height));
		ImGui::Dummy(ImVec2(1.0f, 0.0f));
		return changed;
	}

	bool text_input_internal(const char* label, char* buffer, size_t size, float label_width,
		float widget_width)
	{
		(void)label_width;
		const float available = ImGui::GetContentRegionAvail().x;
		const float width = widget_width > 0.0f && widget_width < available ? widget_width : available;
		const ImVec2 position = ImGui::GetCursorScreenPos();
		const font_metrics fm = measure_font_metrics();

		layout_option option;
		option.value.m_label = label;
		option.value.m_text_buffer = buffer;
		option.value.m_text_size = size;
		option.kind = option_kind::text;
		option.text = label;

		const float height = field_row_height(option, label, width, fm, false);
		ImGui::PushID(label);
		const bool changed = draw_field_row(option, label, position.x, position.y, width, fm, nullptr);
		ImGui::PopID();
		ImGui::SetCursorScreenPos(ImVec2(position.x, position.y + height));
		ImGui::Dummy(ImVec2(1.0f, 0.0f));
		return changed;
	}
}

namespace widgets
{
	void reset()
	{
		g_hover_row = nullptr;
		g_hover_since = 0.0f;
	}

	int grid_columns(const std::vector<command*>& items, bool tag_category)
	{
		const float available = ImGui::GetContentRegionAvail().x;
		if (available <= 1.0f) return 0;

		const std::vector<layout_item> measured = measure_items(items, tag_category);
		std::vector<int> order;
		for (size_t i = 0; i < measured.size(); ++i)
		{
			if (measured[i].options.empty()) order.push_back(static_cast<int>(i));
		}
		if (order.empty()) return 0;
		return choose_grid_columns(measured, order, available);
	}

	void section(const char* label)
	{
		ImGui::Dummy(ImVec2(0.0f, k_section_top_gap));

		fonts::push(fonts::k_heading);
		const ImVec2 size = ImGui::CalcTextSize(label);
		const ImVec2 origin = ImGui::GetCursorScreenPos();
		ImGui::GetWindowDrawList()->AddText(origin, draw::with_alpha(theme::text(), 0.58f), label);
		ImGui::Dummy(size);
		fonts::pop();

		ImGui::Dummy(ImVec2(0.0f, k_section_bottom_gap));
	}

	void hint(const char* text)
	{
		fonts::push(fonts::k_small);
		ImGui::PushStyleColor(ImGuiCol_Text, theme::vec4(theme::dim()));
		ImGui::TextWrapped("%s", text);
		ImGui::PopStyleColor();
		fonts::pop();
	}

	void key_value(const char* label, const char* value, float row_width)
	{
		fonts::push(fonts::k_small);

		const float row_x = ImGui::GetCursorPosX();
		if (row_width <= 0.0f) row_width = ImGui::GetContentRegionAvail().x;
		const float value_width = ImGui::CalcTextSize(value).x;
		const float label_width = ImGui::CalcTextSize(label).x;

		ImGui::PushStyleColor(ImGuiCol_Text, theme::vec4(theme::dim()));
		ImGui::TextUnformatted(label);
		ImGui::PopStyleColor();

		ImGui::SameLine(0.0f, 0.0f);

		if (value_width <= row_width - label_width - 14.0f)
		{
			ImGui::SetCursorPosX(row_x + row_width - value_width);

			ImGui::PushStyleColor(ImGuiCol_Text, theme::vec4(theme::text()));
			ImGui::TextUnformatted(value);
			ImGui::PopStyleColor();
		}
		else
		{
			ImGui::SetCursorPosX(row_x + label_width + 14.0f);
			ImGui::PushTextWrapPos(row_x + row_width);

			ImGui::PushStyleColor(ImGuiCol_Text, theme::vec4(theme::text()));
			ImGui::TextUnformatted(value);
			ImGui::PopStyleColor();

			ImGui::PopTextWrapPos();
		}

		fonts::pop();
	}

	bool checkbox(const char* label, bool* value, float max_width)
	{
		ImGui::PushID(label);
		const font_metrics fm = measure_font_metrics();
		const float available = ImGui::GetContentRegionAvail().x;
		const float limit = (max_width > 0.0f && max_width < available) ? max_width : available;
		const float text_max = std::max(24.0f,
			limit - 2.0f * k_tile_pad_x - k_switch_gap - k_switch_w);

		fonts::push(fonts::k_label);
		ImFont* label_font = ImGui::GetFont();
		const float label_size = ImGui::GetFontSize();
		const std::vector<text_line> lines = wrap_text_lines(label_font, label_size,
			label != nullptr ? label : "", text_max);
		float max_line = 0.0f;
		for (const text_line& line : lines)
		{
			max_line = std::max(max_line, label_font->CalcTextSizeA(label_size, 100000.0f, 0.0f,
				line.begin, line.end).x);
		}
		fonts::pop();

		const int line_count = static_cast<int>(lines.size());
		const float content_height = static_cast<float>(line_count) * fm.label_line_height +
			static_cast<float>(std::max(0, line_count - 1)) * 2.0f;
		const float height = std::max(k_tile_min_height, content_height + 2.0f * k_tile_pad_y);
		const float width = std::min(limit,
			max_line + 2.0f * k_tile_pad_x + k_switch_gap + k_switch_w);
		const ImVec2 origin = ImGui::GetCursorScreenPos();
		const ImVec2 rect_min = origin;
		const ImVec2 rect_max(origin.x + std::max(1.0f, width), origin.y + height);

		const bool pressed = ImGui::InvisibleButton("##checkbox", ImVec2(rect_max.x - rect_min.x, height));
		const bool hovered = ImGui::IsItemHovered();
		const bool held = ImGui::IsItemActive();
		const bool focused = ImGui::IsItemFocused() && ImGui::GetIO().NavVisible;
		bool changed = false;
		if (pressed)
		{
			*value = !*value;
			changed = true;
		}

		draw_state_tile(ImGui::GetWindowDrawList(), rect_min, rect_max, *value, hovered, held, focused);

		fonts::push(fonts::k_label);
		draw_text_lines(ImGui::GetWindowDrawList(), label_font, label_size, lines,
			origin.x + k_tile_pad_x, origin.y + (height - content_height) * 0.5f,
			fm.label_line_height, 2.0f, (*value || hovered) ? theme::text() : theme::dim(), false, 0.0f);
		fonts::pop();

		draw_mini_switch(ImGui::GetWindowDrawList(), rect_max.x - k_tile_pad_x - k_switch_w,
			origin.y + height * 0.5f, *value, hovered);
		if (hovered) ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
		ImGui::PopID();
		return changed;
	}

	bool slider_float(const char* label, float* value, float min_value, float max_value,
		const char* format, float label_width, float widget_width)
	{
		return slider_float_internal(label, value, min_value, max_value, format, label_width,
			widget_width);
	}

	bool slider_int(const char* label, int* value, int min_value, int max_value, float label_width,
		float widget_width)
	{
		return slider_int_internal(label, value, min_value, max_value, label_width, widget_width);
	}

	bool text_input(const char* label, char* buffer, size_t size, float label_width, float widget_width)
	{
		return text_input_internal(label, buffer, size, label_width, widget_width);
	}

	bool button(const char* text, bool primary, float width)
	{
		fonts::push(fonts::k_label);
		const ImVec2 text_size = ImGui::CalcTextSize(text);
		fonts::pop();
		const float available = ImGui::GetContentRegionAvail().x;
		const float button_width = width > 0.0f ? width
			: std::min(available, std::max(96.0f, text_size.x + 32.0f));
		constexpr float height = 36.0f;
		const ImVec2 origin = ImGui::GetCursorScreenPos();
		const ImVec2 rect_min = origin;
		const ImVec2 rect_max(origin.x + std::max(1.0f, button_width), origin.y + height);

		ImGui::PushID(text);
		ImGui::PushID(primary ? 1 : 0);
		const bool pressed = ImGui::InvisibleButton("##button", ImVec2(rect_max.x - rect_min.x, height));
		const bool hovered = ImGui::IsItemHovered();
		const bool held = ImGui::IsItemActive();
		const bool focused = ImGui::IsItemFocused() && ImGui::GetIO().NavVisible;
		ImGui::PopID();
		ImGui::PopID();

		ImDrawList* list = ImGui::GetWindowDrawList();
		ImU32 background = theme::surface();
		if (held) background = theme::pressed();
		else if (hovered) background = theme::raised();
		else if (primary) background = theme::raised();
		list->AddRectFilled(rect_min, rect_max, background, k_tile_radius);
		if (primary)
		{
			list->AddRectFilled(rect_min, rect_max, theme::accent(held ? 0.16f : (hovered ? 0.12f : 0.10f)),
				k_tile_radius);
		}
		if (focused) draw_focus_ring(list, rect_min, rect_max, k_tile_radius);

		fonts::push(fonts::k_label);
		const ImVec2 size = ImGui::CalcTextSize(text);
		list->AddText(ImVec2(origin.x + (button_width - size.x) * 0.5f,
				origin.y + (height - size.y) * 0.5f),
			(hovered || held || primary) ? theme::text() : theme::dim(), text);
		fonts::pop();
		if (hovered) ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
		return pressed;
	}

	void command_flow(const std::vector<command*>& items, bool tag_category, int columns)
	{
		if (items.empty()) return;

		const float available = ImGui::GetContentRegionAvail().x;
		if (available <= 1.0f) return;
		const ImVec2 start = ImGui::GetCursorScreenPos();

		std::vector<layout_item> measured = measure_items(items, tag_category);
		if (measured.empty()) return;

		std::vector<int> grid_order;
		std::vector<int> control_order;
		for (size_t i = 0; i < measured.size(); ++i)
		{
			if (measured[i].options.empty())
				grid_order.push_back(static_cast<int>(i));
			else
				control_order.push_back(static_cast<int>(i));
		}

		const font_metrics fm = measure_font_metrics();
		ImDrawList* list = ImGui::GetWindowDrawList();
		float y = start.y;

		if (!grid_order.empty())
		{
			const int grid_column_count = columns > 0
				? std::clamp(columns, 1, k_grid_max_columns)
				: choose_grid_columns(measured, grid_order, available);
			const float tile_width = (available - static_cast<float>(grid_column_count - 1) * k_grid_gap_x) /
				static_cast<float>(grid_column_count);
			const std::vector<grid_row> rows = build_grid_rows(measured, grid_order, grid_column_count,
				tile_width, fm);
			for (size_t r = 0; r < rows.size(); ++r)
			{
				const grid_row& row = rows[r];
				for (size_t c = 0; c < row.indices.size(); ++c)
				{
					layout_item& item = measured[static_cast<size_t>(row.indices[c])];
					const float x = start.x + static_cast<float>(c) * (tile_width + k_grid_gap_x);
					bool hovered = false;
					if (item.action)
					{
						hovered = draw_action_tile(list, item.target, item.title, item.suffix, x, y,
							tile_width, row.height, fm);
					}
					else
					{
						hovered = draw_toggle_tile(list, item.target, item.title, item.suffix, x, y,
							tile_width, row.height, fm).hovered;
					}
					update_row_tooltip(item.target, item.note, hovered);
				}
				y += row.height;
				if (r + 1 < rows.size()) y += k_grid_gap_y;
			}
		}

		if (!control_order.empty())
		{
			if (!grid_order.empty()) y += k_grid_block_gap;
			std::vector<control_entry> entries;
			build_control_entries(measured, control_order, entries);

			const int columns = available >= k_control_two_column_min ? 2 : 1;
			const float track = (available - static_cast<float>(columns - 1) * k_control_column_gap) /
				static_cast<float>(columns);
			size_t index = 0;
			bool first_section = true;
			while (index < entries.size())
			{
				if (!first_section) y += k_control_row_gap;
				first_section = false;

				if (control_entry_full_width(entries[index]))
				{
					const float height = control_entry_height(entries[index], available, fm);
					ImGui::PushID(static_cast<int>(index));
					draw_control_entry(entries[index], start.x, y, available, height, fm);
					ImGui::PopID();
					y += height;
					++index;
					continue;
				}

				size_t run_end = index;
				while (run_end < entries.size() && !control_entry_full_width(entries[run_end])) ++run_end;
				for (size_t row = index; row < run_end; row += static_cast<size_t>(columns))
				{
					if (row > index) y += k_control_row_gap;
					const size_t count = std::min(static_cast<size_t>(columns), run_end - row);
					float row_height = 0.0f;
					for (size_t c = 0; c < count; ++c)
					{
						row_height = std::max(row_height,
							control_entry_height(entries[row + c], track, fm));
					}
					for (size_t c = 0; c < count; ++c)
					{
						const float x = start.x + static_cast<float>(c) * (track + k_control_column_gap);
						ImGui::PushID(static_cast<int>(row + c));
						draw_control_entry(entries[row + c], x, y, track, row_height, fm);
						ImGui::PopID();
					}
					y += row_height;
				}
				index = run_end;
			}
		}

		ImGui::SetCursorScreenPos(ImVec2(start.x, y));
		ImGui::Dummy(ImVec2(1.0f, 0.0f));
	}
}
