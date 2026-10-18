#include "stdafx.hpp"
#include "game/abi.hpp"
#include "hooking/hook.hpp"

bool install_hook(uintptr_t rva, void* detour, void** original, const char* label)
{
	if (!g_game_assembly_base)
	{
		std::cout << "[ERROR] hook '" << label << "': game base unknown\n";
		return false;
	}

	MH_STATUS status = MH_CreateHook(reinterpret_cast<void*>(g_game_assembly_base + rva), detour, original);
	if (status != MH_OK)
	{
		std::cout << "[ERROR] hook '" << label << "' failed: " << MH_StatusToString(status) << '\n';
		return false;
	}
	return true;
}
