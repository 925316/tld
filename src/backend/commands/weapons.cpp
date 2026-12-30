#include "stdafx.hpp"
#include "backend/commands.hpp"
#include "game/static_list.hpp"
#include "game/tracking.hpp"

namespace
{
	template<typename F>
	void for_each_gun(F&& func)
	{
		if (for_each_static_list("GearManager", "m_Gear", [&](void* gi)
			{
				if (!gi) return;
				void* gun = read_ptr(reinterpret_cast<uintptr_t>(gi), offsets::gear_gun_item);
				if (gun) func(gun);
			}))
		{
			return;
		}

		tracking::gear_list().for_each([&](void* gi)
			{
				if (!gi) return;
				void* gun = read_ptr(reinterpret_cast<uintptr_t>(gi), offsets::gear_gun_item);
				if (gun) func(gun);
			});
	}

	class no_recoil : public command
	{
	public:
		bool restores_writes() const override { return true; }

		no_recoil() : command("Weapons", "No Recoil") {}

		void on_tick() override
		{
			for_each_gun([](void* gun)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(gun);
					write_float(a, offsets::gun_pitch_recoil_min, 0.0f);
					write_float(a, offsets::gun_pitch_recoil_max, 0.0f);
					write_float(a, offsets::gun_yaw_recoil_min, 0.0f);
					write_float(a, offsets::gun_yaw_recoil_max, 0.0f);
				});
		}

		const char* hint() const override { return "zeroes all pitch and yaw recoil on every loaded firearm"; }
	};

	class no_sway : public command
	{
	public:
		bool restores_writes() const override { return true; }

		no_sway() : command("Weapons", "No Sway") {}

		void on_tick() override
		{
			for_each_gun([](void* gun)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(gun);
					write_float(a, offsets::gun_sway_zero_fatigue, 0.0f);
					write_float(a, offsets::gun_sway_max_fatigue, 0.0f);
				});
		}

		const char* hint() const override { return "zeroes firearm sway at zero and maximum fatigue"; }
	};

	class no_jam : public command
	{
	public:
		bool restores_writes() const override { return true; }

		no_jam() : command("Weapons", "No Misfire") {}

		void on_tick() override
		{
			for_each_gun([](void* gun)
				{
					write_static_bool(gun, offsets::gun_force_no_jam_static, true);
				});
		}

		const char* hint() const override { return "forces every loaded firearm to never jam"; }
	};

	class infinite_clip : public command
	{
	public:
		infinite_clip() : command("Weapons", "Infinite Clip") {}

		void on_tick() override
		{
			for_each_gun([](void* gun)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(gun);
					write_int(a, offsets::gun_rounds_in_clip, read_int(a, offsets::gun_clip_size));
				});
		}

		const char* hint() const override { return "keeps every loaded firearm's clip topped up to its full size"; }
	};

	class rapid_fire : public command
	{
	public:
		bool restores_writes() const override { return true; }

		rapid_fire() : command("Weapons", "Rapid Fire") {}

		void on_tick() override
		{
			for_each_gun([](void* gun)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(gun);
					write_float(a, offsets::gun_firing_rate, 0.0f);
					write_float(a, offsets::gun_reload_cooldown, 0.0f);
				});
		}

		const char* hint() const override { return "zeroes the firing rate and reload cooldown on every loaded firearm"; }
	};

	class gun_damage : public command
	{
	public:
		bool restores_writes() const override { return true; }

		gun_damage() : command("Weapons", "Gun Damage") {}

		void on_tick() override
		{
			for_each_gun([&](void* gun)
				{
					write_float(reinterpret_cast<uintptr_t>(gun), offsets::gun_damage_hp, m_damage);
				});
		}

		void collect_options(std::vector<command_option>& options) override
		{
			options.push_back(float_slider_option("Damage", &m_damage, 1.0f, 1000.0f, "%.0f"));
		}

		const char* hint() const override { return "overrides every loaded firearm's damage with the slider value"; }

	private:
		float m_damage = 100.0f;
	};

	class gun_accuracy : public command
	{
	public:
		bool restores_writes() const override { return true; }

		gun_accuracy() : command("Weapons", "Gun Accuracy Range") {}

		void on_tick() override
		{
			for_each_gun([&](void* gun)
				{
					write_float(reinterpret_cast<uintptr_t>(gun), offsets::gun_accuracy_range, m_range);
				});
		}

		void collect_options(std::vector<command_option>& options) override
		{
			options.push_back(float_slider_option("Effective Range", &m_range, 1.0f, 1000.0f, "%.0f m"));
		}

		const char* hint() const override { return "overrides the effective range of every loaded firearm with the slider value"; }

	private:
		float m_range = 200.0f;
	};

	REGISTER_COMMAND(no_recoil)
	REGISTER_COMMAND(no_sway)
	REGISTER_COMMAND(no_jam)
	REGISTER_COMMAND(infinite_clip)
	REGISTER_COMMAND(rapid_fire)
	REGISTER_COMMAND(gun_damage)
	REGISTER_COMMAND(gun_accuracy)
}
