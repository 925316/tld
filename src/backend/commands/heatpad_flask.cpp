#include "pch.h"
#include "backend/commands.hpp"
#include "game/gear_iter.hpp"

namespace
{
	class heat_pad : public command
	{
	public:
		heat_pad() : command("Equipment", "Heat Pad Boost") {}

		void on_tick() override
		{
			ForEachGearSubcomponent(Offsets::GearHeatPadItem, [&](void* pad)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(pad);
					WriteFloat(a, 0x2C, m_heat);   // m_MaxHeatBonus
					WriteFloat(a, 0x20, 0.0f);     // m_HoursUntilFullyActive
					WriteFloat(a, 0x24, 999.0f);   // m_HoursFullyActive
					WriteFloat(a, 0x28, 999.0f);   // m_HoursUntilExpired
				});
		}

		void on_menu() override { ImGui::SliderFloat("Heat", &m_heat, 0.0f, 60.0f, "%.1f"); }

	private:
		float m_heat = 30.0f;
	};

	class flask_no_heat_loss : public command
	{
	public:
		flask_no_heat_loss() : command("Equipment", "Flask No Heat Loss") {}

		void on_tick() override
		{
			ForEachGearSubcomponent(Offsets::GearInsulatedFlask, [](void* flask)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(flask);
					WriteFloat(a, 0x28, 0.0f); // Indoors
					WriteFloat(a, 0x2C, 0.0f); // Outdoors
				});
		}
	};

	REGISTER_COMMAND(heat_pad)
	REGISTER_COMMAND(flask_no_heat_loss)
}
