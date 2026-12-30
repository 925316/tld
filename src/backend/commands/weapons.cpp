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

	void refill_clip(void* gun)
	{
		constexpr int max_clip_rounds = 4096;
		const uintptr_t a = reinterpret_cast<uintptr_t>(gun);
		const int clip_size = read_int(a, offsets::gun_clip_size);
		if (clip_size <= 0 || clip_size > max_clip_rounds) return;

		void* list = read_ptr(a, offsets::gun_clip_list);
		if (!list) return;
		const uintptr_t list_addr = reinterpret_cast<uintptr_t>(list);

		void* items = read_ptr(list_addr, 0x10);
		if (!items) return;
		const uintptr_t items_addr = reinterpret_cast<uintptr_t>(items);
		const int capacity = read_int(items_addr, 0x18);
		if (capacity <= 0) return;

		const int target = clip_size < capacity ? clip_size : capacity;
		int condition = read_int(items_addr, 0x20);
		if (condition <= 0 || condition > 100) condition = 100;
		const uintptr_t data = items_addr + 0x20;
		for (int i = 0; i < target; ++i)
			write_int(data, static_cast<uintptr_t>(i) * sizeof(int), condition);

		write_int(list_addr, 0x18, target);
		write_int(a, offsets::gun_rounds_in_clip, target);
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
					refill_clip(gun);
				});
		}

		const char* hint() const override { return "refills every loaded firearm's real clip list to its full size every frame"; }
	};

	class rapid_fire : public command
	{
	public:
		bool restores_writes() const override { return true; }

		rapid_fire() : command("Weapons", "Rapid Fire") {}

		void on_tick() override
		{
			for_each_gun([&](void* gun)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(gun);
					cap_delay(a, offsets::gun_firing_rate, m_interval);
					cap_delay(a, offsets::gun_reload_cooldown, m_interval);
				});
		}

		void collect_options(std::vector<command_option>& options) override
		{
			options.push_back(float_slider_option("Min Interval", &m_interval, 0.25f, 2.0f, "%.2f s"));
		}

		const char* hint() const override { return "caps each firearm's firing interval and reload cooldown at the slider value; zero or negative delays fall back to the slider value"; }

	private:
		static void cap_delay(uintptr_t gun, uintptr_t offset, float cap)
		{
			const float current = read_float(gun, offset);
			if (current > 0.0f && current <= cap) return;
			write_float(gun, offset, cap);
		}

		float m_interval = 0.75f;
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
