#include "pch.h"
#include "backend/commands.hpp"
#include "core/tracking.h"

namespace
{
	template<typename F>
	void ForEachSubcomponent(uintptr_t fieldOffset, F&& func)
	{
		Tracking::GearList().for_each([&](void* gi)
			{
				if (!gi) return;
				void* component = ReadPtr(reinterpret_cast<uintptr_t>(gi), fieldOffset);
				if (component) func(component);
			});
	}

	class instant_repair : public command
	{
	public:
		instant_repair() : command("Equipment", "Instant Repair") {}

		void on_tick() override
		{
			ForEachSubcomponent(Offsets::GearRepairable, [](void* c)
				{
					WriteInt(reinterpret_cast<uintptr_t>(c), Offsets::RepairableDurationMinutes, 0);
				});
		}
	};

	class instant_sharpen : public command
	{
	public:
		instant_sharpen() : command("Equipment", "Instant Sharpening") {}

		void on_tick() override
		{
			ForEachSubcomponent(Offsets::GearSharpenable, [](void* c)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(c);
					WriteInt(a, Offsets::SharpenDurationMinutesMin, 0);
					WriteInt(a, Offsets::SharpenDurationMinutesMax, 0);
				});
		}
	};

	class repair_amount : public command
	{
	public:
		repair_amount() : command("Equipment", "Repair Condition Amount") {}

		void on_tick() override
		{
			ForEachSubcomponent(Offsets::GearRepairable, [&](void* c)
				{
					WriteFloat(reinterpret_cast<uintptr_t>(c), Offsets::RepairConditionIncrease, m_amount);
				});
		}

		void on_menu() override
		{
			ImGui::SliderFloat("Amount", &m_amount, 0.0f, 100.0f, "%.0f");
		}

	private:
		float m_amount = 50.0f;
	};

	REGISTER_COMMAND(instant_repair)
	REGISTER_COMMAND(instant_sharpen)
	REGISTER_COMMAND(repair_amount)
}
