#include "pch.h"
#include "views/root.hpp"

#include "backend/command.hpp"
#include "core/camera.h"
#include "core/tracking.h"
#include "gui/components.hpp"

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

	bool visible(const Feature* feature)
	{
		if (g_filter[0] == '\0') return true;

		return contains_ignore_case(feature->Name(), g_filter) ||
			contains_ignore_case(feature->Category(), g_filter);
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
		ImGui::Begin("TLD Mod", nullptr, ImGuiWindowFlags_AlwaysAutoResize);

		components::search_box(g_filter, sizeof(g_filter), "Search features...");
		ImGui::Separator();

		// Collect the distinct categories in registration order, then draw each
		// group so that features sharing a category name always sit together.
		std::vector<const char*> categories;
		for (Feature* feature : FeatureRegistry::Commands())
		{
			if (!visible(feature)) continue;

			bool known = false;
			for (const char* category : categories)
			{
				if (same_category(category, feature->Category())) { known = true; break; }
			}
			if (!known) categories.push_back(feature->Category());
		}

		for (const char* category : categories)
		{
			bool open = ImGui::TreeNodeEx(category, ImGuiTreeNodeFlags_DefaultOpen);
			if (!open) continue;

			for (Feature* feature : FeatureRegistry::Commands())
			{
				if (!visible(feature)) continue;
				if (!same_category(feature->Category(), category)) continue;

				components::command_row(feature);
			}

			ImGui::TreePop();
		}

		ImGui::Separator();
		ImGui::Text("Animals: %zu  Items: %zu", Tracking::AiList().size(), Tracking::GearList().size());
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
