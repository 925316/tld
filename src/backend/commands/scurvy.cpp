#include "pch.h"
#include "backend/commands.hpp"

namespace
{
	class no_scurvy_impact : public command
	{
	public:
		no_scurvy_impact() : command("Medical", "No Scurvy Impact") {}

		void on_tick() override
		{
			void* scurvy = Comp(&GM_GetScurvy);
			if (!scurvy) return;
			uintptr_t a = reinterpret_cast<uintptr_t>(scurvy);
			WriteFloat(a, Offsets::ScurvyRiskThreshold, 1.0e9f);
			WriteFloat(a, Offsets::ScurvyCureThreshold, 0.0f);
			WriteFloat(a, Offsets::ScurvyStaminaDrainMultiplier, 1.0f);
			WriteFloat(a, Offsets::ScurvyFatigueMultiplier, 1.0f);
		}
	};

	REGISTER_COMMAND(no_scurvy_impact)

	REGISTER_COMMAND_AS(scurvy_risk_threshold, float_slider_command, "Medical", "Scurvy Risk Threshold",
		&GM_GetScurvy, Offsets::ScurvyRiskThreshold, 1.0e9f, 0.0f, 1.0e9f, "%.0f")
}
