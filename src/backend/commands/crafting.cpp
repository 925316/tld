#include "stdafx.hpp"
#include "backend/commands.hpp"
#include "game/gear_iter.hpp"
#include "game/tracking.hpp"

namespace
{
	class instant_cook : public command
	{
	public:
		bool restores_writes() const override { return true; }

		instant_cook() : command("Crafting", "Instant Cook") {}

		const char* hint() const override { return "sets cooking and ready time to zero on all cookables while enabled"; }

		void on_tick() override
		{
			for_each_gear_subcomponent(offsets::gear_cookable, [](void* c)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(c);
					write_float(a, offsets::cook_time_minutes, 0.0f);
					write_float(a, 0x34, 0.0f); // m_ReadyTimeMinutes
				});
		}
	};

	class cook_time : public command
	{
	public:
		bool restores_writes() const override { return true; }

		cook_time() : command("Crafting", "Cook Time") {}

		const char* hint() const override { return "sets the cooking time of all cookables to the chosen minutes"; }

		void on_tick() override
		{
			for_each_gear_subcomponent(offsets::gear_cookable, [&](void* c)
				{
					write_float(reinterpret_cast<uintptr_t>(c), offsets::cook_time_minutes, m_minutes);
				});
		}

		void collect_options(std::vector<command_option>& options) override
		{
			options.push_back(float_slider_option("Minutes", &m_minutes, 0.0f, 120.0f, "%.0f"));
		}

	private:
		float m_minutes = 5.0f;
	};

	class instant_ignite : public command
	{
	public:
		bool restores_writes() const override { return true; }

		instant_ignite() : command("Crafting", "Instant Ignite") {}

		const char* hint() const override { return "reduces tinder and torch ignite time to zero for all fire starters"; }

		void on_tick() override
		{
			for_each_gear_subcomponent(offsets::gear_fire_starter_item, [](void* c)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(c);
					write_float(a, offsets::fire_starter_ignite_tinder, 0.0f);
					write_float(a, offsets::fire_starter_ignite_torch, 0.0f);
				});
		}
	};

	class cooking_speed : public command
	{
	public:
		bool restores_writes() const override { return true; }

		cooking_speed() : command("Crafting", "Cooking Pot Time Multiplier") {}

		const char* hint() const override { return "sets the cooking pot's cooking time multiplier with the slider"; }

		void on_tick() override
		{
			for_each_gear_subcomponent(offsets::gear_cooking_pot_item, [&](void* c)
				{
					write_float(reinterpret_cast<uintptr_t>(c), offsets::pot_cooking_time_multiplier, m_multiplier);
				});
		}

		void collect_options(std::vector<command_option>& options) override
		{
			options.push_back(float_slider_option("Multiplier", &m_multiplier, 0.0f, 5.0f, "%.2f"));
		}

	private:
		float m_multiplier = 0.0f;
	};

	REGISTER_COMMAND(instant_cook)
	REGISTER_COMMAND(cook_time)
	REGISTER_COMMAND(instant_ignite)
	REGISTER_COMMAND(cooking_speed)
}
