#include "stdafx.hpp"
#include "backend/commands.hpp"
#include "game/gear_iter.hpp"

namespace
{
	class bow_no_sway : public command
	{
	public:
		bool restores_writes() const override { return true; }

		bow_no_sway() : command("Weapons", "No Bow Sway") {}

		void on_tick() override
		{
			for_each_gear_subcomponent(offsets::gear_bow_item, [](void* bow)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(bow);
					write_float(a, 0x48, 0.0f); // m_SwayValueZeroFatigue
					write_float(a, 0x4C, 0.0f); // m_SwayValueMaxFatigue
					write_float(a, 0x50, 0.0f); // m_SwayIncreasePerSecond
				});
		}

		const char* hint() const override { return "zeroes every bow's sway on zero and max fatigue so bows stay steady"; }
	};

	class bow_damage : public command
	{
	public:
		bool restores_writes() const override { return true; }

		bow_damage() : command("Weapons", "Bow Damage Multiplier") {}

		void on_tick() override
		{
			for_each_gear_subcomponent(offsets::gear_bow_item, [&](void* bow)
				{
					write_float(reinterpret_cast<uintptr_t>(bow), 0x64, m_multiplier);
				});
		}

		void collect_options(std::vector<command_option>& options) override
		{
			options.push_back(float_slider_option("Multiplier", &m_multiplier, 1.0f, 50.0f, "%.1f"));
		}

		const char* hint() const override { return "sets the damage multiplier on every bow to the slider value"; }

	private:
		float m_multiplier = 10.0f;
	};

	class arrow_damage : public command
	{
	public:
		bool restores_writes() const override { return true; }

		arrow_damage() : command("Weapons", "Arrow Damage") {}

		void on_tick() override
		{
			for_each_gear_subcomponent(offsets::gear_arrow_item, [&](void* arrow)
				{
					write_float(reinterpret_cast<uintptr_t>(arrow), 0x70, m_damage);
				});
		}

		void collect_options(std::vector<command_option>& options) override
		{
			options.push_back(float_slider_option("Damage", &m_damage, 1.0f, 1000.0f, "%.0f"));
		}

		const char* hint() const override { return "sets the damage of every arrow to the slider value"; }

	private:
		float m_damage = 100.0f;
	};

	class arrow_velocity : public command
	{
	public:
		bool restores_writes() const override { return true; }

		arrow_velocity() : command("Weapons", "Arrow Release Velocity") {}

		void on_tick() override
		{
			for_each_gear_subcomponent(offsets::gear_arrow_item, [&](void* arrow)
				{
					write_float(reinterpret_cast<uintptr_t>(arrow), 0x68, m_velocity);
				});
		}

		void collect_options(std::vector<command_option>& options) override
		{
			options.push_back(float_slider_option("Velocity", &m_velocity, 10.0f, 500.0f, "%.0f"));
		}

		const char* hint() const override { return "sets the release velocity of every arrow to the slider value"; }

	private:
		float m_velocity = 100.0f;
	};

	class no_bow_degrade : public command
	{
	public:
		bool restores_writes() const override { return true; }

		no_bow_degrade() : command("Weapons", "No Bow Degrade") {}

		void on_tick() override
		{
			for_each_gear_subcomponent(offsets::gear_arrow_item, [](void* arrow)
				{
					write_float(reinterpret_cast<uintptr_t>(arrow), 0x84, 0.0f); // m_BowDegradeModifier
				});
		}

		const char* hint() const override { return "zeroes each arrow's bow-degrade modifier so arrows never wear bows"; }
	};

	REGISTER_COMMAND(bow_no_sway)
	REGISTER_COMMAND(bow_damage)
	REGISTER_COMMAND(arrow_damage)
	REGISTER_COMMAND(arrow_velocity)
	REGISTER_COMMAND(no_bow_degrade)
}
