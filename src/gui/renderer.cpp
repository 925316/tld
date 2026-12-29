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
	bool g_context_created = false;
	bool g_win32_ready = false;
	bool g_dx11_ready = false;

	void create_target(IDXGISwapChain* swap_chain)
	{
		ID3D11Texture2D* back_buffer = nullptr;
		swap_chain->GetBuffer(0, __uuidof(ID3D11Texture2D), reinterpret_cast<void**>(&back_buffer));
		if (back_buffer)
		{
			g_device->CreateRenderTargetView(back_buffer, nullptr, &g_render_target);
			back_buffer->Release();
		}
	}

	void destroy_target()
	{
		if (g_render_target)
		{
			g_render_target->Release();
			g_render_target = nullptr;
		}
	}
}

namespace renderer
{
	void init(IDXGISwapChain* swap_chain)
	{
		swap_chain->GetDevice(__uuidof(ID3D11Device), reinterpret_cast<void**>(&g_device));
		g_device->GetImmediateContext(&g_context);

		DXGI_SWAP_CHAIN_DESC desc;
		swap_chain->GetDesc(&desc);
		g_window = desc.OutputWindow;

		create_target(swap_chain);

		ImGui::CreateContext();
		g_context_created = true;

		// The menu must not touch the file system, so there is no imgui.ini.
		ImGui::GetIO().IniFilename = nullptr;

		fonts::load();
		theme::apply();

		ImGui_ImplWin32_Init(g_window);
		g_win32_ready = true;
		ImGui_ImplDX11_Init(g_device, g_context);
		g_dx11_ready = true;
		g_ready = true;
	}

	void shutdown()
	{
		if (g_context)
		{
			g_context->OMSetRenderTargets(0, nullptr, nullptr);
			g_context->Flush();
		}

		if (g_dx11_ready)
		{
			ImGui_ImplDX11_Shutdown();
			g_dx11_ready = false;
		}
		if (g_win32_ready)
		{
			ImGui_ImplWin32_Shutdown();
			g_win32_ready = false;
		}
		if (g_context_created && ImGui::GetCurrentContext() != nullptr)
		{
			ImGui::DestroyContext();
		}
		g_context_created = false;

		destroy_target();

		if (g_context)
		{
			g_context->Release();
			g_context = nullptr;
		}
		if (g_device)
		{
			g_device->Release();
			g_device = nullptr;
		}

		g_window = nullptr;
		g_ready = false;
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

	void release_targets()
	{
		if (!g_ready) return;

		if (g_context)
		{
			// A bound view is still an outstanding reference to the back buffer,
			// so the context has to let go of it or the resize fails.
			g_context->OMSetRenderTargets(0, nullptr, nullptr);
			g_context->Flush();
		}

		ImGui_ImplDX11_InvalidateDeviceObjects();
		destroy_target();
	}

	void recreate_targets(IDXGISwapChain* swap_chain)
	{
		if (!g_ready) return;

		create_target(swap_chain);
		ImGui_ImplDX11_CreateDeviceObjects();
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
