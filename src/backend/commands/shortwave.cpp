#include "stdafx.hpp"
#include "backend/commands.hpp"
#include "game/gear_iter.hpp"

namespace
{
	class shortwave_range : public command
	{
	public:
		bool restores_writes() const override { return true; }

		shortwave_range() : command("World", "Shortwave Max Range") {}

		const char* hint() const override { return "sets handheld shortwave intensity to 1 and both signal ranges to 99999"; }

		void on_tick() override
		{
			for_each_gear_subcomponent(offsets::gear_handheld_shortwave, [](void* shortwave)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(shortwave);
					write_float(a, offsets::shortwave_intensity, 1.0f);
					write_float(a, offsets::shortwave_full_signal_range, 99999.0f);
					write_float(a, offsets::shortwave_max_range, 99999.0f);
				});
		}
	};

	REGISTER_COMMAND(shortwave_range)
}
