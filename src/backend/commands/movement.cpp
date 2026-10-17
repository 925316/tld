#include "pch.h"
#include "backend/commands.hpp"

namespace
{
	void* FPSPlayer()
	{
		return Comp(&GM_GetVpFPSPlayer);
	}

	void* FPSController()
	{
		void* player = FPSPlayer();
		return player ? ReadPtr(reinterpret_cast<uintptr_t>(player), Offsets::FPSPlayerController) : nullptr;
	}

	// Keeps sprint stamina topped up.
	class unlimited_sprint : public command
	{
	public:
		unlimited_sprint() : command("Movement", "Unlimited Sprint") {}

		void on_tick() override
		{
			void* pm = Comp(&GM_GetPlayerMovement);
			if (!pm) return;
			uintptr_t p = reinterpret_cast<uintptr_t>(pm);
			WriteFloat(p, Offsets::SprintStamina, ReadFloat(p, Offsets::MaxSprintStamina));
		}
	};

	class move_speed : public command
	{
	public:
		move_speed() : command("Movement", "Movement Speed") {}

		void on_tick() override
		{
			void* c = FPSController();
			if (!c) return;
			uintptr_t a = reinterpret_cast<uintptr_t>(c);
			WriteFloat(a, Offsets::MotorVelocityMin, m_min);
			WriteFloat(a, Offsets::MotorVelocityMax, m_max);
		}

		void on_menu() override
		{
			ImGui::SliderFloat("Min", &m_min, 0.0f, 30.0f, "%.1f");
			ImGui::SliderFloat("Max", &m_max, 0.5f, 40.0f, "%.1f");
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
			void* c = FPSController();
			if (c) WriteFloat(reinterpret_cast<uintptr_t>(c), Offsets::MotorJumpForce, m_force);
		}

		void on_menu() override
		{
			ImGui::SliderFloat("Force", &m_force, 0.0f, 30.0f, "%.1f");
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
			void* c = FPSController();
			if (c) WriteFloat(reinterpret_cast<uintptr_t>(c), Offsets::PhysicsGravityModifier, m_scale);
		}

		void on_menu() override
		{
			ImGui::SliderFloat("Gravity", &m_scale, 0.0f, 3.0f, "%.2f");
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
			void* pm = Comp(&GM_GetPlayerMovement);
			if (pm) WriteInt(reinterpret_cast<uintptr_t>(pm), Offsets::PlayerForcedMovement, 2);
		}
	};

	class force_crouch : public command
	{
	public:
		force_crouch() : command("Movement", "Force Crouch") {}

		void on_tick() override
		{
			void* pm = Comp(&GM_GetPlayerMovement);
			if (pm) WriteInt(reinterpret_cast<uintptr_t>(pm), Offsets::PlayerForcedMovement, 1);
		}
	};

	class climb_speed : public command
	{
	public:
		climb_speed() : command("Movement", "Climb Speed") {}

		void on_tick() override
		{
			void* c = Comp(&GM_GetPlayerClimbRope);
			if (!c) return;
			uintptr_t a = reinterpret_cast<uintptr_t>(c);
			WriteFloat(a, Offsets::ClimbSpeedUpFullyRested, m_speed);
			WriteFloat(a, Offsets::ClimbSpeedDownFullyRested, m_speed);
		}

		void on_menu() override
		{
			ImGui::SliderFloat("Speed", &m_speed, 0.0f, 20.0f, "%.1f");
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
		&GM_GetPlayerMovement, Offsets::SprintStaminaUsagePerSecond, 0.0f, 0.0f, 20.0f, "%.1f")
	REGISTER_COMMAND_AS(no_fall_damage, float_field_command, "Movement", "No Fall Damage",
		&GM_GetFallDamage, Offsets::FallDamagePerMeter, 0.0f)
	REGISTER_COMMAND_AS(fall_start_height, float_slider_command, "Movement", "Fall Damage Height",
		&GM_GetFallDamage, Offsets::FallHeightStartDamage, 999.0f, 0.0f, 999.0f, "%.0f")
	REGISTER_COMMAND_AS(no_fall_clothing_damage, float_field_command, "Movement", "No Fall Clothing Damage",
		&GM_GetFallDamage, Offsets::FallClothingDamagePerMeter, 0.0f)
	REGISTER_COMMAND_AS(rope_no_slip, float_field_command, "Movement", "No Rope Slip",
		&GM_GetPlayerClimbRope, Offsets::ClimbSlipChanceInitial, 0.0f)
	REGISTER_COMMAND_AS(rope_no_fall, float_field_command, "Movement", "No Rope Fall",
		&GM_GetPlayerClimbRope, Offsets::ClimbFallChanceInitial, 0.0f)
	REGISTER_COMMAND_AS(climb_no_stamina_drain, float_field_command, "Movement", "Climb No Stamina Drain",
		&GM_GetPlayerClimbRope, Offsets::ClimbStaminaDrainUp, 0.0f)
	REGISTER_COMMAND_AS(no_sprain_from_falls, bool_field_command, "Movement", "No Sprain From Falls",
		&GM_GetPlayerMovement, Offsets::PlayerForceNoRandomSprain, true)
	REGISTER_COMMAND_AS(no_weight_calorie_burn, float_field_command, "Movement", "No Weight Calorie Burn",
		&GM_GetEncumber, Offsets::HourlyCalorieBurnPerKG, 0.0f)
}
