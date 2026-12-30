#include "stdafx.hpp"
#include "backend/commands.hpp"
#include "game/gear_iter.hpp"

namespace
{
	class lure_boost : public command
	{
	public:
		bool restores_writes() const override { return true; }

		lure_boost() : command("Fishing", "Lure Catch Boost") {}

		const char* hint() const override { return "sets the lure catch and rare-fish multipliers with the sliders while enabled"; }

		void on_tick() override
		{
			for_each_gear_subcomponent(offsets::gear_lure_item, [&](void* lure)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(lure);
					write_float(a, 0x20, m_catch);   // m_CatchModifier
					write_float(a, 0x24, m_rare);    // m_RareFishModifier
				});
		}

		void collect_options(std::vector<command_option>& options) override
		{
			options.push_back(float_slider_option("Lure Catch Multiplier", &m_catch, 0.0f, 10.0f, "%.1f"));
			options.push_back(float_slider_option("Rare Fish Multiplier", &m_rare, 0.0f, 10.0f, "%.1f"));
		}

	private:
		float m_catch = 5.0f;
		float m_rare = 5.0f;
	};

	class bait_boost : public command
	{
	public:
		bool restores_writes() const override { return true; }

		bait_boost() : command("Fishing", "Bait Weight Boost") {}

		const char* hint() const override { return "sets the minimum fish weight modifier on all baits with the slider"; }

		void on_tick() override
		{
			for_each_gear_subcomponent(offsets::gear_bait_item, [&](void* bait)
				{
					write_float(reinterpret_cast<uintptr_t>(bait), 0x20, m_weight); // m_MinFishWeightModifier
				});
		}

		void collect_options(std::vector<command_option>& options) override
		{
			options.push_back(float_slider_option("Weight Multiplier", &m_weight, 0.0f, 10.0f, "%.1f"));
		}

	private:
		float m_weight = 5.0f;
	};

	REGISTER_COMMAND(lure_boost)
	REGISTER_COMMAND(bait_boost)
}
