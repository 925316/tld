#include "pch.h"
#include "backend/commands.hpp"

namespace
{
	// FireManager exposes static List<Campfire> m_Campfires (0x18) and
	// static List<WoodStove> m_WoodStoves (0x10) through class statics.
	class campfires_never_burn_out : public command
	{
	public:
		campfires_never_burn_out() : command("Fire", "Campfires Never Burn Out") {}

		void on_tick() override
		{
			void* manager = Comp(&GM_GetFireManager);
			if (!manager) return;
			void* statics = StaticFields(manager);
			if (!statics) return;

			const uintptr_t lists[] = { 0x18, 0x10 }; // Campfires, WoodStoves
			for (uintptr_t offset : lists)
			{
				void* list = ReadPtr(reinterpret_cast<uintptr_t>(statics), offset);
				if (!list) continue;

				void* items = ManagedListItems(list);
				int count = ManagedListCount(list);
				if (count > 4096) count = 4096;
				for (int i = 0; i < count; ++i)
				{
					void* place = ManagedArrayAt(items, i);
					if (!place) continue;

					WriteBool(reinterpret_cast<uintptr_t>(place), Offsets::CampfireBurnedOut, false);

					void* fire = ReadPtr(reinterpret_cast<uintptr_t>(place), Offsets::FireplaceFire);
					if (fire) WriteBool(reinterpret_cast<uintptr_t>(fire), Offsets::FireIsPerpetual, true);
				}
			}
		}
	};

	// Adds fuel time to every live fire so it never runs out.
	class fires_keep_burning : public command
	{
	public:
		fires_keep_burning() : command("Fire", "Keep Fires Burning") {}

		void on_tick() override
		{
			void* manager = Comp(&GM_GetFireManager);
			if (!manager) return;
			void* statics = StaticFields(manager);
			if (!statics) return;

			void* list = ReadPtr(reinterpret_cast<uintptr_t>(statics), 0x0); // m_Fires
			if (!list) return;

			void* items = ManagedListItems(list);
			int count = ManagedListCount(list);
			if (count > 4096) count = 4096;
			for (int i = 0; i < count; ++i)
			{
				void* fire = ManagedArrayAt(items, i);
				if (!fire) continue;
				uintptr_t a = reinterpret_cast<uintptr_t>(fire);
				WriteBool(a, Offsets::FireIsPerpetual, true);
				WriteFloat(a, Offsets::FireElapsedOnTOD, 0.0f);
			}
		}
	};

	REGISTER_COMMAND(campfires_never_burn_out)
	REGISTER_COMMAND(fires_keep_burning)
}
