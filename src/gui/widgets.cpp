#include "stdafx.hpp"
#include "gui/widgets.hpp"

#include "backend/command.hpp"
#include "gui/draw.hpp"
#include "gui/fonts.hpp"
#include "gui/theme.hpp"
#include "services/hotkeys.hpp"
#include "services/translation.hpp"

namespace
{
	constexpr float k_chip_width = 58.0f;
	constexpr float k_chip_height = 26.0f;
	constexpr float k_box = 18.0f;
	constexpr float k_box_gap = 10.0f;
	constexpr float k_tooltip_delay = 0.28f;

	const command* g_hover_row = nullptr;
	float g_hover_since = 0.0f;
	std::vector<command_option> g_options;

	void draw_tooltip(const char* detail, bool bindable = false)
	{
		if (detail == nullptr || detail[0] == '\0') return;

		ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(14.0f, 11.0f));
		ImGui::PushStyleColor(ImGuiCol_PopupBg, ImVec4(0.062f, 0.076f, 0.108f, 0.985f));
		ImGui::PushStyleColor(ImGuiCol_Border, theme::accent(0.32f));
		ImGui::PushStyleColor(ImGuiCol_Text, theme::vec4(draw::with_alpha(theme::text(), 0.92f)));

		if (ImGui::BeginTooltip())
		{
			fonts::push(fonts::k_small);
			ImGui::TextUnformatted(detail);
			if (bindable)
			{
				ImGui::Dummy(ImVec2(0.0f, 3.0f));
				ImGui::PushStyleColor(ImGuiCol_Text, theme::vec4(theme::dim()));
				ImGui::TextUnformatted(services::translation::tr("Right-click to bind a hotkey"));
				ImGui::PopStyleColor();
			}
			fonts::pop();

			ImGui::EndTooltip();
		}

		ImGui::PopStyleColor(3);
		ImGui::PopStyleVar();
	}

	void row_label(const char* text, float width)
	{
		const float start = ImGui::GetCursorPosX();

		ImGui::AlignTextToFramePadding();
		ImDrawList* list = ImGui::GetWindowDrawList();
		const ImVec2 origin = ImGui::GetCursorScreenPos();
		const float text_y = origin.y + ImGui::GetStyle().FramePadding.y;
		const float line_height = ImGui::GetTextLineHeight();

		list->PushClipRect(ImVec2(origin.x, text_y - 2.0f),
			ImVec2(origin.x + width - 10.0f, text_y + line_height + 3.0f), true);
		list->AddText(ImVec2(origin.x, text_y), draw::with_alpha(theme::text(), 0.82f), text);
		list->PopClipRect();
		ImGui::Dummy(ImVec2(width - 10.0f, line_height));

		ImGui::SameLine(0.0f, 0.0f);
		ImGui::SetCursorPosX(start + width);
	}

	bool slider_float_internal(const char* label, float* value, float min_value, float max_value,
		const char* format, float label_width, float widget_width)
	{
		ImGui::PushID(label);
		row_label(label, label_width);

		ImGui::SetNextItemWidth(widget_width > 0.0f ? widget_width : -1.0f);
		const bool changed = ImGui::SliderFloat("##value", value, min_value, max_value, format);

		ImGui::PopID();
		return changed;
	}

	bool slider_int_internal(const char* label, int* value, int min_value, int max_value, float label_width,
		float widget_width)
	{
		ImGui::PushID(label);
		row_label(label, label_width);

		ImGui::SetNextItemWidth(widget_width > 0.0f ? widget_width : -1.0f);
		const bool changed = ImGui::SliderInt("##value", value, min_value, max_value);

		ImGui::PopID();
		return changed;
	}

	bool text_input_internal(const char* label, char* buffer, size_t size, float label_width,
		float widget_width)
	{
		ImGui::PushID(label);
		row_label(label, label_width);

		ImGui::SetNextItemWidth(widget_width > 0.0f ? widget_width : -1.0f);
		const bool changed = ImGui::InputText("##value", buffer, size);

		ImGui::PopID();
		return changed;
	}
}

namespace widgets
{
	void reset()
	{
		g_hover_row = nullptr;
		g_hover_since = 0.0f;
		g_options.clear();
	}

	void section(const char* label)
	{
		ImGui::Dummy(ImVec2(0.0f, 4.0f));

		fonts::push(fonts::k_heading);

		const ImVec2 size = ImGui::CalcTextSize(label);
		const ImVec2 origin = ImGui::GetCursorScreenPos();
		ImDrawList* list = ImGui::GetWindowDrawList();
		const float right = origin.x + ImGui::GetContentRegionAvail().x;

		list->AddText(origin, theme::dim(), label);
		draw::fade_hline(list, origin.x + size.x + 12.0f, right, origin.y + size.y * 0.5f,
			theme::line(), 1.0f, 14, false);

		ImGui::Dummy(size);
		fonts::pop();

		ImGui::Dummy(ImVec2(0.0f, 2.0f));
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

		const ImVec2 text_size = ImGui::CalcTextSize(label);
		const float height = text_size.y > k_box + 6.0f ? text_size.y : k_box + 6.0f;
		const ImVec2 origin = ImGui::GetCursorScreenPos();

		const float available = ImGui::GetContentRegionAvail().x;
		const float limit = (max_width > 0.0f && max_width < available) ? max_width : available;
		const float needed = k_box + k_box_gap + text_size.x;
		const float hit_width = needed < limit ? needed : limit;

		ImGui::InvisibleButton("##hit", ImVec2(hit_width, height));

		const bool hovered = ImGui::IsItemHovered();
		bool changed = false;

		if (ImGui::IsItemClicked())
		{
			*value = !*value;
			changed = true;
		}

		ImDrawList* list = ImGui::GetWindowDrawList();
		const float center_y = origin.y + height * 0.5f;
		const ImVec2 box_min(origin.x, center_y - k_box * 0.5f);
		const ImVec2 box_max(box_min.x + k_box, box_min.y + k_box);

		if (*value)
		{
			draw::glow_rect(list, box_min, box_max, theme::accent(), 4.0f, 0.8f, 3);
		}

		list->AddRectFilled(box_min, box_max, *value ? theme::accent() : IM_COL32(0, 0, 0, 110), 4.0f);
		list->AddRect(box_min, box_max,
			*value ? theme::accent() : (hovered ? theme::accent(0.75f) : IM_COL32(255, 255, 255, 58)),
			4.0f, 0, 1.4f);

		if (*value)
		{
			const ImU32 tick = IM_COL32(8, 16, 24, 255);
			list->AddLine(ImVec2(box_min.x + 4.0f, center_y + 0.8f), ImVec2(box_min.x + 7.4f, center_y + 4.4f), tick, 2.2f);
			list->AddLine(ImVec2(box_min.x + 7.4f, center_y + 4.4f), ImVec2(box_min.x + 14.2f, center_y - 4.2f), tick, 2.2f);
		}

		const ImU32 text_color = (*value || hovered) ? theme::text() : IM_COL32(182, 192, 210, 255);
		if (needed > limit)
		{
			list->PushClipRect(ImVec2(box_max.x + k_box_gap, origin.y),
				ImVec2(origin.x + limit, origin.y + height), true);
			list->AddText(ImVec2(box_max.x + k_box_gap, center_y - text_size.y * 0.5f), text_color, label);
			list->PopClipRect();
		}
		else
		{
			list->AddText(ImVec2(box_max.x + k_box_gap, center_y - text_size.y * 0.5f), text_color, label);
		}

		ImGui::PopID();
		return changed;
	}

	bool slider_float(const char* label, float* value, float min_value, float max_value,
		const char* format, float label_width, float widget_width)
	{
		return slider_float_internal(label, value, min_value, max_value, format, label_width, widget_width);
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
		if (primary)
		{
			ImGui::PushStyleColor(ImGuiCol_Button, theme::vec4(theme::accent(0.22f)));
			ImGui::PushStyleColor(ImGuiCol_ButtonHovered, theme::vec4(theme::accent(0.34f)));
			ImGui::PushStyleColor(ImGuiCol_ButtonActive, theme::vec4(theme::accent(0.44f)));
		}

		fonts::push(fonts::k_label);
		const bool pressed = ImGui::Button(text, ImVec2(width, 36.0f));
		fonts::pop();

		if (primary)
		{
			ImGui::PopStyleColor(3);
		}

		return pressed;
	}

	namespace
	{
		constexpr float k_row_height = 36.0f;
		constexpr float k_subrow_gap = 4.0f;
		constexpr float k_field_gap = 10.0f;
		constexpr float k_chip_gap = 8.0f;
		constexpr float k_tile_pad = 12.0f;
		constexpr float k_button_pad = 32.0f;
		constexpr float k_button_min = 104.0f;
		constexpr float k_control_gap = 16.0f;
		constexpr float k_control_row_gap = 8.0f;
		constexpr float k_control_title_min = 160.0f;
		constexpr float k_control_title_ratio = 0.42f;
		constexpr float k_grid_gap_x = 16.0f;
		constexpr float k_grid_gap_y = 8.0f;
		constexpr float k_grid_block_gap = 16.0f;
		constexpr int k_grid_max_cols = 5;
		constexpr float k_grid_min_track = 150.0f;
		constexpr int k_grid_max_lines = 2;
		constexpr float k_pill_pad = 10.0f;
		constexpr float k_pill_gap = 8.0f;
		constexpr float k_pill_height = 28.0f;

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
			float button_width = 0.0f;
			std::vector<layout_option> options;
		};

		struct control_entry
		{
			command* target = nullptr;
			const char* title = nullptr;
			const char* note = nullptr;
			const char* suffix = nullptr;
			bool action = false;
			bool group = false;
			bool has_field = false;
			float title_width = 0.0f;
			float suffix_width = 0.0f;
			float button_width = 0.0f;
			layout_option field;
			std::vector<layout_option> pills;
			std::vector<layout_option> fields;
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

		struct text_line
		{
			const char* begin = nullptr;
			const char* end = nullptr;
		};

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

		struct font_metrics
		{
			float label_line_height = 0.0f;
			float small_line_height = 0.0f;
		};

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

		float title_header_height(int title_lines, int suffix_lines, const font_metrics& metrics)
		{
			float height = k_row_height +
				static_cast<float>(std::max(0, title_lines - 1)) * (metrics.label_line_height + 2.0f);
			if (suffix_lines > 0)
				height += static_cast<float>(suffix_lines) * (metrics.small_line_height + 2.0f);
			return height;
		}

		bool has_bound_chip(const command* target)
		{
			return target != nullptr &&
				(target->toggle_key() != 0 || services::hotkeys::is_binding(target));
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
				if (item.action)
					item.button_width = std::max(item.title_width + k_button_pad, k_button_min);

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

		float grid_text_width(const layout_item& item, float track)
		{
			const float reserve = !item.action && has_bound_chip(item.target)
				? k_chip_gap + k_chip_width : 0.0f;
			return std::max(1.0f, track - 2.0f * k_tile_pad - reserve);
		}

		int choose_grid_columns(const std::vector<layout_item>& items, const std::vector<int>& order,
			float available)
		{
			const int limit = std::clamp(static_cast<int>(std::floor(
				(available + k_grid_gap_x) / (k_grid_min_track + k_grid_gap_x))), 1, k_grid_max_cols);
			int columns = 1;
			for (int candidate = limit; candidate >= 1; --candidate)
			{
				const float track = (available - static_cast<float>(candidate - 1) * k_grid_gap_x) /
					static_cast<float>(candidate);
				bool fits = true;
				for (int index : order)
				{
					const float width = grid_text_width(items[index], track);
					if (width < 32.0f || wrap_line_count(fonts::k_label, items[index].title, width) > k_grid_max_lines)
					{
						fits = false;
						break;
					}
				}
				if (fits)
				{
					columns = candidate;
					break;
				}
			}

			const int count = static_cast<int>(order.size());
			while (columns > 2 && count > columns && count % columns == 1 && count % (columns - 1) != 1)
				--columns;
			return columns;
		}

		struct grid_metrics
		{
			int columns = 1;
			int max_title_lines = 1;
			int max_suffix_lines = 0;
			float track = 0.0f;
			float row_height = k_row_height;
		};

		grid_metrics build_grid_metrics(const std::vector<layout_item>& items,
			const std::vector<int>& order, int columns, float available, bool tag_category,
			const font_metrics& fonts_metrics)
		{
			grid_metrics metrics;
			metrics.columns = std::max(1, columns);
			metrics.track = (available - static_cast<float>(metrics.columns - 1) * k_grid_gap_x) /
				static_cast<float>(metrics.columns);
			for (int index : order)
			{
				const layout_item& item = items[index];
				const float width = grid_text_width(item, metrics.track);
				metrics.max_title_lines = std::max(metrics.max_title_lines,
					wrap_line_count(fonts::k_label, item.title, width));
				if (tag_category && item.suffix != nullptr)
					metrics.max_suffix_lines = std::max(metrics.max_suffix_lines,
						wrap_line_count(fonts::k_small, item.suffix, width));
			}
			metrics.row_height = title_header_height(metrics.max_title_lines, metrics.max_suffix_lines,
				fonts_metrics);
			return metrics;
		}

		void append_field_row(std::vector<control_entry>& entries, const layout_item& item,
			const char* title, float title_width, const layout_option& option)
		{
			control_entry entry;
			entry.target = item.target;
			entry.title = title;
			entry.note = item.note;
			entry.suffix = item.suffix;
			entry.title_width = title_width;
			entry.suffix_width = item.suffix_width;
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
					entry.suffix = item.suffix;
					entry.action = true;
					entry.title_width = item.title_width;
					entry.suffix_width = item.suffix_width;
					entry.button_width = item.button_width;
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

				if (!booleans.empty())
				{
					control_entry group;
					group.target = item.target;
					group.title = item.title;
					group.note = item.note;
					group.suffix = item.suffix;
					group.group = true;
					group.title_width = item.title_width;
					group.suffix_width = item.suffix_width;
					for (const layout_option* option : booleans)
						group.pills.push_back(*option);
					entries.push_back(std::move(group));
				}

				if (booleans.empty() && values.size() == 1)
				{
					append_field_row(entries, item, item.title, item.title_width, *values[0]);
					continue;
				}

				for (const layout_option* option : values)
				{
					const bool named = option->text != nullptr && option->text[0] != '\0';
					const char* title = named ? option->text : item.title;
					const float width = named ? measure_text(fonts::k_label, title).x : item.title_width;
					append_field_row(entries, item, title, width, *option);
				}
			}
		}

		float control_title_width(const std::vector<control_entry>& entries, float available)
		{
			float needed = 0.0f;
			for (const control_entry& entry : entries)
				needed = std::max(needed, entry.action ? entry.button_width : entry.title_width);
			const float cap = std::max(k_control_title_min, available * k_control_title_ratio);
			return std::clamp(needed + k_tile_pad + k_control_gap, k_control_title_min, cap);
		}

		float action_label_width(const std::vector<control_entry>& entries)
		{
			float width = 0.0f;
			for (const control_entry& entry : entries)
			{
				if (!entry.action) continue;
				for (const layout_option& option : entry.fields)
				{
					if (option.kind == option_kind::boolean) continue;
					if (option.text != nullptr && option.text[0] != '\0')
						width = std::max(width, option.label_width);
				}
			}
			return width;
		}

		int layout_pills(const std::vector<layout_option>& pills, float width,
			std::vector<int>* rows, std::vector<float>* offsets)
		{
			if (rows != nullptr) rows->assign(pills.size(), 0);
			if (offsets != nullptr) offsets->assign(pills.size(), 0.0f);
			if (pills.empty()) return 0;

			int line = 0;
			float used = 0.0f;
			for (size_t i = 0; i < pills.size(); ++i)
			{
				const float pill_width = pills[i].label_width + 2.0f * k_pill_pad;
				if (used > 0.0f && used + pill_width > width + 0.5f)
				{
					++line;
					used = 0.0f;
				}
				if (rows != nullptr) (*rows)[i] = line;
				if (offsets != nullptr) (*offsets)[i] = used;
				used += pill_width + k_pill_gap;
			}
			return line + 1;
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

		void draw_toggle_surface(ImDrawList* list, const ImVec2& min, const ImVec2& max,
			bool enabled, bool hovered, bool strong)
		{
			const float rounding = 8.0f;
			if (enabled)
			{
				const float fill = strong ? (hovered ? 0.27f : 0.20f) : (hovered ? 0.18f : 0.13f);
				const float border = strong ? (hovered ? 0.82f : 0.62f) : (hovered ? 0.70f : 0.50f);
				if (strong) draw::glow_rect(list, min, max, theme::accent(), rounding, 0.45f, 2);
				list->AddRectFilled(min, max, theme::accent(fill), rounding);
				list->AddRect(min, max, theme::accent(border), rounding, 0, 1.2f);
				return;
			}

			const int fill_alpha = strong ? (hovered ? 18 : 11) : (hovered ? 17 : 9);
			const int border_alpha = strong ? 18 : 14;
			list->AddRectFilled(min, max, IM_COL32(255, 255, 255, fill_alpha), rounding);
			list->AddRect(min, max,
				hovered ? theme::accent(strong ? 0.45f : 0.38f) : IM_COL32(255, 255, 255, border_alpha),
				rounding, 0, 1.0f);
		}

		void draw_pill_surface(ImDrawList* list, const ImVec2& min, const ImVec2& max,
			bool enabled, bool hovered)
		{
			const float rounding = 6.0f;
			list->AddRectFilled(min, max, enabled
				? theme::accent(hovered ? 0.30f : 0.22f)
				: (hovered ? IM_COL32(255, 255, 255, 22) : IM_COL32(255, 255, 255, 11)), rounding);
			list->AddRect(min, max, enabled
				? theme::accent(hovered ? 0.85f : 0.62f)
				: (hovered ? theme::accent(0.45f) : IM_COL32(255, 255, 255, 20)), rounding, 0, 1.0f);
		}

		int format_decimals(const char* format)
		{
			if (format == nullptr) return 2;
			const char* dot = std::strchr(format, '.');
			if (dot == nullptr) return 0;
			int decimals = 0;
			for (const char* p = dot + 1; *p >= '0' && *p <= '9'; ++p)
				decimals = decimals * 10 + (*p - '0');
			return decimals;
		}

		void nudge_option(layout_option& option, int direction)
		{
			if (option.kind == option_kind::float_slider)
			{
				const float step = std::pow(10.0f,
					-static_cast<float>(format_decimals(option.value.m_format)));
				float& value = *option.value.m_float_value;
				value = std::round(value / step + static_cast<float>(direction)) * step;
				value = std::clamp(value, option.value.m_min_value, option.value.m_max_value);
				return;
			}

			if (option.kind == option_kind::int_slider)
			{
				int& value = *option.value.m_int_value;
				const int low = static_cast<int>(option.value.m_min_value);
				const int high = static_cast<int>(option.value.m_max_value);
				value = std::clamp(value + direction, low, high);
			}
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
			nudge_option(option, increase ? 1 : -1);
		}

		void draw_option_field(layout_option& option, float x, float y, float width, bool row_hovered)
		{
			fonts::push(fonts::k_small);
			ImGui::SetCursorScreenPos(ImVec2(x, y));
			ImGui::SetNextItemWidth(width);
			bool active = false;
			bool hovered = false;
			if (option.kind == option_kind::float_slider)
			{
				ImGui::PushItemFlag(ImGuiItemFlags_NoNav, true);
				ImGui::SliderFloat("##value", option.value.m_float_value, option.value.m_min_value,
					option.value.m_max_value, option.value.m_format,
					ImGuiSliderFlags_NoInput);
				active = ImGui::IsItemActive();
				hovered = ImGui::IsItemHovered();
				ImGui::PopItemFlag();
			}
			else if (option.kind == option_kind::int_slider)
			{
				ImGui::PushItemFlag(ImGuiItemFlags_NoNav, true);
				ImGui::SliderInt("##value", option.value.m_int_value,
					static_cast<int>(option.value.m_min_value),
					static_cast<int>(option.value.m_max_value), "%d",
					ImGuiSliderFlags_NoInput);
				active = ImGui::IsItemActive();
				hovered = ImGui::IsItemHovered();
				ImGui::PopItemFlag();
			}
			else if (option.kind == option_kind::text)
			{
				ImGui::InputText("##value", option.value.m_text_buffer, option.value.m_text_size);
				active = ImGui::IsItemActive();
				hovered = ImGui::IsItemHovered();
			}
			fonts::pop();
			apply_field_keys(option, active, hovered, row_hovered);
		}

		bool draw_key_chip(command* target, float x, float row_y, bool hovered)
		{
			if (!has_bound_chip(target)) return false;

			const bool binding = services::hotkeys::is_binding(target);
			const float chip_y = row_y + (k_row_height - k_chip_height) * 0.5f;
			const int key = target->toggle_key();
			const char* text = binding ? "..." : (key != 0 ? services::hotkeys::key_name(key)
				: services::translation::tr("Bind"));
			const bool bound = (key != 0) || binding;

			ImGui::SetCursorScreenPos(ImVec2(x, chip_y));
			ImGui::PushID("key");
			fonts::push(fonts::k_small);
			const ImVec2 text_size = ImGui::CalcTextSize(text);
			fonts::pop();

			const ImVec2 origin = ImGui::GetCursorScreenPos();
			ImGui::InvisibleButton("##chip", ImVec2(k_chip_width, k_chip_height));
			const bool chip_hovered = ImGui::IsItemHovered();

			if (bound || hovered || chip_hovered)
			{
				ImDrawList* list = ImGui::GetWindowDrawList();
				const ImVec2 max(origin.x + k_chip_width, origin.y + k_chip_height);

				list->AddRectFilled(origin, max,
					bound ? theme::accent(0.18f) : IM_COL32(255, 255, 255, 10), 6.0f);
				list->AddRect(origin, max, bound ? theme::accent(0.55f) : theme::line(), 6.0f, 0, 1.0f);

				fonts::push(fonts::k_small);
				list->AddText(ImVec2(origin.x + (k_chip_width - text_size.x) * 0.5f,
						origin.y + (k_chip_height - text_size.y) * 0.5f),
					bound ? theme::text() : theme::dim(), text);
				fonts::pop();
			}

			if (ImGui::IsItemClicked(ImGuiMouseButton_Left))
			{
				services::hotkeys::begin_bind(target);
			}
			else if (ImGui::IsItemClicked(ImGuiMouseButton_Right))
			{
				target->set_toggle_key(0);
			}
			else if (chip_hovered)
			{
				ImGui::SetTooltip("%s", services::translation::tr("Click to bind, right click to clear"));
			}
			ImGui::PopID();
			return chip_hovered;
		}

		void update_row_tooltip(const command* target, const char* note, bool hovered,
			bool chip_hovered, bool bindable)
		{
			if (hovered && !chip_hovered && !ImGui::IsAnyItemActive())
			{
				const float now = static_cast<float>(ImGui::GetTime());
				if (g_hover_row != target)
				{
					g_hover_row = target;
					g_hover_since = now;
				}
				else if (now - g_hover_since >= k_tooltip_delay)
				{
					draw_tooltip(note, bindable);
				}
			}
			else if (g_hover_row == target)
			{
				g_hover_row = nullptr;
			}
		}

		void draw_grid_toggle(layout_item& item, float x, float row_y, const grid_metrics& metrics,
			const font_metrics& fm)
		{
			ImDrawList* list = ImGui::GetWindowDrawList();
			const bool has_chip = has_bound_chip(item.target);
			const float hit_width = std::max(1.0f,
				metrics.track - (has_chip ? k_tile_pad + k_chip_gap + k_chip_width : 0.0f));
			const ImVec2 rect_min(x, row_y);
			const ImVec2 rect_max(x + metrics.track, row_y + metrics.row_height);
			const bool hovered = ImGui::IsMouseHoveringRect(rect_min, rect_max, true);

			ImGui::PushID(item.target);
			ImGui::SetCursorScreenPos(rect_min);
			ImGui::InvisibleButton("##toggle", ImVec2(hit_width, metrics.row_height));
			bool& enabled = item.target->is_enabled();
			if (ImGui::IsItemClicked(ImGuiMouseButton_Left)) enabled = !enabled;
			if (ImGui::IsItemClicked(ImGuiMouseButton_Right)) services::hotkeys::begin_bind(item.target);

			draw_toggle_surface(list, rect_min, rect_max, enabled, hovered, true);

			const float label_x = x + k_tile_pad;
			const float text_width = grid_text_width(item, metrics.track);
			fonts::push(fonts::k_label);
			ImFont* label_font = ImGui::GetFont();
			const float label_size = ImGui::GetFontSize();
			const std::vector<text_line> lines = wrap_text_lines(label_font, label_size, item.title,
				text_width);
			fonts::pop();

			std::vector<text_line> suffix_lines;
			ImFont* small_font = nullptr;
			float small_size = 0.0f;
			if (item.suffix != nullptr)
			{
				fonts::push(fonts::k_small);
				small_font = ImGui::GetFont();
				small_size = ImGui::GetFontSize();
				suffix_lines = wrap_text_lines(small_font, small_size, item.suffix, text_width);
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

			float text_y = row_y + (metrics.row_height - content_height) * 0.5f;
			const ImU32 text_color = (enabled || hovered) ? theme::text() : IM_COL32(182, 192, 210, 255);
			draw_text_lines(list, label_font, label_size, lines, label_x, text_y, fm.label_line_height,
				2.0f, text_color, false, 0.0f);
			if (suffix_count > 0)
			{
				text_y += static_cast<float>(title_count) * fm.label_line_height +
					static_cast<float>(std::max(0, title_count - 1)) * 2.0f + 2.0f;
				draw_text_lines(list, small_font, small_size, suffix_lines, label_x, text_y,
					fm.small_line_height, 2.0f, theme::dim(), false, 0.0f);
			}

			bool chip_hovered = false;
			if (has_chip)
				chip_hovered = draw_key_chip(item.target,
					x + metrics.track - k_tile_pad - k_chip_width, row_y, hovered);
			update_row_tooltip(item.target, item.note, hovered, chip_hovered, true);
			ImGui::PopID();
		}

		void draw_grid_action(layout_item& item, float x, float row_y, const grid_metrics& metrics,
			const font_metrics& fm)
		{
			ImDrawList* list = ImGui::GetWindowDrawList();
			ImGui::PushID(item.target);
			ImGui::SetCursorScreenPos(ImVec2(x, row_y));
			const bool pressed = ImGui::InvisibleButton("##action", ImVec2(metrics.track, metrics.row_height));
			const bool hovered = ImGui::IsItemHovered();
			const bool held = ImGui::IsItemActive();

			ImGuiStyle& style = ImGui::GetStyle();
			const ImU32 background = ImGui::GetColorU32(
				held ? ImGuiCol_ButtonActive : (hovered ? ImGuiCol_ButtonHovered : ImGuiCol_Button));
			const ImVec2 rect_min(x, row_y);
			const ImVec2 rect_max(x + metrics.track, row_y + metrics.row_height);
			list->AddRectFilled(rect_min, rect_max, background, style.FrameRounding);
			if (hovered)
				list->AddRect(rect_min, rect_max, theme::accent(0.40f), style.FrameRounding, 0, 1.0f);

			const float text_width = grid_text_width(item, metrics.track);
			fonts::push(fonts::k_label);
			ImFont* label_font = ImGui::GetFont();
			const float label_size = ImGui::GetFontSize();
			const std::vector<text_line> title_lines = wrap_text_lines(label_font, label_size, item.title,
				text_width);
			fonts::pop();

			std::vector<text_line> suffix_lines;
			ImFont* small_font = nullptr;
			float small_size = 0.0f;
			if (item.suffix != nullptr)
			{
				fonts::push(fonts::k_small);
				small_font = ImGui::GetFont();
				small_size = ImGui::GetFontSize();
				suffix_lines = wrap_text_lines(small_font, small_size, item.suffix, text_width);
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

			float text_y = row_y + (metrics.row_height - content_height) * 0.5f;
			const ImU32 text_color = ImGui::GetColorU32(ImGuiCol_Text);
			draw_text_lines(list, label_font, label_size, title_lines, x + k_tile_pad, text_y,
				fm.label_line_height, 2.0f, text_color, true, text_width);
			if (suffix_count > 0)
			{
				text_y += static_cast<float>(title_count) * fm.label_line_height +
					static_cast<float>(std::max(0, title_count - 1)) * 2.0f + 2.0f;
				draw_text_lines(list, small_font, small_size, suffix_lines, x + k_tile_pad, text_y,
					fm.small_line_height, 2.0f, theme::dim(), true, text_width);
			}

			if (pressed) registry::request_action(item.target);
			update_row_tooltip(item.target, item.note, hovered, false, false);
			ImGui::PopID();
		}

		float draw_control_entry(control_entry& entry, float x, float y, float available,
			float title_col, float label_col, const font_metrics& fm)
		{
			const bool has_chip = !entry.action && has_bound_chip(entry.target);
			const float reserve = has_chip ? k_chip_gap + k_chip_width : 0.0f;
			const float title_text_width = std::max(1.0f, title_col - k_tile_pad - k_control_gap);
			const float controls_x = x + title_col;
			const float controls_width = std::max(64.0f, available - title_col - k_tile_pad - reserve);
			const int title_count = entry.action ? 1
				: wrap_line_count(fonts::k_label, entry.title, title_text_width);
			const int suffix_count = entry.suffix != nullptr
				? wrap_line_count(fonts::k_small, entry.suffix, title_text_width)
				: 0;
			const float header_height = title_header_height(title_count, suffix_count, fm);
			ImDrawList* list = ImGui::GetWindowDrawList();

			if (entry.action)
			{
				const float fields_height = entry.fields.empty() ? 0.0f
					: static_cast<float>(entry.fields.size()) * k_row_height +
					static_cast<float>(entry.fields.size() - 1) * k_subrow_gap;
				const float height = std::max(header_height, fields_height);
				const float button_width = std::min(entry.button_width, std::max(64.0f, title_col - k_tile_pad));

				ImGui::SetCursorScreenPos(ImVec2(x, y));
				if (button(entry.title, false, button_width)) registry::request_action(entry.target);

				if (entry.suffix != nullptr)
				{
					fonts::push(fonts::k_small);
					ImFont* small_font = ImGui::GetFont();
					const float small_size = ImGui::GetFontSize();
					const std::vector<text_line> suffix_lines = wrap_text_lines(small_font, small_size,
						entry.suffix, title_text_width);
					fonts::pop();
					const float suffix_y = y + title_header_height(1, 0, fm) + 2.0f;
					draw_text_lines(list, small_font, small_size, suffix_lines, x, suffix_y,
						fm.small_line_height, 2.0f, theme::dim(), false, 0.0f);
				}

				for (size_t i = 0; i < entry.fields.size(); ++i)
				{
					layout_option& option = entry.fields[i];
					const float field_y = y + static_cast<float>(i) * (k_row_height + k_subrow_gap);
					const bool labeled = option.kind != option_kind::boolean &&
						option.text != nullptr && option.text[0] != '\0' && label_col > 0.0f;
					const float label_offset = labeled ? label_col + k_field_gap : 0.0f;
					if (labeled)
					{
						fonts::push(fonts::k_small);
						list->AddText(ImVec2(controls_x,
								field_y + (k_row_height - ImGui::GetTextLineHeight()) * 0.5f),
							draw::with_alpha(theme::text(), 0.72f), option.text);
						fonts::pop();
					}
					ImGui::PushID(static_cast<int>(i));
					if (option.kind != option_kind::boolean)
					{
						const float frame_y = field_y + (k_row_height - ImGui::GetFrameHeight()) * 0.5f;
						draw_option_field(option, controls_x + label_offset, frame_y,
							std::max(64.0f, controls_width - label_offset), false);
					}
					ImGui::PopID();
				}

				const ImVec2 rect_min(x, y);
				const ImVec2 rect_max(x + available, y + height);
				const bool hovered = ImGui::IsMouseHoveringRect(rect_min, rect_max, true);
				update_row_tooltip(entry.target, entry.note, hovered, false, false);
				return height;
			}

			std::vector<int> pill_rows;
			std::vector<float> pill_offsets;
			const int pill_line_count = entry.group
				? layout_pills(entry.pills, controls_width, &pill_rows, &pill_offsets) : 0;
			const float pills_height = pill_line_count == 0 ? 0.0f
				: static_cast<float>(pill_line_count) * k_pill_height +
				static_cast<float>(pill_line_count - 1) * k_pill_gap;
			const float height = std::max(header_height, pills_height);
			const ImVec2 rect_min(x, y);
			const ImVec2 rect_max(x + available, y + height);
			const bool hovered = ImGui::IsMouseHoveringRect(rect_min, rect_max, true);

			ImGui::SetCursorScreenPos(rect_min);
			ImGui::InvisibleButton("##row_toggle", ImVec2(std::max(1.0f, title_col), height));
			bool& enabled = entry.target->is_enabled();
			if (ImGui::IsItemClicked(ImGuiMouseButton_Left)) enabled = !enabled;
			if (ImGui::IsItemClicked(ImGuiMouseButton_Right)) services::hotkeys::begin_bind(entry.target);

			draw_toggle_surface(list, rect_min, rect_max, enabled, hovered, false);

			fonts::push(fonts::k_label);
			ImFont* label_font = ImGui::GetFont();
			const float label_size = ImGui::GetFontSize();
			const std::vector<text_line> lines = wrap_text_lines(label_font, label_size, entry.title,
				title_text_width);
			fonts::pop();

			std::vector<text_line> suffix_lines;
			ImFont* small_font = nullptr;
			float small_size = 0.0f;
			if (entry.suffix != nullptr)
			{
				fonts::push(fonts::k_small);
				small_font = ImGui::GetFont();
				small_size = ImGui::GetFontSize();
				suffix_lines = wrap_text_lines(small_font, small_size, entry.suffix, title_text_width);
				fonts::pop();
			}

			const int line_count = static_cast<int>(lines.size());
			const int suffix_line_count = static_cast<int>(suffix_lines.size());
			float content_height = static_cast<float>(line_count) * fm.label_line_height +
				static_cast<float>(std::max(0, line_count - 1)) * 2.0f;
			if (suffix_line_count > 0)
			{
				content_height += 2.0f + static_cast<float>(suffix_line_count) * fm.small_line_height +
					static_cast<float>(suffix_line_count - 1) * 2.0f;
			}

			float text_y = y + (height - content_height) * 0.5f;
			const ImU32 text_color = (enabled || hovered) ? theme::text() : IM_COL32(182, 192, 210, 255);
			draw_text_lines(list, label_font, label_size, lines, x + k_tile_pad, text_y,
				fm.label_line_height, 2.0f, text_color, false, 0.0f);
			if (suffix_line_count > 0)
			{
				text_y += static_cast<float>(line_count) * fm.label_line_height +
					static_cast<float>(std::max(0, line_count - 1)) * 2.0f + 2.0f;
				draw_text_lines(list, small_font, small_size, suffix_lines, x + k_tile_pad, text_y,
					fm.small_line_height, 2.0f, theme::dim(), false, 0.0f);
			}

			if (entry.has_field)
			{
				const float frame_y = y + (height - ImGui::GetFrameHeight()) * 0.5f;
				draw_option_field(entry.field, controls_x, frame_y, controls_width, hovered);
			}

			if (entry.group)
			{
				const float pills_top = y + (height - pills_height) * 0.5f;
				for (size_t i = 0; i < entry.pills.size(); ++i)
				{
					layout_option& pill = entry.pills[i];
					const float pill_width = pill.label_width + 2.0f * k_pill_pad;
					const float px = controls_x + pill_offsets[i];
					const float py = pills_top + static_cast<float>(pill_rows[i]) * (k_pill_height + k_pill_gap);
					ImGui::PushID(static_cast<int>(i));
					ImGui::SetCursorScreenPos(ImVec2(px, py));
					ImGui::InvisibleButton("##pill", ImVec2(pill_width, k_pill_height));
					const bool pill_hovered = ImGui::IsItemHovered();
					bool& on = *pill.value.m_bool_value;
					if (ImGui::IsItemClicked()) on = !on;
					draw_pill_surface(list, ImVec2(px, py), ImVec2(px + pill_width, py + k_pill_height),
						on, pill_hovered);
					fonts::push(fonts::k_small);
					list->AddText(ImVec2(px + k_pill_pad, py + (k_pill_height - ImGui::GetTextLineHeight()) * 0.5f),
						(on || pill_hovered) ? theme::text() : IM_COL32(182, 192, 210, 255), pill.text);
					fonts::pop();
					ImGui::PopID();
				}
			}

			bool chip_hovered = false;
			if (has_chip)
				chip_hovered = draw_key_chip(entry.target,
					x + available - k_tile_pad - k_chip_width, y, hovered);
			update_row_tooltip(entry.target, entry.note, hovered, chip_hovered, true);
			return height;
		}
	}

	void command_flow(const std::vector<command*>& items, bool tag_category)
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
		float y = start.y;
		if (!grid_order.empty())
		{
			const int columns = choose_grid_columns(measured, grid_order, available);
			const grid_metrics metrics = build_grid_metrics(measured, grid_order, columns, available,
				tag_category, fm);
			const int count = static_cast<int>(grid_order.size());
			const int rows = (count + metrics.columns - 1) / metrics.columns;
			for (int row = 0; row < rows; ++row)
			{
				const int first = row * metrics.columns;
				const int last = std::min(first + metrics.columns, count);
				for (int i = first; i < last; ++i)
				{
					const float x = start.x + static_cast<float>(i - first) * (metrics.track + k_grid_gap_x);
					layout_item& item = measured[grid_order[i]];
					if (item.action)
						draw_grid_action(item, x, y, metrics, fm);
					else
						draw_grid_toggle(item, x, y, metrics, fm);
				}
				y += metrics.row_height;
				if (row + 1 < rows) y += k_grid_gap_y;
			}
		}

		if (!control_order.empty())
		{
			if (!grid_order.empty()) y += k_grid_block_gap;
			std::vector<control_entry> entries;
			build_control_entries(measured, control_order, entries);
			const float title_col = control_title_width(entries, available);
			const float label_col = action_label_width(entries);
			for (size_t i = 0; i < entries.size(); ++i)
			{
				if (i > 0) y += k_control_row_gap;
				ImGui::PushID(static_cast<int>(i));
				y += draw_control_entry(entries[i], start.x, y, available, title_col, label_col, fm);
				ImGui::PopID();
			}
		}

		ImGui::SetCursorScreenPos(ImVec2(start.x, y));
		ImGui::Dummy(ImVec2(1.0f, 0.0f));
	}
}
