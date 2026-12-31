#include "stdafx.hpp"
#include "backend/command.hpp"

#include "game/abi.hpp"
#include "game/scene.hpp"
#include "game/tracking.hpp"
#include "hooking/hook.hpp"

namespace
{
	using game_manager_update_fn = void(__fastcall*)(void*, void*);
	game_manager_update_fn g_update_original = nullptr;
	std::mutex g_action_mutex;
	std::vector<command*> g_pending_actions;
	command* g_capture_target = nullptr;
	bool g_tracking_synced = false;

	std::vector<command*>& command_list()
	{
		static std::vector<command*> instance;
		return instance;
	}

	void drain_actions()
	{
		std::vector<command*> pending;
		{
			std::lock_guard<std::mutex> lock(g_action_mutex);
			pending.swap(g_pending_actions);
		}
		for (command* target : pending)
		{
			if (target) target->on_action();
		}
	}

	void capture_write(uintptr_t address, const void* value, size_t size)
	{
		if (g_capture_target) g_capture_target->record_write(address, value, size);
	}

	void __fastcall hk_game_manager_update(void* self, void* method)
	{
		hook_scope scope;
		if (g_update_original) g_update_original(self, method);
		if (!g_tracking_synced) g_tracking_synced = tracking::sync_existing();
		drain_actions();
	}
}

command::command(const char* category, const char* name, int toggle_key, const char* hint)
	: m_category(category)
	, m_name(name)
	, m_toggle_key(toggle_key)
	, m_hint(hint)
	, m_key_was_down(toggle_key != 0 && (GetAsyncKeyState(toggle_key) & 0x8000) != 0)
{
}

command_registrar::command_registrar(command* feature)
{
	command_list().push_back(feature);
}

void command::set_toggle_key(int key)
{
	// A key that is already held while it gets bound must not register as a
	// fresh press on the next poll.
	m_toggle_key = key;
	m_key_was_down = key != 0 && (GetAsyncKeyState(key) & 0x8000) != 0;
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
	m_last_tick_enabled = false;
}

void command::begin_write_capture()
{
	if (!restores_writes()) return;
	g_capture_target = this;
	g_write_observer = &capture_write;
}

void command::end_write_capture()
{
	if (g_capture_target != this) return;
	g_capture_target = nullptr;
	g_write_observer = nullptr;
}

void command::record_write(uintptr_t address, const void* value, size_t size)
{
	if (address == 0 || value == nullptr || size == 0 || size > sizeof(write_snapshot::before)) return;
	for (write_snapshot& snapshot : m_write_snapshots)
	{
		if (snapshot.address != address) continue;
		if (snapshot.size == size) std::memcpy(snapshot.after, value, size);
		return;
	}
	write_snapshot snapshot;
	snapshot.address = address;
	snapshot.size = static_cast<unsigned char>(size);
	std::memcpy(snapshot.before, reinterpret_cast<const void*>(address), size);
	std::memcpy(snapshot.after, value, size);
	m_write_snapshots.push_back(snapshot);
}

void command::restore_writes()
{
	for (auto it = m_write_snapshots.rbegin(); it != m_write_snapshots.rend(); ++it)
	{
		void* address = reinterpret_cast<void*>(it->address);
		MEMORY_BASIC_INFORMATION info{};
		if (VirtualQuery(address, &info, sizeof(info)) != sizeof(info)) continue;
		if (info.State != MEM_COMMIT) continue;
		const DWORD protect = info.Protect & 0xFF;
		if (protect != PAGE_READWRITE && protect != PAGE_WRITECOPY && protect != PAGE_EXECUTE_READWRITE) continue;
		if (std::memcmp(address, it->after, it->size) != 0) continue;
		std::memcpy(address, it->before, it->size);
	}
	m_write_snapshots.clear();
}

namespace registry
{
	void startup(uintptr_t game_assembly_base)
	{
		g_tracking_synced = false;
		if (!g_update_original)
		{
			install_hook(rva::game_manager_update, hk_game_manager_update,
				reinterpret_cast<void**>(&g_update_original), "GameManager.Update");
		}
		for (command* feature : command_list())
		{
			feature->on_startup(game_assembly_base);
		}
	}

	void request_action(command* target)
	{
		if (!target) return;
		std::lock_guard<std::mutex> lock(g_action_mutex);
		g_pending_actions.push_back(target);
	}

	void tick()
	{
		clear_scene();

		for (command* feature : command_list())
		{
			const bool was_enabled = feature->was_enabled_last_tick();
			feature->poll_toggle_key();

			const bool enabled = feature->is_enabled();
			if (!was_enabled && enabled)
			{
				feature->begin_write_capture();
				feature->on_enable();
				feature->end_write_capture();
			}

			if (enabled)
			{
				feature->begin_write_capture();
				feature->on_tick();
				feature->end_write_capture();
			}

			if (was_enabled && !enabled)
			{
				feature->on_disable();
				feature->restore_writes();
			}
			feature->record_tick_state(enabled);
		}
	}

	void shutdown()
	{
		{
			std::lock_guard<std::mutex> lock(g_action_mutex);
			g_pending_actions.clear();
		}
		for (command* feature : command_list())
		{
			feature->reset();
			feature->on_shutdown();
			feature->restore_writes();
		}
		clear_scene();
		std::vector<command*>().swap(command_list());
		g_update_original = nullptr;
		g_tracking_synced = false;
	}

	const std::vector<command*>& commands()
	{
		return command_list();
	}
}
