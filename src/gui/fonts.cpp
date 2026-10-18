#include "stdafx.hpp"
#include "gui/fonts.hpp"

namespace fonts
{
	void load()
	{
		static const char* candidates[] = {
			"C:\\Windows\\Fonts\\msyh.ttc",    // Microsoft YaHei
			"C:\\Windows\\Fonts\\msyh.ttf",
			"C:\\Windows\\Fonts\\simhei.ttf",  // SimHei
		};

		ImGuiIO& io = ImGui::GetIO();

		for (const char* path : candidates)
		{
			if (GetFileAttributesA(path) == INVALID_FILE_ATTRIBUTES) continue;

			// YaHei also carries latin glyphs, so the menu uses a single face
			// instead of mixing proggy with a merged CJK font. This only reads a
			// system font; the DLL still creates no files of its own.
			if (io.Fonts->AddFontFromFileTTF(path, k_base, nullptr,
					io.Fonts->GetGlyphRangesChineseSimplifiedCommon()) != nullptr)
			{
				ImGui::GetStyle().FontSizeBase = k_base;
				return;
			}
		}

		io.Fonts->AddFontDefaultVector();
		ImGui::GetStyle().FontSizeBase = k_base;
	}

	void push(float size)
	{
		ImGui::PushFont(nullptr, size);
	}

	void pop()
	{
		ImGui::PopFont();
	}
}
