#pragma once

#include <imgui.h>

// One accent colour drives the whole menu: every tint in the style and in the
// custom drawing is derived from it, so switching a theme is a single value.
namespace theme
{
	struct swatch
	{
		const char* m_name;
		unsigned char m_red;
		unsigned char m_green;
		unsigned char m_blue;
	};

	const swatch* swatches(int& count);
	int active();
	void set_active(int index);

	ImU32 accent();
	ImU32 accent(float alpha);
	ImU32 text();
	ImU32 dim();
	ImU32 line();
	ImU32 bg_top();
	ImU32 bg_bottom();

	ImVec4 vec4(ImU32 color);

	// Pushes the palette into ImGuiStyle. Called once at start up and again
	// whenever the accent changes.
	void apply();
	void reset();
}
