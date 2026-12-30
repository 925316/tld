#include "stdafx.hpp"
#include "backend/commands.hpp"

namespace
{
	// FireManager exposes static List<Campfire> m_Campfires (0x18) and
	// static List<WoodStove> m_WoodStoves (0x10) through class statics.
	class campfires_never_burn_out : public command
	{
	public:
		bool restores_writes() const override { return true; }

		campfires_never_burn_out() : command("Fire", "Campfires Never Burn Out") {}

		const char* hint() const override { return "keeps all campfires and wood stoves from burning out while enabled"; }

		void on_tick() override
		{
			void* manager = comp(&gm_get_fire_manager);
			if (!manager) return;
			void* statics = static_fields(manager);
			if (!statics) return;

			const uintptr_t lists[] = { 0x18, 0x10 }; // Campfires, WoodStoves
			for (uintptr_t offset : lists)
			{
				void* list = read_ptr(reinterpret_cast<uintptr_t>(statics), offset);
				if (!list) continue;

				void* items = managed_list_items(list);
				int count = managed_list_count(list);
				if (count > 4096) count = 4096;
				for (int i = 0; i < count; ++i)
				{
					void* place = managed_array_at(items, i);
					if (!place) continue;

					write_bool(reinterpret_cast<uintptr_t>(place), offsets::campfire_burned_out, false);

					void* fire = read_ptr(reinterpret_cast<uintptr_t>(place), offsets::fireplace_fire);
					if (fire) write_bool(reinterpret_cast<uintptr_t>(fire), offsets::fire_is_perpetual, true);
				}
			}
		}
	};

	// Adds fuel time to every live fire so it never runs out.
	class fires_keep_burning : public command
	{
	public:
		bool restores_writes() const override { return true; }

		fires_keep_burning() : command("Fire", "Keep Fires Burning") {}

		const char* hint() const override { return "marks every fire perpetual and resets its elapsed burn time"; }

		void on_tick() override
		{
			void* manager = comp(&gm_get_fire_manager);
			if (!manager) return;
			void* statics = static_fields(manager);
			if (!statics) return;

			void* list = read_ptr(reinterpret_cast<uintptr_t>(statics), 0x0); // m_Fires
			if (!list) return;

			void* items = managed_list_items(list);
			int count = managed_list_count(list);
			if (count > 4096) count = 4096;
			for (int i = 0; i < count; ++i)
			{
				void* fire = managed_array_at(items, i);
				if (!fire) continue;
				uintptr_t a = reinterpret_cast<uintptr_t>(fire);
				write_bool(a, offsets::fire_is_perpetual, true);
				write_float(a, offsets::fire_elapsed_on_tod, 0.0f);
			}
		}
	};

	REGISTER_COMMAND(campfires_never_burn_out)
	REGISTER_COMMAND(fires_keep_burning)
}
