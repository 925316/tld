#pragma once

class command;

// Reusable overlay widgets. The frontend draws every command through exactly
// one of these; the backend never touches ImGui itself.
namespace components
{
	void title(const char* text);
	void sub_title(const char* text);

	// Returns true when the buffer changed.
	bool search_box(char* buffer, size_t size, const char* hint);

	// One row per command: a checkbox for toggles, a button for actions.
	void command_row(command* cmd);
}
