#include "stdafx.hpp"
#include "backend/commands.hpp"
#include "game/tracking.hpp"

namespace
{
	template<typename F>
	void for_each_clothing(F&& func)
	{
		tracking::gear_list().for_each([&](void* gi)
			{
				if (!gi) return;
				void* clothing = read_ptr(reinterpret_cast<uintptr_t>(gi), offsets::gear_clothing_item);
				if (clothing) func(clothing);
			});
	}

	class clothing_no_damage : public command
	{
	public:
		bool restores_writes() const override { return true; }

		clothing_no_damage() : command("Equipment", "Clothing No Damage") {}

		const char* hint() const override { return "stops worn clothing from losing condition indoors and outdoors"; }

		void on_tick() override
		{
			for_each_clothing([](void* c)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(c);
					write_float(a, offsets::clothing_decay_worn_outside, 0.0f);
					write_float(a, offsets::clothing_decay_worn_inside, 0.0f);
				});
		}
	};

	REGISTER_COMMAND(clothing_no_damage)
}
