#pragma once

#include <cstddef>
#include <vector>

class command;

namespace widgets
{
	void reset();

	// Small uppercase heading with 20px space above and 10px below, no rule.
	void section(const char* label);

	void hint(const char* text);

	void key_value(const char* label, const char* value, float row_width = 0.0f);

	// max_width limits the hit area and the label clip to the space that is
	// actually free on the row; 0 means "to the end of the content region".
	bool checkbox(const char* label, bool* value, float max_width = 0.0f);
	bool slider_float(const char* label, float* value, float min_value, float max_value,
		const char* format, float label_width, float widget_width = 0.0f);
	bool slider_int(const char* label, int* value, int min_value, int max_value, float label_width,
		float widget_width = 0.0f);
	bool text_input(const char* label, char* buffer, size_t size, float label_width,
		float widget_width = 0.0f);

	bool button(const char* text, bool primary, float width = 0.0f);

	// Grid column count shared by every grid in the given item list. Items that
	// own options are control rows and do not take part. Returns 0 when the list
	// has no grid items.
	int grid_columns(const std::vector<command*>& items, bool tag_category = false);
	// columns <= 0 derives the grid column count from this flow alone.
	void command_flow(const std::vector<command*>& items, bool tag_category = false, int columns = 0);
}
