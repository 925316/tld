#include "stdafx.hpp"
#include "backend/commands.hpp"

namespace
{
	class aurora_calm_wildlife : public command
	{
	public:
		aurora_calm_wildlife() : command("Weather", "Aurora Calm Wildlife") {}

		void on_tick() override
		{
			void* aurora = comp(&gm_get_aurora_manager);
			if (!aurora) return;
			uintptr_t a = reinterpret_cast<uintptr_t>(aurora);
			write_float(a, offsets::aurora_predator_inflict_damage_scale, 0.0f);
			write_float(a, offsets::aurora_predator_flee_chance_scale, 1.0f);
			write_float(a, offsets::aurora_wildlife_detection_scale, 0.0f);
		}
	};

	REGISTER_COMMAND(aurora_calm_wildlife)

	REGISTER_COMMAND_AS(aurora_wildlife_detection, float_slider_command, "Weather", "Aurora Wildlife Detection Scale",
		&gm_get_aurora_manager, offsets::aurora_wildlife_detection_scale, 1.0f, 0.0f, 5.0f, "%.2f")
	REGISTER_COMMAND_AS(aurora_predator_damage, float_slider_command, "Weather", "Aurora Predator Damage Scale",
		&gm_get_aurora_manager, offsets::aurora_predator_inflict_damage_scale, 1.0f, 0.0f, 5.0f, "%.2f")
	REGISTER_COMMAND_AS(aurora_damage_to_predators, float_slider_command, "Weather", "Aurora Damage To Predators Scale",
		&gm_get_aurora_manager, offsets::aurora_damage_to_predators_scale, 1.0f, 0.0f, 20.0f, "%.2f")
	REGISTER_COMMAND_AS(aurora_predator_attack_distance, float_slider_command, "Weather", "Aurora Predator Attack Distance",
		&gm_get_aurora_manager, offsets::aurora_predator_attack_distance_scale, 1.0f, 0.0f, 5.0f, "%.2f")
}
