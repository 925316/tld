#include "pch.h"
#include "backend/commands.hpp"

namespace
{
	class aurora_calm_wildlife : public command
	{
	public:
		aurora_calm_wildlife() : command("Weather", "Aurora Calm Wildlife") {}

		void on_tick() override
		{
			void* aurora = Comp(&GM_GetAuroraManager);
			if (!aurora) return;
			uintptr_t a = reinterpret_cast<uintptr_t>(aurora);
			WriteFloat(a, Offsets::AuroraPredatorInflictDamageScale, 0.0f);
			WriteFloat(a, Offsets::AuroraPredatorFleeChanceScale, 1.0f);
			WriteFloat(a, Offsets::AuroraWildlifeDetectionScale, 0.0f);
		}
	};

	REGISTER_COMMAND(aurora_calm_wildlife)

	REGISTER_COMMAND_AS(aurora_wildlife_detection, float_slider_command, "Weather", "Aurora Wildlife Detection Scale",
		&GM_GetAuroraManager, Offsets::AuroraWildlifeDetectionScale, 1.0f, 0.0f, 5.0f, "%.2f")
	REGISTER_COMMAND_AS(aurora_predator_damage, float_slider_command, "Weather", "Aurora Predator Damage Scale",
		&GM_GetAuroraManager, Offsets::AuroraPredatorInflictDamageScale, 1.0f, 0.0f, 5.0f, "%.2f")
	REGISTER_COMMAND_AS(aurora_damage_to_predators, float_slider_command, "Weather", "Aurora Damage To Predators Scale",
		&GM_GetAuroraManager, Offsets::AuroraDamageToPredatorsScale, 1.0f, 0.0f, 20.0f, "%.2f")
	REGISTER_COMMAND_AS(aurora_predator_attack_distance, float_slider_command, "Weather", "Aurora Predator Attack Distance",
		&GM_GetAuroraManager, Offsets::AuroraPredatorAttackDistanceScale, 1.0f, 0.0f, 5.0f, "%.2f")
}
