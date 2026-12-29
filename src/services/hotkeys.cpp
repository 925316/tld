#include "stdafx.hpp"
#include "services/hotkeys.hpp"

#include <array>

#include "backend/command.hpp"

namespace
{
	// Mouse buttons and the keys windows reserves for itself are not useful as
	// toggles, so the scan window starts after them.
	constexpr int first_virtual_key = 0x08;
	constexpr int last_virtual_key = 0xFE;

	std::array<bool, 256> g_key_was_down{};
	command* g_bind_target = nullptr;
	bool g_armed_this_frame = false;


	bool key_is_down(int virtual_key)
	{
		return (GetAsyncKeyState(virtual_key) & 0x8000) != 0;
	}
}

namespace services::hotkeys
{
	void begin_bind(command* target)
	{
		g_bind_target = target;
		g_armed_this_frame = true;
	}

	void cancel_bind()
	{
		g_bind_target = nullptr;
	}

	bool is_binding(const command* target)
	{
		return g_bind_target != nullptr && g_bind_target == target;
	}

	void reset()
	{
		g_key_was_down.fill(false);
		g_bind_target = nullptr;
		g_armed_this_frame = false;
	}

	void update()
	{
		if (!g_bind_target) return;

		// The click that armed the bind may still hold a key down; snapshot the
		// current state so only a fresh press is accepted.
		const bool snapshot_only = g_armed_this_frame;
		g_armed_this_frame = false;

		for (int key = first_virtual_key; key <= last_virtual_key; ++key)
		{
			const bool down = key_is_down(key);
			const bool pressed = down && !g_key_was_down[key];
			g_key_was_down[key] = down;

			if (snapshot_only || !pressed) continue;

			if (key == VK_ESCAPE)
			{
				cancel_bind();
				return;
			}

			g_bind_target->set_toggle_key(key == VK_DELETE || key == VK_BACK ? 0 : key);
			g_bind_target = nullptr;
			return;
		}
	}

	const char* key_name(int virtual_key)
	{
		static char name[32]{};

		if (virtual_key == 0)
		{
			snprintf(name, sizeof(name), "none");
			return name;
		}

		if (virtual_key >= VK_F1 && virtual_key <= VK_F24)
		{
			snprintf(name, sizeof(name), "F%d", virtual_key - VK_F1 + 1);
			return name;
		}

		if ((virtual_key >= '0' && virtual_key <= '9') || (virtual_key >= 'A' && virtual_key <= 'Z'))
		{
			snprintf(name, sizeof(name), "%c", static_cast<char>(virtual_key));
			return name;
		}

		switch (virtual_key)
		{
		case VK_SPACE: return "Space";
		case VK_TAB: return "Tab";
		case VK_INSERT: return "Ins";
		case VK_HOME: return "Home";
		case VK_END: return "End";
		case VK_PRIOR: return "PgUp";
		case VK_NEXT: return "PgDn";
		default: break;
		}

		snprintf(name, sizeof(name), "0x%02X", virtual_key);
		return name;
	}
}
