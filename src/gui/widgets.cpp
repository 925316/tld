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
	constexpr float k_indent = 28.0f;
	constexpr float k_box = 18.0f;
	constexpr float k_box_gap = 10.0f;
	constexpr float k_tooltip_delay = 0.28f;

	const command* g_hover_row = nullptr;
	float g_hover_since = 0.0f;
	std::vector<command_option> g_options;

	void draw_tooltip(const char* detail)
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
		constexpr float k_item_gap = 26.0f;
		constexpr float k_row_gap = 6.0f;
		constexpr float k_subrow_gap = 4.0f;
		constexpr float k_slider_width = 132.0f;
		constexpr float k_input_width = 178.0f;
		constexpr float k_field_gap = 10.0f;
		constexpr float k_block_gap = 14.0f;
		constexpr float k_chip_gap = 12.0f;
		constexpr float k_suffix_gap = 8.0f;
		constexpr float k_button_pad = 32.0f;
		constexpr float k_button_min = 104.0f;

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
			bool show_label = false;
			float label_width = 0.0f;
			float base_width = 0.0f;
			float final_width = 0.0f;
		};

		struct nested_row
		{
			std::vector<int> indices;
		};

		struct layout_item
		{
			command* target = nullptr;
			const char* title = nullptr;
			const char* note = nullptr;
			const char* suffix = nullptr;
			bool action = false;
			bool wrapped = false;
			float title_width = 0.0f;
			float suffix_width = 0.0f;
			float title_block_width = 0.0f;
			float button_width = 0.0f;
			float base_width = 0.0f;
			float final_width = 0.0f;
			float height = k_row_height;
			std::vector<layout_option> options;
			std::vector<nested_row> nested;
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

		void pack_nested(layout_item& item, float available)
		{
			item.final_width = available;
			if (item.options.empty()) return;

			const float inner = std::max(64.0f, available - (item.action ? 0.0f : k_indent));
			std::vector<float> used;
			for (size_t i = 0; i < item.options.size(); ++i)
			{
				const float width = item.options[i].base_width;
				if (item.nested.empty() || used.back() + k_block_gap + width > inner + 0.5f)
				{
					item.nested.push_back(nested_row{});
					used.push_back(width);
				}
				else
				{
					used.back() += k_block_gap + width;
				}
				item.nested.back().indices.push_back(static_cast<int>(i));
			}

			for (size_t r = 0; r < item.nested.size(); ++r)
			{
				const nested_row& row = item.nested[r];
				if (used[r] > inner)
				{
					for (int index : row.indices)
						item.options[index].final_width = inner;
					continue;
				}

				int flexible = 0;
				for (int index : row.indices)
					if (item.options[index].kind != option_kind::boolean) ++flexible;
				if (flexible == 0) continue;

				const float share = (inner - used[r]) / static_cast<float>(flexible);
				for (int index : row.indices)
					if (item.options[index].kind != option_kind::boolean)
						item.options[index].final_width += share;
			}

			const size_t rows = item.nested.size();
			item.height = k_row_height + k_subrow_gap + static_cast<float>(rows) * k_row_height +
				static_cast<float>(rows - 1) * k_subrow_gap;
		}

		std::vector<layout_item> measure_items(const std::vector<command*>& source, bool tag_category,
			float available)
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
				{
					item.button_width = std::max(item.title_width + k_button_pad, k_button_min);
					item.title_block_width = item.button_width;
				}
				else
				{
					item.title_block_width = k_box + k_box_gap + item.title_width;
				}

				std::vector<command_option> raw;
				target->collect_options(raw);
				const bool only = raw.size() == 1;
				item.options.reserve(raw.size());
				for (const command_option& option : raw)
				{
					layout_option laid;
					laid.value = option;
					laid.kind = kind_of(option);
					laid.text = services::translation::tr(option.m_label != nullptr ? option.m_label : "");

					if (laid.kind == option_kind::boolean)
					{
						laid.base_width = k_box + k_box_gap + measure_text(fonts::k_small, laid.text).x;
					}
					else
					{
						const bool hidden = option.m_label == nullptr || option.m_label[0] == '\0' ||
							(only && std::strcmp(option.m_label, "Value") == 0);
						laid.show_label = !hidden;
						laid.label_width = laid.show_label ? measure_text(fonts::k_small, laid.text).x : 0.0f;
						const float control = laid.kind == option_kind::text ? k_input_width : k_slider_width;
						laid.base_width = control + (laid.show_label ? laid.label_width + k_field_gap : 0.0f);
					}
					laid.final_width = laid.base_width;
					item.options.push_back(laid);
				}

				float options_width = 0.0f;
				for (size_t i = 0; i < item.options.size(); ++i)
					options_width += (i == 0 ? 0.0f : k_block_gap) + item.options[i].base_width;
				if (!item.options.empty()) options_width += k_block_gap;

				const float suffix_extra = item.suffix != nullptr ? k_suffix_gap + item.suffix_width : 0.0f;
				item.base_width = item.title_block_width + suffix_extra + options_width +
					(item.action ? 0.0f : k_chip_gap + k_chip_width);
				item.wrapped = available > 0.0f && item.base_width > available + 0.5f;
				if (item.wrapped)
				{
					if (item.action)
						item.button_width = std::min(item.button_width, std::max(64.0f, available - suffix_extra));
					pack_nested(item, available);
				}
				items.push_back(std::move(item));
			}
			return items;
		}

		std::vector<std::vector<int>> pack_rows(const std::vector<layout_item>& items, float available)
		{
			std::vector<std::vector<int>> rows;
			for (size_t i = 0; i < items.size(); ++i)
			{
				const int index = static_cast<int>(i);
				const layout_item& item = items[i];
				if (item.wrapped)
				{
					rows.push_back({ index });
					continue;
				}

				bool start_new = rows.empty();
				if (!start_new)
				{
					const std::vector<int>& last = rows.back();
					if (last.size() == 1 && items[last[0]].wrapped)
					{
						start_new = true;
					}
					else
					{
						float used = 0.0f;
						for (size_t k = 0; k < last.size(); ++k)
							used += (k == 0 ? 0.0f : k_item_gap) + items[last[k]].base_width;
						start_new = used + k_item_gap + item.base_width > available + 0.5f;
					}
				}
				if (start_new) rows.push_back({});
				rows.back().push_back(index);
			}
			return rows;
		}

		void distribute_rows(std::vector<layout_item>& items, const std::vector<std::vector<int>>& rows,
			float available)
		{
			for (const std::vector<int>& row : rows)
			{
				if (row.size() == 1 && items[row[0]].wrapped)
				{
					items[row[0]].final_width = available;
					continue;
				}

				float used = 0.0f;
				for (size_t k = 0; k < row.size(); ++k)
					used += (k == 0 ? 0.0f : k_item_gap) + items[row[k]].base_width;
				const float extra = std::max(0.0f, available - used);

				int flexible = 0;
				for (int index : row)
					for (const layout_option& option : items[index].options)
						if (option.kind != option_kind::boolean) ++flexible;

				if (flexible > 0)
				{
					const float share = extra / static_cast<float>(flexible);
					for (int index : row)
					{
						layout_item& item = items[index];
						float added = 0.0f;
						for (layout_option& option : item.options)
						{
							if (option.kind == option_kind::boolean) continue;
							option.final_width = option.base_width + share;
							added += share;
						}
						item.final_width = item.base_width + added;
					}
				}
				else
				{
					const float share = extra / static_cast<float>(row.size());
					for (int index : row)
					{
						layout_item& item = items[index];
						item.final_width = item.base_width + share;
						if (item.action) item.button_width += share;
					}
				}
			}
		}

		void draw_suffix_text(const char* text, float x, float row_y)
		{
			fonts::push(fonts::k_small);
			const float height = ImGui::GetTextLineHeight();
			ImGui::GetWindowDrawList()->AddText(ImVec2(x, row_y + (k_row_height - height) * 0.5f),
				theme::dim(), text);
			fonts::pop();
		}

		void draw_option(const layout_option& option, float x, float y, float width)
		{
			fonts::push(fonts::k_small);
			if (option.kind == option_kind::boolean)
			{
				const float height = std::max(ImGui::GetTextLineHeight(), k_box + 6.0f);
				ImGui::SetCursorScreenPos(ImVec2(x, y + (k_row_height - height) * 0.5f));
				checkbox(option.text, option.value.m_bool_value, width);
				fonts::pop();
				return;
			}

			const float frame_height = ImGui::GetFrameHeight();
			const float frame_y = y + (k_row_height - frame_height) * 0.5f;
			float control_x = x;
			if (option.show_label)
			{
				ImGui::GetWindowDrawList()->AddText(
					ImVec2(x, y + (k_row_height - ImGui::GetTextLineHeight()) * 0.5f),
					draw::with_alpha(theme::text(), 0.72f), option.text);
				control_x = x + option.label_width + k_field_gap;
			}

			const float control_width = std::max(64.0f, width - (control_x - x));
			ImGui::SetCursorScreenPos(ImVec2(control_x, frame_y));
			ImGui::SetNextItemWidth(control_width);
			if (option.kind == option_kind::float_slider)
			{
				ImGui::SliderFloat("##value", option.value.m_float_value, option.value.m_min_value,
					option.value.m_max_value, option.value.m_format);
			}
			else if (option.kind == option_kind::int_slider)
			{
				ImGui::SliderInt("##value", option.value.m_int_value,
					static_cast<int>(option.value.m_min_value), static_cast<int>(option.value.m_max_value));
			}
			else if (option.kind == option_kind::text)
			{
				ImGui::InputText("##value", option.value.m_text_buffer, option.value.m_text_size);
			}
			fonts::pop();
		}

		void draw_flow_item(layout_item& item, float x, float row_y)
		{
			const ImVec2 rect_min(x, row_y);
			const ImVec2 rect_max(x + item.final_width, row_y + item.height);
			const bool hovered = ImGui::IsMouseHoveringRect(rect_min, rect_max, true);

			ImGui::PushID(item.target);
			if (hovered)
			{
				ImGui::GetWindowDrawList()->AddRectFilled(rect_min, rect_max, IM_COL32(255, 255, 255, 5), 8.0f);
			}

			const bool binding = services::hotkeys::is_binding(item.target);
			bool chip_hovered = false;

			if (item.action)
			{
				ImGui::SetCursorScreenPos(ImVec2(x, row_y));
				if (button(item.title, false, item.button_width)) item.target->on_action();
			}
			else
			{
				const float suffix_extra = item.suffix != nullptr ? k_suffix_gap + item.suffix_width : 0.0f;
				const float title_limit = item.wrapped
					? std::max(k_box + k_box_gap + 24.0f, item.final_width - k_chip_gap - k_chip_width - suffix_extra)
					: item.title_block_width;
				fonts::push(fonts::k_label);
				ImGui::SetCursorScreenPos(ImVec2(x, row_y));
				checkbox(item.title, &item.target->is_enabled(), title_limit);
				fonts::pop();
			}

			const float header_width = item.action ? item.button_width : item.title_block_width;
			const float suffix_extra = item.suffix != nullptr ? k_suffix_gap + item.suffix_width : 0.0f;
			if (item.suffix != nullptr)
			{
				float suffix_x = x + header_width + k_suffix_gap;
				if (item.wrapped && !item.action)
				{
					const float room = std::max(k_box + k_box_gap + 24.0f,
						item.final_width - k_chip_gap - k_chip_width - k_suffix_gap - item.suffix_width);
					suffix_x = x + std::min(item.title_block_width, room) + k_suffix_gap;
				}
				const float right_limit = item.action ? x + item.final_width
					: x + item.final_width - k_chip_gap - k_chip_width;
				if (suffix_x + item.suffix_width <= right_limit + 0.5f)
					draw_suffix_text(item.suffix, suffix_x, row_y);
			}

			if (!item.wrapped && !item.options.empty())
			{
				float option_x = x + header_width + suffix_extra + k_block_gap;
				for (size_t i = 0; i < item.options.size(); ++i)
				{
					ImGui::PushID(static_cast<int>(i));
					draw_option(item.options[i], option_x, row_y, item.options[i].final_width);
					ImGui::PopID();
					option_x += item.options[i].final_width + k_block_gap;
				}
			}
			else if (item.wrapped && !item.nested.empty())
			{
				const float option_x = x + (item.action ? 0.0f : k_indent);
				float option_y = row_y + k_row_height + k_subrow_gap;
				for (const nested_row& sub : item.nested)
				{
					float sx = option_x;
					for (int index : sub.indices)
					{
						ImGui::PushID(index);
						draw_option(item.options[index], sx, option_y, item.options[index].final_width);
						ImGui::PopID();
						sx += item.options[index].final_width + k_block_gap;
					}
					option_y += k_row_height + k_subrow_gap;
				}
			}

			if (!item.action)
			{
				const float chip_x = x + item.final_width - k_chip_width;
				const float chip_y = row_y + (k_row_height - k_chip_height) * 0.5f;
				const int key = item.target->toggle_key();
				const char* text = binding ? "..." : (key != 0 ? services::hotkeys::key_name(key)
					: services::translation::tr("Bind"));
				const bool bound = (key != 0) || binding;

				ImGui::SetCursorScreenPos(ImVec2(chip_x, chip_y));
				ImGui::PushID("key");
				fonts::push(fonts::k_small);
				const ImVec2 text_size = ImGui::CalcTextSize(text);
				fonts::pop();

				const ImVec2 origin = ImGui::GetCursorScreenPos();
				ImGui::InvisibleButton("##chip", ImVec2(k_chip_width, k_chip_height));
				chip_hovered = ImGui::IsItemHovered();

				if (bound || hovered || chip_hovered)
				{
					ImDrawList* list = ImGui::GetWindowDrawList();
					const ImVec2 max(origin.x + k_chip_width, origin.y + k_chip_height);

					list->AddRectFilled(origin, max,
						bound ? theme::accent(0.14f) : IM_COL32(255, 255, 255, 10), 6.0f);
					list->AddRect(origin, max, bound ? theme::accent(0.50f) : theme::line(), 6.0f, 0, 1.0f);

					fonts::push(fonts::k_small);
					list->AddText(ImVec2(origin.x + (k_chip_width - text_size.x) * 0.5f,
							origin.y + (k_chip_height - text_size.y) * 0.5f),
						bound ? theme::text() : theme::dim(), text);
					fonts::pop();
				}

				if (ImGui::IsItemClicked(ImGuiMouseButton_Left))
				{
					services::hotkeys::begin_bind(item.target);
				}
				else if (ImGui::IsItemClicked(ImGuiMouseButton_Right))
				{
					item.target->set_toggle_key(0);
				}
				else if (chip_hovered)
				{
					ImGui::SetTooltip("%s", services::translation::tr("Click to bind, right click to clear"));
				}
				ImGui::PopID();
			}

			if (hovered && !chip_hovered && !ImGui::IsAnyItemActive())
			{
				const float now = static_cast<float>(ImGui::GetTime());
				if (g_hover_row != item.target)
				{
					g_hover_row = item.target;
					g_hover_since = now;
				}
				else if (now - g_hover_since >= k_tooltip_delay)
				{
					draw_tooltip(item.note);
				}
			}
			else if (g_hover_row == item.target)
			{
				g_hover_row = nullptr;
			}

			ImGui::PopID();
		}
	}

	void command_flow(const std::vector<command*>& items, bool tag_category)
	{
		if (items.empty()) return;

		const float available = ImGui::GetContentRegionAvail().x;
		if (available <= 1.0f) return;
		const ImVec2 start = ImGui::GetCursorScreenPos();

		std::vector<layout_item> measured = measure_items(items, tag_category, available);
		if (measured.empty()) return;

		const std::vector<std::vector<int>> rows = pack_rows(measured, available);
		distribute_rows(measured, rows, available);

		float y = start.y;
		bool first = true;
		for (const std::vector<int>& row : rows)
		{
			if (!first) y += k_row_gap;
			first = false;

			float row_height = k_row_height;
			for (int index : row)
				row_height = std::max(row_height, measured[index].height);

			float x = start.x;
			for (int index : row)
			{
				draw_flow_item(measured[index], x, y);
				x += measured[index].final_width + k_item_gap;
			}
			y += row_height;
		}

		ImGui::SetCursorScreenPos(ImVec2(start.x, y));
		ImGui::Dummy(ImVec2(1.0f, 0.0f));
	}
}
