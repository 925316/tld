#include "stdafx.hpp"
#include "game/abi.hpp"
#include "memory/module.hpp"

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
camera_get_field_of_view_fn get_camera_field_of_view = nullptr;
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
object_instantiate_fn instantiate_object = nullptr;
metadata_initialize_fn initialize_metadata = nullptr;
game_object_get_component_fn get_component_vp_bullet = nullptr;
transform_set_local_scale_fn set_transform_local_scale = nullptr;
object_set_hide_flags_fn set_object_hide_flags = nullptr;
transform_rotate_fn rotate_transform = nullptr;
skill_rifle_get_effective_range_fn get_rifle_effective_range = nullptr;
gear_item_set_current_hp_fn gear_item_set_current_hp = nullptr;
arrow_item_set_placement_helper_fn arrow_item_set_placement_helper = nullptr;
arrow_item_fire_fn arrow_item_fire = nullptr;
change_layers_for_gear_item_fn change_layers_for_gear_item = nullptr;
flare_gun_round_spawn_and_fire_fn flare_gun_round_spawn_and_fire = nullptr;
gun_item_fired_fn gun_item_fired = nullptr;
transform_get_local_position_fn get_local_position = nullptr;
transform_get_local_rotation_fn get_local_rotation = nullptr;
transform_transform_point_fn transform_point = nullptr;
gm_player_transform_getter get_player_transform = nullptr;
gm_player_animation_getter get_player_animation = nullptr;
player_animation_is_aiming is_aiming = nullptr;
base_ai_get_line_of_sight_mask get_los_mask = nullptr;
physics_linecast linecast = nullptr;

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
RenderBoolGetter_fn render_settings_get_fog = nullptr;
RenderFloatGetter_fn render_settings_get_ambient_intensity = nullptr;
RenderFloatGetter_fn render_settings_get_fog_density = nullptr;
RenderFloatGetter_fn render_settings_get_fog_start_distance = nullptr;
RenderFloatGetter_fn render_settings_get_fog_end_distance = nullptr;

il2cpp_string_new_fn il2cpp_string_new = nullptr;

System_String* make_string(const char* utf8)
{
	if (!il2cpp_string_new || !utf8) return nullptr;
	return il2cpp_string_new(utf8);
}

template<typename T>
static T resolve(uintptr_t base, uintptr_t rva)
{
	return reinterpret_cast<T>(base + rva);
}

bool resolve_game_functions()
{
	memory::module game_assembly("GameAssembly.dll");
	if (!game_assembly.loaded())
	{
		std::cout << "[ERROR] GameAssembly.dll not loaded\n";
		return false;
	}

	g_game_assembly_base = game_assembly.begin().address();
	uintptr_t base = g_game_assembly_base;
	std::cout << "[INFO] GameAssembly.dll base: 0x" << std::hex << base << std::dec << '\n';

	get_vp_fps_camera = resolve<GameManager_GetVpFPSCamera>(base, rva::get_vp_fps_camera);
	get_camera_component = resolve<vp_FPSCamera_GetCameraComponent>(base, rva::get_camera_component);
	get_transform = resolve<component_get_transform>(base, rva::component_get_transform);
	get_position = resolve<transform_get_position>(base, rva::transform_get_position);
	get_rotation = resolve<transform_get_rotation>(base, rva::transform_get_rotation);
	get_game_object = resolve<component_get_game_object>(base, rva::component_get_game_object);
	is_active = resolve<game_object_get_active_in_hierarchy>(base, rva::game_object_get_active_in_hierarchy);
	get_game_object_transform = resolve<game_object_get_transform>(base, rva::game_object_get_transform);
	get_main_camera = resolve<camera_get_main>(base, rva::camera_get_main);
	get_camera_field_of_view = resolve<camera_get_field_of_view_fn>(base, rva::camera_get_field_of_view);
	world_to_screen = resolve<camera_world_to_screen_point>(base, rva::camera_world_to_screen_point);
	GearItem_GetName = resolve<gear_item_get_display_name>(base, rva::gear_item_get_display_name);
	get_player_manager = resolve<GameManager_GetPlayerManager>(base, rva::get_player_manager_component);
	get_condition = resolve<GameManager_GetCondition>(base, rva::get_condition_component);
	get_fatigue = resolve<GameManager_GetFatigue>(base, rva::get_fatigue_component);
	get_freezing = resolve<GameManager_GetFreezing>(base, rva::get_freezing_component);
	get_hunger = resolve<GameManager_GetHunger>(base, rva::get_hunger_component);
	get_thirst = resolve<GameManager_GetThirst>(base, rva::get_thirst_component);
	set_camera_angle = resolve<vp_FPSCamera_SetAngle>(base, rva::set_angle);
	get_ai_eye_pos = resolve<base_ai_get_eye_pos>(base, rva::base_ai_get_eye_pos);
	instantiate_object = resolve<object_instantiate_fn>(base, rva::object_instantiate_game_object);
	initialize_metadata = resolve<metadata_initialize_fn>(base, rva::metadata_initialize);
	get_component_vp_bullet = resolve<game_object_get_component_fn>(base, rva::game_object_get_component_vp_bullet);
	set_transform_local_scale = resolve<transform_set_local_scale_fn>(base, rva::transform_set_local_scale);
	set_object_hide_flags = resolve<object_set_hide_flags_fn>(base, rva::object_set_hide_flags);
	rotate_transform = resolve<transform_rotate_fn>(base, rva::transform_rotate);
	get_rifle_effective_range = resolve<skill_rifle_get_effective_range_fn>(base, rva::skill_rifle_get_effective_range);
	gear_item_set_current_hp = resolve<gear_item_set_current_hp_fn>(base, rva::gear_item_set_current_hp);
	arrow_item_set_placement_helper = resolve<arrow_item_set_placement_helper_fn>(base, rva::arrow_item_set_placement_helper_enabled);
	arrow_item_fire = resolve<arrow_item_fire_fn>(base, rva::arrow_item_fire);
	change_layers_for_gear_item = resolve<change_layers_for_gear_item_fn>(base, rva::utils_change_layers_for_gear_item);
	flare_gun_round_spawn_and_fire = resolve<flare_gun_round_spawn_and_fire_fn>(base, rva::flare_gun_round_spawn_and_fire);
	gun_item_fired = resolve<gun_item_fired_fn>(base, rva::gun_item_fired);
	get_local_position = resolve<transform_get_local_position_fn>(base, rva::transform_get_local_position);
	get_local_rotation = resolve<transform_get_local_rotation_fn>(base, rva::transform_get_local_rotation);
	transform_point = resolve<transform_transform_point_fn>(base, rva::transform_transform_point);
	get_player_transform = resolve<gm_player_transform_getter>(base, rva::gm_get_player_transform);
	get_player_animation = resolve<gm_player_animation_getter>(base, rva::gm_get_player_animation);
	is_aiming = resolve<player_animation_is_aiming>(base, rva::player_animation_is_aiming);
	get_los_mask = resolve<base_ai_get_line_of_sight_mask>(base, rva::base_ai_get_line_of_sight_mask);
	linecast = resolve<physics_linecast>(base, rva::physics_linecast);

	// component getters
	gm_get_uni_storm = resolve<game_component_getter>(base, rva::gm_get_uni_storm);
	gm_get_burns = resolve<game_component_getter>(base, rva::gm_get_burns);
	gm_get_burns_electric = resolve<game_component_getter>(base, rva::gm_get_burns_electric);
	gm_get_blood_loss = resolve<game_component_getter>(base, rva::gm_get_blood_loss);
	gm_get_body_harvest_manager = resolve<game_component_getter>(base, rva::gm_get_body_harvest_manager);
	gm_get_breath = resolve<game_component_getter>(base, rva::gm_get_breath);
	gm_get_broken_rib = resolve<game_component_getter>(base, rva::gm_get_broken_rib);
	gm_get_cabin_fever = resolve<game_component_getter>(base, rva::gm_get_cabin_fever);
	gm_get_dysentery = resolve<game_component_getter>(base, rva::gm_get_dysentery);
	gm_get_emergency_stim = resolve<game_component_getter>(base, rva::gm_get_emergency_stim);
	gm_get_encumber = resolve<game_component_getter>(base, rva::gm_get_encumber);
	gm_get_energy_boost = resolve<game_component_getter>(base, rva::gm_get_energy_boost);
	gm_get_experience_mode_manager = resolve<game_component_getter>(base, rva::gm_get_experience_mode_manager);
	gm_get_fire_manager = resolve<game_component_getter>(base, rva::gm_get_fire_manager);
	gm_get_food_poisoning = resolve<game_component_getter>(base, rva::gm_get_food_poisoning);
	gm_get_frostbite = resolve<game_component_getter>(base, rva::gm_get_frostbite);
	gm_get_suffocating = resolve<game_component_getter>(base, rva::gm_get_suffocating);
	gm_get_heat_source_manager = resolve<game_component_getter>(base, rva::gm_get_heat_source_manager);
	gm_get_headache = resolve<game_component_getter>(base, rva::gm_get_headache);
	gm_get_hypothermia = resolve<game_component_getter>(base, rva::gm_get_hypothermia);
	gm_get_infection = resolve<game_component_getter>(base, rva::gm_get_infection);
	gm_get_infection_risk = resolve<game_component_getter>(base, rva::gm_get_infection_risk);
	gm_get_intestinal_parasites = resolve<game_component_getter>(base, rva::gm_get_intestinal_parasites);
	gm_get_fall_damage = resolve<game_component_getter>(base, rva::gm_get_fall_damage);
	gm_get_inventory = resolve<game_component_getter>(base, rva::gm_get_inventory);
	gm_get_log = resolve<game_component_getter>(base, rva::gm_get_log);
	gm_get_player_climb_rope = resolve<game_component_getter>(base, rva::gm_get_player_climb_rope);
	gm_get_player_game_stats = resolve<game_component_getter>(base, rva::gm_get_player_game_stats);
	gm_get_player_knowledge = resolve<game_component_getter>(base, rva::gm_get_player_knowledge);
	gm_get_player_movement = resolve<game_component_getter>(base, rva::gm_get_player_movement);
	gm_get_player_skills = resolve<game_component_getter>(base, rva::gm_get_player_skills);
	gm_get_player_struggle = resolve<game_component_getter>(base, rva::gm_get_player_struggle);
	gm_get_player_stunned = resolve<game_component_getter>(base, rva::gm_get_player_stunned);
	gm_get_player_swing = resolve<game_component_getter>(base, rva::gm_get_player_swing);
	gm_get_player_voice = resolve<game_component_getter>(base, rva::gm_get_player_voice);
	gm_get_rest = resolve<game_component_getter>(base, rva::gm_get_rest);
	gm_get_skill_archery = resolve<game_component_getter>(base, rva::gm_get_skill_archery);
	gm_get_skill_carcass_harvesting = resolve<game_component_getter>(base, rva::gm_get_skill_carcass_harvesting);
	gm_get_skill_clothing_repair = resolve<game_component_getter>(base, rva::gm_get_skill_clothing_repair);
	gm_get_skill_cooking = resolve<game_component_getter>(base, rva::gm_get_skill_cooking);
	gm_get_skill_fire_starting = resolve<game_component_getter>(base, rva::gm_get_skill_fire_starting);
	gm_get_skill_ice_fishing = resolve<game_component_getter>(base, rva::gm_get_skill_ice_fishing);
	gm_get_skill_rifle = resolve<game_component_getter>(base, rva::gm_get_skill_rifle);
	gm_get_skill_revolver = resolve<game_component_getter>(base, rva::gm_get_skill_revolver);
	gm_get_skill_gunsmithing = resolve<game_component_getter>(base, rva::gm_get_skill_gunsmithing);
	gm_get_skills_manager = resolve<game_component_getter>(base, rva::gm_get_skills_manager);
	gm_get_sprained_ankle = resolve<game_component_getter>(base, rva::gm_get_sprained_ankle);
	gm_get_sprained_wrist = resolve<game_component_getter>(base, rva::gm_get_sprained_wrist);
	gm_get_sprain_pain = resolve<game_component_getter>(base, rva::gm_get_sprain_pain);
	gm_get_sprains = resolve<game_component_getter>(base, rva::gm_get_sprains);
	gm_get_anxiety = resolve<game_component_getter>(base, rva::gm_get_anxiety);
	gm_get_fear = resolve<game_component_getter>(base, rva::gm_get_fear);
	gm_get_toxic_fog = resolve<game_component_getter>(base, rva::gm_get_toxic_fog);
	gm_get_stats_manager = resolve<game_component_getter>(base, rva::gm_get_stats_manager);
	gm_get_time_of_day = resolve<game_component_getter>(base, rva::gm_get_time_of_day);
	gm_get_weather = resolve<game_component_getter>(base, rva::gm_get_weather);
	gm_get_weather_transition = resolve<game_component_getter>(base, rva::gm_get_weather_transition);
	gm_get_well_fed = resolve<game_component_getter>(base, rva::gm_get_well_fed);
	gm_get_willpower = resolve<game_component_getter>(base, rva::gm_get_willpower);
	gm_get_wind = resolve<game_component_getter>(base, rva::gm_get_wind);
	gm_get_sprain_protection = resolve<game_component_getter>(base, rva::gm_get_sprain_protection);
	gm_get_insomnia = resolve<game_component_getter>(base, rva::gm_get_insomnia);
	gm_get_chemical_poisoning = resolve<game_component_getter>(base, rva::gm_get_chemical_poisoning);
	gm_get_scurvy = resolve<game_component_getter>(base, rva::gm_get_scurvy);

	// game methods
	player_manager_add_item_console = resolve<PlayerManager_AddItemCONSOLE_fn>(base, rva::player_manager_add_item_console);
	player_manager_teleport_player = resolve<PlayerManager_TeleportPlayer_fn>(base, rva::player_manager_teleport_player);
	gear_item_set_normalized_hp = resolve<GearItem_SetNormalizedHP_fn>(base, rva::gear_item_set_normalized_hp);
	gear_item_get_normalized_condition = resolve<GearItem_GetNormalizedCondition_fn>(base, rva::gear_item_get_normalized_condition);
	gear_item_set_halt_decay = resolve<GearItem_SetHaltDecay_fn>(base, rva::gear_item_set_halt_decay);
	gear_item_set_decay_scale = resolve<GearItem_SetDecayScale_fn>(base, rva::gear_item_set_decay_scale);
	Inventory_SetSuppressScent = resolve<Inventory_SetSuppressScentIndicator_fn>(base, rva::inventory_set_suppress_scent_indicator);
	skill_set_points = resolve<Skill_SetPoints_fn>(base, rva::skill_set_points);
	Console_AddAllGear = resolve<ConsoleCommand_fn>(base, rva::console_manager_add_all_gear);
	Console_BuffsAddAll = resolve<ConsoleCommand_fn>(base, rva::console_manager_buffs_add_all);
	Console_ForceGearWeight = resolve<ConsoleCommand_fn>(base, rva::console_manager_force_gear_weight);
	Console_ResetForcedGearWeight = resolve<ConsoleCommand_fn>(base, rva::console_manager_reset_forced_gear_weight);
	Console_SpawnBear = resolve<ConsoleCommand_fn>(base, rva::console_manager_spawn_bear);
	Console_SpawnDoe = resolve<ConsoleCommand_fn>(base, rva::console_manager_spawn_doe);
	Console_SpawnMoose = resolve<ConsoleCommand_fn>(base, rva::console_manager_spawn_moose);
	Console_SpawnRabbit = resolve<ConsoleCommand_fn>(base, rva::console_manager_spawn_rabbit);
	Console_SpawnStag = resolve<ConsoleCommand_fn>(base, rva::console_manager_spawn_stag);
	Console_SpawnPtarmigan = resolve<ConsoleCommand_fn>(base, rva::console_manager_spawn_ptarmigan);
	Console_SpawnWolf = resolve<ConsoleCommand_fn>(base, rva::console_manager_spawn_wolf);
	Console_SpawnWolfStarving = resolve<ConsoleCommand_fn>(base, rva::console_manager_spawn_wolf_starving);
	Console_SpawnGreyWolf = resolve<ConsoleCommand_fn>(base, rva::console_manager_spawn_grey_wolf);
	Console_SpawnCougar = resolve<ConsoleCommand_fn>(base, rva::console_manager_spawn_cougar);
	Console_SpawnAuroraWolf = resolve<ConsoleCommand_fn>(base, rva::console_manager_spawn_aurora_wolf);
	Console_SpawnAuroraBear = resolve<ConsoleCommand_fn>(base, rva::console_manager_spawn_aurora_bear);
	Console_UseBestGearItem = resolve<ConsoleCommand_fn>(base, rva::console_manager_use_best_gear_item);
	Console_DropLitItemInHands = resolve<ConsoleCommand_fn>(base, rva::console_manager_drop_lit_item_in_hands);
	game_manager_save_game = resolve<ConsoleCommand_fn>(base, rva::game_manager_save_game);
	game_manager_force_save_game = resolve<ConsoleCommand_fn>(base, rva::game_manager_force_save_game);
	gm_get_vp_fps_player = resolve<game_component_getter>(base, rva::gm_get_vp_fps_player);
	gm_get_aurora_manager = resolve<game_component_getter>(base, rva::gm_get_aurora_manager);
	WeatherTransition_SetStage = resolve<WeatherTransition_SetStage_fn>(base, rva::weather_transition_activate_stage);
	WeatherTransition_ForceStage = resolve<WeatherTransition_ForceStage_fn>(base, rva::weather_transition_force_unmanaged_stage);
	blueprint_manager_get_instance = resolve<ObjectGetter_fn>(base, rva::blueprint_manager_get_instance);
	blueprint_manager_unlock_silent = resolve<UnlockBlueprint_fn>(base, rva::blueprint_manager_unlock_silent);
	render_settings_set_fog = resolve<RenderBool_fn>(base, rva::render_settings_set_fog);
	render_settings_set_ambient_intensity = resolve<RenderFloat_fn>(base, rva::render_settings_set_ambient_intensity);
	render_settings_set_fog_density = resolve<RenderFloat_fn>(base, rva::render_settings_set_fog_density);
	render_settings_set_fog_start_distance = resolve<RenderFloat_fn>(base, rva::render_settings_set_fog_start_distance);
	render_settings_set_fog_end_distance = resolve<RenderFloat_fn>(base, rva::render_settings_set_fog_end_distance);
	render_settings_get_fog = resolve<RenderBoolGetter_fn>(base, rva::render_settings_get_fog);
	render_settings_get_ambient_intensity = resolve<RenderFloatGetter_fn>(base, rva::render_settings_get_ambient_intensity);
	render_settings_get_fog_density = resolve<RenderFloatGetter_fn>(base, rva::render_settings_get_fog_density);
	render_settings_get_fog_start_distance = resolve<RenderFloatGetter_fn>(base, rva::render_settings_get_fog_start_distance);
	render_settings_get_fog_end_distance = resolve<RenderFloatGetter_fn>(base, rva::render_settings_get_fog_end_distance);

	il2cpp_string_new = game_assembly.get_export("il2cpp_string_new").as<il2cpp_string_new_fn>();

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

void reset_game_functions()
{
	g_game_assembly_base = 0;
	g_game_ready = false;

	get_vp_fps_camera = nullptr;
	get_camera_component = nullptr;
	get_transform = nullptr;
	get_position = nullptr;
	get_rotation = nullptr;
	get_game_object = nullptr;
	is_active = nullptr;
	get_game_object_transform = nullptr;
	get_main_camera = nullptr;
	get_camera_field_of_view = nullptr;
	world_to_screen = nullptr;
	GearItem_GetName = nullptr;
	get_player_manager = nullptr;
	get_condition = nullptr;
	get_fatigue = nullptr;
	get_freezing = nullptr;
	get_hunger = nullptr;
	get_thirst = nullptr;
	set_camera_angle = nullptr;
	get_ai_eye_pos = nullptr;
	instantiate_object = nullptr;
	initialize_metadata = nullptr;
	get_component_vp_bullet = nullptr;
	set_transform_local_scale = nullptr;
	set_object_hide_flags = nullptr;
	rotate_transform = nullptr;
	get_rifle_effective_range = nullptr;
	gear_item_set_current_hp = nullptr;
	arrow_item_set_placement_helper = nullptr;
	arrow_item_fire = nullptr;
	change_layers_for_gear_item = nullptr;
	flare_gun_round_spawn_and_fire = nullptr;
	gun_item_fired = nullptr;
	get_local_position = nullptr;
	get_local_rotation = nullptr;
	transform_point = nullptr;
	get_player_transform = nullptr;
	get_player_animation = nullptr;
	is_aiming = nullptr;
	get_los_mask = nullptr;
	linecast = nullptr;

	gm_get_vp_fps_player = nullptr;
	gm_get_uni_storm = nullptr;
	gm_get_aurora_manager = nullptr;
	gm_get_burns = nullptr;
	gm_get_burns_electric = nullptr;
	gm_get_blood_loss = nullptr;
	gm_get_body_harvest_manager = nullptr;
	gm_get_breath = nullptr;
	gm_get_broken_rib = nullptr;
	gm_get_cabin_fever = nullptr;
	gm_get_dysentery = nullptr;
	gm_get_emergency_stim = nullptr;
	gm_get_encumber = nullptr;
	gm_get_energy_boost = nullptr;
	gm_get_experience_mode_manager = nullptr;
	gm_get_fire_manager = nullptr;
	gm_get_food_poisoning = nullptr;
	gm_get_frostbite = nullptr;
	gm_get_suffocating = nullptr;
	gm_get_heat_source_manager = nullptr;
	gm_get_headache = nullptr;
	gm_get_hypothermia = nullptr;
	gm_get_infection = nullptr;
	gm_get_infection_risk = nullptr;
	gm_get_intestinal_parasites = nullptr;
	gm_get_fall_damage = nullptr;
	gm_get_inventory = nullptr;
	gm_get_log = nullptr;
	gm_get_player_climb_rope = nullptr;
	gm_get_player_game_stats = nullptr;
	gm_get_player_knowledge = nullptr;
	gm_get_player_movement = nullptr;
	gm_get_player_skills = nullptr;
	gm_get_player_struggle = nullptr;
	gm_get_player_stunned = nullptr;
	gm_get_player_swing = nullptr;
	gm_get_player_voice = nullptr;
	gm_get_rest = nullptr;
	gm_get_skill_archery = nullptr;
	gm_get_skill_carcass_harvesting = nullptr;
	gm_get_skill_clothing_repair = nullptr;
	gm_get_skill_cooking = nullptr;
	gm_get_skill_fire_starting = nullptr;
	gm_get_skill_ice_fishing = nullptr;
	gm_get_skill_rifle = nullptr;
	gm_get_skill_revolver = nullptr;
	gm_get_skill_gunsmithing = nullptr;
	gm_get_skills_manager = nullptr;
	gm_get_sprained_ankle = nullptr;
	gm_get_sprained_wrist = nullptr;
	gm_get_sprain_pain = nullptr;
	gm_get_sprains = nullptr;
	gm_get_anxiety = nullptr;
	gm_get_fear = nullptr;
	gm_get_toxic_fog = nullptr;
	gm_get_stats_manager = nullptr;
	gm_get_time_of_day = nullptr;
	gm_get_weather = nullptr;
	gm_get_weather_transition = nullptr;
	gm_get_well_fed = nullptr;
	gm_get_willpower = nullptr;
	gm_get_wind = nullptr;
	gm_get_sprain_protection = nullptr;
	gm_get_insomnia = nullptr;
	gm_get_chemical_poisoning = nullptr;
	gm_get_scurvy = nullptr;

	player_manager_add_item_console = nullptr;
	player_manager_teleport_player = nullptr;
	gear_item_set_normalized_hp = nullptr;
	gear_item_get_normalized_condition = nullptr;
	gear_item_set_halt_decay = nullptr;
	gear_item_set_decay_scale = nullptr;
	Inventory_SetSuppressScent = nullptr;
	skill_set_points = nullptr;
	Console_AddAllGear = nullptr;
	Console_BuffsAddAll = nullptr;
	Console_ForceGearWeight = nullptr;
	Console_ResetForcedGearWeight = nullptr;
	Console_SpawnBear = nullptr;
	Console_SpawnDoe = nullptr;
	Console_SpawnMoose = nullptr;
	Console_SpawnRabbit = nullptr;
	Console_SpawnStag = nullptr;
	Console_SpawnPtarmigan = nullptr;
	Console_SpawnWolf = nullptr;
	Console_SpawnWolfStarving = nullptr;
	Console_SpawnGreyWolf = nullptr;
	Console_SpawnCougar = nullptr;
	Console_SpawnAuroraWolf = nullptr;
	Console_SpawnAuroraBear = nullptr;
	Console_UseBestGearItem = nullptr;
	Console_DropLitItemInHands = nullptr;
	game_manager_save_game = nullptr;
	game_manager_force_save_game = nullptr;

	WeatherTransition_SetStage = nullptr;
	WeatherTransition_ForceStage = nullptr;
	blueprint_manager_get_instance = nullptr;
	blueprint_manager_unlock_silent = nullptr;
	render_settings_set_fog = nullptr;
	render_settings_set_ambient_intensity = nullptr;
	render_settings_set_fog_density = nullptr;
	render_settings_set_fog_start_distance = nullptr;
	render_settings_set_fog_end_distance = nullptr;
	render_settings_get_fog = nullptr;
	render_settings_get_ambient_intensity = nullptr;
	render_settings_get_fog_density = nullptr;
	render_settings_get_fog_start_distance = nullptr;
	render_settings_get_fog_end_distance = nullptr;
	il2cpp_string_new = nullptr;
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
