#pragma once

#include <imgui.h>

namespace draw
{
	ImU32 with_alpha(ImU32 color, float alpha);

	// Hairline rule built from short segments so it can fade. With center_out
	// the fade is symmetric (a glow line), otherwise it dies out towards x1.
	void fade_hline(ImDrawList* list, float x0, float x1, float y, ImU32 color,
		float thickness, int segments, bool center_out);

	// Vertical rule that fades out towards both ends: the column divider.
	void fade_vline(ImDrawList* list, float x, float y0, float y1, ImU32 color,
		float thickness, int segments);

	// Soft glow without a blur pass: stacked translucent rounded rects. Draw it
	// before the shape it belongs to.
	void glow_rect(ImDrawList* list, const ImVec2& min, const ImVec2& max, ImU32 color,
		float rounding, float strength, int layers);

	// Same for a thin bar: the tab underline.
	void glow_bar(ImDrawList* list, const ImVec2& min, const ImVec2& max, ImU32 color,
		float strength, int layers);

	// Rounded vertical gradient. ImDrawList has no rounded multi colour fill, so
	// the gradient stays square and only the two end caps are rounded.
	void gradient_panel(ImDrawList* list, const ImVec2& min, const ImVec2& max, ImU32 top,
		ImU32 bottom, float rounding);
}
