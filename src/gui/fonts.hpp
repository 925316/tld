#pragma once

namespace fonts
{
	// Base size of the whole menu. ImGui 1.92 and newer rasterise fonts on
	// demand, so every other size below is reached with PushFont(NULL, size)
	// instead of loading the same file again at another pixel height.
	constexpr float k_base = 15.0f;
	constexpr float k_tab = 11.0f;
	constexpr float k_heading = 10.5f;
	constexpr float k_small = 12.0f;
	constexpr float k_label = 13.0f;

	// Loads the one font the menu uses. Called once, after CreateContext.
	void load();

	void push(float size);
	void pop();
}
