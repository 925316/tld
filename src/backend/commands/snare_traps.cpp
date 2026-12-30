#include "stdafx.hpp"
#include "backend/commands.hpp"
#include "game/gear_iter.hpp"

namespace
{
	class snare_chance : public command
	{
	public:
		bool restores_writes() const override { return true; }

		snare_chance() : command("Crafting", "Snare Always Catches") {}

		const char* hint() const override { return "makes every snare catch on every roll, with no wait and no chance of breaking"; }

		void on_tick() override
		{
			for_each_gear_subcomponent(offsets::gear_snare_item, [](void* snare)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(snare);
					write_float(a, 0x58, 1.0f); // m_ChanceSpawnCarcassOnRoll
					write_float(a, 0x5C, 0.0f); // m_ChanceBreakOnRoll
					write_float(a, 0x54, 0.0f); // m_HoursBeforeRoll
				});
		}
	};

	class snare_never_breaks : public command
	{
	public:
		bool restores_writes() const override { return true; }

		snare_never_breaks() : command("Crafting", "Snare Never Breaks") {}

		const char* hint() const override { return "sets the chance of a snare breaking on a roll to zero"; }

		void on_tick() override
		{
			for_each_gear_subcomponent(offsets::gear_snare_item, [](void* snare)
				{
					write_float(reinterpret_cast<uintptr_t>(snare), 0x5C, 0.0f);
				});
		}
	};

	REGISTER_COMMAND(snare_chance)
	REGISTER_COMMAND(snare_never_breaks)
}
