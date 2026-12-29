#pragma once

class command;

namespace services::hotkeys
{
	// Listens for the next key press and binds it to the command. Escape
	// cancels, backspace or delete clears the binding.
	void begin_bind(command* target);
	void cancel_bind();

	// Once per frame: while a bind is armed, waits for a key to go down and
	// installs it on the target command.
	void update();

	bool is_binding(const command* target);

	void reset();

	// Human readable name of a virtual key, e.g. "F6" or "V".
	const char* key_name(int virtual_key);
}
