#pragma once

#include <cstddef>

class command;

namespace widgets
{
	// Small uppercase heading followed by a hairline that fades to the right.
	void section(const char* label);

	bool checkbox(const char* label, bool* value);
	bool slider_float(const char* label, float* value, float min_value, float max_value, const char* format);
	bool slider_int(const char* label, int* value, int min_value, int max_value);
	bool text_input(const char* label, char* buffer, size_t size);
	bool button(const char* text, bool primary);

	// One command: its toggle (or action button), the key chip on the right and
	// the option widgets the command publishes underneath.
	void command_row(command* target);
}
