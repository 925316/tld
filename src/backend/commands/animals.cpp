#include "pch.h"
#include "backend/commands.hpp"
#include "core/tracking.h"

namespace
{
	void KillAllAnimals()
	{
		Tracking::AiList().for_each([](void* ai)
			{
				if (ai) WriteFloat(reinterpret_cast<uintptr_t>(ai), Offsets::AiCurrentHP, 0.0f);
			});
	}

	class one_hit_kill : public command
	{
	public:
		one_hit_kill() : command("Animals", "One Hit Kill") {}

		void on_tick() override
		{
			Tracking::AiList().for_each([](void* ai)
				{
					if (!ai) return;
					uintptr_t a = reinterpret_cast<uintptr_t>(ai);
					if (ReadFloat(a, Offsets::AiCurrentHP) > 1.0f)
						WriteFloat(a, Offsets::AiCurrentHP, 1.0f);
				});
		}
	};

	class freeze_animals : public command
	{
	public:
		freeze_animals() : command("Animals", "Freeze Animals") {}

		void on_tick() override
		{
			Tracking::AiList().for_each([](void* ai)
				{
					if (!ai) return;
					uintptr_t a = reinterpret_cast<uintptr_t>(ai);
					WriteBool(a, 0xA0, true);                 // m_SpeedForPathfindingOverride
					WriteFloat(a, Offsets::AiOverrideSpeed, 0.0f);
				});
		}
	};

	class max_ai_hp : public command
	{
	public:
		max_ai_hp() : command("Animals", "Animals Full HP") {}

		void on_tick() override
		{
			Tracking::AiList().for_each([](void* ai)
				{
					if (!ai) return;
					uintptr_t a = reinterpret_cast<uintptr_t>(ai);
					WriteFloat(a, Offsets::AiCurrentHP, ReadFloat(a, Offsets::AiMaxHP));
				});
		}
	};

	REGISTER_COMMAND(one_hit_kill)
	REGISTER_COMMAND(freeze_animals)
	REGISTER_COMMAND(max_ai_hp)
	REGISTER_COMMAND_AS(kill_all_animals_action, action_command, "Animals", "Kill All Animals", KillAllAnimals)

	REGISTER_COMMAND_AS(spawn_wolf, action_command, "Animals", "Spawn Wolf", [] { if (Console_SpawnWolf) Console_SpawnWolf(nullptr); })
	REGISTER_COMMAND_AS(spawn_wolf_starving, action_command, "Animals", "Spawn Starving Wolf", [] { if (Console_SpawnWolfStarving) Console_SpawnWolfStarving(nullptr); })
	REGISTER_COMMAND_AS(spawn_grey_wolf, action_command, "Animals", "Spawn Grey Wolf", [] { if (Console_SpawnGreyWolf) Console_SpawnGreyWolf(nullptr); })
	REGISTER_COMMAND_AS(spawn_aurora_wolf, action_command, "Animals", "Spawn Aurora Wolf", [] { if (Console_SpawnAuroraWolf) Console_SpawnAuroraWolf(nullptr); })
	REGISTER_COMMAND_AS(spawn_bear, action_command, "Animals", "Spawn Bear", [] { if (Console_SpawnBear) Console_SpawnBear(nullptr); })
	REGISTER_COMMAND_AS(spawn_aurora_bear, action_command, "Animals", "Spawn Aurora Bear", [] { if (Console_SpawnAuroraBear) Console_SpawnAuroraBear(nullptr); })
	REGISTER_COMMAND_AS(spawn_moose, action_command, "Animals", "Spawn Moose", [] { if (Console_SpawnMoose) Console_SpawnMoose(nullptr); })
	REGISTER_COMMAND_AS(spawn_stag, action_command, "Animals", "Spawn Stag", [] { if (Console_SpawnStag) Console_SpawnStag(nullptr); })
	REGISTER_COMMAND_AS(spawn_doe, action_command, "Animals", "Spawn Doe", [] { if (Console_SpawnDoe) Console_SpawnDoe(nullptr); })
	REGISTER_COMMAND_AS(spawn_rabbit, action_command, "Animals", "Spawn Rabbit", [] { if (Console_SpawnRabbit) Console_SpawnRabbit(nullptr); })
	REGISTER_COMMAND_AS(spawn_ptarmigan, action_command, "Animals", "Spawn Ptarmigan", [] { if (Console_SpawnPtarmigan) Console_SpawnPtarmigan(nullptr); })
	REGISTER_COMMAND_AS(spawn_cougar, action_command, "Animals", "Spawn Cougar", [] { if (Console_SpawnCougar) Console_SpawnCougar(nullptr); })
}
