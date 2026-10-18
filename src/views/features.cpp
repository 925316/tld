#include "stdafx.hpp"
#include "views/features.hpp"

#include "backend/command.hpp"
#include "gui/draw.hpp"
#include "gui/theme.hpp"
#include "gui/widgets.hpp"
#include "services/translation.hpp"

namespace
{
	char g_filter[128] = "";
	int g_selected = 0;

	constexpr float k_rail_width = 164.0f;
	constexpr float k_rail_gap = 18.0f;

	bool contains_ignore_case(const char* haystack, const char* needle)
	{
		if (haystack == nullptr || needle == nullptr) return false;

		std::string hay(haystack);
		std::string want(needle);
		std::transform(hay.begin(), hay.end(), hay.begin(), ::tolower);
		std::transform(want.begin(), want.end(), want.begin(), ::tolower);
		return hay.find(want) != std::string::npos;
	}

	bool matches(const command* item)
	{
		if (g_filter[0] == '\0') return true;

		return contains_ignore_case(item->name(), g_filter) || contains_ignore_case(item->category(), g_filter);
	}

	// Distinct categories in registration order. Built once: the registry does
	// not change after start up.
	const std::vector<const char*>& categories()
	{
		static const std::vector<const char*> list = []()
		{
			std::vector<const char*> out;

			for (const command* item : registry::commands())
			{
				bool known = false;
				for (const char* category : out)
				{
					if (std::strcmp(category, item->category()) == 0)
					{
						known = true;
						break;
					}
				}

				if (!known) out.push_back(item->category());
			}

			return out;
		}();

		return list;
	}

	void draw_rail(float height)
	{
		ImGui::BeginChild("##rail", ImVec2(k_rail_width, height), ImGuiChildFlags_None);

		const std::vector<const char*>& list = categories();
		for (int i = 0; i < static_cast<int>(list.size()); ++i)
		{
			const bool selected = (g_selected == i);

			ImGui::PushID(i);
			if (ImGui::Selectable(services::translation::tr(list[i]), selected, 0, ImVec2(0.0f, 24.0f)))
			{
				g_selected = i;
			}
			ImGui::PopID();

			if (selected)
			{
				const ImVec2 min = ImGui::GetItemRectMin();
				const ImVec2 max = ImGui::GetItemRectMax();
				ImGui::GetWindowDrawList()->AddRectFilled(ImVec2(min.x, min.y + 4.0f),
					ImVec2(min.x + 2.0f, max.y - 4.0f), theme::accent(), 1.0f);
			}
		}

		ImGui::EndChild();
	}

	void draw_list(float height)
	{
		ImGui::BeginChild("##list", ImVec2(0.0f, height), ImGuiChildFlags_None);

		if (g_filter[0] != '\0')
		{
			int count = 0;
			for (command* item : registry::commands())
			{
				if (!matches(item)) continue;

				widgets::command_row(item);
				++count;
			}

			if (count == 0)
			{
				ImGui::TextDisabled("%s", services::translation::tr("No feature matches."));
			}
		}
		else
		{
			const std::vector<const char*>& list = categories();
			if (g_selected >= static_cast<int>(list.size()))
			{
				g_selected = 0;
			}

			if (!list.empty())
			{
				const char* category = list[g_selected];
				for (command* item : registry::commands())
				{
					if (std::strcmp(item->category(), category) != 0) continue;

					widgets::command_row(item);
				}
			}
		}

		ImGui::EndChild();
	}
}

namespace views::features
{
	void draw()
	{
		ImGui::SetNextItemWidth(-1.0f);
		ImGui::InputTextWithHint("##search", services::translation::tr("Search features..."),
			g_filter, sizeof(g_filter));

		ImGui::Dummy(ImVec2(0.0f, 2.0f));

		const float height = ImGui::GetContentRegionAvail().y;
		const ImVec2 start = ImGui::GetCursorScreenPos();

		if (g_filter[0] == '\0')
		{
			draw_rail(height);
			ImGui::SameLine(0.0f, k_rail_gap);
		}

		draw_list(height);

		if (g_filter[0] == '\0')
		{
			const float divider_x = start.x + k_rail_width + k_rail_gap * 0.5f;
			draw::fade_vline(ImGui::GetWindowDrawList(), divider_x, start.y + 2.0f,
				start.y + height - 2.0f, theme::line(), 1.0f, 16);
		}
	}
}
