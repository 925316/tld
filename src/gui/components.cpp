#include "stdafx.hpp"
#include "gui/components.hpp"

#include "backend/command.hpp"
#include "services/hotkeys.hpp"
#include "services/translation.hpp"

namespace
{
	// Renders whatever widget the command described. The view owns the ImGui
	// call so backend/ stays free of it.
	void draw_option(const command_option& option)
	{
		const char* label = services::translation::tr(option.m_label);

		if (option.m_bool_value)
		{
			ImGui::Checkbox(label, option.m_bool_value);
			return;
		}

		if (option.m_float_value)
		{
			ImGui::SliderFloat(label, option.m_float_value, option.m_min_value, option.m_max_value, option.m_format);
			return;
		}

		if (option.m_int_value)
		{
			ImGui::SliderInt(label, option.m_int_value,
				static_cast<int>(option.m_min_value), static_cast<int>(option.m_max_value));
			return;
		}

		if (option.m_text_buffer)
		{
			ImGui::SetNextItemWidth(200.0f);
			ImGui::InputTextWithHint(label, label, option.m_text_buffer, option.m_text_size);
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
			if (ImGui::Button(services::translation::tr(cmd->name())))
			{
				cmd->on_action();
			}
		}
		else
		{
			ImGui::Checkbox(services::translation::tr(cmd->name()), &cmd->is_enabled());

			if (services::hotkeys::is_binding(cmd))
			{
				ImGui::SameLine();
				ImGui::TextDisabled("%s", services::translation::tr("[press a key, Esc cancels]"));
			}
			else if (cmd->toggle_key() != 0)
			{
				ImGui::SameLine();
				ImGui::PushID("key");
				if (ImGui::SmallButton(services::hotkeys::key_name(cmd->toggle_key())))
				{
					services::hotkeys::begin_bind(cmd);
				}
				ImGui::PopID();

				if (ImGui::IsItemClicked(ImGuiMouseButton_Right))
				{
					cmd->set_toggle_key(0);
				}
				else if (ImGui::IsItemHovered())
				{
					ImGui::SetTooltip("%s", services::translation::tr("Click to rebind, right-click to clear"));
				}
			}
		}

		if (const char* hint = cmd->hint())
		{
			ImGui::SameLine();
			ImGui::TextDisabled("%s", services::translation::tr(hint));
		}

		// Reused across rows so steady-state rendering does not allocate.
		static std::vector<command_option> options;
		options.clear();
		cmd->collect_options(options);
		for (const command_option& option : options)
		{
			draw_option(option);
		}

		ImGui::PopID();
	}
}
