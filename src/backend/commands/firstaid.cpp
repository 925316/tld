#include "pch.h"
#include "backend/commands.hpp"
#include "game/gear_iter.hpp"

namespace
{
	class first_aid_boost : public command
	{
	public:
		first_aid_boost() : command("Medical", "First Aid HP Boost") {}

		void on_tick() override
		{
			ForEachGearSubcomponent(Offsets::GearFirstAidItem, [&](void* aid)
				{
					WriteFloat(reinterpret_cast<uintptr_t>(aid), 0x38, m_hp); // m_HPIncrease
				});
		}

		void on_menu() override { ImGui::SliderFloat("HP", &m_hp, 0.0f, 200.0f, "%.0f"); }

	private:
		float m_hp = 100.0f;
	};

	class instant_first_aid : public command
	{
	public:
		instant_first_aid() : command("Medical", "Instant First Aid") {}

		void on_tick() override
		{
			ForEachGearSubcomponent(Offsets::GearFirstAidItem, [](void* aid)
				{
					WriteFloat(reinterpret_cast<uintptr_t>(aid), 0x44, 0.0f); // m_TimeToUseSeconds
				});
		}
	};

	class free_first_aid : public command
	{
	public:
		free_first_aid() : command("Medical", "Free First Aid Use") {}

		void on_tick() override
		{
			ForEachGearSubcomponent(Offsets::GearFirstAidItem, [](void* aid)
				{
					WriteInt(reinterpret_cast<uintptr_t>(aid), 0x50, 0); // m_UnitsPerUse
				});
		}
	};

	class purify_water : public command
	{
	public:
		purify_water() : command("Medical", "Instant Purify Water") {}

		void on_tick() override
		{
			ForEachGearSubcomponent(Offsets::GearPurifyWater, [](void* purify)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(purify);
					WriteFloat(a, 0x28, 0.0f); // m_ProgressBarDurationSeconds
					WriteFloat(a, 0x20, 5.0f); // m_LitersPurify
				});
		}
	};

	REGISTER_COMMAND(first_aid_boost)
	REGISTER_COMMAND(instant_first_aid)
	REGISTER_COMMAND(free_first_aid)
	REGISTER_COMMAND(purify_water)
}
