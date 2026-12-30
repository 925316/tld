#include "stdafx.hpp"
#include "backend/commands.hpp"
#include "game/gear_iter.hpp"

namespace
{
	class forage_no_hp_loss : public command
	{
	public:
		bool restores_writes() const override { return true; }

		forage_no_hp_loss() : command("Crafting", "Forage No HP Loss") {}

		const char* hint() const override { return "prevents HP loss from foraging while enabled"; }

		void on_tick() override
		{
			for_each_gear_subcomponent(offsets::gear_forage_item, [](void* forage)
				{
					write_float(reinterpret_cast<uintptr_t>(forage), 0x34, 0.0f); // m_HPDecreasePerHourForaging
				});
		}
	};

	class forage_rate : public command
	{
	public:
		bool restores_writes() const override { return true; }

		forage_rate() : command("Crafting", "Forage Rate") {}

		const char* hint() const override { return "sets tinder and wood forage yield per hour with the slider"; }

		void on_tick() override
		{
			for_each_gear_subcomponent(offsets::gear_forage_item, [&](void* forage)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(forage);
					write_float(a, 0x20, m_rate); // Tinder outdoor
					write_float(a, 0x24, m_rate); // Tinder indoor
					write_float(a, 0x28, m_rate); // Softwood
					write_float(a, 0x2C, m_rate); // Hardwood
					write_float(a, 0x30, m_rate); // Reclaimed wood
				});
		}

		void collect_options(std::vector<command_option>& options) override
		{
			options.push_back(float_slider_option("Units per Hour", &m_rate, 0.0f, 20.0f, "%.1f"));
		}

	private:
		float m_rate = 5.0f;
	};

	class instant_break_down : public command
	{
	public:
		bool restores_writes() const override { return true; }

		instant_break_down() : command("Crafting", "Instant Break Down") {}

		const char* hint() const override { return "makes breaking down tracked gear instantaneous while enabled"; }

		void on_tick() override
		{
			for_each_gear_subcomponent(offsets::gear_break_down_item, [](void* bd)
				{
					write_float(reinterpret_cast<uintptr_t>(bd), 0x20, 0.0f); // m_BreakDownTimeModifier
				});
		}
	};

	class instant_mill : public command
	{
	public:
		bool restores_writes() const override { return true; }

		instant_mill() : command("Crafting", "Instant Mill Repair") {}

		const char* hint() const override { return "sets milling machine repair and recovery times to zero while enabled"; }

		void on_tick() override
		{
			for_each_gear_subcomponent(offsets::gear_millable, [](void* mill)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(mill);
					write_int(a, 0x44, 0); // m_RepairDurationMinutes
					write_int(a, 0x48, 0); // m_RecoveryDurationMinutes
				});
		}
	};

	class smash_no_loss : public command
	{
	public:
		bool restores_writes() const override { return true; }

		smash_no_loss() : command("Crafting", "Smash No Condition Loss") {}

		const char* hint() const override { return "makes smashing instant with no smash condition loss while enabled"; }

		void on_tick() override
		{
			for_each_gear_subcomponent(offsets::gear_smashable_item, [](void* smash)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(smash);
					write_int(a, 0x20, 0); // m_MinPercentLoss
					write_int(a, 0x24, 0); // m_MaxPercentLoss
					write_int(a, 0x28, 0); // m_TimeToSmash
				});
		}
	};

	REGISTER_COMMAND(forage_no_hp_loss)
	REGISTER_COMMAND(forage_rate)
	REGISTER_COMMAND(instant_break_down)
	REGISTER_COMMAND(instant_mill)
	REGISTER_COMMAND(smash_no_loss)
}
