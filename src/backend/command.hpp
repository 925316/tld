#pragma once

#include <vector>

// Base class for every command. Registration is automatic via REGISTER_COMMAND;
// the registry dispatches ticks and drives the menu.
class command
{
public:
	command(const char* category, const char* name, int toggle_key = 0);
	virtual ~command() = default;

	// Called once after the game function pointers are resolved.
	virtual void on_startup(uintptr_t game_assembly_base) {}
	// Called every frame while enabled.
	virtual void on_tick() {}
	// Extra widgets rendered under the command's checkbox.
	virtual void on_menu() {}
	// Edge callbacks for toggle transitions.
	virtual void on_enable() {}
	virtual void on_disable() {}
	// Commands that render a button and run once when pressed.
	virtual bool is_action() const { return false; }
	virtual void on_action() {}

	void poll_toggle_key();

	const char* category() const { return m_category; }
	const char* name() const { return m_name; }
	int toggle_key() const { return m_toggle_key; }

	bool& is_enabled() { return m_enabled; }

private:
	const char* m_category;
	const char* m_name;
	int m_toggle_key;
	bool m_key_was_down = false;
	bool m_enabled = false;
};

#define REGISTER_COMMAND(class_name) \
	static class_name g_##class_name; \
	static ::command_registrar g_##class_name##_registrar(&g_##class_name);

// Registers a command whose type takes constructor arguments. The first macro
// argument is used only as the instance name.
#define REGISTER_COMMAND_AS(var_name, type_name, ...) \
	static type_name g_##var_name(__VA_ARGS__); \
	static ::command_registrar g_##var_name##_registrar(&g_##var_name);

struct command_registrar
{
	command_registrar(command* cmd);
};

namespace registry
{
	void startup(uintptr_t game_assembly_base);
	void tick();
	const std::vector<command*>& commands();
}
