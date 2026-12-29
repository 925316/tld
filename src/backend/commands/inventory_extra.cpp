#include "stdafx.hpp"
#include "backend/commands.hpp"
#include "game/tracking.hpp"

namespace
{
	class set_all_items_condition : public command
	{
	public:
		set_all_items_condition() : command("Inventory", "Set All Items' Condition") {}

		const char* hint() const override { return "sets every tracked gear item to the chosen condition fraction while enabled"; }

		void on_tick() override
		{
			if (!gear_item_set_normalized_hp) return;
			tracking::gear_list().for_each([&](void* gi)
				{
					if (gi) gear_item_set_normalized_hp(gi, m_condition, true, nullptr);
				});
		}

		void collect_options(std::vector<command_option>& options) override
		{
			options.push_back(float_slider_option("Condition", &m_condition, 0.0f, 1.0f, "%.2f"));
		}

	private:
		float m_condition = 1.0f;
	};

	class degrade_all_items : public command
	{
	public:
		degrade_all_items() : command("Inventory", "All Items Ruined") {}

		const char* hint() const override { return "sets every tracked gear item's condition to 0% while enabled"; }

		void on_tick() override
		{
			if (!gear_item_set_normalized_hp) return;
			tracking::gear_list().for_each([](void* gi)
				{
					if (gi) gear_item_set_normalized_hp(gi, 0.0f, true, nullptr);
				});
		}
	};

	REGISTER_COMMAND(set_all_items_condition)
	REGISTER_COMMAND(degrade_all_items)
}
