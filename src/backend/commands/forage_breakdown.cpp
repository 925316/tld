#include "pch.h"
#include "backend/commands.hpp"
#include "game/gear_iter.hpp"

namespace
{
	class forage_no_hp_loss : public command
	{
	public:
		forage_no_hp_loss() : command("Crafting", "Forage No HP Loss") {}

		void on_tick() override
		{
			ForEachGearSubcomponent(Offsets::GearForageItem, [](void* forage)
				{
					WriteFloat(reinterpret_cast<uintptr_t>(forage), 0x34, 0.0f); // m_HPDecreasePerHourForaging
				});
		}
	};

	class forage_rate : public command
	{
	public:
		forage_rate() : command("Crafting", "Forage Rate") {}

		void on_tick() override
		{
			ForEachGearSubcomponent(Offsets::GearForageItem, [&](void* forage)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(forage);
					WriteFloat(a, 0x20, m_rate); // Tinder outdoor
					WriteFloat(a, 0x24, m_rate); // Tinder indoor
					WriteFloat(a, 0x28, m_rate); // Softwood
					WriteFloat(a, 0x2C, m_rate); // Hardwood
					WriteFloat(a, 0x30, m_rate); // Reclaimed wood
				});
		}

		void on_menu() override { ImGui::SliderFloat("Units/hour", &m_rate, 0.0f, 20.0f, "%.1f"); }

	private:
		float m_rate = 5.0f;
	};

	class instant_break_down : public command
	{
	public:
		instant_break_down() : command("Crafting", "Instant Break Down") {}

		void on_tick() override
		{
			ForEachGearSubcomponent(Offsets::GearBreakDownItem, [](void* bd)
				{
					WriteFloat(reinterpret_cast<uintptr_t>(bd), 0x20, 0.0f); // m_BreakDownTimeModifier
				});
		}
	};

	class instant_mill : public command
	{
	public:
		instant_mill() : command("Crafting", "Instant Mill Repair") {}

		void on_tick() override
		{
			ForEachGearSubcomponent(Offsets::GearMillable, [](void* mill)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(mill);
					WriteInt(a, 0x44, 0); // m_RepairDurationMinutes
					WriteInt(a, 0x48, 0); // m_RecoveryDurationMinutes
				});
		}
	};

	class smash_no_loss : public command
	{
	public:
		smash_no_loss() : command("Crafting", "Smash No Condition Loss") {}

		void on_tick() override
		{
			ForEachGearSubcomponent(Offsets::GearSmashableItem, [](void* smash)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(smash);
					WriteInt(a, 0x20, 0); // m_MinPercentLoss
					WriteInt(a, 0x24, 0); // m_MaxPercentLoss
					WriteInt(a, 0x28, 0); // m_TimeToSmash
				});
		}
	};

	REGISTER_COMMAND(forage_no_hp_loss)
	REGISTER_COMMAND(forage_rate)
	REGISTER_COMMAND(instant_break_down)
	REGISTER_COMMAND(instant_mill)
	REGISTER_COMMAND(smash_no_loss)
}
