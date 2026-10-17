#include "pch.h"
#include "backend/commands.hpp"

namespace
{
	// Silences footsteps by zeroing the footstep range scales.
	class silent_footsteps : public command
	{
	public:
		silent_footsteps() : command("Stealth", "No Footstep Sound") {}

		void on_tick() override
		{
			void* pm = Comp(&GM_GetPlayerMovement);
			if (!pm) return;
			uintptr_t a = reinterpret_cast<uintptr_t>(pm);
			WriteFloat(a, Offsets::FootStepRangeScaleCrouched, 0.0f);
			WriteFloat(a, Offsets::FootStepRangeScaleWalking, 0.0f);
		}
	};

	class undetectable : public command
	{
	public:
		undetectable() : command("Stealth", "Invisible To Wildlife") {}

		void on_tick() override
		{
			void* pm = Comp(&GM_GetPlayerMovement);
			if (!pm) return;
			uintptr_t a = reinterpret_cast<uintptr_t>(pm);
			WriteFloat(a, Offsets::DetectionRangeScaleCrouched, 0.0f);
			WriteFloat(a, Offsets::FootStepRangeScaleWalking, 0.0f);
		}
	};

	class detection_range : public command
	{
	public:
		detection_range() : command("Stealth", "Detection Range Scale") {}

		void on_tick() override
		{
			void* pm = Comp(&GM_GetPlayerMovement);
			if (pm) WriteFloat(reinterpret_cast<uintptr_t>(pm), Offsets::DetectionRangeScaleCrouched, m_scale);
		}

		void on_menu() override
		{
			ImGui::SliderFloat("Scale", &m_scale, 0.0f, 2.0f, "%.2f");
		}

	private:
		float m_scale = 0.0f;
	};

	REGISTER_COMMAND(silent_footsteps)
	REGISTER_COMMAND(undetectable)
	REGISTER_COMMAND(detection_range)

	REGISTER_COMMAND_AS(footstep_range_crouched, float_slider_command, "Stealth", "Footstep Range (Crouched)",
		&GM_GetPlayerMovement, Offsets::FootStepRangeScaleCrouched, 0.0f, 0.0f, 2.0f, "%.2f")
	REGISTER_COMMAND_AS(footstep_range_walking, float_slider_command, "Stealth", "Footstep Range (Walking)",
		&GM_GetPlayerMovement, Offsets::FootStepRangeScaleWalking, 0.0f, 0.0f, 2.0f, "%.2f")
}
