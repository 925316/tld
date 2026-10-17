#include "pch.h"
#include "backend/commands.hpp"
#include "game/gear_iter.hpp"

namespace
{
	class shortwave_range : public command
	{
	public:
		shortwave_range() : command("World", "Shortwave Max Range") {}

		void on_tick() override
		{
			ForEachGearSubcomponent(Offsets::GearHandheldShortwave, [](void* shortwave)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(shortwave);
					WriteFloat(a, Offsets::ShortwaveIntensity, 1.0f);
					WriteFloat(a, Offsets::ShortwaveFullSignalRange, 99999.0f);
					WriteFloat(a, Offsets::ShortwaveMaxRange, 99999.0f);
				});
		}
	};

	REGISTER_COMMAND(shortwave_range)
}
