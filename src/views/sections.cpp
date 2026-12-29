#include "stdafx.hpp"
#include "views/sections.hpp"

// Every command category returned by registry::commands() must appear in exactly
// one group below, otherwise it becomes unreachable.

namespace
{
	const char* const g_player[] = { "Player", "Needs", "Medical", "Skills", "Rest" };
	const char* const g_combat[] = { "Combat", "Weapons", "Movement", "Stealth" };
	const char* const g_items[] = { "Inventory", "Equipment", "Crafting", "Fire", "Fishing" };
	const char* const g_world[] = { "World", "Animals", "Time", "Weather" };
	const char* const g_visual[] = { "Visual", "Camera", "Overlay", "Markers", "Audio" };
	const char* const g_system[] = { "Console" };

	const views::sections::group g_groups[] = {
		{ "PLAYER", g_player, 5, false },
		{ "COMBAT", g_combat, 4, false },
		{ "ITEMS", g_items, 5, false },
		{ "WORLD", g_world, 4, false },
		{ "VISUAL", g_visual, 5, false },
		{ "SYSTEM", g_system, 1, false },
		{ "SETTINGS", nullptr, 0, true },
	};

	constexpr int g_group_count = static_cast<int>(sizeof(g_groups) / sizeof(g_groups[0]));
}

namespace views::sections
{
	const group* list(int& count)
	{
		count = g_group_count;
		return g_groups;
	}
}
