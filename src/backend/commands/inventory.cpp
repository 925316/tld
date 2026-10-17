#include "pch.h"
#include "backend/commands.hpp"
#include "core/tracking.h"

namespace
{
	void GiveItem(const char* name, int count)
	{
		void* pm = comp(&GetPlayerManager);
		if (!pm || !player_manager_add_item_console) return;
		System_String* str = make_string(name);
		if (!str) return;
		player_manager_add_item_console(pm, str, count, 1.0f, nullptr);
	}

	void RepairAllItems()
	{
		if (!gear_item_set_normalized_hp) return;
		tracking::gear_list().for_each([](void* gi)
			{
				if (gi) gear_item_set_normalized_hp(gi, 1.0f, true, nullptr);
			});
	}

	// Manufacturer: sets weight override through the Inventory component.
	class unlimited_weight : public command
	{
	public:
		unlimited_weight() : command("Inventory", "Unlimited Weight") {}

		void on_tick() override
		{
			void* inv = comp(&gm_get_inventory);
			if (!inv) return;
			uintptr_t a = reinterpret_cast<uintptr_t>(inv);
			write_bool(a, offsets::inv_force_override_weight, true);
			write_int64(a, offsets::inv_overrided_weight, 0);
		}
	};

	// Keeps every tracked gear item at full condition.
	class repair_all_continuous : public command
	{
	public:
		repair_all_continuous() : command("Inventory", "All Items 100%") {}

		void on_tick() override
		{
			RepairAllItems();
		}
	};

	class no_decay : public command
	{
	public:
		no_decay() : command("Inventory", "Items Never Decay") {}

		void on_tick() override
		{
			tracking::gear_list().for_each([](void* gi)
				{
					if (!gi) return;
					uintptr_t a = reinterpret_cast<uintptr_t>(gi);
					write_bool(a, offsets::gear_halt_decay, true);
					write_float(a, offsets::gear_decay_scalar, 0.0f);
				});
		}
	};

	class spawn_item : public command
	{
	public:
		spawn_item() : command("Inventory", "Spawn Item") {}

		bool is_action() const override { return true; }

		void on_action() override
		{
			GiveItem(m_name, m_count);
		}

		void on_menu() override
		{
			ImGui::SetNextItemWidth(220.0f);
			ImGui::InputTextWithHint("Name", "e.g. GEAR_Knife", m_name, sizeof(m_name));
			ImGui::SliderInt("Count", &m_count, 1, 100);
		}

	private:
		char m_name[128] = "GEAR_Knife";
		int m_count = 1;
	};

	REGISTER_COMMAND(unlimited_weight)
	REGISTER_COMMAND(repair_all_continuous)
	REGISTER_COMMAND(no_decay)
	REGISTER_COMMAND(spawn_item)

	REGISTER_COMMAND_AS(repair_all_action, action_command, "Inventory", "Repair All Items", RepairAllItems)
	REGISTER_COMMAND_AS(add_all_gear_action, action_command, "Inventory", "Add All Gear", [] { if (Console_AddAllGear) Console_AddAllGear(nullptr); })
	REGISTER_COMMAND_AS(buffs_add_all_action, action_command, "Inventory", "Add All Buffs", [] { if (Console_BuffsAddAll) Console_BuffsAddAll(nullptr); })
	REGISTER_COMMAND_AS(force_weight_action, action_command, "Inventory", "Force Gear Weight (console)", [] { if (Console_ForceGearWeight) Console_ForceGearWeight(nullptr); })
	REGISTER_COMMAND_AS(reset_weight_action, action_command, "Inventory", "Reset Forced Weight", [] { if (Console_ResetForcedGearWeight) Console_ResetForcedGearWeight(nullptr); })
	REGISTER_COMMAND_AS(drop_lit_item_action, action_command, "Inventory", "Drop Lit Item In Hands", [] { if (Console_DropLitItemInHands) Console_DropLitItemInHands(nullptr); })
	REGISTER_COMMAND_AS(use_best_gear_action, action_command, "Inventory", "Use Best Gear Item", [] { if (Console_UseBestGearItem) Console_UseBestGearItem(nullptr); })

	REGISTER_COMMAND_AS(give_knife, action_command, "Inventory", "Give Knife", [] { GiveItem("GEAR_Knife", 1); })
	REGISTER_COMMAND_AS(give_hatchet, action_command, "Inventory", "Give Hatchet", [] { GiveItem("GEAR_Hatchet", 1); })
	REGISTER_COMMAND_AS(give_hacksaw, action_command, "Inventory", "Give Hacksaw", [] { GiveItem("GEAR_Hacksaw", 1); })
	REGISTER_COMMAND_AS(give_hammer, action_command, "Inventory", "Give Hammer", [] { GiveItem("GEAR_Hammer", 1); })
	REGISTER_COMMAND_AS(give_prybar, action_command, "Inventory", "Give Prybar", [] { GiveItem("GEAR_Prybar", 1); })
	REGISTER_COMMAND_AS(give_rifle, action_command, "Inventory", "Give Rifle", [] { GiveItem("GEAR_Rifle", 1); })
	REGISTER_COMMAND_AS(give_revolver, action_command, "Inventory", "Give Revolver", [] { GiveItem("GEAR_Revolver", 1); })
	REGISTER_COMMAND_AS(give_bow, action_command, "Inventory", "Give Bow", [] { GiveItem("GEAR_Bow", 1); })
	REGISTER_COMMAND_AS(give_bear_spear, action_command, "Inventory", "Give Bear Spear", [] { GiveItem("GEAR_BearSpear", 1); })
	REGISTER_COMMAND_AS(give_flare_gun, action_command, "Inventory", "Give Flare Gun", [] { GiveItem("GEAR_FlareGun", 1); })
	REGISTER_COMMAND_AS(give_ammo, action_command, "Inventory", "Give Rifle Ammo", [] { GiveItem("GEAR_RifleAmmoSingle", 20); })
	REGISTER_COMMAND_AS(give_revolver_ammo, action_command, "Inventory", "Give Revolver Ammo", [] { GiveItem("GEAR_RevolverAmmoSingle", 20); })
	REGISTER_COMMAND_AS(give_arrow, action_command, "Inventory", "Give Arrows", [] { GiveItem("GEAR_Arrow", 10); })
	REGISTER_COMMAND_AS(give_flare_ammo, action_command, "Inventory", "Give Flare Shells", [] { GiveItem("GEAR_FlareGunAmmoSingle", 10); })
	REGISTER_COMMAND_AS(give_matches, action_command, "Inventory", "Give Firestriker", [] { GiveItem("GEAR_Firestriker", 1); })
	REGISTER_COMMAND_AS(give_flint_steel, action_command, "Inventory", "Give Flint & Steel", [] { GiveItem("GEAR_FlintAndSteel", 1); })
	REGISTER_COMMAND_AS(give_tinder, action_command, "Inventory", "Give Tinder", [] { GiveItem("GEAR_Tinder", 20); })
	REGISTER_COMMAND_AS(give_cattail_tinder, action_command, "Inventory", "Give Cattail Tinder", [] { GiveItem("GEAR_CattailTinder", 20); })
	REGISTER_COMMAND_AS(give_water, action_command, "Inventory", "Give Water", [] { GiveItem("GEAR_WaterSupplyPotable", 3); })
	REGISTER_COMMAND_AS(give_bandage, action_command, "Inventory", "Give Bandages", [] { GiveItem("GEAR_HeavyBandage", 10); })
	REGISTER_COMMAND_AS(give_painkillers, action_command, "Inventory", "Give Painkillers", [] { GiveItem("GEAR_BottlePainKillers", 10); })
	REGISTER_COMMAND_AS(give_antibiotics, action_command, "Inventory", "Give Antibiotics", [] { GiveItem("GEAR_BottleAntibiotics", 10); })
	REGISTER_COMMAND_AS(give_stim, action_command, "Inventory", "Give Emergency Stim", [] { GiveItem("GEAR_EmergencyStim", 5); })
	REGISTER_COMMAND_AS(give_bed_roll, action_command, "Inventory", "Give Bed Roll", [] { GiveItem("GEAR_BedRoll", 1); })
	REGISTER_COMMAND_AS(give_rope, action_command, "Inventory", "Give Rope", [] { GiveItem("GEAR_Rope", 5); })
	REGISTER_COMMAND_AS(give_lamp_fuel, action_command, "Inventory", "Give Lamp Fuel", [] { GiveItem("GEAR_LampFuel", 5); })
	REGISTER_COMMAND_AS(give_jerrycan, action_command, "Inventory", "Give Jerry Can", [] { GiveItem("GEAR_JerrycanRusty", 1); })
	REGISTER_COMMAND_AS(give_gunpowder, action_command, "Inventory", "Give Gunpowder", [] { GiveItem("GEAR_GunpowderCan", 1); })
}
