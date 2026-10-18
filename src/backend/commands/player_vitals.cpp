#include "stdafx.hpp"
#include "backend/command.hpp"
#include "game/abi.hpp"

namespace
{
	void* player_manager()
	{
		return g_game_ready ? get_player_manager(nullptr) : nullptr;
	}

	class invincible : public command
	{
	public:
		invincible() : command("Player", "Invincible") {}

		void on_tick() override
		{
			void* pm = player_manager();
			if (!pm) return;
			uintptr_t addr = reinterpret_cast<uintptr_t>(pm);
			write_bool(addr, offsets::player_invincible, true);
			write_bool(addr, offsets::suspend_condition, true);

			void* cond = get_condition(nullptr);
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
			void* fatigue = get_fatigue(nullptr);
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
			void* freezing = get_freezing(nullptr);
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
			void* hunger = get_hunger(nullptr);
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
			void* thirst = get_thirst(nullptr);
			if (thirst)
			{
				write_float(reinterpret_cast<uintptr_t>(thirst), offsets::current_thirst, 0.0f);
			}
		}
	};

	REGISTER_COMMAND(invincible)
	REGISTER_COMMAND(no_fatigue)
	REGISTER_COMMAND(no_freezing)
	REGISTER_COMMAND(no_hunger)
	REGISTER_COMMAND(no_thirst)
}
