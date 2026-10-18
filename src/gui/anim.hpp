#pragma once

#include <cmath>

#include <imgui.h>

namespace anim
{
	// Frame rate independent exponential approach. There are no CSS transitions
	// in an immediate mode ui, so a transition is just "move the current value
	// towards the target every frame" - no state machine involved.
	inline float approach(float current, float target, float rate)
	{
		const float step = 1.0f - std::exp(-rate * ImGui::GetIO().DeltaTime);
		return current + (target - current) * step;
	}

	inline ImVec2 approach(const ImVec2& current, const ImVec2& target, float rate)
	{
		return ImVec2(approach(current.x, target.x, rate), approach(current.y, target.y, rate));
	}
}
