#include "stdafx.hpp"
#include "backend/commands.hpp"
#include "game/static_list.hpp"

namespace
{
	// HarvestableManager keeps a static List<Harvestable> m_Harvestables.
	class harvest_always_ready : public command
	{
	public:
		bool restores_writes() const override { return true; }

		harvest_always_ready() : command("World", "Harvestables Always Ready") {}

		const char* hint() const override { return "resets every harvestable so it can be gathered again while enabled"; }

		void on_tick() override
		{
			for_each_static_list("HarvestableManager", "m_Harvestables", [](void* harvestable)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(harvestable);
					write_bool(a, offsets::harvestable_harvested, false);
					write_float(a, offsets::harvestable_refresh_min, 0.0f);
					write_float(a, offsets::harvestable_refresh_max, 0.0f);
				});
		}
	};

	class harvest_extra_units : public command
	{
	public:
		bool restores_writes() const override { return true; }

		harvest_extra_units() : command("World", "Harvestable Extra Units") {}

		const char* hint() const override { return "sets the primary and secondary yield of every harvestable with the slider"; }

		void on_tick() override
		{
			for_each_static_list("HarvestableManager", "m_Harvestables", [&](void* harvestable)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(harvestable);
					write_int(a, offsets::harvestable_num_primary, m_units);
					write_int(a, offsets::harvestable_num_secondary, m_units);
				});
		}

		void collect_options(std::vector<command_option>& options) override
		{
			options.push_back(int_slider_option("Units", &m_units, 1, 200));
		}

	private:
		int m_units = 50;
	};

	REGISTER_COMMAND(harvest_always_ready)
	REGISTER_COMMAND(harvest_extra_units)
}
