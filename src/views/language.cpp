#include "stdafx.hpp"
#include "views/language.hpp"

#include <nlohmann/json.hpp>

#include <set>
#include <string>
#include <utility>
#include <vector>

#include "backend/command.hpp"
#include "services/translation.hpp"

namespace
{
	bool g_requested_index = false;

	// The keys are the english labels themselves, collected from the live
	// registry, so the list cannot go stale the way a hand maintained one does.
	// Paste it into Languages/<code>.json and translate the values.
	std::string build_template()
	{
		std::set<std::string> keys = {
			"Animals: %zu  Items: %zu",
			"Copy key template",
			"Copy the list of translatable keys to the clipboard",
			"English (default)",
			"Language",
			"Refresh",
		};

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

void views::language::draw()
{
	if (!ImGui::TreeNodeEx(services::translation::tr("Language"), ImGuiTreeNodeFlags_DefaultOpen))
		return;

	// The list lives in the repository, so it is fetched once on first use and
	// refreshed on demand - never at startup.
	if (!g_requested_index)
	{
		g_requested_index = true;
		services::translation::request_index();
	}

	ImGui::TextDisabled("%s", services::translation::status_text());

	if (ImGui::Button(services::translation::tr("English (default)")))
	{
		services::translation::reset_to_english();
	}
	ImGui::SameLine();
	if (ImGui::Button(services::translation::tr("Refresh")))
	{
		services::translation::request_index();
	}

	for (const std::pair<std::string, std::string>& language : services::translation::languages())
	{
		ImGui::SameLine();
		if (ImGui::Button(language.second.c_str()))
		{
			services::translation::request_language(language.first);
		}
	}

	ImGui::TextDisabled("%s", services::translation::current_language()[0] ? services::translation::current_language() : "en");

	if (ImGui::Button(services::translation::tr("Copy key template")))
	{
		ImGui::SetClipboardText(build_template().c_str());
	}
	if (ImGui::IsItemHovered())
	{
		ImGui::SetTooltip("%s", services::translation::tr("Copy the list of translatable keys to the clipboard"));
	}

	ImGui::TreePop();
}
