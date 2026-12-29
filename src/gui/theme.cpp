#include "stdafx.hpp"
#include "gui/theme.hpp"

namespace
{
	const theme::swatch g_swatches[] = {
		{ "Cyan", 57, 208, 255 },
		{ "Violet", 177, 124, 255 },
		{ "Mint", 52, 224, 138 },
		{ "Amber", 255, 178, 72 },
		{ "Rose", 255, 107, 190 },
		{ "Crimson", 255, 92, 92 },
	};

	constexpr int g_swatch_count = static_cast<int>(sizeof(g_swatches) / sizeof(g_swatches[0]));
	int g_active = 0;

	unsigned char alpha_byte(float alpha)
	{
		return static_cast<unsigned char>(std::clamp(alpha, 0.0f, 1.0f) * 255.0f);
	}
}

namespace theme
{
	const swatch* swatches(int& count)
	{
		count = g_swatch_count;
		return g_swatches;
	}

	int active()
	{
		return g_active;
	}

	void set_active(int index)
	{
		if (index < 0 || index >= g_swatch_count || index == g_active) return;

		g_active = index;
		apply();
	}

	ImU32 accent()
	{
		const swatch& value = g_swatches[g_active];
		return IM_COL32(value.m_red, value.m_green, value.m_blue, 255);
	}

	ImU32 accent(float alpha)
	{
		const swatch& value = g_swatches[g_active];
		return IM_COL32(value.m_red, value.m_green, value.m_blue, alpha_byte(alpha));
	}

	ImU32 text()
	{
		return IM_COL32(219, 225, 237, 255);
	}

	ImU32 dim()
	{
		return IM_COL32(136, 146, 167, 255);
	}

	ImU32 line()
	{
		return IM_COL32(255, 255, 255, 22);
	}

	ImU32 bg_top()
	{
		return IM_COL32(19, 22, 31, 255);
	}

	ImU32 bg_bottom()
	{
		return IM_COL32(11, 13, 19, 255);
	}

	ImVec4 vec4(ImU32 color)
	{
		return ImGui::ColorConvertU32ToFloat4(color);
	}

	void apply()
	{
		ImGuiStyle& style = ImGui::GetStyle();

		style.WindowRounding = 14.0f;
		style.ChildRounding = 10.0f;
		style.FrameRounding = 8.0f;
		style.PopupRounding = 10.0f;
		style.GrabRounding = 5.0f;
		style.ScrollbarRounding = 5.0f;

		style.WindowBorderSize = 0.0f;
		style.ChildBorderSize = 0.0f;
		style.FrameBorderSize = 0.0f;
		style.PopupBorderSize = 1.0f;

		style.WindowPadding = ImVec2(28.0f, 18.0f);
		style.FramePadding = ImVec2(12.0f, 8.0f);
		style.CellPadding = ImVec2(5.0f, 3.0f);
		style.ItemSpacing = ImVec2(12.0f, 10.0f);
		style.ItemInnerSpacing = ImVec2(8.0f, 6.0f);
		style.IndentSpacing = 18.0f;
		style.ScrollbarSize = 8.0f;
		style.GrabMinSize = 14.0f;

		ImVec4* colors = style.Colors;

		colors[ImGuiCol_Text] = vec4(text());
		colors[ImGuiCol_TextDisabled] = vec4(dim());
		colors[ImGuiCol_WindowBg] = ImVec4(0.055f, 0.062f, 0.078f, 0.96f);
		colors[ImGuiCol_ChildBg] = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
		colors[ImGuiCol_PopupBg] = ImVec4(0.055f, 0.067f, 0.094f, 0.98f);
		colors[ImGuiCol_Border] = vec4(line());
		colors[ImGuiCol_BorderShadow] = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);

		colors[ImGuiCol_FrameBg] = ImVec4(0.0f, 0.0f, 0.0f, 0.40f);
		colors[ImGuiCol_FrameBgHovered] = vec4(accent(0.10f));
		colors[ImGuiCol_FrameBgActive] = vec4(accent(0.16f));

		colors[ImGuiCol_TitleBg] = ImVec4(0.06f, 0.07f, 0.09f, 1.0f);
		colors[ImGuiCol_TitleBgActive] = colors[ImGuiCol_TitleBg];
		colors[ImGuiCol_TitleBgCollapsed] = colors[ImGuiCol_TitleBg];

		colors[ImGuiCol_Button] = ImVec4(1.0f, 1.0f, 1.0f, 0.045f);
		colors[ImGuiCol_ButtonHovered] = vec4(accent(0.14f));
		colors[ImGuiCol_ButtonActive] = vec4(accent(0.22f));

		colors[ImGuiCol_Header] = vec4(accent(0.10f));
		colors[ImGuiCol_HeaderHovered] = vec4(accent(0.16f));
		colors[ImGuiCol_HeaderActive] = vec4(accent(0.22f));

		colors[ImGuiCol_CheckMark] = vec4(accent());
		colors[ImGuiCol_SliderGrab] = vec4(accent(0.55f));
		colors[ImGuiCol_SliderGrabActive] = vec4(accent());

		colors[ImGuiCol_TextSelectedBg] = vec4(accent(0.30f));
		colors[ImGuiCol_InputTextCursor] = vec4(accent());
		colors[ImGuiCol_NavCursor] = vec4(accent(0.60f));

		colors[ImGuiCol_Separator] = vec4(line());
		colors[ImGuiCol_SeparatorHovered] = vec4(accent(0.40f));
		colors[ImGuiCol_SeparatorActive] = vec4(accent());

		colors[ImGuiCol_ScrollbarBg] = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
		colors[ImGuiCol_ScrollbarGrab] = ImVec4(1.0f, 1.0f, 1.0f, 0.14f);
		colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(1.0f, 1.0f, 1.0f, 0.24f);
		colors[ImGuiCol_ScrollbarGrabActive] = vec4(accent(0.50f));

		colors[ImGuiCol_ResizeGrip] = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
		colors[ImGuiCol_ResizeGripHovered] = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
		colors[ImGuiCol_ResizeGripActive] = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
	}

	void reset()
	{
		g_active = 0;
	}
}
