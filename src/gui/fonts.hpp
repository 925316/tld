#pragma once

namespace fonts
{
	// Base size of the whole menu. ImGui 1.92 and newer rasterise fonts on
	// demand, so every other size below is reached with PushFont(NULL, size)
	// instead of loading the same file again at another pixel height.
	constexpr float k_base = 20.0f;
	constexpr float k_tab = 17.0f;
	constexpr float k_heading = 13.5f;
	constexpr float k_small = 16.0f;
	constexpr float k_label = 19.0f;

	// Loads the one font the menu uses. Called once, after CreateContext.
	void load();

	void push(float size);
	void pop();
}
