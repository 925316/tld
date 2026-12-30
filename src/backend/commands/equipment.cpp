#include "stdafx.hpp"
#include "backend/commands.hpp"
#include "game/gear_iter.hpp"
#include "game/tracking.hpp"

namespace
{
	class clothing_dry : public command
	{
	public:
		clothing_dry() : command("Equipment", "Clothing Never Wet") {}

		void on_tick() override
		{
			for_each_gear_subcomponent(offsets::gear_clothing_item, [](void* c)
				{
					write_float(reinterpret_cast<uintptr_t>(c), offsets::clothing_percent_wet, 0.0f);
				});
		}

		const char* hint() const override { return "zeroes wetness on every piece of clothing each frame"; }
	};

	class clothing_thaw : public command
	{
	public:
		clothing_thaw() : command("Equipment", "Clothing Never Frozen") {}

		void on_tick() override
		{
			for_each_gear_subcomponent(offsets::gear_clothing_item, [](void* c)
				{
					write_float(reinterpret_cast<uintptr_t>(c), offsets::clothing_percent_frozen, 0.0f);
				});
		}

		const char* hint() const override { return "zeroes frozen percentage on every piece of clothing each frame"; }
	};

	class clothing_warmth : public command
	{
	public:
		bool restores_writes() const override { return true; }

		clothing_warmth() : command("Equipment", "Clothing Warmth & Windproof") {}

		void on_tick() override
		{
			for_each_gear_subcomponent(offsets::gear_clothing_item, [&](void* c)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(c);
					write_float(a, offsets::clothing_warmth, m_warmth);
					write_float(a, offsets::clothing_windproof, m_windproof);
				});
		}

		void collect_options(std::vector<command_option>& options) override
		{
			options.push_back(float_slider_option("Clothing Warmth", &m_warmth, 0.0f, 50.0f, "%.0f"));
			options.push_back(float_slider_option("Clothing Windproof", &m_windproof, 0.0f, 50.0f, "%.0f"));
		}

		const char* hint() const override { return "overrides clothing warmth and windproof bonus on every item with the sliders"; }

	private:
		float m_warmth = 20.0f;
		float m_windproof = 20.0f;
	};

	class clothing_waterproof : public command
	{
	public:
		bool restores_writes() const override { return true; }

		clothing_waterproof() : command("Equipment", "Clothing Waterproof") {}

		void on_tick() override
		{
			for_each_gear_subcomponent(offsets::gear_clothing_item, [](void* c)
				{
					write_float(reinterpret_cast<uintptr_t>(c), offsets::clothing_waterproofness, 1.0f);
				});
		}

		const char* hint() const override { return "sets every clothing item's waterproofness to 100%"; }
	};

	class torch_infinite : public command
	{
	public:
		torch_infinite() : command("Equipment", "Torch Infinite Burn") {}

		void on_tick() override
		{
			for_each_gear_subcomponent(offsets::gear_torch_item, [](void* c)
				{
					write_float(reinterpret_cast<uintptr_t>(c), offsets::torch_elapsed_burn, 0.0f);
				});
		}

		const char* hint() const override { return "resets elapsed burn time on every torch so it never burns out"; }
	};

	class torch_no_wind : public command
	{
	public:
		bool restores_writes() const override { return true; }

		torch_no_wind() : command("Equipment", "Torch Never Blown Out") {}

		void on_tick() override
		{
			for_each_gear_subcomponent(offsets::gear_torch_item, [](void* c)
				{
					write_float(reinterpret_cast<uintptr_t>(c), offsets::torch_wind_extinguish, 9999.0f);
				});
		}

		const char* hint() const override { return "sets the torch wind-extinguish value to 9999 so torches resist wind"; }
	};

	class lamp_infinite_fuel : public command
	{
	public:
		lamp_infinite_fuel() : command("Equipment", "Lamp Infinite Fuel") {}

		void on_tick() override
		{
			for_each_gear_subcomponent(offsets::gear_kerosene_lamp_item, [](void* c)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(c);
					write_float(a, offsets::lamp_current_fuel, read_float(a, offsets::lamp_max_fuel));
				});
		}

		const char* hint() const override { return "refills every kerosene lamp to its maximum fuel each frame"; }
	};

	class flashlight_battery : public command
	{
	public:
		flashlight_battery() : command("Equipment", "Flashlight Infinite Battery") {}

		void on_tick() override
		{
			for_each_gear_subcomponent(offsets::gear_flashlight_item, [](void* c)
				{
					write_float(reinterpret_cast<uintptr_t>(c), offsets::flashlight_battery, 1.0f);
				});
		}

		const char* hint() const override { return "keeps every flashlight battery at 100%"; }
	};

	class flare_infinite : public command
	{
	public:
		flare_infinite() : command("Equipment", "Flare Infinite Burn") {}

		void on_tick() override
		{
			for_each_gear_subcomponent(offsets::gear_flare_item, [](void* c)
				{
					write_float(reinterpret_cast<uintptr_t>(c), offsets::flare_elapsed_burn, 0.0f);
				});
		}

		const char* hint() const override { return "resets elapsed burn time on every flare so it never burns out"; }
	};

	class food_fresh : public command
	{
	public:
		food_fresh() : command("Equipment", "Food Never Spoils") {}

		void on_tick() override
		{
			for_each_gear_subcomponent(offsets::gear_food_item, [](void* c)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(c);
					write_float(a, offsets::food_calories_remaining, read_float(a, offsets::food_calories_total));
					write_float(a, offsets::food_heat_percent, 1.0f);
				});
		}

		const char* hint() const override { return "keeps every food item fresh with full calories and full heat"; }
	};

	class food_no_poison : public command
	{
	public:
		bool restores_writes() const override { return true; }

		food_no_poison() : command("Equipment", "Food Never Poisons") {}

		void on_tick() override
		{
			for_each_gear_subcomponent(offsets::gear_food_item, [](void* c)
				{
					write_float(reinterpret_cast<uintptr_t>(c), offsets::food_chance_poisoning, 0.0f);
				});
		}

		const char* hint() const override { return "zeroes the food poisoning chance on every food item"; }
	};

	class water_infinite : public command
	{
	public:
		water_infinite() : command("Equipment", "Water Supply Full") {}

		void on_tick() override
		{
			for_each_gear_subcomponent(offsets::gear_water_supply, [](void* c)
				{
					write_float(reinterpret_cast<uintptr_t>(c), offsets::water_volume, 10.0f);
				});
		}

		const char* hint() const override { return "sets every water container's water volume to 10 each frame"; }
	};

	class tool_no_degrade : public command
	{
	public:
		bool restores_writes() const override { return true; }

		tool_no_degrade() : command("Equipment", "Tools Never Degrade") {}

		void on_tick() override
		{
			for_each_gear_subcomponent(offsets::gear_degrade_on_use, [](void* c)
				{
					write_float(reinterpret_cast<uintptr_t>(c), offsets::degrade_hp, 0.0f);
				});
		}

		const char* hint() const override { return "zeroes per-use condition loss on every item that degrades with use"; }
	};

	REGISTER_COMMAND(clothing_dry)
	REGISTER_COMMAND(clothing_thaw)
	REGISTER_COMMAND(clothing_warmth)
	REGISTER_COMMAND(clothing_waterproof)
	REGISTER_COMMAND(torch_infinite)
	REGISTER_COMMAND(torch_no_wind)
	REGISTER_COMMAND(lamp_infinite_fuel)
	REGISTER_COMMAND(flashlight_battery)
	REGISTER_COMMAND(flare_infinite)
	REGISTER_COMMAND(food_fresh)
	REGISTER_COMMAND(food_no_poison)
	REGISTER_COMMAND(water_infinite)
	REGISTER_COMMAND(tool_no_degrade)

	// Repair/sharpening subcomponents (per gear item).
	class repair_never_fail : public command
	{
	public:
		bool restores_writes() const override { return true; }

		repair_never_fail() : command("Equipment", "Repair Never Fails") {}

		void on_tick() override
		{
			for_each_gear_subcomponent(offsets::gear_repairable, [](void* c)
				{
					write_bool(reinterpret_cast<uintptr_t>(c), offsets::repair_never_fail, true);
				});
		}

		const char* hint() const override { return "forces every item repair to succeed"; }
	};

	class sharpen_boost : public command
	{
	public:
		bool restores_writes() const override { return true; }

		sharpen_boost() : command("Equipment", "Sharpen Condition Boost") {}

		void on_tick() override
		{
			for_each_gear_subcomponent(offsets::gear_sharpenable, [&](void* c)
				{
					write_float(reinterpret_cast<uintptr_t>(c), offsets::sharpen_condition_increase_min, m_amount);
				});
		}

		void collect_options(std::vector<command_option>& options) override
		{
			options.push_back(float_slider_option("Condition Gain", &m_amount, 0.0f, 50.0f, "%.0f"));
		}

		const char* hint() const override { return "sets the minimum condition gain from sharpening to the slider value"; }

	private:
		float m_amount = 10.0f;
	};

	REGISTER_COMMAND(repair_never_fail)
	REGISTER_COMMAND(sharpen_boost)
}
