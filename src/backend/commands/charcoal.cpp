#include "stdafx.hpp"
#include "backend/commands.hpp"
#include "game/gear_iter.hpp"

namespace
{
	class instant_survey : public command
	{
	public:
		bool restores_writes() const override { return true; }

		instant_survey() : command("World", "Instant Charcoal Survey") {}

		const char* hint() const override { return "sets the charcoal survey wait to zero game minutes and real seconds"; }

		void on_tick() override
		{
			for_each_gear_subcomponent(offsets::gear_charcoal_item, [](void* charcoal)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(charcoal);
					write_float(a, offsets::charcoal_survey_game_minutes, 0.0f);
					write_float(a, offsets::charcoal_survey_real_seconds, 0.0f);
				});
		}
	};

	REGISTER_COMMAND(instant_survey)
}
