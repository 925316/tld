#pragma once

namespace views::features
{
	void reset();

	void draw_page(const char* category);

	// A name can appear under more than one category, so search rows carry it.
	void draw_search(const char* filter);
}
