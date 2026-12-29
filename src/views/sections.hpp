#pragma once

namespace views::sections
{
	// A top level group of the menu. Feature groups own a list of command
	// categories which become the second level tabs; the settings group has none
	// and draws its own pages instead.
	struct group
	{
		const char* m_label;
		const char* const* m_categories;
		int m_count;
		bool m_settings;
	};

	// Left to right order of the top bar.
	const group* list(int& count);
}
