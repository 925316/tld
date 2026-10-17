#include "pch.h"
#include "gui/components.hpp"

#include "backend/command.hpp"

namespace
{
	// Renders whatever widget the command described. The view owns the ImGui
	// call so backend/ stays free of it.
	void draw_option(const command_option& option)
	{
		if (option.m_bool_value)
		{
			ImGui::Checkbox(option.m_label, option.m_bool_value);
			return;
		}

		if (option.m_float_value)
		{
			ImGui::SliderFloat(option.m_label, option.m_float_value, option.m_min_value, option.m_max_value, option.m_format);
			return;
		}

		if (option.m_int_value)
		{
			ImGui::SliderInt(option.m_label, option.m_int_value,
				static_cast<int>(option.m_min_value), static_cast<int>(option.m_max_value));
			return;
		}

		if (option.m_text_buffer)
		{
			ImGui::SetNextItemWidth(200.0f);
			ImGui::InputTextWithHint(option.m_label, option.m_label, option.m_text_buffer, option.m_text_size);
		}
	}
}

namespace components
{
	void title(const char* text)
	{
		ImGui::TextUnformatted(text);
	}

	void sub_title(const char* text)
	{
		ImGui::TextDisabled("%s", text);
	}

	bool search_box(char* buffer, size_t size, const char* hint)
	{
		ImGui::SetNextItemWidth(260.0f);
		return ImGui::InputTextWithHint("##search", hint, buffer, size);
	}

	void command_row(command* cmd)
	{
		ImGui::PushID(cmd);

		if (cmd->is_action())
		{
			if (ImGui::Button(cmd->name()))
			{
				cmd->on_action();
			}
		}
		else
		{
			ImGui::Checkbox(cmd->name(), &cmd->is_enabled());
			if (cmd->toggle_key() != 0)
			{
				ImGui::SameLine();
				ImGui::TextDisabled("[F%d]", cmd->toggle_key() - VK_F1 + 1);
			}
		}

		if (const char* hint = cmd->hint())
		{
			ImGui::SameLine();
			ImGui::TextDisabled("%s", hint);
		}

		// Reused across rows so steady-state rendering does not allocate.
		static std::vector<command_option> options;
		options.clear();
		cmd->collect_options(options);
		for (const command_option& option : options)
		{
			draw_option(option);
		}

		cmd->on_menu();

		ImGui::PopID();
	}
}
