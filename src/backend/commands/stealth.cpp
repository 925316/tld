#include "stdafx.hpp"
#include "backend/commands.hpp"

namespace
{
	// Silences footsteps by zeroing the footstep range scales.
	class silent_footsteps : public command
	{
	public:
		bool restores_writes() const override { return true; }

		silent_footsteps() : command("Stealth", "No Footstep Sound") {}

		void on_tick() override
		{
			void* pm = comp(&gm_get_player_movement);
			if (!pm) return;
			uintptr_t a = reinterpret_cast<uintptr_t>(pm);
			write_float(a, offsets::foot_step_range_scale_crouched, 0.0f);
			write_float(a, offsets::foot_step_range_scale_walking, 0.0f);
		}

		const char* hint() const override { return "zeroes crouched and walking footstep range so those steps stay silent"; }
	};

	class undetectable : public command
	{
	public:
		bool restores_writes() const override { return true; }

		undetectable() : command("Stealth", "Invisible To Wildlife (Crouched)") {}

		void on_tick() override
		{
			void* pm = comp(&gm_get_player_movement);
			if (!pm) return;
			uintptr_t a = reinterpret_cast<uintptr_t>(pm);
			write_float(a, offsets::detection_range_scale_crouched, 0.0f);
			write_float(a, offsets::foot_step_range_scale_walking, 0.0f);
		}

		const char* hint() const override { return "zeroes crouched wildlife detection range and silences walking footsteps"; }
	};

	class detection_range : public command
	{
	public:
		bool restores_writes() const override { return true; }

		detection_range() : command("Stealth", "Detection Range Scale (Crouched)") {}

		void on_tick() override
		{
			void* pm = comp(&gm_get_player_movement);
			if (pm) write_float(reinterpret_cast<uintptr_t>(pm), offsets::detection_range_scale_crouched, m_scale);
		}

		void collect_options(std::vector<command_option>& options) override
		{
			options.push_back(float_slider_option("Scale", &m_scale, 0.0f, 2.0f, "%.2f"));
		}

		const char* hint() const override { return "scales wildlife detection range against a crouched player; 0 means undetectable"; }

	private:
		float m_scale = 0.0f;
	};

	REGISTER_COMMAND(silent_footsteps)
	REGISTER_COMMAND(undetectable)
	REGISTER_COMMAND(detection_range)

	REGISTER_COMMAND_AS(footstep_range_crouched, float_slider_command, "Stealth", "Footstep Range (Crouched)",
		&gm_get_player_movement, offsets::foot_step_range_scale_crouched, 0.0f, 0.0f, 2.0f, "%.2f",
		"scales how far crouched footsteps are heard; 0 makes them silent")
	REGISTER_COMMAND_AS(footstep_range_walking, float_slider_command, "Stealth", "Footstep Range (Walking)",
		&gm_get_player_movement, offsets::foot_step_range_scale_walking, 0.0f, 0.0f, 2.0f, "%.2f",
		"scales how far walking footsteps are heard; 0 makes them silent")
}
