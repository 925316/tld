#include "stdafx.hpp"
#include "backend/commands.hpp"
#include "game/gear_iter.hpp"

namespace
{
	class heat_pad : public command
	{
	public:
		bool restores_writes() const override { return true; }

		heat_pad() : command("Equipment", "Heat Pad Boost") {}

		const char* hint() const override { return "overrides the heat pad's heat bonus and keeps it active for 999 hours"; }

		void on_tick() override
		{
			for_each_gear_subcomponent(offsets::gear_heat_pad_item, [&](void* pad)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(pad);
					write_float(a, 0x2C, m_heat);   // m_MaxHeatBonus
					write_float(a, 0x20, 0.0f);     // m_HoursUntilFullyActive
					write_float(a, 0x24, 999.0f);   // m_HoursFullyActive
					write_float(a, 0x28, 999.0f);   // m_HoursUntilExpired
				});
		}

		void collect_options(std::vector<command_option>& options) override
		{
			options.push_back(float_slider_option("Heat", &m_heat, 0.0f, 60.0f, "%.1f"));
		}

	private:
		float m_heat = 30.0f;
	};

	class flask_no_heat_loss : public command
	{
	public:
		bool restores_writes() const override { return true; }

		flask_no_heat_loss() : command("Equipment", "Flask Never Loses Heat") {}

		const char* hint() const override { return "stops the insulated flask from losing heat indoors and outdoors"; }

		void on_tick() override
		{
			for_each_gear_subcomponent(offsets::gear_insulated_flask, [](void* flask)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(flask);
					write_float(a, 0x28, 0.0f); // Indoors
					write_float(a, 0x2C, 0.0f); // Outdoors
				});
		}
	};

	REGISTER_COMMAND(heat_pad)
	REGISTER_COMMAND(flask_no_heat_loss)
}
