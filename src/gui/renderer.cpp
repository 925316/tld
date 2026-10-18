#include "stdafx.hpp"
#include "gui/renderer.hpp"

namespace
{
	ID3D11Device* g_device = nullptr;
	ID3D11DeviceContext* g_context = nullptr;
	ID3D11RenderTargetView* g_render_target = nullptr;
	HWND g_window = nullptr;
	bool g_ready = false;

	// imgui's built in font has no CJK glyphs, so a translated menu would render
	// boxes. Merge a system font that has them into the default one, keeping the
	// crisp built in font for latin text. This only reads a Windows font; the
	// DLL still creates no files of its own.
	void load_font()
	{
		static const char* candidates[] = {
			"C:\\Windows\\Fonts\\msyh.ttc",    // Microsoft YaHei
			"C:\\Windows\\Fonts\\msyh.ttf",
			"C:\\Windows\\Fonts\\simhei.ttf",  // SimHei
		};

		ImGuiIO& io = ImGui::GetIO();
		io.Fonts->AddFontDefault();

		for (const char* path : candidates)
		{
			if (GetFileAttributesA(path) == INVALID_FILE_ATTRIBUTES) continue;

			ImFontConfig config;
			config.MergeMode = true;
			if (io.Fonts->AddFontFromFileTTF(path, 16.0f, &config,
					io.Fonts->GetGlyphRangesChineseSimplifiedCommon()))
				return;
		}
	}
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
		load_font();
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
