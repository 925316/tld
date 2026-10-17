#include "pch.h"
#include "backend/commands.hpp"

namespace
{
	class resist_insomnia : public command
	{
	public:
		resist_insomnia() : command("Medical", "Resist Insomnia") {}

		void on_tick() override
		{
			void* insomnia = Comp(&GM_GetInsomnia);
			if (!insomnia) return;
			uintptr_t a = reinterpret_cast<uintptr_t>(insomnia);
			WriteFloat(a, Offsets::InsomniaResistHours, 1.0e9f);
			WriteFloat(a, Offsets::InsomniaResistMultiplier, 1.0f);
		}
	};

	REGISTER_COMMAND(resist_insomnia)
}
