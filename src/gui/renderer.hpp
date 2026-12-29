#pragma once

// D3D11 swap chain plus the ImGui backend lifetime. The overlay itself lives in
// gui.hpp; this file only owns the device, the render target and the frames.
namespace renderer
{
	void init(IDXGISwapChain* swap_chain);
	void shutdown();
	void new_frame();
	void render();

	// Called around IDXGISwapChain::ResizeBuffers. Dxgi refuses to resize while a
	// view onto the back buffer is still alive, so the render target has to be
	// dropped before the game resizes and rebuilt afterwards.
	void release_targets();
	void recreate_targets(IDXGISwapChain* swap_chain);

	bool ready();
	HWND window();
}
