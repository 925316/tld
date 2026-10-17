#include "pch.h"
#include "backend/commands.hpp"

namespace
{
	REGISTER_COMMAND_AS(no_anxiety, bool_field_command, "Medical", "No Anxiety",
		&GM_GetAnxiety, Offsets::MentalHasAffliction, false)
	REGISTER_COMMAND_AS(no_fear, bool_field_command, "Medical", "No Fear",
		&GM_GetFear, Offsets::MentalHasAffliction, false)
	REGISTER_COMMAND_AS(no_toxic_fog, bool_field_command, "Medical", "No Toxic Fog",
		&GM_GetToxicFog, Offsets::ToxicFogHasAffliction, false)
	REGISTER_COMMAND_AS(no_toxic_fog_headache, bool_field_command, "Medical", "No Toxic Fog Headache",
		&GM_GetToxicFog, Offsets::ToxicFogAllowHeadache, false)
	REGISTER_COMMAND_AS(anxiety_damage_rate, float_slider_command, "Medical", "Anxiety Damage/Minute",
		&GM_GetAnxiety, Offsets::MentalHealthLossPerMinute, 0.0f, 0.0f, 20.0f, "%.2f")
	REGISTER_COMMAND_AS(fear_damage_rate, float_slider_command, "Medical", "Fear Damage/Minute",
		&GM_GetFear, Offsets::MentalHealthLossPerMinute, 0.0f, 0.0f, 20.0f, "%.2f")
	REGISTER_COMMAND_AS(toxic_fog_damage_rate, float_slider_command, "Medical", "Toxic Fog Damage/Minute",
		&GM_GetToxicFog, Offsets::ToxicFogHealthLossPerMinute, 0.0f, 0.0f, 20.0f, "%.2f")
	REGISTER_COMMAND_AS(willpower_time, float_slider_command, "Medical", "Willpower Time (s)",
		&GM_GetWillpower, Offsets::WillpowerTimeRemainingSeconds, 1.0e9f, 0.0f, 1.0e9f, "%.0f")
	REGISTER_COMMAND_AS(willpower_bonus, float_slider_command, "Medical", "Willpower HP Bonus/Second",
		&GM_GetWillpower, Offsets::WillpowerConditionBonusPerSecond, 10.0f, 0.0f, 100.0f, "%.1f")
	REGISTER_COMMAND_AS(willpower_no_damage, float_field_command, "Medical", "Willpower No Damage Scale",
		&GM_GetWillpower, Offsets::WillpowerConditionDamageScale, 0.0f)
}
