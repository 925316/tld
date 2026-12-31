#include "stdafx.hpp"
#include "views/features.hpp"

#include "backend/command.hpp"
#include "gui/widgets.hpp"
#include "services/translation.hpp"

namespace
{
	std::vector<command*> g_toggles;
	std::vector<command*> g_actions;
	char g_last_key[256] = "";

	bool contains_ignore_case(const char* haystack, const char* needle)
	{
		if (haystack == nullptr || needle == nullptr) return false;
		std::string hay(haystack), want(needle);
		std::transform(hay.begin(), hay.end(), hay.begin(), ::tolower);
		std::transform(want.begin(), want.end(), want.begin(), ::tolower);
		return hay.find(want) != std::string::npos;
	}

	void split_commands(const char* category, const char* filter)
	{
		g_toggles.clear();
		g_actions.clear();
		for (command* item : registry::commands())
		{
			if (category != nullptr && std::strcmp(item->category(), category) != 0) continue;
			if (filter != nullptr && filter[0] != '\0' &&
				!contains_ignore_case(item->name(), filter) && !contains_ignore_case(item->category(), filter))
				continue;
			if (item->is_action()) g_actions.push_back(item);
			else g_toggles.push_back(item);
		}
	}

	void reset_scroll_for(const char* group, const char* tab, const char* search)
	{
		char key[256];
		snprintf(key, sizeof(key), "%s|%s|%s", group, tab, search);
		if (std::strcmp(g_last_key, key) == 0) return;
		snprintf(g_last_key, sizeof(g_last_key), "%s", key);
		ImGui::SetScrollY(0.0f);
	}

	void draw_section(const char* heading, const std::vector<command*>& items, bool tag_category,
		int columns)
	{
		widgets::section(heading);
		widgets::command_flow(items, tag_category, columns);
	}

	void draw_results(const char* group, const char* tab, const char* filter, bool tag_category)
	{
		reset_scroll_for(group, tab, filter);

		if (g_toggles.empty() && g_actions.empty())
		{
			widgets::hint(services::translation::tr("No feature matches."));
			return;
		}

		std::vector<command*> page_items;
		page_items.reserve(g_toggles.size() + g_actions.size());
		page_items.insert(page_items.end(), g_toggles.begin(), g_toggles.end());
		page_items.insert(page_items.end(), g_actions.begin(), g_actions.end());
		const int columns = widgets::grid_columns(page_items, tag_category);

		if (!g_toggles.empty())
		{
			draw_section(services::translation::tr("TOGGLES"), g_toggles, tag_category, columns);
		}

		if (!g_actions.empty())
		{
			draw_section(services::translation::tr("ACTIONS"), g_actions, tag_category, columns);
		}
	}
}

namespace views::features
{
	void reset()
	{
		g_toggles.clear();
		g_actions.clear();
		g_last_key[0] = '\0';
	}

	void draw_page(const char* category)
	{
		split_commands(category, nullptr);
		draw_results("page", category, "", false);
	}

	void draw_search(const char* filter)
	{
		split_commands(nullptr, filter);
		draw_results("search", "", filter, true);
	}
}
