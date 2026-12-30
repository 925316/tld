#include "stdafx.hpp"
#include "backend/commands.hpp"
#include "game/il2cpp_api.hpp"

namespace
{
	// IceFishingHole keeps a static List<IceFishingHole> s_IceFishingHoles.
	void* ice_hole_class()
	{
		static void* klass = nullptr;
		if (!klass) klass = il2cpp::find_class("", "IceFishingHole");
		return klass;
	}

	template<typename F>
	void for_each_ice_hole(F&& func)
	{
		void* klass = ice_hole_class();
		if (!klass) return;

		void* list = il2cpp::get_static_field_value(klass, "s_IceFishingHoles");
		if (!list) return;

		void* items = managed_list_items(list);
		int count = managed_list_count(list);
		if (count > 4096) count = 4096;
		for (int i = 0; i < count; ++i)
		{
			if (void* hole = managed_array_at(items, i)) func(hole);
		}
	}

	class ice_never_freezes : public command
	{
	public:
		bool restores_writes() const override { return true; }

		ice_never_freezes() : command("Fishing", "Ice Never Freezes") {}

		const char* hint() const override { return "stops fishing holes from freezing over while enabled"; }

		void on_tick() override
		{
			for_each_ice_hole([](void* hole)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(hole);
					write_float(a, offsets::ice_freeze_percent_per_hour, 0.0f);
					write_bool(a, offsets::ice_pause_freezing, true);
				});
		}
	};

	class instant_catch : public command
	{
	public:
		bool restores_writes() const override { return true; }

		instant_catch() : command("Fishing", "Instant Catch Fish") {}

		const char* hint() const override { return "reduces the wait between catches at fishing holes to zero"; }

		void on_tick() override
		{
			for_each_ice_hole([](void* hole)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(hole);
					write_float(a, offsets::ice_min_minutes_catch, 0.0f);
					write_float(a, offsets::ice_max_minutes_catch, 0.0f);
				});
		}
	};

	class no_line_snap : public command
	{
	public:
		bool restores_writes() const override { return true; }

		no_line_snap() : command("Fishing", "No Line Snap") {}

		const char* hint() const override { return "stops the fishing line from snapping while enabled"; }

		void on_tick() override
		{
			for_each_ice_hole([](void* hole)
				{
					write_float(reinterpret_cast<uintptr_t>(hole), offsets::ice_line_snap_decay, 0.0f);
				});
		}
	};

	class no_overfishing : public command
	{
	public:
		bool restores_writes() const override { return true; }

		no_overfishing() : command("Fishing", "No Overfishing") {}

		const char* hint() const override { return "raises each fishing hole's catch limit to 9999 fish"; }

		void on_tick() override
		{
			for_each_ice_hole([](void* hole)
				{
					write_int(reinterpret_cast<uintptr_t>(hole), offsets::ice_overfishing_limit, 9999);
				});
		}
	};

	REGISTER_COMMAND(ice_never_freezes)
	REGISTER_COMMAND(instant_catch)
	REGISTER_COMMAND(no_line_snap)
	REGISTER_COMMAND(no_overfishing)
}
