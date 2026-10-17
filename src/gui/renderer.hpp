#pragma once

// D3D11 swap chain plus the ImGui backend lifetime. The overlay itself lives in
// gui.hpp; this file only owns the device, the render target and the frames.
namespace renderer
{
	void init(IDXGISwapChain* swap_chain);
	void new_frame();
	void render();

	void create_render_target(IDXGISwapChain* swap_chain);
	void cleanup_render_target();

	bool ready();
	HWND window();
}
