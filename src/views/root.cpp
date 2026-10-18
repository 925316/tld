#include "pch.h"
#include "views/root.hpp"

#include "views/language.hpp"

#include "backend/command.hpp"
#include "game/camera.hpp"
#include "game/tracking.hpp"
#include "gui/components.hpp"
#include "services/translation.hpp"
#include "version.hpp"

namespace
{
	char g_filter[128] = "";

	bool contains_ignore_case(const char* haystack, const char* needle)
	{
		if (!haystack || !needle) return false;

		std::string h(haystack), n(needle);
		std::transform(h.begin(), h.end(), h.begin(), ::tolower);
		std::transform(n.begin(), n.end(), n.begin(), ::tolower);
		return h.find(n) != std::string::npos;
	}

	bool visible(const command* feature)
	{
		if (g_filter[0] == '\0') return true;

		return contains_ignore_case(feature->name(), g_filter) ||
			contains_ignore_case(feature->category(), g_filter);
	}

	bool same_category(const char* a, const char* b)
	{
		if (!a || !b) return false;

		return std::strcmp(a, b) == 0;
	}
}

namespace views::root
{
	void draw()
	{
		ImGui::Begin(services::translation::tr("TLD Mod"), nullptr, ImGuiWindowFlags_AlwaysAutoResize);

		components::search_box(g_filter, sizeof(g_filter), services::translation::tr("Search features..."));
		ImGui::Separator();

		// Collect the distinct categories in registration order, then draw each
		// group so that features sharing a category name always sit together.
		std::vector<const char*> categories;
		for (command* feature : registry::commands())
		{
			if (!visible(feature)) continue;

			bool known = false;
			for (const char* category : categories)
			{
				if (same_category(category, feature->category())) { known = true; break; }
			}
			if (!known) categories.push_back(feature->category());
		}

		for (const char* category : categories)
		{
			bool open = ImGui::TreeNodeEx(services::translation::tr(category), ImGuiTreeNodeFlags_DefaultOpen);
			if (!open) continue;

			for (command* feature : registry::commands())
			{
				if (!visible(feature)) continue;
				if (!same_category(feature->category(), category)) continue;

				components::command_row(feature);
			}

			ImGui::TreePop();
		}

		ImGui::Separator();
		views::language::draw();

		ImGui::Separator();
		ImGui::Text(services::translation::tr("Animals: %zu  Items: %zu"),
			tracking::ai_list().size(), tracking::gear_list().size());
		ImGui::TextDisabled("tld %s%s (%s)", build_info::commit, build_info::dirty ? " dirty" : "", build_info::date);
		ImGui::End();

		ImDrawList* bg = ImGui::GetBackgroundDrawList();
		if (g_camera.valid)
		{
			char status[256];
			snprintf(status, sizeof(status),
				"Camera Pos: (%.1f, %.1f, %.1f) | Rot: (%.2f, %.2f, %.2f, %.2f)",
				g_camera.position.x, g_camera.position.y, g_camera.position.z,
				g_camera.rotation.x, g_camera.rotation.y, g_camera.rotation.z, g_camera.rotation.w);
			bg->AddText(ImVec2(10, 10), IM_COL32(0, 255, 0, 255), status);
		}
		else
		{
			bg->AddText(ImVec2(10, 10), IM_COL32(255, 0, 0, 255), "Camera not found / Player not loaded");
		}
	}
}
