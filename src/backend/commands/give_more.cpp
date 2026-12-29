#include "stdafx.hpp"
#include "backend/commands.hpp"
#include "game/abi.hpp"

namespace
{
	REGISTER_COMMAND_AS(give_improvised_knife, action_command, "Inventory", "Give Improvised Knife", [] { give_item("GEAR_KnifeImprovised", 1); }, "adds 1 Improvised Knife to the inventory (needs a loaded game)")
	REGISTER_COMMAND_AS(give_improvised_hatchet, action_command, "Inventory", "Give Improvised Hatchet", [] { give_item("GEAR_HatchetImprovised", 1); }, "adds 1 Improvised Hatchet to the inventory (needs a loaded game)")
	REGISTER_COMMAND_AS(give_scrap_knife, action_command, "Inventory", "Give Scrap Metal Knife", [] { give_item("GEAR_KnifeScrapMetal", 1); }, "adds 1 Scrap Metal Knife to the inventory (needs a loaded game)")
	REGISTER_COMMAND_AS(give_peroxide, action_command, "Inventory", "Give Hydrogen Peroxide", [] { give_item("GEAR_BottleHydrogenPeroxide", 5); }, "adds 5 Hydrogen Peroxide to the inventory (needs a loaded game)")
	REGISTER_COMMAND_AS(give_cattail_stalk, action_command, "Inventory", "Give Cattail Stalk", [] { give_item("GEAR_CattailStalk", 20); }, "adds 20 Cattail Stalks to the inventory (needs a loaded game)")
	REGISTER_COMMAND_AS(give_rose_hip_tea, action_command, "Inventory", "Give Rose Hip Tea", [] { give_item("GEAR_RoseHipTea", 5); }, "adds 5 Rose Hip Teas to the inventory (needs a loaded game)")
	REGISTER_COMMAND_AS(give_reishi_tea, action_command, "Inventory", "Give Reishi Tea", [] { give_item("GEAR_ReishiTea", 5); }, "adds 5 Reishi Teas to the inventory (needs a loaded game)")
	REGISTER_COMMAND_AS(give_birchbark_tea, action_command, "Inventory", "Give Birchbark Tea", [] { give_item("GEAR_BirchbarkTea", 5); }, "adds 5 Birchbark Teas to the inventory (needs a loaded game)")
	REGISTER_COMMAND_AS(give_old_mans_beard, action_command, "Inventory", "Give Old Man's Beard", [] { give_item("GEAR_OldMansBeard", 10); }, "adds 10 Old Man's Beard to the inventory (needs a loaded game)")
	REGISTER_COMMAND_AS(give_old_mans_beard_dressing, action_command, "Inventory", "Give Old Man's Beard Dressing", [] { give_item("GEAR_OldMansBeardDressing", 5); }, "adds 5 Old Man's Beard Dressings to the inventory (needs a loaded game)")
	REGISTER_COMMAND_AS(give_candy_bar, action_command, "Inventory", "Give Candy Bar", [] { give_item("GEAR_CandyBar", 10); }, "adds 10 Candy Bars to the inventory (needs a loaded game)")
	REGISTER_COMMAND_AS(give_birchbark, action_command, "Inventory", "Give Prepared Birchbark", [] { give_item("GEAR_BirchbarkPrepared", 10); }, "adds 10 Prepared Birchbark to the inventory (needs a loaded game)")
	REGISTER_COMMAND_AS(give_toque, action_command, "Inventory", "Give Toque", [] { give_item("GEAR_Toque", 1); }, "adds 1 Toque to the inventory (needs a loaded game)")
	REGISTER_COMMAND_AS(give_wolf_skin_cape, action_command, "Inventory", "Give Wolf Skin Cape", [] { give_item("GEAR_WolfSkinCape", 1); }, "adds 1 Wolf Skin Cape to the inventory (needs a loaded game)")
	REGISTER_COMMAND_AS(give_deer_skin_boots, action_command, "Inventory", "Give Deerskin Boots", [] { give_item("GEAR_DeerSkinBoots", 1); }, "adds 1 pair of Deerskin Boots to the inventory (needs a loaded game)")
	REGISTER_COMMAND_AS(give_rabbit_mittens, action_command, "Inventory", "Give Rabbit Skin Mittens", [] { give_item("GEAR_RabbitSkinMittens", 1); }, "adds 1 pair of Rabbit Skin Mittens to the inventory (needs a loaded game)")
	REGISTER_COMMAND_AS(give_bear_skin_bed_roll, action_command, "Inventory", "Give Bear Skin Bedroll", [] { give_item("GEAR_BearSkinBedRoll", 1); }, "adds 1 Bear Skin Bedroll to the inventory (needs a loaded game)")
	REGISTER_COMMAND_AS(give_cooking_pot, action_command, "Inventory", "Give Cooking Pot", [] { give_item("GEAR_CookingPotDummy", 1); }, "adds 1 Cooking Pot to the inventory (needs a loaded game)")
	REGISTER_COMMAND_AS(give_spray_paint, action_command, "Inventory", "Give Spray Paint", [] { give_item("GEAR_SprayPaintCan", 1); }, "adds 1 Spray Paint to the inventory (needs a loaded game)")
	REGISTER_COMMAND_AS(give_camera, action_command, "Inventory", "Give Camera", [] { give_item("GEAR_Camera", 1); }, "adds 1 Camera to the inventory (needs a loaded game)")
}
