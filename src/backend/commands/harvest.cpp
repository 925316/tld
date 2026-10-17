#include "pch.h"
#include "backend/commands.hpp"
#include "game/static_list.hpp"

namespace
{
	// HarvestableManager keeps a static List<Harvestable> m_Harvestables.
	class harvest_always_ready : public command
	{
	public:
		harvest_always_ready() : command("World", "Harvestables Always Ready") {}

		void on_tick() override
		{
			ForEachStaticList("HarvestableManager", "m_Harvestables", [](void* harvestable)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(harvestable);
					WriteBool(a, Offsets::HarvestableHarvested, false);
					WriteFloat(a, Offsets::HarvestableRefreshMin, 0.0f);
					WriteFloat(a, Offsets::HarvestableRefreshMax, 0.0f);
				});
		}
	};

	class harvest_extra_units : public command
	{
	public:
		harvest_extra_units() : command("World", "Harvestable Extra Units") {}

		void on_tick() override
		{
			ForEachStaticList("HarvestableManager", "m_Harvestables", [&](void* harvestable)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(harvestable);
					WriteInt(a, Offsets::HarvestableNumPrimary, m_units);
					WriteInt(a, Offsets::HarvestableNumSecondary, m_units);
				});
		}

		void on_menu() override { ImGui::SliderInt("Units", &m_units, 1, 200); }

	private:
		int m_units = 50;
	};

	REGISTER_COMMAND(harvest_always_ready)
	REGISTER_COMMAND(harvest_extra_units)
}
