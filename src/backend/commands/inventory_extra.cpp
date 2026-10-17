#include "pch.h"
#include "backend/commands.hpp"
#include "core/tracking.h"

namespace
{
	class set_all_items_condition : public command
	{
	public:
		set_all_items_condition() : command("Inventory", "Set All Items Condition") {}

		void on_tick() override
		{
			if (!GearItem_SetNormalizedHP) return;
			Tracking::GearList().for_each([&](void* gi)
				{
					if (gi) GearItem_SetNormalizedHP(gi, m_condition, true, nullptr);
				});
		}

		void on_menu() override
		{
			ImGui::SliderFloat("Condition", &m_condition, 0.0f, 1.0f, "%.2f");
		}

	private:
		float m_condition = 1.0f;
	};

	class degrade_all_items : public command
	{
	public:
		degrade_all_items() : command("Inventory", "All Items Ruined") {}

		void on_tick() override
		{
			if (!GearItem_SetNormalizedHP) return;
			Tracking::GearList().for_each([](void* gi)
				{
					if (gi) GearItem_SetNormalizedHP(gi, 0.0f, true, nullptr);
				});
		}
	};

	REGISTER_COMMAND(set_all_items_condition)
	REGISTER_COMMAND(degrade_all_items)
}
