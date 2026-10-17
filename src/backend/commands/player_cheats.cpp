#include "pch.h"
#include "backend/command.hpp"
#include "core/game.h"

namespace
{
	void* PlayerManager()
	{
		return g_gameReady ? GetPlayerManager(nullptr) : nullptr;
	}

	class god_mode : public command
	{
	public:
		god_mode() : command("Player", "God Mode") {}

		void on_tick() override
		{
			void* pm = PlayerManager();
			if (!pm) return;
			uintptr_t addr = reinterpret_cast<uintptr_t>(pm);
			write_bool(addr, offsets::god_mode, true);
			write_bool(addr, offsets::suspend_condition, true);

			void* cond = GetCondition(nullptr);
			if (cond)
			{
				uintptr_t cond_addr = reinterpret_cast<uintptr_t>(cond);
				write_bool(cond_addr, offsets::never_die, true);
				write_float(cond_addr, offsets::condition_hp, read_float(cond_addr, offsets::condition_max_hp));
			}
		}
	};

	class no_fatigue : public command
	{
	public:
		no_fatigue() : command("Player", "No Fatigue") {}

		void on_tick() override
		{
			void* fatigue = GetFatigue(nullptr);
			if (fatigue)
			{
				write_float(reinterpret_cast<uintptr_t>(fatigue), offsets::current_fatigue, 0.0f);
			}
		}
	};

	class no_freezing : public command
	{
	public:
		no_freezing() : command("Player", "No Freezing") {}

		void on_tick() override
		{
			void* freezing = GetFreezing(nullptr);
			if (freezing)
			{
				write_float(reinterpret_cast<uintptr_t>(freezing), offsets::current_freezing, 0.0f);
			}
		}
	};

	class no_hunger : public command
	{
	public:
		no_hunger() : command("Player", "No Hunger") {}

		void on_tick() override
		{
			void* hunger = GetHunger(nullptr);
			if (hunger)
			{
				uintptr_t addr = reinterpret_cast<uintptr_t>(hunger);
				write_float(addr, offsets::current_calories, read_float(addr, offsets::max_calories));
			}
		}
	};

	class no_thirst : public command
	{
	public:
		no_thirst() : command("Player", "No Thirst") {}

		void on_tick() override
		{
			void* thirst = GetThirst(nullptr);
			if (thirst)
			{
				write_float(reinterpret_cast<uintptr_t>(thirst), offsets::current_thirst, 0.0f);
			}
		}
	};

	REGISTER_COMMAND(god_mode)
	REGISTER_COMMAND(no_fatigue)
	REGISTER_COMMAND(no_freezing)
	REGISTER_COMMAND(no_hunger)
	REGISTER_COMMAND(no_thirst)
}
