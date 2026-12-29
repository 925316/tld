#include "stdafx.hpp"
#include "game/abi.hpp"
#include "hooking/hook.hpp"

#include <atomic>
#include <vector>

namespace
{
	std::mutex g_hook_mutex;
	std::vector<void*> g_hook_targets;
	std::atomic<int> g_active_hooks{ 0 };
	bool g_mh_initialized = false;

	void wait_for_callbacks()
	{
		int stable_polls = 0;
		const ULONGLONG started = GetTickCount64();
		while (stable_polls < 3 && GetTickCount64() - started < 5000)
		{
			if (g_active_hooks.load(std::memory_order_acquire) > 0)
			{
				stable_polls = 0;
				Sleep(1);
				continue;
			}

			Sleep(5);
			if (g_active_hooks.load(std::memory_order_acquire) > 0)
			{
				stable_polls = 0;
				continue;
			}

			++stable_polls;
		}
	}
}

hook_scope::hook_scope()
{
	g_active_hooks.fetch_add(1, std::memory_order_acq_rel);
}

hook_scope::~hook_scope()
{
	g_active_hooks.fetch_sub(1, std::memory_order_acq_rel);
}

bool initialize_hooks()
{
	if (g_mh_initialized) return true;

	const MH_STATUS status = MH_Initialize();
	if (status == MH_OK || status == MH_ERROR_ALREADY_INITIALIZED)
	{
		g_mh_initialized = true;
		return true;
	}

	std::cout << "[ERROR] MinHook init failed: " << MH_StatusToString(status) << '\n';
	return false;
}

bool install_hook_at(void* target, void* detour, void** original, const char* label)
{
	if (!target || !detour || !original)
	{
		std::cout << "[ERROR] hook '" << label << "': invalid target\n";
		return false;
	}

	const MH_STATUS status = MH_CreateHook(target, detour, original);
	if (status != MH_OK)
	{
		std::cout << "[ERROR] hook '" << label << "' failed: " << MH_StatusToString(status) << '\n';
		return false;
	}

	std::lock_guard<std::mutex> lock(g_hook_mutex);
	g_hook_targets.push_back(target);
	return true;
}

bool install_hook(uintptr_t rva, void* detour, void** original, const char* label)
{
	if (!g_game_assembly_base)
	{
		std::cout << "[ERROR] hook '" << label << "': game base unknown\n";
		return false;
	}

	return install_hook_at(reinterpret_cast<void*>(g_game_assembly_base + rva), detour, original, label);
}

void shutdown_hooks()
{
	std::vector<void*> targets;
	{
		std::lock_guard<std::mutex> lock(g_hook_mutex);
		targets.swap(g_hook_targets);
	}

	if (!g_mh_initialized)
	{
		targets.clear();
		return;
	}

	MH_DisableHook(MH_ALL_HOOKS);
	wait_for_callbacks();

	for (void* target : targets)
	{
		MH_DisableHook(target);
		MH_RemoveHook(target);
	}

	MH_Uninitialize();
	g_mh_initialized = false;
}
