#include "pch.h"
#include "backend/commands.hpp"
#include "core/tracking.h"

namespace
{
	template<typename F>
	void ForEachGearItem(F&& func)
	{
		Tracking::GearList().for_each([&](void* gi)
			{
				if (gi) func(gi);
			});
	}

	// Applies a subcomponent action to every gear item that exposes the
	// given subcomponent field.
	template<typename F>
	void ForEachSubcomponent(uintptr_t fieldOffset, F&& func)
	{
		ForEachGearItem([&](void* gi)
			{
				void* component = ReadPtr(reinterpret_cast<uintptr_t>(gi), fieldOffset);
				if (component) func(component);
			});
	}

	class clothing_dry : public command
	{
	public:
		clothing_dry() : command("Equipment", "Clothing Never Wet") {}

		void on_tick() override
		{
			ForEachSubcomponent(Offsets::GearClothingItem, [](void* c)
				{
					WriteFloat(reinterpret_cast<uintptr_t>(c), Offsets::ClothingPercentWet, 0.0f);
				});
		}
	};

	class clothing_thaw : public command
	{
	public:
		clothing_thaw() : command("Equipment", "Clothing Never Frozen") {}

		void on_tick() override
		{
			ForEachSubcomponent(Offsets::GearClothingItem, [](void* c)
				{
					WriteFloat(reinterpret_cast<uintptr_t>(c), Offsets::ClothingPercentFrozen, 0.0f);
				});
		}
	};

	class clothing_warmth : public command
	{
	public:
		clothing_warmth() : command("Equipment", "Clothing Warmth Boost") {}

		void on_tick() override
		{
			ForEachSubcomponent(Offsets::GearClothingItem, [&](void* c)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(c);
					WriteFloat(a, Offsets::ClothingWarmth, m_warmth);
					WriteFloat(a, Offsets::ClothingWindproof, m_windproof);
				});
		}

		void on_menu() override
		{
			ImGui::SliderFloat("Warmth", &m_warmth, 0.0f, 50.0f, "%.0f");
			ImGui::SliderFloat("Windproof", &m_windproof, 0.0f, 50.0f, "%.0f");
		}

	private:
		float m_warmth = 20.0f;
		float m_windproof = 20.0f;
	};

	class clothing_waterproof : public command
	{
	public:
		clothing_waterproof() : command("Equipment", "Clothing Waterproof") {}

		void on_tick() override
		{
			ForEachSubcomponent(Offsets::GearClothingItem, [](void* c)
				{
					WriteFloat(reinterpret_cast<uintptr_t>(c), Offsets::ClothingWaterproofness, 1.0f);
				});
		}
	};

	class torch_infinite : public command
	{
	public:
		torch_infinite() : command("Equipment", "Torch Infinite Burn") {}

		void on_tick() override
		{
			ForEachSubcomponent(Offsets::GearTorchItem, [](void* c)
				{
					WriteFloat(reinterpret_cast<uintptr_t>(c), Offsets::TorchElapsedBurn, 0.0f);
				});
		}
	};

	class torch_no_wind : public command
	{
	public:
		torch_no_wind() : command("Equipment", "Torch No Wind Blowout") {}

		void on_tick() override
		{
			ForEachSubcomponent(Offsets::GearTorchItem, [](void* c)
				{
					WriteFloat(reinterpret_cast<uintptr_t>(c), Offsets::TorchWindExtinguish, 9999.0f);
				});
		}
	};

	class lamp_infinite_fuel : public command
	{
	public:
		lamp_infinite_fuel() : command("Equipment", "Lamp Infinite Fuel") {}

		void on_tick() override
		{
			ForEachSubcomponent(Offsets::GearKeroseneLampItem, [](void* c)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(c);
					WriteFloat(a, Offsets::LampCurrentFuel, ReadFloat(a, Offsets::LampMaxFuel));
				});
		}
	};

	class flashlight_battery : public command
	{
	public:
		flashlight_battery() : command("Equipment", "Flashlight Infinite Battery") {}

		void on_tick() override
		{
			ForEachSubcomponent(Offsets::GearFlashlightItem, [](void* c)
				{
					WriteFloat(reinterpret_cast<uintptr_t>(c), Offsets::FlashlightBattery, 1.0f);
				});
		}
	};

	class flare_infinite : public command
	{
	public:
		flare_infinite() : command("Equipment", "Flare Infinite Burn") {}

		void on_tick() override
		{
			ForEachSubcomponent(Offsets::GearFlareItem, [](void* c)
				{
					WriteFloat(reinterpret_cast<uintptr_t>(c), Offsets::FlareElapsedBurn, 0.0f);
				});
		}
	};

	class food_fresh : public command
	{
	public:
		food_fresh() : command("Equipment", "Food Never Spoils") {}

		void on_tick() override
		{
			ForEachSubcomponent(Offsets::GearFoodItem, [](void* c)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(c);
					WriteFloat(a, Offsets::FoodCaloriesRemaining, ReadFloat(a, Offsets::FoodCaloriesTotal));
					WriteFloat(a, Offsets::FoodHeatPercent, 1.0f);
				});
		}
	};

	class food_no_poison : public command
	{
	public:
		food_no_poison() : command("Equipment", "Food No Poisoning") {}

		void on_tick() override
		{
			ForEachSubcomponent(Offsets::GearFoodItem, [](void* c)
				{
					WriteFloat(reinterpret_cast<uintptr_t>(c), Offsets::FoodChancePoisoning, 0.0f);
				});
		}
	};

	class water_infinite : public command
	{
	public:
		water_infinite() : command("Equipment", "Water Supply Full") {}

		void on_tick() override
		{
			ForEachSubcomponent(Offsets::GearWaterSupply, [](void* c)
				{
					WriteFloat(reinterpret_cast<uintptr_t>(c), Offsets::WaterVolume, 10.0f);
				});
		}
	};

	class tool_no_degrade : public command
	{
	public:
		tool_no_degrade() : command("Equipment", "Tools No Degrade") {}

		void on_tick() override
		{
			ForEachSubcomponent(Offsets::GearDegradeOnUse, [](void* c)
				{
					WriteFloat(reinterpret_cast<uintptr_t>(c), Offsets::DegradeHP, 0.0f);
				});
		}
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
		repair_never_fail() : command("Equipment", "Repair Never Fails") {}

		void on_tick() override
		{
			ForEachSubcomponent(Offsets::GearRepairable, [](void* c)
				{
					WriteBool(reinterpret_cast<uintptr_t>(c), Offsets::RepairNeverFail, true);
				});
		}
	};

	class sharpen_boost : public command
	{
	public:
		sharpen_boost() : command("Equipment", "Sharpen Condition Boost") {}

		void on_tick() override
		{
			ForEachSubcomponent(Offsets::GearSharpenable, [&](void* c)
				{
					WriteFloat(reinterpret_cast<uintptr_t>(c), Offsets::SharpenConditionIncreaseMin, m_amount);
				});
		}

		void on_menu() override
		{
			ImGui::SliderFloat("Increase", &m_amount, 0.0f, 50.0f, "%.0f");
		}

	private:
		float m_amount = 10.0f;
	};

	REGISTER_COMMAND(repair_never_fail)
	REGISTER_COMMAND(sharpen_boost)
}
