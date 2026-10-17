#include "pch.h"
#include "backend/commands.hpp"
#include "core/il2cpp_api.h"

namespace
{
	// IceFishingHole keeps a static List<IceFishingHole> s_IceFishingHoles.
	void* IceHoleClass()
	{
		static void* klass = nullptr;
		if (!klass) klass = Il2Cpp::FindClass("", "IceFishingHole");
		return klass;
	}

	template<typename F>
	void ForEachIceHole(F&& func)
	{
		void* klass = IceHoleClass();
		if (!klass) return;

		void* list = Il2Cpp::GetStaticFieldValue(klass, "s_IceFishingHoles");
		if (!list) return;

		void* items = ManagedListItems(list);
		int count = ManagedListCount(list);
		if (count > 4096) count = 4096;
		for (int i = 0; i < count; ++i)
		{
			if (void* hole = ManagedArrayAt(items, i)) func(hole);
		}
	}

	class ice_never_freezes : public command
	{
	public:
		ice_never_freezes() : command("Fishing", "Ice Never Freezes") {}

		void on_tick() override
		{
			ForEachIceHole([](void* hole)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(hole);
					WriteFloat(a, Offsets::IceFreezePercentPerHour, 0.0f);
					WriteBool(a, Offsets::IcePauseFreezing, true);
				});
		}
	};

	class instant_catch : public command
	{
	public:
		instant_catch() : command("Fishing", "Instant Catch Fish") {}

		void on_tick() override
		{
			ForEachIceHole([](void* hole)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(hole);
					WriteFloat(a, Offsets::IceMinMinutesCatch, 0.0f);
					WriteFloat(a, Offsets::IceMaxMinutesCatch, 0.0f);
				});
		}
	};

	class no_line_snap : public command
	{
	public:
		no_line_snap() : command("Fishing", "No Line Snap") {}

		void on_tick() override
		{
			ForEachIceHole([](void* hole)
				{
					WriteFloat(reinterpret_cast<uintptr_t>(hole), Offsets::IceLineSnapDecay, 0.0f);
				});
		}
	};

	class no_overfishing : public command
	{
	public:
		no_overfishing() : command("Fishing", "No Overfishing") {}

		void on_tick() override
		{
			ForEachIceHole([](void* hole)
				{
					WriteInt(reinterpret_cast<uintptr_t>(hole), Offsets::IceOverfishingLimit, 9999);
				});
		}
	};

	REGISTER_COMMAND(ice_never_freezes)
	REGISTER_COMMAND(instant_catch)
	REGISTER_COMMAND(no_line_snap)
	REGISTER_COMMAND(no_overfishing)
}
