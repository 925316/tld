#include "pch.h"
#include "core/game.h"
#include "core/hooks.h"
#include "core/tracking.h"

namespace
{
	ObjectList<void*> g_aiList;
	ObjectList<void*> g_gearList;

	base_ai_manager_add o_ai_add = nullptr;
	base_ai_manager_remove o_ai_remove = nullptr;
	gear_manager_add o_gear_add = nullptr;
	gear_manager_remove o_gear_remove = nullptr;

	// BaseAiManager.Add/Remove and GearManager.Add/Remove are STATIC in this
	// build: first arg is the tracked object itself (no this pointer).
	void hk_ai_add(void* bai, void* method)
	{
		o_ai_add(bai, method);
		g_aiList.add(bai);
	}

	void hk_ai_remove(void* bai, void* method)
	{
		g_aiList.remove(bai);
		o_ai_remove(bai, method);
	}

	void hk_gear_add(void* gi, void* method)
	{
		o_gear_add(gi, method);
		g_gearList.add(gi);
	}

	void hk_gear_remove(void* gi, void* method)
	{
		g_gearList.remove(gi);
		o_gear_remove(gi, method);
	}
}

namespace tracking
{
	const ObjectList<void*>& ai_list() { return g_aiList; }
	const ObjectList<void*>& gear_list() { return g_gearList; }

	void install()
	{
		install_hook(rva::base_ai_manager_add, hk_ai_add, reinterpret_cast<void**>(&o_ai_add), "BaseAiManager.Add");
		install_hook(rva::base_ai_manager_remove, hk_ai_remove, reinterpret_cast<void**>(&o_ai_remove), "BaseAiManager.Remove");
		install_hook(rva::gear_manager_add, hk_gear_add, reinterpret_cast<void**>(&o_gear_add), "GearManager.Add");
		install_hook(rva::gear_manager_remove, hk_gear_remove, reinterpret_cast<void**>(&o_gear_remove), "GearManager.Remove");
	}
}
