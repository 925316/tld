#include "stdafx.hpp"
#include "gui/theme.hpp"

namespace
{
	const theme::swatch g_swatches[] = {
		{ "Cyan", 57, 208, 255 },
		{ "Violet", 177, 124, 255 },
		{ "Mint", 52, 224, 138 },
		{ "Amber", 240, 162, 74 },
		{ "Rose", 255, 107, 190 },
		{ "Crimson", 255, 92, 92 },
	};

	constexpr int g_swatch_count = static_cast<int>(sizeof(g_swatches) / sizeof(g_swatches[0]));
	constexpr int g_default_active = 3;
	int g_active = g_default_active;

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

	ImU32 ice()
	{
		return IM_COL32(155, 195, 211, 255);
	}

	ImU32 ice(float alpha)
	{
		return IM_COL32(155, 195, 211, alpha_byte(alpha));
	}

	ImU32 text()
	{
		return IM_COL32(234, 240, 241, 255);
	}

	ImU32 dim()
	{
		return IM_COL32(164, 176, 181, 255);
	}

	ImU32 muted()
	{
		return IM_COL32(118, 130, 137, 255);
	}

	ImU32 line()
	{
		return IM_COL32(255, 255, 255, 18);
	}

	ImU32 bg_top()
	{
		return IM_COL32(17, 23, 28, 255);
	}

	ImU32 bg_bottom()
	{
		return IM_COL32(13, 18, 22, 255);
	}

	ImU32 trough()
	{
		return IM_COL32(11, 17, 21, 255);
	}

	ImU32 surface()
	{
		return IM_COL32(21, 29, 35, 255);
	}

	ImU32 raised()
	{
		return IM_COL32(28, 39, 46, 255);
	}

	ImU32 pressed()
	{
		return IM_COL32(36, 50, 59, 255);
	}

	ImU32 track()
	{
		return IM_COL32(38, 50, 58, 255);
	}

	ImVec4 vec4(ImU32 color)
	{
		return ImGui::ColorConvertU32ToFloat4(color);
	}

	void apply()
	{
		ImGuiStyle& style = ImGui::GetStyle();

		style.WindowRounding = 10.0f;
		style.ChildRounding = 10.0f;
		style.FrameRounding = 6.0f;
		style.PopupRounding = 10.0f;
		style.GrabRounding = 6.0f;
		style.ScrollbarRounding = 4.0f;

		style.WindowBorderSize = 0.0f;
		style.ChildBorderSize = 0.0f;
		style.FrameBorderSize = 0.0f;
		style.PopupBorderSize = 0.0f;

		style.WindowPadding = ImVec2(28.0f, 20.0f);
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
		colors[ImGuiCol_WindowBg] = ImVec4(0.051f, 0.071f, 0.086f, 0.98f);
		colors[ImGuiCol_ChildBg] = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
		colors[ImGuiCol_PopupBg] = ImVec4(0.063f, 0.086f, 0.106f, 0.98f);
		colors[ImGuiCol_Border] = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
		colors[ImGuiCol_BorderShadow] = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);

		colors[ImGuiCol_FrameBg] = vec4(surface());
		colors[ImGuiCol_FrameBgHovered] = vec4(raised());
		colors[ImGuiCol_FrameBgActive] = vec4(pressed());

		colors[ImGuiCol_TitleBg] = vec4(bg_top());
		colors[ImGuiCol_TitleBgActive] = colors[ImGuiCol_TitleBg];
		colors[ImGuiCol_TitleBgCollapsed] = colors[ImGuiCol_TitleBg];

		colors[ImGuiCol_Button] = vec4(surface());
		colors[ImGuiCol_ButtonHovered] = vec4(raised());
		colors[ImGuiCol_ButtonActive] = vec4(pressed());

		colors[ImGuiCol_Header] = vec4(raised());
		colors[ImGuiCol_HeaderHovered] = vec4(raised());
		colors[ImGuiCol_HeaderActive] = vec4(pressed());

		colors[ImGuiCol_CheckMark] = vec4(ice());
		colors[ImGuiCol_SliderGrab] = vec4(ice());
		colors[ImGuiCol_SliderGrabActive] = vec4(accent());

		colors[ImGuiCol_TextSelectedBg] = vec4(ice(0.30f));
		colors[ImGuiCol_InputTextCursor] = vec4(ice());
		colors[ImGuiCol_NavCursor] = vec4(ice(0.80f));

		colors[ImGuiCol_Separator] = vec4(line());
		colors[ImGuiCol_SeparatorHovered] = vec4(ice(0.40f));
		colors[ImGuiCol_SeparatorActive] = vec4(ice());

		colors[ImGuiCol_ScrollbarBg] = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
		colors[ImGuiCol_ScrollbarGrab] = ImVec4(1.0f, 1.0f, 1.0f, 0.14f);
		colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(1.0f, 1.0f, 1.0f, 0.24f);
		colors[ImGuiCol_ScrollbarGrabActive] = vec4(ice(0.50f));

		colors[ImGuiCol_ResizeGrip] = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
		colors[ImGuiCol_ResizeGripHovered] = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
		colors[ImGuiCol_ResizeGripActive] = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);
	}

	void reset()
	{
		g_active = g_default_active;
		if (ImGui::GetCurrentContext() != nullptr) apply();
	}
}
