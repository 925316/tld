#include "stdafx.hpp"
#include "game/abi.hpp"
#include "game/il2cpp_api.hpp"
#include "hooking/hook.hpp"
#include "game/tracking.hpp"

namespace
{
	object_list<void*> g_ai_list;
	object_list<void*> g_gear_list;
	bool g_ai_synced = false;
	bool g_gear_synced = false;

	base_ai_manager_add o_ai_add = nullptr;
	base_ai_manager_remove o_ai_remove = nullptr;
	gear_manager_add o_gear_add = nullptr;
	gear_manager_remove o_gear_remove = nullptr;

	// BaseAiManager.Add/Remove and GearManager.Add/Remove are STATIC in this
	// build: first arg is the tracked object itself (no this pointer).
	void hk_ai_add(void* bai, void* method)
	{
		hook_scope scope;
		o_ai_add(bai, method);
		g_ai_list.add(bai);
	}

	void hk_ai_remove(void* bai, void* method)
	{
		hook_scope scope;
		g_ai_list.remove(bai);
		o_ai_remove(bai, method);
	}

	void hk_gear_add(void* gi, void* method)
	{
		hook_scope scope;
		o_gear_add(gi, method);
		g_gear_list.add(gi);
	}

	void hk_gear_remove(void* gi, void* method)
	{
		hook_scope scope;
		g_gear_list.remove(gi);
		o_gear_remove(gi, method);
	}
}

namespace tracking
{
	const object_list<void*>& ai_list() { return g_ai_list; }
	const object_list<void*>& gear_list() { return g_gear_list; }

	void install()
	{
		g_ai_synced = false;
		g_gear_synced = false;
		install_hook(rva::base_ai_manager_add, hk_ai_add, reinterpret_cast<void**>(&o_ai_add), "BaseAiManager.Add");
		install_hook(rva::base_ai_manager_remove, hk_ai_remove, reinterpret_cast<void**>(&o_ai_remove), "BaseAiManager.Remove");
		install_hook(rva::gear_manager_add, hk_gear_add, reinterpret_cast<void**>(&o_gear_add), "GearManager.Add");
		install_hook(rva::gear_manager_remove, hk_gear_remove, reinterpret_cast<void**>(&o_gear_remove), "GearManager.Remove");
	}

	void shutdown()
	{
		g_ai_list.clear();
		g_gear_list.clear();
		g_ai_synced = false;
		g_gear_synced = false;
		o_ai_add = nullptr;
		o_ai_remove = nullptr;
		o_gear_add = nullptr;
		o_gear_remove = nullptr;
	}

	bool sync_existing()
	{
		if (!g_ai_synced)
		{
			void* klass = il2cpp::find_class("", "BaseAiManager");
			void* list = klass ? il2cpp::get_static_field_value(klass, "m_BaseAis") : nullptr;
			if (list)
			{
				void* items = managed_list_items(list);
				const int count = managed_list_count(list);
				for (int i = 0; i < count && i < 65536; ++i)
				{
					if (void* ai = managed_array_at(items, i)) g_ai_list.add(ai);
				}
				g_ai_synced = true;
			}
		}
		if (!g_gear_synced)
		{
			void* klass = il2cpp::find_class("", "GearManager");
			void* list = klass ? il2cpp::get_static_field_value(klass, "m_Gear") : nullptr;
			if (list)
			{
				void* items = managed_list_items(list);
				const int count = managed_list_count(list);
				for (int i = 0; i < count && i < 65536; ++i)
				{
					if (void* gi = managed_array_at(items, i)) g_gear_list.add(gi);
				}
				g_gear_synced = true;
			}
		}
		return g_ai_synced && g_gear_synced;
	}
}
