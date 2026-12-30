#include "stdafx.hpp"
#include "backend/commands.hpp"
#include "game/gear_iter.hpp"

namespace
{
	class first_aid_boost : public command
	{
	public:
		bool restores_writes() const override { return true; }

		first_aid_boost() : command("Medical", "First Aid HP Boost") {}

		const char* hint() const override { return "sets how much health every first aid item restores"; }

		void on_tick() override
		{
			for_each_gear_subcomponent(offsets::gear_first_aid_item, [&](void* aid)
				{
					write_float(reinterpret_cast<uintptr_t>(aid), 0x38, m_hp); // m_HPIncrease
				});
		}

		void collect_options(std::vector<command_option>& options) override
		{
			options.push_back(float_slider_option("HP", &m_hp, 0.0f, 200.0f, "%.0f"));
		}

	private:
		float m_hp = 100.0f;
	};

	class instant_first_aid : public command
	{
	public:
		bool restores_writes() const override { return true; }

		instant_first_aid() : command("Medical", "Instant First Aid") {}

		const char* hint() const override { return "sets the use time of every first aid item to zero seconds"; }

		void on_tick() override
		{
			for_each_gear_subcomponent(offsets::gear_first_aid_item, [](void* aid)
				{
					write_float(reinterpret_cast<uintptr_t>(aid), 0x44, 0.0f); // m_TimeToUseSeconds
				});
		}
	};

	class free_first_aid : public command
	{
	public:
		bool restores_writes() const override { return true; }

		free_first_aid() : command("Medical", "Unlimited First Aid Uses") {}

		const char* hint() const override { return "makes first aid items consume no units when used"; }

		void on_tick() override
		{
			for_each_gear_subcomponent(offsets::gear_first_aid_item, [](void* aid)
				{
					write_int(reinterpret_cast<uintptr_t>(aid), 0x50, 0); // m_UnitsPerUse
				});
		}
	};

	class purify_water : public command
	{
	public:
		bool restores_writes() const override { return true; }

		purify_water() : command("Medical", "Instant Purify Water (5 L)") {}

		const char* hint() const override { return "makes water purification instant and sets the purified amount to 5 liters"; }

		void on_tick() override
		{
			for_each_gear_subcomponent(offsets::gear_purify_water, [](void* purify)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(purify);
					write_float(a, 0x28, 0.0f); // m_ProgressBarDurationSeconds
					write_float(a, 0x20, 5.0f); // m_LitersPurify
				});
		}
	};

	REGISTER_COMMAND(first_aid_boost)
	REGISTER_COMMAND(instant_first_aid)
	REGISTER_COMMAND(free_first_aid)
	REGISTER_COMMAND(purify_water)
}
