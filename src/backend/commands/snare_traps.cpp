#include "pch.h"
#include "backend/commands.hpp"
#include "game/gear_iter.hpp"

namespace
{
	class snare_chance : public command
	{
	public:
		snare_chance() : command("Crafting", "Snare Always Catches") {}

		void on_tick() override
		{
			ForEachGearSubcomponent(Offsets::GearSnareItem, [](void* snare)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(snare);
					WriteFloat(a, 0x58, 1.0f); // m_ChanceSpawnCarcassOnRoll
					WriteFloat(a, 0x5C, 0.0f); // m_ChanceBreakOnRoll
					WriteFloat(a, 0x54, 0.0f); // m_HoursBeforeRoll
				});
		}
	};

	class snare_never_breaks : public command
	{
	public:
		snare_never_breaks() : command("Crafting", "Snare Never Breaks") {}

		void on_tick() override
		{
			ForEachGearSubcomponent(Offsets::GearSnareItem, [](void* snare)
				{
					WriteFloat(reinterpret_cast<uintptr_t>(snare), 0x5C, 0.0f);
				});
		}
	};

	REGISTER_COMMAND(snare_chance)
	REGISTER_COMMAND(snare_never_breaks)
}
