#include "stdafx.hpp"
#include "gui/gui.hpp"

#include "backend/command.hpp"
#include "game/camera.hpp"
#include "gui/renderer.hpp"
#include "gui/shell.hpp"
#include "services/services.hpp"
#include "views/overlays.hpp"

// imgui keeps this declaration inside '#if 0' on purpose, so the host has to
// forward declare it (see backends/imgui_impl_win32.h).
extern LRESULT ImGui_ImplWin32_WndProcHandler(HWND, UINT, WPARAM, LPARAM);

namespace
{
	WNDPROC g_original_wnd_proc = nullptr;
	gui* g_instance = nullptr;
	bool g_toggle_was_down = false;

	// Messages the game must not also act on while the menu owns the input.
	bool is_input_message(UINT msg)
	{
		switch (msg)
		{
		case WM_KEYDOWN: case WM_KEYUP: case WM_SYSKEYDOWN: case WM_SYSKEYUP:
		case WM_CHAR: case WM_SYSCHAR: case WM_DEADCHAR: case WM_SYSDEADCHAR:
		case WM_MOUSEMOVE:
		case WM_LBUTTONDOWN: case WM_LBUTTONUP: case WM_LBUTTONDBLCLK:
		case WM_RBUTTONDOWN: case WM_RBUTTONUP: case WM_RBUTTONDBLCLK:
		case WM_MBUTTONDOWN: case WM_MBUTTONUP: case WM_MBUTTONDBLCLK:
		case WM_XBUTTONDOWN: case WM_XBUTTONUP: case WM_XBUTTONDBLCLK:
		case WM_MOUSEWHEEL: case WM_MOUSEHWHEEL:
		case WM_INPUT: case WM_SETCURSOR:
			return true;
		default:
			return false;
		}
	}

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

	// Polled instead of handled in the window procedure so the key also works
	// while the game has keyboard focus and the menu is closed.
	const bool toggle_down = (GetAsyncKeyState(VK_INSERT) & 0x8000) != 0;
	if (toggle_down && !g_toggle_was_down)
	{
		toggle();
	}
	g_toggle_was_down = toggle_down;

	g_camera.update();
	registry::tick();
	services::tick();

	// ImGui draws its own cursor, so the menu stays usable when the game hides
	// or confines the system one. Must be set before the frame starts.
	ImGui::GetIO().MouseDrawCursor = m_open;
	if (m_open)
	{
		ClipCursor(nullptr);
	}

	renderer::new_frame();

	if (m_open)
	{
		shell::draw();
	}

	views::overlays::draw();
	renderer::render();
}

bool gui::wnd_proc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam)
{
	if (ImGui_ImplWin32_WndProcHandler(hwnd, msg, wparam, lparam) != 0)
	{
		return true;
	}

	// Without this, dragging a slider would also move the camera.
	return m_open && is_input_message(msg);
}
