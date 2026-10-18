#include "stdafx.hpp"
#include "backend/commands.hpp"

namespace
{
	class resist_insomnia : public command
	{
	public:
		resist_insomnia() : command("Medical", "Resist Insomnia") {}

		void on_tick() override
		{
			void* insomnia = comp(&gm_get_insomnia);
			if (!insomnia) return;
			uintptr_t a = reinterpret_cast<uintptr_t>(insomnia);
			write_float(a, offsets::insomnia_resist_hours, 1.0e9f);
			write_float(a, offsets::insomnia_resist_multiplier, 1.0f);
		}
	};

	REGISTER_COMMAND(resist_insomnia)
}
