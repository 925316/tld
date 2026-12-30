#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

// One extra widget a command owns: a checkbox, a slider or a text box. A
// command only describes it - gui/widgets.cpp renders it - so no ImGui type
// ever leaks into backend/.
struct command_option
{
	const char* m_label = nullptr;
	bool* m_bool_value = nullptr;
	float* m_float_value = nullptr;
	int* m_int_value = nullptr;
	char* m_text_buffer = nullptr;
	size_t m_text_size = 0;
	float m_min_value = 0.0f;
	float m_max_value = 0.0f;
	const char* m_format = "%.2f";
};

inline command_option checkbox_option(const char* label, bool* value)
{
	command_option option;
	option.m_label = label;
	option.m_bool_value = value;
	return option;
}

inline command_option float_slider_option(const char* label, float* value,
	float min_value, float max_value, const char* format = "%.2f")
{
	command_option option;
	option.m_label = label;
	option.m_float_value = value;
	option.m_min_value = min_value;
	option.m_max_value = max_value;
	option.m_format = format;
	return option;
}

inline command_option int_slider_option(const char* label, int* value, int min_value, int max_value)
{
	command_option option;
	option.m_label = label;
	option.m_int_value = value;
	option.m_min_value = static_cast<float>(min_value);
	option.m_max_value = static_cast<float>(max_value);
	return option;
}

inline command_option text_input_option(const char* label, char* buffer, size_t size)
{
	command_option option;
	option.m_label = label;
	option.m_text_buffer = buffer;
	option.m_text_size = size;
	return option;
}

// Base class for every command. Registration is automatic via REGISTER_COMMAND;
// the registry dispatches ticks and drives the menu.
class command
{
public:
	command(const char* category, const char* name, int toggle_key = 0, const char* hint = nullptr);
	virtual ~command() = default;

	// Called once after the game function pointers are resolved.
	virtual void on_startup(uintptr_t game_assembly_base) {}
	// Called every frame while enabled.
	virtual void on_tick() {}
	// Edge callbacks for toggle transitions.
	virtual void on_enable() {}
	virtual void on_disable() {}
	virtual void on_shutdown() {}
	// Commands that render a button and run once when pressed.
	virtual bool is_action() const { return false; }
	virtual void on_action() {}
	// Opt-in snapshot/rollback of fields written via write_* helpers.
	virtual bool restores_writes() const { return false; }

	// The extra widgets this command owns. The view layer renders them under
	// the command's row (see gui/widgets.cpp). Non-const so a command can
	// hand out pointers to its own members.
	virtual void collect_options(std::vector<command_option>& options) {}
	// One-line detail shown in the hover tooltip of the command row.
	virtual const char* hint() const { return m_hint; }

	void poll_toggle_key();

	const char* category() const { return m_category; }
	const char* name() const { return m_name; }
	int toggle_key() const { return m_toggle_key; }
	void set_toggle_key(int key) { m_toggle_key = key; }

	bool& is_enabled() { return m_enabled; }
	bool was_enabled_last_tick() const { return m_last_tick_enabled; }
	void record_tick_state(bool enabled) { m_last_tick_enabled = enabled; }
	void reset();
	void begin_write_capture();
	void end_write_capture();
	void record_write(uintptr_t address, const void* value, size_t size);
	void restore_writes();

private:
	struct write_snapshot
	{
		uintptr_t address = 0;
		unsigned char before[8]{};
		unsigned char after[8]{};
		unsigned char size = 0;
	};

	const char* m_category;
	const char* m_name;
	int m_toggle_key;
	const char* m_hint;
	bool m_key_was_down = false;
	bool m_enabled = false;
	bool m_last_tick_enabled = false;
	std::vector<write_snapshot> m_write_snapshots;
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
	void shutdown();
	void request_action(command* target);
	const std::vector<command*>& commands();
}
