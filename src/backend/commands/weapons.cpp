#include "pch.h"
#include "backend/commands.hpp"
#include "core/tracking.h"

namespace
{
	template<typename F>
	void ForEachGun(F&& func)
	{
		Tracking::GearList().for_each([&](void* gi)
			{
				if (!gi) return;
				void* gun = ReadPtr(reinterpret_cast<uintptr_t>(gi), Offsets::GearGunItem);
				if (gun) func(gun);
			});
	}

	class no_recoil : public command
	{
	public:
		no_recoil() : command("Weapons", "No Recoil") {}

		void on_tick() override
		{
			ForEachGun([](void* gun)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(gun);
					WriteFloat(a, Offsets::GunPitchRecoilMin, 0.0f);
					WriteFloat(a, Offsets::GunPitchRecoilMax, 0.0f);
					WriteFloat(a, Offsets::GunYawRecoilMin, 0.0f);
					WriteFloat(a, Offsets::GunYawRecoilMax, 0.0f);
				});
		}
	};

	class no_sway : public command
	{
	public:
		no_sway() : command("Weapons", "No Sway") {}

		void on_tick() override
		{
			ForEachGun([](void* gun)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(gun);
					WriteFloat(a, Offsets::GunSwayZeroFatigue, 0.0f);
					WriteFloat(a, Offsets::GunSwayMaxFatigue, 0.0f);
				});
		}
	};

	class no_jam : public command
	{
	public:
		no_jam() : command("Weapons", "No Misfire") {}

		void on_tick() override
		{
			ForEachGun([](void* gun)
				{
					WriteStaticBool(gun, Offsets::GunForceNoJamStatic, true);
				});
		}
	};

	class infinite_clip : public command
	{
	public:
		infinite_clip() : command("Weapons", "Infinite Clip") {}

		void on_tick() override
		{
			ForEachGun([](void* gun)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(gun);
					WriteInt(a, Offsets::GunRoundsInClip, ReadInt(a, Offsets::GunClipSize));
				});
		}
	};

	class rapid_fire : public command
	{
	public:
		rapid_fire() : command("Weapons", "Rapid Fire") {}

		void on_tick() override
		{
			ForEachGun([](void* gun)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(gun);
					WriteFloat(a, Offsets::GunFiringRate, 0.0f);
					WriteFloat(a, Offsets::GunReloadCooldown, 0.0f);
				});
		}
	};

	class gun_damage : public command
	{
	public:
		gun_damage() : command("Weapons", "Gun Damage") {}

		void on_tick() override
		{
			ForEachGun([&](void* gun)
				{
					WriteFloat(reinterpret_cast<uintptr_t>(gun), Offsets::GunDamageHP, m_damage);
				});
		}

		void on_menu() override
		{
			ImGui::SliderFloat("Damage", &m_damage, 1.0f, 1000.0f, "%.0f");
		}

	private:
		float m_damage = 100.0f;
	};

	class gun_accuracy : public command
	{
	public:
		gun_accuracy() : command("Weapons", "Gun Accuracy Range") {}

		void on_tick() override
		{
			ForEachGun([&](void* gun)
				{
					WriteFloat(reinterpret_cast<uintptr_t>(gun), Offsets::GunAccuracyRange, m_range);
				});
		}

		void on_menu() override
		{
			ImGui::SliderFloat("Range", &m_range, 1.0f, 1000.0f, "%.0f m");
		}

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
