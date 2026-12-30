#include "stdafx.hpp"
#include "backend/commands.hpp"

namespace
{
	class aurora_calm_wildlife : public command
	{
	public:
		bool restores_writes() const override { return true; }

		aurora_calm_wildlife() : command("Weather", "Calm Aurora Wildlife") {}

		const char* hint() const override { return "zeroes aurora detection and predator damage, restoring normal flee chance while enabled"; }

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
		&gm_get_aurora_manager, offsets::aurora_wildlife_detection_scale, 1.0f, 0.0f, 5.0f, "%.2f",
		"scales how easily aurora wildlife detects the player while enabled")
	REGISTER_COMMAND_AS(aurora_predator_damage, float_slider_command, "Weather", "Aurora Predator Damage Scale",
		&gm_get_aurora_manager, offsets::aurora_predator_inflict_damage_scale, 1.0f, 0.0f, 5.0f, "%.2f",
		"scales damage aurora predators deal to the player while enabled")
	REGISTER_COMMAND_AS(aurora_damage_to_predators, float_slider_command, "Weather", "Aurora Damage To Predators Scale",
		&gm_get_aurora_manager, offsets::aurora_damage_to_predators_scale, 1.0f, 0.0f, 20.0f, "%.2f",
		"scales damage aurora predators receive while enabled")
	REGISTER_COMMAND_AS(aurora_predator_attack_distance, float_slider_command, "Weather", "Aurora Predator Attack Distance Scale",
		&gm_get_aurora_manager, offsets::aurora_predator_attack_distance_scale, 1.0f, 0.0f, 5.0f, "%.2f",
		"scales the distance from which aurora predators can attack while enabled")
}
