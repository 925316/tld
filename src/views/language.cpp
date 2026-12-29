#include "stdafx.hpp"
#include "views/language.hpp"

#include <nlohmann/json.hpp>

#include <set>
#include <string>
#include <utility>
#include <vector>

#include "backend/command.hpp"
#include "gui/fonts.hpp"
#include "gui/widgets.hpp"
#include "services/translation.hpp"

namespace
{
	bool g_requested_index = false;

	std::string build_template()
	{
		std::set<std::string> keys;
		for (const std::string& key : services::translation::all_keys())
		{
			keys.insert(key);
		}

		for (command* cmd : registry::commands())
		{
			keys.insert(cmd->category());
			keys.insert(cmd->name());

			if (const char* hint = cmd->hint())
				keys.insert(hint);

			std::vector<command_option> options;
			cmd->collect_options(options);
			for (const command_option& option : options)
			{
				if (option.m_label)
					keys.insert(option.m_label);
			}
		}

		nlohmann::json document;
		document["name"] = "display name";
		for (const std::string& key : keys)
		{
			document["strings"][key] = key;
		}

		return document.dump(1, '\t');
	}
}

namespace views::language
{
	void reset()
	{
		g_requested_index = false;
	}

	void draw()
	{
		if (!g_requested_index)
		{
			g_requested_index = true;
			services::translation::request_index();
		}

		const std::string status = services::translation::status_text();
		widgets::hint(status.c_str());

		if (widgets::button(services::translation::tr("English (default)"), false))
		{
			services::translation::reset_to_english();
		}

		ImGui::SameLine(0.0f, 6.0f);
		if (widgets::button(services::translation::tr("Refresh"), false))
		{
			services::translation::request_index();
		}

		std::string current = services::translation::current_language();
		if (current.empty())
		{
			current = "en";
		}

		widgets::key_value(services::translation::tr("CURRENT"), current.c_str());

		const std::vector<std::pair<std::string, std::string>>& languages = services::translation::languages();

		if (!languages.empty())
		{
			const float row_x = ImGui::GetCursorPosX();
			const float row_width = ImGui::GetContentRegionAvail().x;
			float pen = 0.0f;

			for (const std::pair<std::string, std::string>& language : languages)
			{
				fonts::push(fonts::k_label);
				const float width = ImGui::CalcTextSize(language.second.c_str()).x + 24.0f;
				fonts::pop();

				if (pen > 0.0f && pen + width > row_width)
				{
					pen = 0.0f;
				}

				if (pen > 0.0f)
				{
					ImGui::SameLine(row_x + pen);
				}

				if (widgets::button(language.second.c_str(), language.first == current, width))
				{
					services::translation::request_language(language.first);
				}

				pen += width + 6.0f;
			}
		}

		if (widgets::button(services::translation::tr("Copy key template"), false))
		{
			ImGui::SetClipboardText(build_template().c_str());
		}

		if (ImGui::IsItemHovered())
		{
			ImGui::SetTooltip("%s", services::translation::tr("Copy the list of translatable keys to the clipboard"));
		}
	}
}
