#pragma once

#include "backend/command.hpp"
#include "game/abi.hpp"

// Small building blocks shared by the feature files. Every helper reads its
// target object lazily (at tick time), so passing the address of a global
// getter is safe even though the getters are null during static init.

inline void* comp(game_component_getter* getter)
{
	if (!g_game_ready || !getter || !*getter) return nullptr;
	return (*getter)(nullptr);
}

// The vp_FPSPlayer component, or nullptr when the player is not loaded.
inline void* fps_player()
{
	return comp(&gm_get_vp_fps_player);
}

// Spawns count copies of a gear asset by name through PlayerManager.
inline void give_item(const char* name, int count)
{
	void* pm = comp(&get_player_manager);
	if (!pm || !player_manager_add_item_console) return;

	System_String* text = make_string(name);
	if (!text) return;

	player_manager_add_item_console(pm, text, count, 1.0f, nullptr);
}

// Writes a constant bool into an object field every frame while enabled.
class bool_field_command : public command
{
public:
	bool_field_command(const char* category, const char* name, game_component_getter* getter,
		uintptr_t offset, bool value, const char* hint = nullptr, int toggle_key = 0)
		: command(category, name, toggle_key, hint)
		, m_getter(getter)
		, m_offset(offset)
		, m_value(value)
	{
	}

	void on_tick() override
	{
		void* obj = comp(m_getter);
		if (obj) write_bool(reinterpret_cast<uintptr_t>(obj), m_offset, m_value);
	}

private:
	game_component_getter* m_getter;
	uintptr_t m_offset;
	bool m_value;
};

// Writes a constant float into an object field every frame while enabled.
class float_field_command : public command
{
public:
	float_field_command(const char* category, const char* name, game_component_getter* getter,
		uintptr_t offset, float value, const char* hint = nullptr)
		: command(category, name, 0, hint)
		, m_getter(getter)
		, m_offset(offset)
		, m_value(value)
	{
	}

	void on_tick() override
	{
		void* obj = comp(m_getter);
		if (obj) write_float(reinterpret_cast<uintptr_t>(obj), m_offset, m_value);
	}

private:
	game_component_getter* m_getter;
	uintptr_t m_offset;
	float m_value;
};

// Writes a constant int into an object field every frame while enabled.
class int_field_command : public command
{
public:
	int_field_command(const char* category, const char* name, game_component_getter* getter,
		uintptr_t offset, int value, const char* hint = nullptr)
		: command(category, name, 0, hint)
		, m_getter(getter)
		, m_offset(offset)
		, m_value(value)
	{
	}

	void on_tick() override
	{
		void* obj = comp(m_getter);
		if (obj) write_int(reinterpret_cast<uintptr_t>(obj), m_offset, m_value);
	}

private:
	game_component_getter* m_getter;
	uintptr_t m_offset;
	int m_value;
};

// Button that runs a callback once per press.
class action_command : public command
{
public:
	action_command(const char* category, const char* name, std::function<void()> action,
		const char* hint = nullptr)
		: command(category, name, 0, hint)
		, m_action(std::move(action))
	{
	}

	bool is_action() const override { return true; }

	void on_action() override
	{
		if (m_action) m_action();
	}

private:
	std::function<void()> m_action;
};

// Runs one of the game's built-in developer-console commands by RVA.
// The commands are static void CONSOLE_xxx() methods on ConsoleManager.
class console_action_command : public command
{
public:
	console_action_command(const char* category, const char* name, uintptr_t rva, const char* hint = nullptr)
		: command(category, name, 0, hint)
		, m_rva(rva)
	{
	}

	bool is_action() const override { return true; }

	void on_action() override
	{
		if (!g_game_assembly_base || m_rva == 0) return;
		using console_fn = void (*)(void*);
		reinterpret_cast<console_fn>(g_game_assembly_base + m_rva)(nullptr);
	}

private:
	uintptr_t m_rva;
};

// Empties one or more managed List<T> fields every frame while enabled.
class clear_lists_command : public command
{
public:
	clear_lists_command(const char* category, const char* name, game_component_getter* getter,
		std::initializer_list<uintptr_t> offsets, const char* hint = nullptr)
		: command(category, name, 0, hint)
		, m_getter(getter)
		, m_offsets(offsets)
	{
	}

	void on_tick() override
	{
		void* obj = comp(m_getter);
		if (!obj) return;
		for (uintptr_t offset : m_offsets)
		{
			clear_managed_list(read_ptr(reinterpret_cast<uintptr_t>(obj), offset));
		}
	}

private:
	game_component_getter* m_getter;
	std::vector<uintptr_t> m_offsets;
};

// Writes a slider-controlled float into an object field every frame.
class float_slider_command : public command
{
public:
	float_slider_command(const char* category, const char* name, game_component_getter* getter,
		uintptr_t offset, float value, float min_value, float max_value, const char* format = "%.2f",
		const char* hint = nullptr)
		: command(category, name, 0, hint)
		, m_getter(getter)
		, m_offset(offset)
		, m_value(value)
		, m_min(min_value)
		, m_max(max_value)
		, m_format(format)
	{
	}

	void on_tick() override
	{
		void* obj = comp(m_getter);
		if (obj) write_float(reinterpret_cast<uintptr_t>(obj), m_offset, m_value);
	}

	void collect_options(std::vector<command_option>& options) override
	{
		options.push_back(float_slider_option("Value", &m_value, m_min, m_max, m_format));
	}

private:
	game_component_getter* m_getter;
	uintptr_t m_offset;
	float m_value;
	float m_min;
	float m_max;
	const char* m_format;
};

// Writes a slider-controlled int into an object field every frame.
class int_slider_command : public command
{
public:
	int_slider_command(const char* category, const char* name, game_component_getter* getter,
		uintptr_t offset, int value, int min_value, int max_value, const char* hint = nullptr)
		: command(category, name, 0, hint)
		, m_getter(getter)
		, m_offset(offset)
		, m_value(value)
		, m_min(min_value)
		, m_max(max_value)
	{
	}

	void on_tick() override
	{
		void* obj = comp(m_getter);
		if (obj) write_int(reinterpret_cast<uintptr_t>(obj), m_offset, m_value);
	}

	void collect_options(std::vector<command_option>& options) override
	{
		options.push_back(int_slider_option("Value", &m_value, m_min, m_max));
	}

private:
	game_component_getter* m_getter;
	uintptr_t m_offset;
	int m_value;
	int m_min;
	int m_max;
};

// Writes a constant bool into a static field (via klass->static_fields).
class static_bool_field_command : public command
{
public:
	static_bool_field_command(const char* category, const char* name, game_component_getter* getter,
		uintptr_t offset, bool value, const char* hint = nullptr)
		: command(category, name, 0, hint)
		, m_getter(getter)
		, m_offset(offset)
		, m_value(value)
	{
	}

	void on_tick() override
	{
		void* obj = comp(m_getter);
		if (obj) write_static_bool(obj, m_offset, m_value);
	}

private:
	game_component_getter* m_getter;
	uintptr_t m_offset;
	bool m_value;
};

// Writes a slider-controlled float into a static field.
class static_float_slider_command : public command
{
public:
	static_float_slider_command(const char* category, const char* name, game_component_getter* getter,
		uintptr_t offset, float value, float min_value, float max_value, const char* format = "%.2f",
		const char* hint = nullptr)
		: command(category, name, 0, hint)
		, m_getter(getter)
		, m_offset(offset)
		, m_value(value)
		, m_min(min_value)
		, m_max(max_value)
		, m_format(format)
	{
	}

	void on_tick() override
	{
		void* obj = comp(m_getter);
		if (obj) write_static_float(obj, m_offset, m_value);
	}

	void collect_options(std::vector<command_option>& options) override
	{
		options.push_back(float_slider_option("Value", &m_value, m_min, m_max, m_format));
	}

private:
	game_component_getter* m_getter;
	uintptr_t m_offset;
	float m_value;
	float m_min;
	float m_max;
	const char* m_format;
};
