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
	constexpr float k_label_width = 66.0f;
	constexpr float k_chip_width = 52.0f;
	constexpr float k_indent = 20.0f;
	constexpr float k_box = 14.0f;
	constexpr float k_box_gap = 8.0f;

	// Left hand label of a framed widget. The widget itself then starts at the
	// same x on every row, which is what makes the column look tidy.
	void row_label(const char* text, float width)
	{
		const float start = ImGui::GetCursorPosX();

		ImGui::AlignTextToFramePadding();
		ImGui::PushStyleColor(ImGuiCol_Text, theme::vec4(theme::dim()));
		ImGui::TextUnformatted(text);
		ImGui::PopStyleColor();

		ImGui::SameLine(0.0f, 0.0f);
		ImGui::SetCursorPosX(start + width);
	}
}

namespace widgets
{
	void section(const char* label)
	{
		ImGui::Dummy(ImVec2(0.0f, 2.0f));

		fonts::push(fonts::k_heading);

		const ImVec2 size = ImGui::CalcTextSize(label);
		const ImVec2 origin = ImGui::GetCursorScreenPos();
		ImDrawList* list = ImGui::GetWindowDrawList();

		list->AddText(origin, theme::dim(), label);
		draw::fade_hline(list, origin.x + size.x + 10.0f, origin.x + ImGui::GetContentRegionAvail().x,
			origin.y + size.y * 0.5f, theme::line(), 1.0f, 12, false);

		ImGui::Dummy(size);
		fonts::pop();

		ImGui::Dummy(ImVec2(0.0f, 2.0f));
	}

	bool checkbox(const char* label, bool* value)
	{
		ImGui::PushID(label);

		const ImVec2 text_size = ImGui::CalcTextSize(label);
		const float height = text_size.y > k_box ? text_size.y : k_box;
		const ImVec2 origin = ImGui::GetCursorScreenPos();
		const float right_edge = origin.x + ImGui::GetContentRegionAvail().x;

		ImGui::InvisibleButton("##hit", ImVec2(k_box + k_box_gap + text_size.x, height));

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
			draw::glow_rect(list, box_min, box_max, theme::accent(), 3.0f, 1.0f, 4);
		}

		list->AddRectFilled(box_min, box_max, *value ? theme::accent() : IM_COL32(0, 0, 0, 115), 3.0f);
		list->AddRect(box_min, box_max,
			*value ? theme::accent() : (hovered ? theme::accent(0.50f) : IM_COL32(255, 255, 255, 41)),
			3.0f, 0, 1.0f);

		if (*value)
		{
			const ImU32 tick = IM_COL32(6, 18, 26, 255);
			list->AddLine(ImVec2(box_min.x + 3.0f, center_y), ImVec2(box_min.x + 5.8f, center_y + 3.0f), tick, 1.8f);
			list->AddLine(ImVec2(box_min.x + 5.8f, center_y + 3.0f), ImVec2(box_min.x + 11.0f, center_y - 3.4f), tick, 1.8f);
		}

		// Clip instead of letting a long label run under the key chip.
		list->PushClipRect(ImVec2(box_max.x + k_box_gap, origin.y),
			ImVec2(right_edge, origin.y + height), true);
		list->AddText(ImVec2(box_max.x + k_box_gap, center_y - text_size.y * 0.5f),
			(*value || hovered) ? theme::text() : theme::dim(), label);
		list->PopClipRect();

		ImGui::PopID();
		return changed;
	}

	bool slider_float(const char* label, float* value, float min_value, float max_value, const char* format)
	{
		ImGui::PushID(label);
		row_label(label, k_label_width);

		ImGui::SetNextItemWidth(-1.0f);
		const bool changed = ImGui::SliderFloat("##value", value, min_value, max_value, format);

		ImGui::PopID();
		return changed;
	}

	bool slider_int(const char* label, int* value, int min_value, int max_value)
	{
		ImGui::PushID(label);
		row_label(label, k_label_width);

		ImGui::SetNextItemWidth(-1.0f);
		const bool changed = ImGui::SliderInt("##value", value, min_value, max_value);

		ImGui::PopID();
		return changed;
	}

	bool text_input(const char* label, char* buffer, size_t size)
	{
		ImGui::PushID(label);
		row_label(label, k_label_width);

		ImGui::SetNextItemWidth(-1.0f);
		const bool changed = ImGui::InputText("##value", buffer, size);

		ImGui::PopID();
		return changed;
	}

	bool button(const char* text, bool primary)
	{
		if (primary)
		{
			ImGui::PushStyleColor(ImGuiCol_Button, theme::vec4(theme::accent(0.22f)));
			ImGui::PushStyleColor(ImGuiCol_ButtonHovered, theme::vec4(theme::accent(0.34f)));
			ImGui::PushStyleColor(ImGuiCol_ButtonActive, theme::vec4(theme::accent(0.44f)));
		}

		fonts::push(fonts::k_label);
		const bool pressed = ImGui::Button(text, ImVec2(0.0f, 22.0f));
		fonts::pop();

		if (primary)
		{
			ImGui::PopStyleColor(3);
		}

		return pressed;
	}

	void command_row(command* target)
	{
		ImGui::PushID(target);

		const float row_x = ImGui::GetCursorPosX();
		const float row_width = ImGui::GetContentRegionAvail().x;
		const bool binding = services::hotkeys::is_binding(target);

		if (target->is_action())
		{
			if (button(services::translation::tr(target->name()), true))
			{
				target->on_action();
			}
		}
		else
		{
			checkbox(services::translation::tr(target->name()), &target->is_enabled());

			const int key = target->toggle_key();
			const char* text = binding ? "..." : (key != 0 ? services::hotkeys::key_name(key) : "--");

			ImGui::SameLine();
			ImGui::SetCursorPosX(row_x + row_width - k_chip_width);
			ImGui::PushID("key");

			fonts::push(fonts::k_small);
			const ImVec2 text_size = ImGui::CalcTextSize(text);
			fonts::pop();

			const ImVec2 origin = ImGui::GetCursorScreenPos();
			ImGui::InvisibleButton("##chip", ImVec2(k_chip_width, 20.0f));

			const bool hovered = ImGui::IsItemHovered();
			const ImVec2 max(origin.x + k_chip_width, origin.y + 20.0f);
			ImDrawList* list = ImGui::GetWindowDrawList();

			list->AddRectFilled(origin, max,
				(key != 0 || binding) ? theme::accent(0.12f) : IM_COL32(255, 255, 255, 10), 4.0f);
			list->AddRect(origin, max,
				(key != 0 || binding) ? theme::accent(0.45f) : theme::line(), 4.0f);

			fonts::push(fonts::k_small);
			list->AddText(ImVec2(origin.x + (k_chip_width - text_size.x) * 0.5f,
					origin.y + (20.0f - text_size.y) * 0.5f),
				(key != 0 || binding) ? theme::text() : theme::dim(), text);
			fonts::pop();

			if (ImGui::IsItemClicked(ImGuiMouseButton_Left))
			{
				services::hotkeys::begin_bind(target);
			}
			else if (ImGui::IsItemClicked(ImGuiMouseButton_Right))
			{
				target->set_toggle_key(0);
			}
			else if (hovered)
			{
				ImGui::SetTooltip("%s", services::translation::tr("Click to bind, right click to clear"));
			}

			ImGui::PopID();
		}

		if (const char* hint = target->hint())
		{
			ImGui::SetCursorPosX(row_x + k_indent);
			fonts::push(fonts::k_small);
			ImGui::PushStyleColor(ImGuiCol_Text, theme::vec4(theme::dim()));
			ImGui::TextUnformatted(services::translation::tr(hint));
			ImGui::PopStyleColor();
			fonts::pop();
		}

		// Reused across rows so steady state rendering does not allocate.
		static std::vector<command_option> options;
		options.clear();
		target->collect_options(options);

		for (const command_option& option : options)
		{
			ImGui::SetCursorPosX(row_x + k_indent);

			const char* text = services::translation::tr(option.m_label);

			if (option.m_bool_value)
			{
				checkbox(text, option.m_bool_value);
			}
			else if (option.m_float_value)
			{
				slider_float(text, option.m_float_value, option.m_min_value, option.m_max_value, option.m_format);
			}
			else if (option.m_int_value)
			{
				slider_int(text, option.m_int_value, static_cast<int>(option.m_min_value),
					static_cast<int>(option.m_max_value));
			}
			else if (option.m_text_buffer)
			{
				text_input(text, option.m_text_buffer, option.m_text_size);
			}
		}

		ImGui::PopID();
	}
}
