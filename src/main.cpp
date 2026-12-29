#include "stdafx.hpp"
#include "backend/command.hpp"
#include "game/abi.hpp"
#include "game/camera.hpp"
#include "game/il2cpp_api.hpp"
#include "game/scene.hpp"
#include "game/static_list.hpp"
#include "hooking/hook.hpp"
#include "game/tracking.hpp"
#include "gui/gui.hpp"
#include "gui/renderer.hpp"
#include "gui/shell.hpp"
#include "gui/theme.hpp"
#include "gui/widgets.hpp"
#include "services/services.hpp"
#include "version.hpp"
#include "views/features.hpp"
#include "views/language.hpp"

#include <atomic>

namespace
{
	constexpr wchar_t kProbeClassName[] = L"tld_overlay_probe";

	void* g_original_present = nullptr;
	void* g_original_resize_buffers = nullptr;
	gui g_overlay;
	std::atomic<bool> g_shutdown_requested{ false };

	HWND create_probe_window(bool& class_registered)
	{
		class_registered = false;
		const HINSTANCE instance = GetModuleHandleW(nullptr);
		WNDCLASSW window_class{};
		window_class.lpfnWndProc = DefWindowProcW;
		window_class.hInstance = instance;
		window_class.lpszClassName = kProbeClassName;
		const ATOM atom = RegisterClassW(&window_class);
		if (atom)
		{
			class_registered = true;
		}
		else if (GetLastError() != ERROR_CLASS_ALREADY_EXISTS)
		{
			return nullptr;
		}

		return CreateWindowExW(0, kProbeClassName, L"", WS_OVERLAPPEDWINDOW,
			0, 0, 64, 64, nullptr, nullptr, instance, nullptr);
	}

	void destroy_probe_window(HWND window, bool class_registered)
	{
		if (window) DestroyWindow(window);
		if (class_registered) UnregisterClassW(kProbeClassName, GetModuleHandleW(nullptr));
	}

	using Present = HRESULT(__stdcall*)(IDXGISwapChain*, UINT, UINT);
	using ResizeBuffers = HRESULT(__stdcall*)(IDXGISwapChain*, UINT, UINT, UINT, DXGI_FORMAT, UINT);

	long __stdcall hk_present(IDXGISwapChain* swap_chain, UINT sync_interval, UINT flags)
	{
		hook_scope scope;
		g_overlay.on_present(swap_chain);
		return reinterpret_cast<Present>(g_original_present)(swap_chain, sync_interval, flags);
	}

	HRESULT __stdcall hk_resize_buffers(IDXGISwapChain* swap_chain, UINT buffer_count, UINT width,
		UINT height, DXGI_FORMAT format, UINT flags)
	{
		hook_scope scope;
		g_overlay.before_resize();

		const HRESULT result = reinterpret_cast<ResizeBuffers>(g_original_resize_buffers)(
			swap_chain, buffer_count, width, height, format, flags);

		g_overlay.after_resize(swap_chain);
		return result;
	}

	DWORD WINAPI start(LPVOID)
	{
		// The target window may belong to the loader's console and vanish before
		// the device is created, so the probe swap chain gets its own window.
		bool class_registered = false;
		const HWND probe_window = create_probe_window(class_registered);
		if (!probe_window)
		{
			if (class_registered) UnregisterClassW(kProbeClassName, GetModuleHandleW(nullptr));
			return 0;
		}

		const D3D_FEATURE_LEVEL levels[] = { D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_0 };
		DXGI_SWAP_CHAIN_DESC sd{};
		sd.BufferCount = 1;
		sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
		sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
		sd.OutputWindow = probe_window;
		sd.SampleDesc.Count = 1;
		sd.Windowed = TRUE;
		sd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

		ID3D11Device* device = nullptr;
		IDXGISwapChain* swap_chain = nullptr;
		const HRESULT create_result = D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0,
			levels, _countof(levels), D3D11_SDK_VERSION,
			&sd, &swap_chain, &device, nullptr, nullptr);

		if (FAILED(create_result) || !swap_chain || !device)
		{
			if (swap_chain) swap_chain->Release();
			if (device) device->Release();
			destroy_probe_window(probe_window, class_registered);
			return 0;
		}

		void*** vtable = *reinterpret_cast<void****>(swap_chain);
		void* present = vtable[8];
		void* resize_buffers = vtable[13];

		if (!g_shutdown_requested.load(std::memory_order_acquire))
		{
			if (initialize_hooks())
			{
				install_hook_at(present, hk_present, &g_original_present, "IDXGISwapChain.Present");
				install_hook_at(resize_buffers, hk_resize_buffers, &g_original_resize_buffers, "IDXGISwapChain.ResizeBuffers");
			}

			std::cout << "[INFO] tld " << build_info::sha1 << " on " << build_info::branch
				<< ", committed " << build_info::date << '\n';
			std::cout << "[INFO] " << build_info::subject << '\n';

			resolve_game_functions();

			if (!g_shutdown_requested.load(std::memory_order_acquire))
			{
				tracking::install();
				registry::startup(g_game_assembly_base);
			}

			if (!g_shutdown_requested.load(std::memory_order_acquire))
			{
				g_gui = &g_overlay;
				MH_EnableHook(MH_ALL_HOOKS);
			}
		}

		device->Release();
		swap_chain->Release();
		destroy_probe_window(probe_window, class_registered);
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
