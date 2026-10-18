#include "stdafx.hpp"
#include "backend/commands.hpp"
#include "game/tracking.hpp"

namespace
{
	void kill_all_animals()
	{
		tracking::ai_list().for_each([](void* ai)
			{
				if (ai) write_float(reinterpret_cast<uintptr_t>(ai), offsets::ai_current_hp, 0.0f);
			});
	}

	class one_hit_kill : public command
	{
	public:
		one_hit_kill() : command("Animals", "One Hit Kill") {}

		void on_tick() override
		{
			tracking::ai_list().for_each([](void* ai)
				{
					if (!ai) return;
					uintptr_t a = reinterpret_cast<uintptr_t>(ai);
					if (read_float(a, offsets::ai_current_hp) > 1.0f)
						write_float(a, offsets::ai_current_hp, 1.0f);
				});
		}
	};

	class freeze_animals : public command
	{
	public:
		freeze_animals() : command("Animals", "Freeze Animals") {}

		void on_tick() override
		{
			tracking::ai_list().for_each([](void* ai)
				{
					if (!ai) return;
					uintptr_t a = reinterpret_cast<uintptr_t>(ai);
					write_bool(a, 0xA0, true);                 // m_SpeedForPathfindingOverride
					write_float(a, offsets::ai_override_speed, 0.0f);
				});
		}
	};

	class max_ai_hp : public command
	{
	public:
		max_ai_hp() : command("Animals", "Animals Full HP") {}

		void on_tick() override
		{
			tracking::ai_list().for_each([](void* ai)
				{
					if (!ai) return;
					uintptr_t a = reinterpret_cast<uintptr_t>(ai);
					write_float(a, offsets::ai_current_hp, read_float(a, offsets::ai_max_hp));
				});
		}
	};

	REGISTER_COMMAND(one_hit_kill)
	REGISTER_COMMAND(freeze_animals)
	REGISTER_COMMAND(max_ai_hp)
	REGISTER_COMMAND_AS(kill_all_animals_action, action_command, "Animals", "Kill All Animals", kill_all_animals)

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
