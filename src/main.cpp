#include "stdafx.hpp"
#include "backend/command.hpp"
#include "game/abi.hpp"
#include "hooking/hook.hpp"
#include "game/tracking.hpp"
#include "gui/gui.hpp"
#include "version.hpp"

namespace
{
	void* g_original_present = nullptr;
	gui g_overlay;

	using Present = HRESULT(__stdcall*)(IDXGISwapChain*, UINT, UINT);

	long __stdcall hk_present(IDXGISwapChain* swap_chain, UINT sync_interval, UINT flags)
	{
		g_overlay.on_present(swap_chain);
		return reinterpret_cast<Present>(g_original_present)(swap_chain, sync_interval, flags);
	}

	DWORD WINAPI start(LPVOID)
	{
		const D3D_FEATURE_LEVEL levels[] = { D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_0 };
		DXGI_SWAP_CHAIN_DESC sd{};
		sd.BufferCount = 1;
		sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
		sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
		sd.OutputWindow = GetForegroundWindow();
		sd.SampleDesc.Count = 1;
		sd.Windowed = TRUE;
		sd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

		ID3D11Device* device = nullptr;
		IDXGISwapChain* swap_chain = nullptr;
		D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0,
			levels, _countof(levels), D3D11_SDK_VERSION,
			&sd, &swap_chain, &device, nullptr, nullptr);

		if (!swap_chain) return 0;

		void*** vtable = *reinterpret_cast<void****>(swap_chain);
		void* present = vtable[8];

		MH_Initialize();
		MH_CreateHook(present, hk_present, &g_original_present);

		std::cout << "[INFO] tld " << build_info::sha1 << " on " << build_info::branch
			<< ", committed " << build_info::date << '\n';
		std::cout << "[INFO] " << build_info::subject << '\n';

		resolve_game_functions();
		tracking::install();
		registry::startup(g_game_assembly_base);

		g_gui = &g_overlay;
		MH_EnableHook(MH_ALL_HOOKS);

		device->Release();
		swap_chain->Release();
		return 0;
	}
}

BOOL APIENTRY DllMain(HMODULE hmodule, DWORD reason, LPVOID)
{
	if (reason == DLL_PROCESS_ATTACH)
	{
		DisableThreadLibraryCalls(hmodule);
		CreateThread(nullptr, 0, start, hmodule, 0, nullptr);
	}
	return TRUE;
}
