#include "stdafx.hpp"
#include "gui/gui.hpp"

#include "backend/command.hpp"
#include "game/camera.hpp"
#include "gui/renderer.hpp"
#include "views/overlays.hpp"
#include "services/services.hpp"
#include "views/root.hpp"

// imgui keeps this declaration inside '#if 0' on purpose, so the host has to
// forward declare it (see backends/imgui_impl_win32.h).
extern LRESULT ImGui_ImplWin32_WndProcHandler(HWND, UINT, WPARAM, LPARAM);

namespace
{
	WNDPROC g_original_wnd_proc = nullptr;
	gui* g_instance = nullptr;

	LRESULT __stdcall wnd_proc_thunk(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam)
	{
		if (g_instance && g_instance->wnd_proc(hwnd, msg, wparam, lparam))
			return true;

		return CallWindowProc(g_original_wnd_proc, hwnd, msg, wparam, lparam);
	}
}

void gui::on_present(IDXGISwapChain* swap_chain)
{
	if (!renderer::ready())
	{
		renderer::init(swap_chain);

		g_instance = this;
		g_original_wnd_proc = reinterpret_cast<WNDPROC>(
			SetWindowLongPtr(renderer::window(), GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(wnd_proc_thunk)));
	}

	g_camera.update();
	registry::tick();
	services::tick();

	renderer::new_frame();
	if (m_open)
		views::root::draw();
	views::overlays::draw();
	renderer::render();
}

bool gui::wnd_proc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam)
{
	return ImGui_ImplWin32_WndProcHandler(hwnd, msg, wparam, lparam);
}
