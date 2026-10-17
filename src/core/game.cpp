#include "pch.h"
#include "core/game.h"

uintptr_t g_game_assembly_base = 0;
bool g_game_ready = false;

GameManager_GetVpFPSCamera get_vp_fps_camera = nullptr;
vp_FPSCamera_GetCameraComponent get_camera_component = nullptr;
component_get_transform get_transform = nullptr;
transform_get_position get_position = nullptr;
transform_get_rotation get_rotation = nullptr;
component_get_game_object get_game_object = nullptr;
game_object_get_active_in_hierarchy is_active = nullptr;
game_object_get_transform get_game_object_transform = nullptr;
camera_get_main get_main_camera = nullptr;
camera_world_to_screen_point world_to_screen = nullptr;
gear_item_get_display_name GearItem_GetName = nullptr;
GameManager_GetPlayerManager get_player_manager = nullptr;
GameManager_GetCondition get_condition = nullptr;
GameManager_GetFatigue get_fatigue = nullptr;
GameManager_GetFreezing get_freezing = nullptr;
GameManager_GetHunger get_hunger = nullptr;
GameManager_GetThirst get_thirst = nullptr;
vp_FPSCamera_SetAngle set_camera_angle = nullptr;
base_ai_get_eye_pos get_ai_eye_pos = nullptr;

// GameManager component getters
game_component_getter gm_get_vp_fps_player = nullptr;
game_component_getter gm_get_uni_storm = nullptr;
game_component_getter gm_get_aurora_manager = nullptr;
game_component_getter gm_get_burns = nullptr;
game_component_getter gm_get_burns_electric = nullptr;
game_component_getter gm_get_blood_loss = nullptr;
game_component_getter gm_get_body_harvest_manager = nullptr;
game_component_getter gm_get_breath = nullptr;
game_component_getter gm_get_broken_rib = nullptr;
game_component_getter gm_get_cabin_fever = nullptr;
game_component_getter gm_get_dysentery = nullptr;
game_component_getter gm_get_emergency_stim = nullptr;
game_component_getter gm_get_encumber = nullptr;
game_component_getter gm_get_energy_boost = nullptr;
game_component_getter gm_get_experience_mode_manager = nullptr;
game_component_getter gm_get_fire_manager = nullptr;
game_component_getter gm_get_food_poisoning = nullptr;
game_component_getter gm_get_frostbite = nullptr;
game_component_getter gm_get_suffocating = nullptr;
game_component_getter gm_get_heat_source_manager = nullptr;
game_component_getter gm_get_headache = nullptr;
game_component_getter gm_get_hypothermia = nullptr;
game_component_getter gm_get_infection = nullptr;
game_component_getter gm_get_infection_risk = nullptr;
game_component_getter gm_get_intestinal_parasites = nullptr;
game_component_getter gm_get_fall_damage = nullptr;
game_component_getter gm_get_inventory = nullptr;
game_component_getter gm_get_log = nullptr;
game_component_getter gm_get_player_climb_rope = nullptr;
game_component_getter gm_get_player_game_stats = nullptr;
game_component_getter gm_get_player_knowledge = nullptr;
game_component_getter gm_get_player_movement = nullptr;
game_component_getter gm_get_player_skills = nullptr;
game_component_getter gm_get_player_struggle = nullptr;
game_component_getter gm_get_player_stunned = nullptr;
game_component_getter gm_get_player_swing = nullptr;
game_component_getter gm_get_player_voice = nullptr;
game_component_getter gm_get_rest = nullptr;
game_component_getter gm_get_skill_archery = nullptr;
game_component_getter gm_get_skill_carcass_harvesting = nullptr;
game_component_getter gm_get_skill_clothing_repair = nullptr;
game_component_getter gm_get_skill_cooking = nullptr;
game_component_getter gm_get_skill_fire_starting = nullptr;
game_component_getter gm_get_skill_ice_fishing = nullptr;
game_component_getter gm_get_skill_rifle = nullptr;
game_component_getter gm_get_skill_revolver = nullptr;
game_component_getter gm_get_skill_gunsmithing = nullptr;
game_component_getter gm_get_skills_manager = nullptr;
game_component_getter gm_get_sprained_ankle = nullptr;
game_component_getter gm_get_sprained_wrist = nullptr;
game_component_getter gm_get_sprain_pain = nullptr;
game_component_getter gm_get_sprains = nullptr;
game_component_getter gm_get_anxiety = nullptr;
game_component_getter gm_get_fear = nullptr;
game_component_getter gm_get_toxic_fog = nullptr;
game_component_getter gm_get_stats_manager = nullptr;
game_component_getter gm_get_time_of_day = nullptr;
game_component_getter gm_get_weather = nullptr;
game_component_getter gm_get_weather_transition = nullptr;
game_component_getter gm_get_well_fed = nullptr;
game_component_getter gm_get_willpower = nullptr;
game_component_getter gm_get_wind = nullptr;
game_component_getter gm_get_sprain_protection = nullptr;
game_component_getter gm_get_insomnia = nullptr;
game_component_getter gm_get_chemical_poisoning = nullptr;
game_component_getter gm_get_scurvy = nullptr;

// game methods
PlayerManager_AddItemCONSOLE_fn player_manager_add_item_console = nullptr;
PlayerManager_TeleportPlayer_fn player_manager_teleport_player = nullptr;
GearItem_SetNormalizedHP_fn gear_item_set_normalized_hp = nullptr;
GearItem_GetNormalizedCondition_fn gear_item_get_normalized_condition = nullptr;
GearItem_SetHaltDecay_fn gear_item_set_halt_decay = nullptr;
GearItem_SetDecayScale_fn gear_item_set_decay_scale = nullptr;
Inventory_SetSuppressScentIndicator_fn Inventory_SetSuppressScent = nullptr;
Skill_SetPoints_fn skill_set_points = nullptr;
ConsoleCommand_fn Console_AddAllGear = nullptr;
ConsoleCommand_fn Console_BuffsAddAll = nullptr;
ConsoleCommand_fn Console_ForceGearWeight = nullptr;
ConsoleCommand_fn Console_ResetForcedGearWeight = nullptr;
ConsoleCommand_fn Console_SpawnBear = nullptr;
ConsoleCommand_fn Console_SpawnDoe = nullptr;
ConsoleCommand_fn Console_SpawnMoose = nullptr;
ConsoleCommand_fn Console_SpawnRabbit = nullptr;
ConsoleCommand_fn Console_SpawnStag = nullptr;
ConsoleCommand_fn Console_SpawnPtarmigan = nullptr;
ConsoleCommand_fn Console_SpawnWolf = nullptr;
ConsoleCommand_fn Console_SpawnWolfStarving = nullptr;
ConsoleCommand_fn Console_SpawnGreyWolf = nullptr;
ConsoleCommand_fn Console_SpawnCougar = nullptr;
ConsoleCommand_fn Console_SpawnAuroraWolf = nullptr;
ConsoleCommand_fn Console_SpawnAuroraBear = nullptr;
ConsoleCommand_fn Console_UseBestGearItem = nullptr;
ConsoleCommand_fn Console_DropLitItemInHands = nullptr;
ConsoleCommand_fn game_manager_save_game = nullptr;
ConsoleCommand_fn game_manager_force_save_game = nullptr;

WeatherTransition_SetStage_fn WeatherTransition_SetStage = nullptr;
WeatherTransition_ForceStage_fn WeatherTransition_ForceStage = nullptr;
ObjectGetter_fn blueprint_manager_get_instance = nullptr;
UnlockBlueprint_fn blueprint_manager_unlock_silent = nullptr;
RenderBool_fn render_settings_set_fog = nullptr;
RenderFloat_fn render_settings_set_ambient_intensity = nullptr;
RenderFloat_fn render_settings_set_fog_density = nullptr;
RenderFloat_fn render_settings_set_fog_start_distance = nullptr;
RenderFloat_fn render_settings_set_fog_end_distance = nullptr;

il2cpp_string_new_fn il2cpp_string_new = nullptr;

System_String* make_string(const char* utf8)
{
	if (!il2cpp_string_new || !utf8) return nullptr;
	return il2cpp_string_new(utf8);
}

template<typename T>
static T Resolve(uintptr_t base, uintptr_t rva)
{
	return reinterpret_cast<T>(base + rva);
}

bool resolve_game_functions()
{
	HMODULE game_assembly = GetModuleHandleA("GameAssembly.dll");
	if (!game_assembly)
	{
		std::cout << "[ERROR] GameAssembly.dll not loaded\n";
		return false;
	}

	g_game_assembly_base = reinterpret_cast<uintptr_t>(game_assembly);
	uintptr_t base = g_game_assembly_base;
	std::cout << "[INFO] GameAssembly.dll base: 0x" << std::hex << base << std::dec << '\n';

	get_vp_fps_camera = Resolve<GameManager_GetVpFPSCamera>(base, rva::get_vp_fps_camera);
	get_camera_component = Resolve<vp_FPSCamera_GetCameraComponent>(base, rva::get_camera_component);
	get_transform = Resolve<component_get_transform>(base, rva::component_get_transform);
	get_position = Resolve<transform_get_position>(base, rva::transform_get_position);
	get_rotation = Resolve<transform_get_rotation>(base, rva::transform_get_rotation);
	get_game_object = Resolve<component_get_game_object>(base, rva::component_get_game_object);
	is_active = Resolve<game_object_get_active_in_hierarchy>(base, rva::game_object_get_active_in_hierarchy);
	get_game_object_transform = Resolve<game_object_get_transform>(base, rva::game_object_get_transform);
	get_main_camera = Resolve<camera_get_main>(base, rva::camera_get_main);
	world_to_screen = Resolve<camera_world_to_screen_point>(base, rva::camera_world_to_screen_point);
	GearItem_GetName = Resolve<gear_item_get_display_name>(base, rva::gear_item_get_display_name);
	get_player_manager = Resolve<GameManager_GetPlayerManager>(base, rva::get_player_manager_component);
	get_condition = Resolve<GameManager_GetCondition>(base, rva::get_condition_component);
	get_fatigue = Resolve<GameManager_GetFatigue>(base, rva::get_fatigue_component);
	get_freezing = Resolve<GameManager_GetFreezing>(base, rva::get_freezing_component);
	get_hunger = Resolve<GameManager_GetHunger>(base, rva::get_hunger_component);
	get_thirst = Resolve<GameManager_GetThirst>(base, rva::get_thirst_component);
	set_camera_angle = Resolve<vp_FPSCamera_SetAngle>(base, rva::set_angle);
	get_ai_eye_pos = Resolve<base_ai_get_eye_pos>(base, rva::base_ai_get_eye_pos);

	// component getters
	gm_get_uni_storm = Resolve<game_component_getter>(base, rva::gm_get_uni_storm);
	gm_get_burns = Resolve<game_component_getter>(base, rva::gm_get_burns);
	gm_get_burns_electric = Resolve<game_component_getter>(base, rva::gm_get_burns_electric);
	gm_get_blood_loss = Resolve<game_component_getter>(base, rva::gm_get_blood_loss);
	gm_get_body_harvest_manager = Resolve<game_component_getter>(base, rva::gm_get_body_harvest_manager);
	gm_get_breath = Resolve<game_component_getter>(base, rva::gm_get_breath);
	gm_get_broken_rib = Resolve<game_component_getter>(base, rva::gm_get_broken_rib);
	gm_get_cabin_fever = Resolve<game_component_getter>(base, rva::gm_get_cabin_fever);
	gm_get_dysentery = Resolve<game_component_getter>(base, rva::gm_get_dysentery);
	gm_get_emergency_stim = Resolve<game_component_getter>(base, rva::gm_get_emergency_stim);
	gm_get_encumber = Resolve<game_component_getter>(base, rva::gm_get_encumber);
	gm_get_energy_boost = Resolve<game_component_getter>(base, rva::gm_get_energy_boost);
	gm_get_experience_mode_manager = Resolve<game_component_getter>(base, rva::gm_get_experience_mode_manager);
	gm_get_fire_manager = Resolve<game_component_getter>(base, rva::gm_get_fire_manager);
	gm_get_food_poisoning = Resolve<game_component_getter>(base, rva::gm_get_food_poisoning);
	gm_get_frostbite = Resolve<game_component_getter>(base, rva::gm_get_frostbite);
	gm_get_suffocating = Resolve<game_component_getter>(base, rva::gm_get_suffocating);
	gm_get_heat_source_manager = Resolve<game_component_getter>(base, rva::gm_get_heat_source_manager);
	gm_get_headache = Resolve<game_component_getter>(base, rva::gm_get_headache);
	gm_get_hypothermia = Resolve<game_component_getter>(base, rva::gm_get_hypothermia);
	gm_get_infection = Resolve<game_component_getter>(base, rva::gm_get_infection);
	gm_get_infection_risk = Resolve<game_component_getter>(base, rva::gm_get_infection_risk);
	gm_get_intestinal_parasites = Resolve<game_component_getter>(base, rva::gm_get_intestinal_parasites);
	gm_get_fall_damage = Resolve<game_component_getter>(base, rva::gm_get_fall_damage);
	gm_get_inventory = Resolve<game_component_getter>(base, rva::gm_get_inventory);
	gm_get_log = Resolve<game_component_getter>(base, rva::gm_get_log);
	gm_get_player_climb_rope = Resolve<game_component_getter>(base, rva::gm_get_player_climb_rope);
	gm_get_player_game_stats = Resolve<game_component_getter>(base, rva::gm_get_player_game_stats);
	gm_get_player_knowledge = Resolve<game_component_getter>(base, rva::gm_get_player_knowledge);
	gm_get_player_movement = Resolve<game_component_getter>(base, rva::gm_get_player_movement);
	gm_get_player_skills = Resolve<game_component_getter>(base, rva::gm_get_player_skills);
	gm_get_player_struggle = Resolve<game_component_getter>(base, rva::gm_get_player_struggle);
	gm_get_player_stunned = Resolve<game_component_getter>(base, rva::gm_get_player_stunned);
	gm_get_player_swing = Resolve<game_component_getter>(base, rva::gm_get_player_swing);
	gm_get_player_voice = Resolve<game_component_getter>(base, rva::gm_get_player_voice);
	gm_get_rest = Resolve<game_component_getter>(base, rva::gm_get_rest);
	gm_get_skill_archery = Resolve<game_component_getter>(base, rva::gm_get_skill_archery);
	gm_get_skill_carcass_harvesting = Resolve<game_component_getter>(base, rva::gm_get_skill_carcass_harvesting);
	gm_get_skill_clothing_repair = Resolve<game_component_getter>(base, rva::gm_get_skill_clothing_repair);
	gm_get_skill_cooking = Resolve<game_component_getter>(base, rva::gm_get_skill_cooking);
	gm_get_skill_fire_starting = Resolve<game_component_getter>(base, rva::gm_get_skill_fire_starting);
	gm_get_skill_ice_fishing = Resolve<game_component_getter>(base, rva::gm_get_skill_ice_fishing);
	gm_get_skill_rifle = Resolve<game_component_getter>(base, rva::gm_get_skill_rifle);
	gm_get_skill_revolver = Resolve<game_component_getter>(base, rva::gm_get_skill_revolver);
	gm_get_skill_gunsmithing = Resolve<game_component_getter>(base, rva::gm_get_skill_gunsmithing);
	gm_get_skills_manager = Resolve<game_component_getter>(base, rva::gm_get_skills_manager);
	gm_get_sprained_ankle = Resolve<game_component_getter>(base, rva::gm_get_sprained_ankle);
	gm_get_sprained_wrist = Resolve<game_component_getter>(base, rva::gm_get_sprained_wrist);
	gm_get_sprain_pain = Resolve<game_component_getter>(base, rva::gm_get_sprain_pain);
	gm_get_sprains = Resolve<game_component_getter>(base, rva::gm_get_sprains);
	gm_get_anxiety = Resolve<game_component_getter>(base, rva::gm_get_anxiety);
	gm_get_fear = Resolve<game_component_getter>(base, rva::gm_get_fear);
	gm_get_toxic_fog = Resolve<game_component_getter>(base, rva::gm_get_toxic_fog);
	gm_get_stats_manager = Resolve<game_component_getter>(base, rva::gm_get_stats_manager);
	gm_get_time_of_day = Resolve<game_component_getter>(base, rva::gm_get_time_of_day);
	gm_get_weather = Resolve<game_component_getter>(base, rva::gm_get_weather);
	gm_get_weather_transition = Resolve<game_component_getter>(base, rva::gm_get_weather_transition);
	gm_get_well_fed = Resolve<game_component_getter>(base, rva::gm_get_well_fed);
	gm_get_willpower = Resolve<game_component_getter>(base, rva::gm_get_willpower);
	gm_get_wind = Resolve<game_component_getter>(base, rva::gm_get_wind);
	gm_get_sprain_protection = Resolve<game_component_getter>(base, rva::gm_get_sprain_protection);
	gm_get_insomnia = Resolve<game_component_getter>(base, rva::gm_get_insomnia);
	gm_get_chemical_poisoning = Resolve<game_component_getter>(base, rva::gm_get_chemical_poisoning);
	gm_get_scurvy = Resolve<game_component_getter>(base, rva::gm_get_scurvy);

	// game methods
	player_manager_add_item_console = Resolve<PlayerManager_AddItemCONSOLE_fn>(base, rva::player_manager_add_item_console);
	player_manager_teleport_player = Resolve<PlayerManager_TeleportPlayer_fn>(base, rva::player_manager_teleport_player);
	gear_item_set_normalized_hp = Resolve<GearItem_SetNormalizedHP_fn>(base, rva::gear_item_set_normalized_hp);
	gear_item_get_normalized_condition = Resolve<GearItem_GetNormalizedCondition_fn>(base, rva::gear_item_get_normalized_condition);
	gear_item_set_halt_decay = Resolve<GearItem_SetHaltDecay_fn>(base, rva::gear_item_set_halt_decay);
	gear_item_set_decay_scale = Resolve<GearItem_SetDecayScale_fn>(base, rva::gear_item_set_decay_scale);
	Inventory_SetSuppressScent = Resolve<Inventory_SetSuppressScentIndicator_fn>(base, rva::inventory_set_suppress_scent_indicator);
	skill_set_points = Resolve<Skill_SetPoints_fn>(base, rva::skill_set_points);
	Console_AddAllGear = Resolve<ConsoleCommand_fn>(base, rva::console_manager_add_all_gear);
	Console_BuffsAddAll = Resolve<ConsoleCommand_fn>(base, rva::console_manager_buffs_add_all);
	Console_ForceGearWeight = Resolve<ConsoleCommand_fn>(base, rva::console_manager_force_gear_weight);
	Console_ResetForcedGearWeight = Resolve<ConsoleCommand_fn>(base, rva::console_manager_reset_forced_gear_weight);
	Console_SpawnBear = Resolve<ConsoleCommand_fn>(base, rva::console_manager_spawn_bear);
	Console_SpawnDoe = Resolve<ConsoleCommand_fn>(base, rva::console_manager_spawn_doe);
	Console_SpawnMoose = Resolve<ConsoleCommand_fn>(base, rva::console_manager_spawn_moose);
	Console_SpawnRabbit = Resolve<ConsoleCommand_fn>(base, rva::console_manager_spawn_rabbit);
	Console_SpawnStag = Resolve<ConsoleCommand_fn>(base, rva::console_manager_spawn_stag);
	Console_SpawnPtarmigan = Resolve<ConsoleCommand_fn>(base, rva::console_manager_spawn_ptarmigan);
	Console_SpawnWolf = Resolve<ConsoleCommand_fn>(base, rva::console_manager_spawn_wolf);
	Console_SpawnWolfStarving = Resolve<ConsoleCommand_fn>(base, rva::console_manager_spawn_wolf_starving);
	Console_SpawnGreyWolf = Resolve<ConsoleCommand_fn>(base, rva::console_manager_spawn_grey_wolf);
	Console_SpawnCougar = Resolve<ConsoleCommand_fn>(base, rva::console_manager_spawn_cougar);
	Console_SpawnAuroraWolf = Resolve<ConsoleCommand_fn>(base, rva::console_manager_spawn_aurora_wolf);
	Console_SpawnAuroraBear = Resolve<ConsoleCommand_fn>(base, rva::console_manager_spawn_aurora_bear);
	Console_UseBestGearItem = Resolve<ConsoleCommand_fn>(base, rva::console_manager_use_best_gear_item);
	Console_DropLitItemInHands = Resolve<ConsoleCommand_fn>(base, rva::console_manager_drop_lit_item_in_hands);
	game_manager_save_game = Resolve<ConsoleCommand_fn>(base, rva::game_manager_save_game);
	game_manager_force_save_game = Resolve<ConsoleCommand_fn>(base, rva::game_manager_force_save_game);
	gm_get_vp_fps_player = Resolve<game_component_getter>(base, rva::gm_get_vp_fps_player);
	gm_get_aurora_manager = Resolve<game_component_getter>(base, rva::gm_get_aurora_manager);
	WeatherTransition_SetStage = Resolve<WeatherTransition_SetStage_fn>(base, rva::weather_transition_activate_stage);
	WeatherTransition_ForceStage = Resolve<WeatherTransition_ForceStage_fn>(base, rva::weather_transition_force_unmanaged_stage);
	blueprint_manager_get_instance = Resolve<ObjectGetter_fn>(base, rva::blueprint_manager_get_instance);
	blueprint_manager_unlock_silent = Resolve<UnlockBlueprint_fn>(base, rva::blueprint_manager_unlock_silent);
	render_settings_set_fog = Resolve<RenderBool_fn>(base, rva::render_settings_set_fog);
	render_settings_set_ambient_intensity = Resolve<RenderFloat_fn>(base, rva::render_settings_set_ambient_intensity);
	render_settings_set_fog_density = Resolve<RenderFloat_fn>(base, rva::render_settings_set_fog_density);
	render_settings_set_fog_start_distance = Resolve<RenderFloat_fn>(base, rva::render_settings_set_fog_start_distance);
	render_settings_set_fog_end_distance = Resolve<RenderFloat_fn>(base, rva::render_settings_set_fog_end_distance);

	il2cpp_string_new = reinterpret_cast<il2cpp_string_new_fn>(
		GetProcAddress(game_assembly, "il2cpp_string_new"));

	g_game_ready = get_vp_fps_camera && get_camera_component && get_transform && get_position &&
		get_rotation && get_game_object && is_active && get_game_object_transform &&
		get_main_camera && world_to_screen && GearItem_GetName &&
		get_player_manager && get_condition && get_fatigue && get_freezing &&
		get_hunger && get_thirst && set_camera_angle && get_ai_eye_pos;

	if (!g_game_ready)
	{
		std::cout << "[ERROR] some function pointers are null - check RVA table against a fresh dump\n";
	}
	if (!il2cpp_string_new)
	{
		std::cout << "[ERROR] il2cpp_string_new export not found - item spawning disabled\n";
	}
	return g_game_ready;
}

const char* ai_sub_type_name(int sub_type)
{
	switch (sub_type)
	{
	case 1: return "Wolf";
	case 2: return "Bear";
	case 3: return "Stag";
	case 4: return "Rabbit";
	case 5: return "Moose";
	case 6: return "Cougar";
	default: return "Ai";
	}
}

bool ai_mode_is_hostile(int mode)
{
	return mode == 1 || mode == 13 || mode == 14 || mode == 25; // Attack/Stalking/Struggle/PassingAttack
}

Vector3 get_world_position(void* component)
{
	if (!component) return { -9999.0f, -9999.0f, -9999.0f };
	void* transform = get_transform(component);
	return transform ? get_position(transform) : Vector3{ -9999.0f, -9999.0f, -9999.0f };
}

Vector3 get_gear_item_world_position(void* gear_item)
{
	if (!gear_item) return { -9999.0f, -9999.0f, -9999.0f };
	void* game_object = get_game_object(gear_item);
	if (!game_object || !is_active(game_object)) return { -9999.0f, -9999.0f, -9999.0f };
	void* transform = get_game_object_transform(game_object);
	return transform ? get_position(transform) : Vector3{ -9999.0f, -9999.0f, -9999.0f };
}
