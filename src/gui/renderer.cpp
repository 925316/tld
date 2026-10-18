#include "stdafx.hpp"
#include "gui/renderer.hpp"

#include "gui/fonts.hpp"
#include "gui/theme.hpp"

namespace
{
	ID3D11Device* g_device = nullptr;
	ID3D11DeviceContext* g_context = nullptr;
	ID3D11RenderTargetView* g_render_target = nullptr;
	HWND g_window = nullptr;
	bool g_ready = false;
}

namespace renderer
{
	void create_render_target(IDXGISwapChain* swap_chain)
	{
		ID3D11Texture2D* back_buffer = nullptr;
		swap_chain->GetBuffer(0, __uuidof(ID3D11Texture2D), reinterpret_cast<void**>(&back_buffer));
		if (back_buffer)
		{
			g_device->CreateRenderTargetView(back_buffer, nullptr, &g_render_target);
			back_buffer->Release();
		}
	}

	void cleanup_render_target()
	{
		if (g_render_target)
		{
			g_render_target->Release();
			g_render_target = nullptr;
		}
	}

	void init(IDXGISwapChain* swap_chain)
	{
		swap_chain->GetDevice(__uuidof(ID3D11Device), reinterpret_cast<void**>(&g_device));
		g_device->GetImmediateContext(&g_context);

		DXGI_SWAP_CHAIN_DESC desc;
		swap_chain->GetDesc(&desc);
		g_window = desc.OutputWindow;

		create_render_target(swap_chain);

		ImGui::CreateContext();

		// The menu must not touch the file system, so there is no imgui.ini.
		ImGui::GetIO().IniFilename = nullptr;

		fonts::load();
		theme::apply();

		ImGui_ImplWin32_Init(g_window);
		ImGui_ImplDX11_Init(g_device, g_context);
		g_ready = true;
	}

	void new_frame()
	{
		ImGui_ImplDX11_NewFrame();
		ImGui_ImplWin32_NewFrame();
		ImGui::NewFrame();
	}

	void render()
	{
		ImGui::EndFrame();
		ImGui::Render();
		g_context->OMSetRenderTargets(1, &g_render_target, nullptr);
		ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
	}

	bool ready()
	{
		return g_ready;
	}

	HWND window()
	{
		return g_window;
	}
}
