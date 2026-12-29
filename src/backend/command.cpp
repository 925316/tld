#include "stdafx.hpp"
#include "backend/command.hpp"

#include "game/scene.hpp"

namespace
{
	std::vector<command*>& command_list()
	{
		static std::vector<command*> instance;
		return instance;
	}
}

command::command(const char* category, const char* name, int toggle_key, const char* hint)
	: m_category(category)
	, m_name(name)
	, m_toggle_key(toggle_key)
	, m_hint(hint)
{
}

command_registrar::command_registrar(command* feature)
{
	command_list().push_back(feature);
}

void command::poll_toggle_key()
{
	if (m_toggle_key == 0) return;

	bool down = (GetAsyncKeyState(m_toggle_key) & 0x8000) != 0;
	if (down && !m_key_was_down)
	{
		m_enabled = !m_enabled;
	}
	m_key_was_down = down;
}

void command::reset()
{
	m_enabled = false;
	m_key_was_down = false;
}

namespace registry
{
	void startup(uintptr_t game_assembly_base)
	{
		for (command* feature : command_list())
		{
			feature->on_startup(game_assembly_base);
		}
	}

	void tick()
	{
		clear_scene();

		for (command* feature : command_list())
		{
			bool was_enabled = feature->is_enabled();
			feature->poll_toggle_key();

			if (!was_enabled && feature->is_enabled()) feature->on_enable();
			if (was_enabled && !feature->is_enabled()) feature->on_disable();

			if (feature->is_enabled())
			{
				feature->on_tick();
			}
		}
	}

	void shutdown()
	{
		for (command* feature : command_list())
		{
			feature->reset();
			feature->on_shutdown();
		}
		clear_scene();
		std::vector<command*>().swap(command_list());
	}

	const std::vector<command*>& commands()
	{
		return command_list();
	}
}
