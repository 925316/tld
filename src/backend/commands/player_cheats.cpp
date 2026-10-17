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
			WriteBool(addr, Offsets::GodMode, true);
			WriteBool(addr, Offsets::SuspendCondition, true);

			void* cond = GetCondition(nullptr);
			if (cond)
			{
				uintptr_t condAddr = reinterpret_cast<uintptr_t>(cond);
				WriteBool(condAddr, Offsets::NeverDie, true);
				WriteFloat(condAddr, Offsets::ConditionHP, ReadFloat(condAddr, Offsets::ConditionMaxHP));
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
				WriteFloat(reinterpret_cast<uintptr_t>(fatigue), Offsets::CurrentFatigue, 0.0f);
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
				WriteFloat(reinterpret_cast<uintptr_t>(freezing), Offsets::CurrentFreezing, 0.0f);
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
				WriteFloat(addr, Offsets::CurrentCalories, ReadFloat(addr, Offsets::MaxCalories));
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
				WriteFloat(reinterpret_cast<uintptr_t>(thirst), Offsets::CurrentThirst, 0.0f);
			}
		}
	};

	REGISTER_COMMAND(god_mode)
	REGISTER_COMMAND(no_fatigue)
	REGISTER_COMMAND(no_freezing)
	REGISTER_COMMAND(no_hunger)
	REGISTER_COMMAND(no_thirst)
}
