#include "pch.h"
#include "backend/commands.hpp"
#include "game/tracking.hpp"

namespace
{
	template<typename F>
	void for_each_subcomponent(uintptr_t field_offset, F&& func)
	{
		tracking::gear_list().for_each([&](void* gi)
			{
				if (!gi) return;
				void* component = read_ptr(reinterpret_cast<uintptr_t>(gi), field_offset);
				if (component) func(component);
			});
	}

	class instant_repair : public command
	{
	public:
		instant_repair() : command("Equipment", "Instant Repair") {}

		void on_tick() override
		{
			for_each_subcomponent(offsets::gear_repairable, [](void* c)
				{
					write_int(reinterpret_cast<uintptr_t>(c), offsets::repairable_duration_minutes, 0);
				});
		}
	};

	class instant_sharpen : public command
	{
	public:
		instant_sharpen() : command("Equipment", "Instant Sharpening") {}

		void on_tick() override
		{
			for_each_subcomponent(offsets::gear_sharpenable, [](void* c)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(c);
					write_int(a, offsets::sharpen_duration_minutes_min, 0);
					write_int(a, offsets::sharpen_duration_minutes_max, 0);
				});
		}
	};

	class repair_amount : public command
	{
	public:
		repair_amount() : command("Equipment", "Repair Condition Amount") {}

		void on_tick() override
		{
			for_each_subcomponent(offsets::gear_repairable, [&](void* c)
				{
					write_float(reinterpret_cast<uintptr_t>(c), offsets::repair_condition_increase, m_amount);
				});
		}

		void collect_options(std::vector<command_option>& options) override
		{
			options.push_back(float_slider_option("Amount", &m_amount, 0.0f, 100.0f, "%.0f"));
		}

	private:
		float m_amount = 50.0f;
	};

	REGISTER_COMMAND(instant_repair)
	REGISTER_COMMAND(instant_sharpen)
	REGISTER_COMMAND(repair_amount)
}
