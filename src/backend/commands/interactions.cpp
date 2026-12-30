#include "stdafx.hpp"
#include "backend/commands.hpp"
#include "game/gear_iter.hpp"
#include "game/tracking.hpp"

namespace
{
	class instant_repair : public command
	{
	public:
		bool restores_writes() const override { return true; }

		instant_repair() : command("Equipment", "Instant Repair") {}

		const char* hint() const override { return "sets the time needed to repair any gear to zero minutes"; }

		void on_tick() override
		{
			for_each_gear_subcomponent(offsets::gear_repairable, [](void* c)
				{
					write_int(reinterpret_cast<uintptr_t>(c), offsets::repairable_duration_minutes, 0);
				});
		}
	};

	class instant_sharpen : public command
	{
	public:
		bool restores_writes() const override { return true; }

		instant_sharpen() : command("Equipment", "Instant Sharpening") {}

		const char* hint() const override { return "sets the time needed to sharpen tools to zero minutes"; }

		void on_tick() override
		{
			for_each_gear_subcomponent(offsets::gear_sharpenable, [](void* c)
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
		bool restores_writes() const override { return true; }

		repair_amount() : command("Equipment", "Repair Condition Gain") {}

		const char* hint() const override { return "sets how much condition each repair restores"; }

		void on_tick() override
		{
			for_each_gear_subcomponent(offsets::gear_repairable, [&](void* c)
				{
					write_float(reinterpret_cast<uintptr_t>(c), offsets::repair_condition_increase, m_amount);
				});
		}

		void collect_options(std::vector<command_option>& options) override
		{
			options.push_back(float_slider_option("Condition Gain", &m_amount, 0.0f, 100.0f, "%.0f"));
		}

	private:
		float m_amount = 50.0f;
	};

	REGISTER_COMMAND(instant_repair)
	REGISTER_COMMAND(instant_sharpen)
	REGISTER_COMMAND(repair_amount)
}
