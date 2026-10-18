#pragma once

namespace views::overlays
{
	// Draws the scene the backend filled during this frame: world markers as
	// overlay text and the game stat windows. Always called, unlike the menu,
	// because markers must stay visible with the menu closed.
	void draw();

	// The overlays page: which windows are open and what the scene holds.
	void draw_page();
}
