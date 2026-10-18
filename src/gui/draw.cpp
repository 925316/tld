#include "stdafx.hpp"
#include "gui/draw.hpp"

namespace
{
	float fade_alpha(float t, bool center_out)
	{
		const float value = std::clamp(t, 0.0f, 1.0f);

		if (center_out)
		{
			return std::sin(3.14159265f * value);
		}

		return 1.0f - value;
	}
}

namespace draw
{
	ImU32 with_alpha(ImU32 color, float alpha)
	{
		const unsigned value = static_cast<unsigned>(std::clamp(alpha, 0.0f, 1.0f) * 255.0f);
		return (color & 0x00FFFFFFu) | (value << 24);
	}

	void fade_hline(ImDrawList* list, float x0, float x1, float y, ImU32 color,
		float thickness, int segments, bool center_out)
	{
		for (int i = 0; i < segments; ++i)
		{
			const float t0 = static_cast<float>(i) / static_cast<float>(segments);
			const float t1 = static_cast<float>(i + 1) / static_cast<float>(segments);
			const float alpha = fade_alpha((t0 + t1) * 0.5f, center_out);

			list->AddLine(ImVec2(x0 + (x1 - x0) * t0, y), ImVec2(x0 + (x1 - x0) * t1, y),
				with_alpha(color, alpha), thickness);
		}
	}

	void fade_vline(ImDrawList* list, float x, float y0, float y1, ImU32 color,
		float thickness, int segments)
	{
		for (int i = 0; i < segments; ++i)
		{
			const float t0 = static_cast<float>(i) / static_cast<float>(segments);
			const float t1 = static_cast<float>(i + 1) / static_cast<float>(segments);
			const float alpha = fade_alpha((t0 + t1) * 0.5f, true);

			list->AddLine(ImVec2(x, y0 + (y1 - y0) * t0), ImVec2(x, y0 + (y1 - y0) * t1),
				with_alpha(color, alpha), thickness);
		}
	}

	void glow_rect(ImDrawList* list, const ImVec2& min, const ImVec2& max, ImU32 color,
		float rounding, float strength, int layers)
	{
		for (int i = layers; i >= 1; --i)
		{
			const float spread = static_cast<float>(i);
			const float alpha = strength * (1.0f - static_cast<float>(i) / static_cast<float>(layers + 1)) * 0.5f;

			list->AddRectFilled(ImVec2(min.x - spread, min.y - spread), ImVec2(max.x + spread, max.y + spread),
				with_alpha(color, alpha), rounding + spread);
		}
	}

	void glow_bar(ImDrawList* list, const ImVec2& min, const ImVec2& max, ImU32 color,
		float strength, int layers)
	{
		for (int i = layers; i >= 1; --i)
		{
			const float spread = static_cast<float>(i) * 1.5f;
			const float alpha = strength * (1.0f - static_cast<float>(i) / static_cast<float>(layers + 1)) * 0.5f;

			list->AddRectFilled(ImVec2(min.x - spread, min.y - spread), ImVec2(max.x + spread, max.y + spread),
				with_alpha(color, alpha), spread + 1.0f);
		}
	}

	void gradient_panel(ImDrawList* list, const ImVec2& min, const ImVec2& max, ImU32 top,
		ImU32 bottom, float rounding)
	{
		list->AddRectFilled(min, ImVec2(max.x, min.y + rounding), top, rounding, ImDrawFlags_RoundCornersTop);
		list->AddRectFilled(ImVec2(min.x, max.y - rounding), max, bottom, rounding, ImDrawFlags_RoundCornersBottom);
		list->AddRectFilledMultiColor(ImVec2(min.x, min.y + rounding), ImVec2(max.x, max.y - rounding),
			top, top, bottom, bottom);
	}
}
