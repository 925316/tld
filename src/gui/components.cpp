#include "pch.h"
#include "gui/components.hpp"

#include "backend/command.hpp"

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

		cmd->on_menu();

		ImGui::PopID();
	}
}
