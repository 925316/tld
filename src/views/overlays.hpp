#pragma once

namespace views::overlays
{
	// Draws the scene the backend filled during this frame: world markers as
	// overlay text and the game stat windows. Always called, unlike the menu,
	// because markers must stay visible with the menu closed.
	void draw();
}
