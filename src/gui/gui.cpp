#include "stdafx.hpp"
#include "gui/gui.hpp"

#include "backend/command.hpp"
#include "game/camera.hpp"
#include "gui/renderer.hpp"
#include "gui/shell.hpp"
#include "services/services.hpp"
#include "views/overlays.hpp"

#include <atomic>

// imgui keeps this declaration inside '#if 0' on purpose, so the host has to
// forward declare it (see backends/imgui_impl_win32.h).
extern LRESULT ImGui_ImplWin32_WndProcHandler(HWND, UINT, WPARAM, LPARAM);

namespace
{
	std::atomic<WNDPROC> g_original_wnd_proc{ nullptr };
	std::atomic<gui*> g_instance{ nullptr };
	std::atomic<int> g_wndproc_depth{ 0 };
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
		g_wndproc_depth.fetch_add(1, std::memory_order_acq_rel);

		LRESULT result = 0;
		gui* instance = g_instance.load(std::memory_order_acquire);
		if (instance && instance->wnd_proc(hwnd, msg, wparam, lparam))
		{
			result = 1;
		}
		else
		{
			const WNDPROC original = g_original_wnd_proc.load(std::memory_order_acquire);
			result = original ? CallWindowProc(original, hwnd, msg, wparam, lparam)
				: DefWindowProc(hwnd, msg, wparam, lparam);
		}

		g_wndproc_depth.fetch_sub(1, std::memory_order_acq_rel);
		return result;
	}
}

void gui::on_present(IDXGISwapChain* swap_chain)
{
	if (!renderer::ready())
	{
		renderer::init(swap_chain);

		g_instance.store(this, std::memory_order_release);
		g_original_wnd_proc.store(reinterpret_cast<WNDPROC>(
			SetWindowLongPtr(renderer::window(), GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(wnd_proc_thunk))),
			std::memory_order_release);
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

void gui::shutdown()
{
	const HWND window = renderer::window();
	const WNDPROC original = g_original_wnd_proc.load(std::memory_order_acquire);
	if (window && original && IsWindow(window))
	{
		SetWindowLongPtr(window, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(original));
	}

	g_instance.store(nullptr, std::memory_order_release);

	const ULONGLONG started = GetTickCount64();
	while (g_wndproc_depth.load(std::memory_order_acquire) > 0 && GetTickCount64() - started < 5000)
	{
		Sleep(1);
	}

	g_original_wnd_proc.store(nullptr, std::memory_order_release);
	g_toggle_was_down = false;
	reset();
}

void gui::reset()
{
	m_open = true;
}

void gui::before_resize()
{
	renderer::release_targets();
}

void gui::after_resize(IDXGISwapChain* swap_chain)
{
	renderer::recreate_targets(swap_chain);
}

bool gui::wnd_proc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam)
{
	if (msg == WM_KEYDOWN && wparam == VK_INSERT && (lparam & 0x40000000) == 0
		&& (GetAsyncKeyState(VK_INSERT) & 0x8000) == 0)
	{
		toggle();
		return true;
	}

	if (ImGui_ImplWin32_WndProcHandler(hwnd, msg, wparam, lparam) != 0)
	{
		return true;
	}

	// Without this, dragging a slider would also move the camera.
	return m_open && is_input_message(msg);
}
