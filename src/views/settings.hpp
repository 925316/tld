#pragma once

namespace views::settings
{
	// Sub tabs of the settings group. The shell asks for the count and the label,
	// then hands the index back to draw().
	int count();
	const char* label(int index);
	void draw(int index);
}
