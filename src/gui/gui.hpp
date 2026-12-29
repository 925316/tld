#pragma once

// Overlay lifecycle: owns the per-frame callback, the window procedure and the
// visibility flag. It drives the backend (commands) and the frontend (views).
class gui
{
public:
	void on_present(IDXGISwapChain* swap_chain);
	bool wnd_proc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam);

	// Hooked IDXGISwapChain::ResizeBuffers calls these around the game's own
	// resize so the render target never keeps the back buffer alive.
	void before_resize();
	void after_resize(IDXGISwapChain* swap_chain);

	void shutdown();
	void reset();

	bool is_open() const { return m_open; }
	void set_open(bool open) { m_open = open; }
	void toggle() { m_open = !m_open; }

private:
	bool m_open{ true };
};

inline gui* g_gui = nullptr;
