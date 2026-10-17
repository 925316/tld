#include "pch.h"
#include "backend/commands.hpp"

namespace
{
	void* FPSPlayer()
	{
		return comp(&gm_get_vp_fps_player);
	}

	void* fps_controller()
	{
		void* player = FPSPlayer();
		return player ? read_ptr(reinterpret_cast<uintptr_t>(player), offsets::fps_player_controller) : nullptr;
	}

	// Keeps sprint stamina topped up.
	class unlimited_sprint : public command
	{
	public:
		unlimited_sprint() : command("Movement", "Unlimited Sprint") {}

		void on_tick() override
		{
			void* pm = comp(&gm_get_player_movement);
			if (!pm) return;
			uintptr_t p = reinterpret_cast<uintptr_t>(pm);
			write_float(p, offsets::sprint_stamina, read_float(p, offsets::max_sprint_stamina));
		}
	};

	class move_speed : public command
	{
	public:
		move_speed() : command("Movement", "Movement Speed") {}

		void on_tick() override
		{
			void* c = fps_controller();
			if (!c) return;
			uintptr_t a = reinterpret_cast<uintptr_t>(c);
			write_float(a, offsets::motor_velocity_min, m_min);
			write_float(a, offsets::motor_velocity_max, m_max);
		}

		void collect_options(std::vector<command_option>& options) override
		{
			options.push_back(float_slider_option("Min", &m_min, 0.0f, 30.0f, "%.1f"));
			options.push_back(float_slider_option("Max", &m_max, 0.5f, 40.0f, "%.1f"));
		}

	private:
		float m_min = 2.0f;
		float m_max = 12.0f;
	};

	class jump_force : public command
	{
	public:
		jump_force() : command("Movement", "Jump Force") {}

		void on_tick() override
		{
			void* c = fps_controller();
			if (c) write_float(reinterpret_cast<uintptr_t>(c), offsets::motor_jump_force, m_force);
		}

		void collect_options(std::vector<command_option>& options) override
		{
			options.push_back(float_slider_option("Force", &m_force, 0.0f, 30.0f, "%.1f"));
		}

	private:
		float m_force = 8.0f;
	};

	class gravity : public command
	{
	public:
		gravity() : command("Movement", "Gravity Scale") {}

		void on_tick() override
		{
			void* c = fps_controller();
			if (c) write_float(reinterpret_cast<uintptr_t>(c), offsets::physics_gravity_modifier, m_scale);
		}

		void collect_options(std::vector<command_option>& options) override
		{
			options.push_back(float_slider_option("Gravity", &m_scale, 0.0f, 3.0f, "%.2f"));
		}

	private:
		float m_scale = 1.0f;
	};

	class forced_movement : public command
	{
	public:
		forced_movement() : command("Movement", "Force Walk") {}

		void on_tick() override
		{
			void* pm = comp(&gm_get_player_movement);
			if (pm) write_int(reinterpret_cast<uintptr_t>(pm), offsets::player_forced_movement, 2);
		}
	};

	class force_crouch : public command
	{
	public:
		force_crouch() : command("Movement", "Force Crouch") {}

		void on_tick() override
		{
			void* pm = comp(&gm_get_player_movement);
			if (pm) write_int(reinterpret_cast<uintptr_t>(pm), offsets::player_forced_movement, 1);
		}
	};

	class climb_speed : public command
	{
	public:
		climb_speed() : command("Movement", "Climb Speed") {}

		void on_tick() override
		{
			void* c = comp(&gm_get_player_climb_rope);
			if (!c) return;
			uintptr_t a = reinterpret_cast<uintptr_t>(c);
			write_float(a, offsets::climb_speed_up_fully_rested, m_speed);
			write_float(a, offsets::climb_speed_down_fully_rested, m_speed);
		}

		void collect_options(std::vector<command_option>& options) override
		{
			options.push_back(float_slider_option("Speed", &m_speed, 0.0f, 20.0f, "%.1f"));
		}

	private:
		float m_speed = 3.0f;
	};

	REGISTER_COMMAND(unlimited_sprint)
	REGISTER_COMMAND(move_speed)
	REGISTER_COMMAND(jump_force)
	REGISTER_COMMAND(gravity)
	REGISTER_COMMAND(forced_movement)
	REGISTER_COMMAND(force_crouch)
	REGISTER_COMMAND(climb_speed)

	REGISTER_COMMAND_AS(no_sprint_drain, float_slider_command, "Movement", "Sprint Drain",
		&gm_get_player_movement, offsets::sprint_stamina_usage_per_second, 0.0f, 0.0f, 20.0f, "%.1f")
	REGISTER_COMMAND_AS(no_fall_damage, float_field_command, "Movement", "No Fall Damage",
		&gm_get_fall_damage, offsets::fall_damage_per_meter, 0.0f)
	REGISTER_COMMAND_AS(fall_start_height, float_slider_command, "Movement", "Fall Damage Height",
		&gm_get_fall_damage, offsets::fall_height_start_damage, 999.0f, 0.0f, 999.0f, "%.0f")
	REGISTER_COMMAND_AS(no_fall_clothing_damage, float_field_command, "Movement", "No Fall Clothing Damage",
		&gm_get_fall_damage, offsets::fall_clothing_damage_per_meter, 0.0f)
	REGISTER_COMMAND_AS(rope_no_slip, float_field_command, "Movement", "No Rope Slip",
		&gm_get_player_climb_rope, offsets::climb_slip_chance_initial, 0.0f)
	REGISTER_COMMAND_AS(rope_no_fall, float_field_command, "Movement", "No Rope Fall",
		&gm_get_player_climb_rope, offsets::climb_fall_chance_initial, 0.0f)
	REGISTER_COMMAND_AS(climb_no_stamina_drain, float_field_command, "Movement", "Climb No Stamina Drain",
		&gm_get_player_climb_rope, offsets::climb_stamina_drain_up, 0.0f)
	REGISTER_COMMAND_AS(no_sprain_from_falls, bool_field_command, "Movement", "No Sprain From Falls",
		&gm_get_player_movement, offsets::player_force_no_random_sprain, true)
	REGISTER_COMMAND_AS(no_weight_calorie_burn, float_field_command, "Movement", "No Weight Calorie Burn",
		&gm_get_encumber, offsets::hourly_calorie_burn_per_kg, 0.0f)
}
