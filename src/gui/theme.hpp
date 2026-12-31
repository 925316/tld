#pragma once

#include <imgui.h>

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
	ImU32 ice();
	ImU32 ice(float alpha);
	ImU32 text();
	ImU32 dim();
	ImU32 muted();
	ImU32 line();
	ImU32 bg_top();
	ImU32 bg_bottom();
	ImU32 trough();
	ImU32 surface();
	ImU32 raised();
	ImU32 pressed();
	ImU32 track();

	ImVec4 vec4(ImU32 color);

	void apply();
	void reset();
}
