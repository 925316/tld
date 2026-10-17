#include "pch.h"
#include "backend/commands.hpp"
#include "game/gear_iter.hpp"

namespace
{
	class lure_boost : public command
	{
	public:
		lure_boost() : command("Fishing", "Lure Catch Boost") {}

		void on_tick() override
		{
			ForEachGearSubcomponent(Offsets::GearLureItem, [&](void* lure)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(lure);
					WriteFloat(a, 0x20, m_catch);   // m_CatchModifier
					WriteFloat(a, 0x24, m_rare);    // m_RareFishModifier
				});
		}

		void on_menu() override
		{
			ImGui::SliderFloat("Catch", &m_catch, 0.0f, 10.0f, "%.1f");
			ImGui::SliderFloat("Rare", &m_rare, 0.0f, 10.0f, "%.1f");
		}

	private:
		float m_catch = 5.0f;
		float m_rare = 5.0f;
	};

	class bait_boost : public command
	{
	public:
		bait_boost() : command("Fishing", "Bait Weight Boost") {}

		void on_tick() override
		{
			ForEachGearSubcomponent(Offsets::GearBaitItem, [&](void* bait)
				{
					WriteFloat(reinterpret_cast<uintptr_t>(bait), 0x20, m_weight); // m_MinFishWeightModifier
				});
		}

		void on_menu() override { ImGui::SliderFloat("Weight", &m_weight, 0.0f, 10.0f, "%.1f"); }

	private:
		float m_weight = 5.0f;
	};

	REGISTER_COMMAND(lure_boost)
	REGISTER_COMMAND(bait_boost)
}
