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

	class instant_cook : public command
	{
	public:
		instant_cook() : command("Crafting", "Instant Cook") {}

		void on_tick() override
		{
			ForEachSubcomponent(Offsets::GearCookable, [](void* c)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(c);
					WriteFloat(a, Offsets::CookTimeMinutes, 0.0f);
					WriteFloat(a, 0x34, 0.0f); // m_ReadyTimeMinutes
				});
		}
	};

	class cook_time : public command
	{
	public:
		cook_time() : command("Crafting", "Cook Time") {}

		void on_tick() override
		{
			ForEachSubcomponent(Offsets::GearCookable, [&](void* c)
				{
					WriteFloat(reinterpret_cast<uintptr_t>(c), Offsets::CookTimeMinutes, m_minutes);
				});
		}

		void on_menu() override
		{
			ImGui::SliderFloat("Minutes", &m_minutes, 0.0f, 120.0f, "%.0f");
		}

	private:
		float m_minutes = 5.0f;
	};

	class instant_ignite : public command
	{
	public:
		instant_ignite() : command("Crafting", "Instant Ignite") {}

		void on_tick() override
		{
			ForEachSubcomponent(Offsets::GearFireStarterItem, [](void* c)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(c);
					WriteFloat(a, Offsets::FireStarterIgniteTinder, 0.0f);
					WriteFloat(a, Offsets::FireStarterIgniteTorch, 0.0f);
				});
		}
	};

	class cooking_speed : public command
	{
	public:
		cooking_speed() : command("Crafting", "Cooking Time Multiplier") {}

		void on_tick() override
		{
			ForEachSubcomponent(Offsets::GearCookingPotItem, [&](void* c)
				{
					WriteFloat(reinterpret_cast<uintptr_t>(c), Offsets::PotCookingTimeMultiplier, m_multiplier);
				});
		}

		void on_menu() override
		{
			ImGui::SliderFloat("Multiplier", &m_multiplier, 0.0f, 5.0f, "%.2f");
		}

	private:
		float m_multiplier = 0.0f;
	};

	REGISTER_COMMAND(instant_cook)
	REGISTER_COMMAND(cook_time)
	REGISTER_COMMAND(instant_ignite)
	REGISTER_COMMAND(cooking_speed)
}
