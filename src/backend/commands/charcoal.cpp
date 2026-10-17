#include "pch.h"
#include "backend/commands.hpp"
#include "game/gear_iter.hpp"

namespace
{
	class instant_survey : public command
	{
	public:
		instant_survey() : command("World", "Instant Charcoal Survey") {}

		void on_tick() override
		{
			ForEachGearSubcomponent(Offsets::GearCharcoalItem, [](void* charcoal)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(charcoal);
					WriteFloat(a, Offsets::CharcoalSurveyGameMinutes, 0.0f);
					WriteFloat(a, Offsets::CharcoalSurveyRealSeconds, 0.0f);
				});
		}
	};

	REGISTER_COMMAND(instant_survey)
}
