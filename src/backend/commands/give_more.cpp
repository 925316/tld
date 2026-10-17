#include "pch.h"
#include "backend/commands.hpp"
#include "core/game.h"

namespace
{
	void Give(const char* name, int count)
	{
		void* pm = comp(&get_player_manager);
		if (!pm || !player_manager_add_item_console) return;
		System_String* str = make_string(name);
		if (!str) return;
		player_manager_add_item_console(pm, str, count, 1.0f, nullptr);
	}

	REGISTER_COMMAND_AS(give_improvised_knife, action_command, "Inventory", "Give Improvised Knife", [] { Give("GEAR_KnifeImprovised", 1); })
	REGISTER_COMMAND_AS(give_improvised_hatchet, action_command, "Inventory", "Give Improvised Hatchet", [] { Give("GEAR_HatchetImprovised", 1); })
	REGISTER_COMMAND_AS(give_scrap_knife, action_command, "Inventory", "Give Scrap Metal Knife", [] { Give("GEAR_KnifeScrapMetal", 1); })
	REGISTER_COMMAND_AS(give_peroxide, action_command, "Inventory", "Give Hydrogen Peroxide", [] { Give("GEAR_BottleHydrogenPeroxide", 5); })
	REGISTER_COMMAND_AS(give_cattail_stalk, action_command, "Inventory", "Give Cattail Stalk", [] { Give("GEAR_CattailStalk", 20); })
	REGISTER_COMMAND_AS(give_rose_hip_tea, action_command, "Inventory", "Give Rose Hip Tea", [] { Give("GEAR_RoseHipTea", 5); })
	REGISTER_COMMAND_AS(give_reishi_tea, action_command, "Inventory", "Give Reishi Tea", [] { Give("GEAR_ReishiTea", 5); })
	REGISTER_COMMAND_AS(give_birchbark_tea, action_command, "Inventory", "Give Birchbark Tea", [] { Give("GEAR_BirchbarkTea", 5); })
	REGISTER_COMMAND_AS(give_old_mans_beard, action_command, "Inventory", "Give Old Man's Beard", [] { Give("GEAR_OldMansBeard", 10); })
	REGISTER_COMMAND_AS(give_old_mans_beard_dressing, action_command, "Inventory", "Give Old Man's Beard Dressing", [] { Give("GEAR_OldMansBeardDressing", 5); })
	REGISTER_COMMAND_AS(give_candy_bar, action_command, "Inventory", "Give Candy Bar", [] { Give("GEAR_CandyBar", 10); })
	REGISTER_COMMAND_AS(give_birchbark, action_command, "Inventory", "Give Prepared Birchbark", [] { Give("GEAR_BirchbarkPrepared", 10); })
	REGISTER_COMMAND_AS(give_toque, action_command, "Inventory", "Give Toque", [] { Give("GEAR_Toque", 1); })
	REGISTER_COMMAND_AS(give_wolf_skin_cape, action_command, "Inventory", "Give Wolf Skin Cape", [] { Give("GEAR_WolfSkinCape", 1); })
	REGISTER_COMMAND_AS(give_deer_skin_boots, action_command, "Inventory", "Give Deerskin Boots", [] { Give("GEAR_DeerSkinBoots", 1); })
	REGISTER_COMMAND_AS(give_rabbit_mittens, action_command, "Inventory", "Give Rabbit Skin Mittens", [] { Give("GEAR_RabbitSkinMittens", 1); })
	REGISTER_COMMAND_AS(give_bear_skin_bed_roll, action_command, "Inventory", "Give Bear Skin Bedroll", [] { Give("GEAR_BearSkinBedRoll", 1); })
	REGISTER_COMMAND_AS(give_cooking_pot, action_command, "Inventory", "Give Cooking Pot", [] { Give("GEAR_CookingPotDummy", 1); })
	REGISTER_COMMAND_AS(give_spray_paint, action_command, "Inventory", "Give Spray Paint", [] { Give("GEAR_SprayPaintCan", 1); })
	REGISTER_COMMAND_AS(give_camera, action_command, "Inventory", "Give Camera", [] { Give("GEAR_Camera", 1); })
}
