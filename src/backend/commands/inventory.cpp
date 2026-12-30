#include "stdafx.hpp"
#include "backend/commands.hpp"
#include "game/tracking.hpp"

namespace
{
	void repair_all_items()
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
		bool restores_writes() const override { return true; }

		unlimited_weight() : command("Inventory", "Unlimited Weight") {}

		const char* hint() const override { return "forces the inventory weight to 0 while enabled"; }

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
		repair_all_continuous() : command("Inventory", "All Items 100% Condition") {}

		const char* hint() const override { return "keeps all tracked gear at 100% condition while enabled"; }

		void on_tick() override
		{
			repair_all_items();
		}
	};

	class no_decay : public command
	{
	public:
		bool restores_writes() const override { return true; }

		no_decay() : command("Inventory", "Items Never Decay") {}

		const char* hint() const override { return "stops condition decay on all tracked gear items while enabled"; }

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

		const char* hint() const override { return "on click, adds the gear asset named in the text field at the selected count"; }

		bool is_action() const override { return true; }

		void on_action() override
		{
			give_item(m_item_name, m_count);
		}

		void collect_options(std::vector<command_option>& options) override
		{
			options.push_back(text_input_option("e.g. GEAR_Knife", m_item_name, sizeof(m_item_name)));
			options.push_back(int_slider_option("Count", &m_count, 1, 100));
		}

	private:
		char m_item_name[128] = "GEAR_Knife";
		int m_count = 1;
	};

	REGISTER_COMMAND(unlimited_weight)
	REGISTER_COMMAND(repair_all_continuous)
	REGISTER_COMMAND(no_decay)
	REGISTER_COMMAND(spawn_item)

	REGISTER_COMMAND_AS(repair_all_action, action_command, "Inventory", "Repair All Items", repair_all_items,
		"sets every tracked gear item to 100% condition once")
	REGISTER_COMMAND_AS(add_all_gear_action, action_command, "Inventory", "Add All Gear", [] { if (Console_AddAllGear) Console_AddAllGear(nullptr); },
		"runs the game's add-all-gear console command once")
	REGISTER_COMMAND_AS(buffs_add_all_action, action_command, "Inventory", "Add All Buffs", [] { if (Console_BuffsAddAll) Console_BuffsAddAll(nullptr); },
		"runs the game's add-all-buffs console command once")
	REGISTER_COMMAND_AS(force_weight_action, action_command, "Inventory", "Force Gear Weight (Console)", [] { if (Console_ForceGearWeight) Console_ForceGearWeight(nullptr); },
		"runs the game's force-gear-weight console command once")
	REGISTER_COMMAND_AS(reset_weight_action, action_command, "Inventory", "Reset Forced Weight", [] { if (Console_ResetForcedGearWeight) Console_ResetForcedGearWeight(nullptr); },
		"runs the console command that clears forced gear weight once")
	REGISTER_COMMAND_AS(drop_lit_item_action, action_command, "Inventory", "Drop Lit Item in Hand", [] { if (Console_DropLitItemInHands) Console_DropLitItemInHands(nullptr); },
		"drops the lit item currently held in the player's hands")
	REGISTER_COMMAND_AS(use_best_gear_action, action_command, "Inventory", "Use Best Gear Item", [] { if (Console_UseBestGearItem) Console_UseBestGearItem(nullptr); },
		"runs the game's use-best-gear-item console command once")

	REGISTER_COMMAND_AS(give_knife, action_command, "Inventory", "Give Knife", [] { give_item("GEAR_Knife", 1); },
		"adds 1 knife to the inventory")
	REGISTER_COMMAND_AS(give_hatchet, action_command, "Inventory", "Give Hatchet", [] { give_item("GEAR_Hatchet", 1); },
		"adds 1 hatchet to the inventory")
	REGISTER_COMMAND_AS(give_hacksaw, action_command, "Inventory", "Give Hacksaw", [] { give_item("GEAR_Hacksaw", 1); },
		"adds 1 hacksaw to the inventory")
	REGISTER_COMMAND_AS(give_hammer, action_command, "Inventory", "Give Hammer", [] { give_item("GEAR_Hammer", 1); },
		"adds 1 hammer to the inventory")
	REGISTER_COMMAND_AS(give_prybar, action_command, "Inventory", "Give Prybar", [] { give_item("GEAR_Prybar", 1); },
		"adds 1 prybar to the inventory")
	REGISTER_COMMAND_AS(give_rifle, action_command, "Inventory", "Give Rifle", [] { give_item("GEAR_Rifle", 1); },
		"adds 1 rifle to the inventory")
	REGISTER_COMMAND_AS(give_revolver, action_command, "Inventory", "Give Revolver", [] { give_item("GEAR_Revolver", 1); },
		"adds 1 revolver to the inventory")
	REGISTER_COMMAND_AS(give_bow, action_command, "Inventory", "Give Bow", [] { give_item("GEAR_Bow", 1); },
		"adds 1 bow to the inventory")
	REGISTER_COMMAND_AS(give_bear_spear, action_command, "Inventory", "Give Bear Spear", [] { give_item("GEAR_BearSpear", 1); },
		"adds 1 bear spear to the inventory")
	REGISTER_COMMAND_AS(give_flare_gun, action_command, "Inventory", "Give Flare Gun", [] { give_item("GEAR_FlareGun", 1); },
		"adds 1 flare gun to the inventory")
	REGISTER_COMMAND_AS(give_ammo, action_command, "Inventory", "Give Rifle Ammo", [] { give_item("GEAR_RifleAmmoSingle", 20); },
		"adds 20 rifle rounds to the inventory")
	REGISTER_COMMAND_AS(give_revolver_ammo, action_command, "Inventory", "Give Revolver Ammo", [] { give_item("GEAR_RevolverAmmoSingle", 20); },
		"adds 20 revolver rounds to the inventory")
	REGISTER_COMMAND_AS(give_arrow, action_command, "Inventory", "Give Arrows", [] { give_item("GEAR_Arrow", 10); },
		"adds 10 arrows to the inventory")
	REGISTER_COMMAND_AS(give_flare_ammo, action_command, "Inventory", "Give Flare Shells", [] { give_item("GEAR_FlareGunAmmoSingle", 10); },
		"adds 10 flare shells to the inventory")
	REGISTER_COMMAND_AS(give_matches, action_command, "Inventory", "Give Firestriker", [] { give_item("GEAR_Firestriker", 1); },
		"adds 1 firestriker to the inventory")
	REGISTER_COMMAND_AS(give_flint_steel, action_command, "Inventory", "Give Flint & Steel", [] { give_item("GEAR_FlintAndSteel", 1); },
		"adds 1 flint & steel to the inventory")
	REGISTER_COMMAND_AS(give_tinder, action_command, "Inventory", "Give Tinder", [] { give_item("GEAR_Tinder", 20); },
		"adds 20 tinder to the inventory")
	REGISTER_COMMAND_AS(give_cattail_tinder, action_command, "Inventory", "Give Cattail Tinder", [] { give_item("GEAR_CattailTinder", 20); },
		"adds 20 cattail tinder to the inventory")
	REGISTER_COMMAND_AS(give_water, action_command, "Inventory", "Give Water", [] { give_item("GEAR_WaterSupplyPotable", 3); },
		"adds 3 potable water supplies to the inventory")
	REGISTER_COMMAND_AS(give_bandage, action_command, "Inventory", "Give Bandages", [] { give_item("GEAR_HeavyBandage", 10); },
		"adds 10 bandages to the inventory")
	REGISTER_COMMAND_AS(give_painkillers, action_command, "Inventory", "Give Painkillers", [] { give_item("GEAR_BottlePainKillers", 10); },
		"adds 10 painkillers to the inventory")
	REGISTER_COMMAND_AS(give_antibiotics, action_command, "Inventory", "Give Antibiotics", [] { give_item("GEAR_BottleAntibiotics", 10); },
		"adds 10 antibiotics to the inventory")
	REGISTER_COMMAND_AS(give_stim, action_command, "Inventory", "Give Emergency Stim", [] { give_item("GEAR_EmergencyStim", 5); },
		"adds 5 emergency stims to the inventory")
	REGISTER_COMMAND_AS(give_bed_roll, action_command, "Inventory", "Give Bed Roll", [] { give_item("GEAR_BedRoll", 1); },
		"adds 1 bedroll to the inventory")
	REGISTER_COMMAND_AS(give_rope, action_command, "Inventory", "Give Rope", [] { give_item("GEAR_Rope", 5); },
		"adds 5 ropes to the inventory")
	REGISTER_COMMAND_AS(give_lamp_fuel, action_command, "Inventory", "Give Lamp Fuel", [] { give_item("GEAR_LampFuel", 5); },
		"adds 5 lamp fuel to the inventory")
	REGISTER_COMMAND_AS(give_jerrycan, action_command, "Inventory", "Give Jerry Can", [] { give_item("GEAR_JerrycanRusty", 1); },
		"adds 1 jerry can to the inventory")
	REGISTER_COMMAND_AS(give_gunpowder, action_command, "Inventory", "Give Gunpowder", [] { give_item("GEAR_GunpowderCan", 1); },
		"adds 1 can of gunpowder to the inventory")
}
