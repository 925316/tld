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

	void command_row(Feature* cmd)
	{
		ImGui::PushID(cmd);

		if (cmd->IsAction())
		{
			if (ImGui::Button(cmd->Name()))
			{
				cmd->OnAction();
			}
		}
		else
		{
			ImGui::Checkbox(cmd->Name(), &cmd->enabled);
			if (cmd->ToggleKey() != 0)
			{
				ImGui::SameLine();
				ImGui::TextDisabled("[F%d]", cmd->ToggleKey() - VK_F1 + 1);
			}
		}

		cmd->OnMenu();

		ImGui::PopID();
	}
}
