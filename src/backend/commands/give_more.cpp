#include "pch.h"
#include "backend/commands.hpp"
#include "game/abi.hpp"

namespace
{
	void give_item(const char* name, int count)
	{
		void* pm = comp(&get_player_manager);
		if (!pm || !player_manager_add_item_console) return;
		System_String* str = make_string(name);
		if (!str) return;
		player_manager_add_item_console(pm, str, count, 1.0f, nullptr);
	}

	REGISTER_COMMAND_AS(give_improvised_knife, action_command, "Inventory", "Give Improvised Knife", [] { give_item("GEAR_KnifeImprovised", 1); })
	REGISTER_COMMAND_AS(give_improvised_hatchet, action_command, "Inventory", "Give Improvised Hatchet", [] { give_item("GEAR_HatchetImprovised", 1); })
	REGISTER_COMMAND_AS(give_scrap_knife, action_command, "Inventory", "Give Scrap Metal Knife", [] { give_item("GEAR_KnifeScrapMetal", 1); })
	REGISTER_COMMAND_AS(give_peroxide, action_command, "Inventory", "Give Hydrogen Peroxide", [] { give_item("GEAR_BottleHydrogenPeroxide", 5); })
	REGISTER_COMMAND_AS(give_cattail_stalk, action_command, "Inventory", "Give Cattail Stalk", [] { give_item("GEAR_CattailStalk", 20); })
	REGISTER_COMMAND_AS(give_rose_hip_tea, action_command, "Inventory", "Give Rose Hip Tea", [] { give_item("GEAR_RoseHipTea", 5); })
	REGISTER_COMMAND_AS(give_reishi_tea, action_command, "Inventory", "Give Reishi Tea", [] { give_item("GEAR_ReishiTea", 5); })
	REGISTER_COMMAND_AS(give_birchbark_tea, action_command, "Inventory", "Give Birchbark Tea", [] { give_item("GEAR_BirchbarkTea", 5); })
	REGISTER_COMMAND_AS(give_old_mans_beard, action_command, "Inventory", "Give Old Man's Beard", [] { give_item("GEAR_OldMansBeard", 10); })
	REGISTER_COMMAND_AS(give_old_mans_beard_dressing, action_command, "Inventory", "Give Old Man's Beard Dressing", [] { give_item("GEAR_OldMansBeardDressing", 5); })
	REGISTER_COMMAND_AS(give_candy_bar, action_command, "Inventory", "Give Candy Bar", [] { give_item("GEAR_CandyBar", 10); })
	REGISTER_COMMAND_AS(give_birchbark, action_command, "Inventory", "Give Prepared Birchbark", [] { give_item("GEAR_BirchbarkPrepared", 10); })
	REGISTER_COMMAND_AS(give_toque, action_command, "Inventory", "Give Toque", [] { give_item("GEAR_Toque", 1); })
	REGISTER_COMMAND_AS(give_wolf_skin_cape, action_command, "Inventory", "Give Wolf Skin Cape", [] { give_item("GEAR_WolfSkinCape", 1); })
	REGISTER_COMMAND_AS(give_deer_skin_boots, action_command, "Inventory", "Give Deerskin Boots", [] { give_item("GEAR_DeerSkinBoots", 1); })
	REGISTER_COMMAND_AS(give_rabbit_mittens, action_command, "Inventory", "Give Rabbit Skin Mittens", [] { give_item("GEAR_RabbitSkinMittens", 1); })
	REGISTER_COMMAND_AS(give_bear_skin_bed_roll, action_command, "Inventory", "Give Bear Skin Bedroll", [] { give_item("GEAR_BearSkinBedRoll", 1); })
	REGISTER_COMMAND_AS(give_cooking_pot, action_command, "Inventory", "Give Cooking Pot", [] { give_item("GEAR_CookingPotDummy", 1); })
	REGISTER_COMMAND_AS(give_spray_paint, action_command, "Inventory", "Give Spray Paint", [] { give_item("GEAR_SprayPaintCan", 1); })
	REGISTER_COMMAND_AS(give_camera, action_command, "Inventory", "Give Camera", [] { give_item("GEAR_Camera", 1); })
}
