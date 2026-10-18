#include "stdafx.hpp"
#include "backend/commands.hpp"

namespace
{
	class no_scurvy_impact : public command
	{
	public:
		no_scurvy_impact() : command("Medical", "No Scurvy Impact") {}

		void on_tick() override
		{
			void* scurvy = comp(&gm_get_scurvy);
			if (!scurvy) return;
			uintptr_t a = reinterpret_cast<uintptr_t>(scurvy);
			write_float(a, offsets::scurvy_risk_threshold, 1.0e9f);
			write_float(a, offsets::scurvy_cure_threshold, 0.0f);
			write_float(a, offsets::scurvy_stamina_drain_multiplier, 1.0f);
			write_float(a, offsets::scurvy_fatigue_multiplier, 1.0f);
		}
	};

	REGISTER_COMMAND(no_scurvy_impact)

	REGISTER_COMMAND_AS(scurvy_risk_threshold, float_slider_command, "Medical", "Scurvy Risk Threshold",
		&gm_get_scurvy, offsets::scurvy_risk_threshold, 1.0e9f, 0.0f, 1.0e9f, "%.0f")
}
