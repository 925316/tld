#pragma once

struct Vector3 { float x, y, z; };
struct Quaternion { float x, y, z, w; };

struct System_String
{
	void* klass;
	void* monitor;
	int m_length;
	wchar_t m_chars[1024];

	std::string to_string() const
	{
		if (!this) return {};
		std::string result(static_cast<size_t>(m_length + 1) * 4, '\0');
		int len = WideCharToMultiByte(CP_UTF8, 0, m_chars, m_length,
			result.data(), static_cast<int>(result.size()),
			nullptr, nullptr);
		result.resize(len);
		return result;
	}
};

// ---- function pointer types ----

using GameManager_GetVpFPSCamera = void* (*)(void*);
using vp_FPSCamera_GetCameraComponent = void* (*)(void*);
using component_get_transform = void* (*)(void*);
using transform_get_position = Vector3(*)(void*);
using transform_get_rotation = Quaternion(*)(void*);
using component_get_game_object = void* (*)(void*);
using game_object_get_active_in_hierarchy = bool (*)(void*);
using game_object_get_transform = void* (*)(void*);
using camera_get_main = void* (*)();
using camera_get_field_of_view_fn = float (*)(void*, void*);
using camera_world_to_screen_point = Vector3(*)(void*, Vector3, int);
using gear_item_get_display_name = System_String * (*)(void*);
using GameManager_GetPlayerManager = void* (*)(void*);
using GameManager_GetCondition = void* (*)(void*);
using GameManager_GetFatigue = void* (*)(void*);
using GameManager_GetFreezing = void* (*)(void*);
using GameManager_GetHunger = void* (*)(void*);
using GameManager_GetThirst = void* (*)(void*);
using vp_FPSCamera_SetAngle = void (*)(void*, float, float, void*);
using base_ai_get_eye_pos = Vector3(*)(void*, void*);
using object_instantiate_fn = void* (*)(void*, const Vector3*, const Quaternion*, void*);
using metadata_initialize_fn = void* (*)(void*);
using game_object_get_component_fn = void* (*)(void*, void*);
using transform_set_local_scale_fn = void (*)(void*, const Vector3*, void*);
using object_set_hide_flags_fn = void (*)(void*, int, void*);
using transform_rotate_fn = void (*)(void*, float, float, float);
using skill_rifle_get_effective_range_fn = float (*)(void*, void*);
using gear_item_set_current_hp_fn = void (*)(void*, float, void*);
using arrow_item_set_placement_helper_fn = void (*)(void*, bool, void*);
using arrow_item_fire_fn = void (*)(void*, float, void*);
using change_layers_for_gear_item_fn = void (*)(void*, int, void*);
using flare_gun_round_spawn_and_fire_fn = void* (*)(void*, const Vector3*, const Quaternion*, void*);
using gun_item_fired_fn = void (*)(void*, void*, void*);
using transform_get_local_position_fn = Vector3(*)(void*);
using transform_get_local_rotation_fn = Quaternion(*)(void*);
using transform_transform_point_fn = Vector3(*)(void*, const Vector3*);
using gm_player_transform_getter = void* (*)();
using gm_player_animation_getter = void* (*)();
using player_animation_is_aiming = bool (*)(void*, void*);
using base_ai_get_line_of_sight_mask = int (*)(void*, void*);
using physics_linecast = bool (*)(Vector3, Vector3, int, int, void*);

using base_ai_manager_add = void (*)(void*, void*);
using base_ai_manager_remove = void (*)(void*, void*);
using gear_manager_add = void (*)(void*, void*);
using gear_manager_remove = void (*)(void*, void*);

using fire_manager_calculate_fire_start_success = float (*)(void*, void*, void*, void*, void*);
using panel_repair_get_chance_success = float (*)(void*, void*);
using examine_roll_for_action_success = bool (*)(void*, float, void*);
using ice_fishing_hole_on_active_fishing_complete = void (*)(void*, bool, bool, float, void*);

// ---- field offsets (sdk/dump.cs, The Long Dark 2.61, Metadata v31) ----

namespace offsets
{
	// UnityEngine.Object
	constexpr uintptr_t unity_object_cached_ptr = 0x10;
	// BaseAi
	constexpr uintptr_t ai_current_hp = 0x328;
	constexpr uintptr_t ai_max_hp = 0x32C;
	constexpr uintptr_t ai_display_name = 0x2F8;
	constexpr uintptr_t ai_mode = 0x478;
	constexpr uintptr_t ai_sub_type = 0x31C;
	constexpr uintptr_t ai_invulnerable = 0x330;
	constexpr uintptr_t ai_override_speed = 0xA4;
	// vp_FPSCamera
	constexpr uintptr_t camera_in_fps = 0x1F0;
	// PlayerManager
	constexpr uintptr_t player_invincible = 0x1C3;
	constexpr uintptr_t suspend_condition = 0x1F2;
	constexpr uintptr_t ghost_mode = 0x1C2;
	constexpr uintptr_t force_ai_flee = 0x1F1;
	constexpr uintptr_t player_freeze_movement = 0x210;
	constexpr uintptr_t player_disable_all_speech = 0x1F4;
	constexpr uintptr_t player_allow_panel_interaction = 0x1F0;
	constexpr uintptr_t player_fatigue_rate_scale = 0x28;
	constexpr uintptr_t player_freezing_rate_scale = 0x20;
	constexpr uintptr_t player_condition_percent_bonus = 0x2C;
	constexpr uintptr_t player_condition_per_hour_bonus = 0x38;
	constexpr uintptr_t player_warmth_bonus_from_clothing = 0xC0;
	constexpr uintptr_t player_windproof_bonus_from_clothing = 0xC4;
	// Condition
	constexpr uintptr_t condition_hp = 0x20;
	constexpr uintptr_t condition_max_hp = 0x24;
	constexpr uintptr_t never_die = 0xD8;
	constexpr uintptr_t invulnerable = 0xD9;
	constexpr uintptr_t hide_damage_events = 0xDA;
	constexpr uintptr_t condition_force_uncrouched = 0xDB;
	// Fatigue
	constexpr uintptr_t current_fatigue = 0x24;
	constexpr uintptr_t max_fatigue = 0x28;
	// Freezing
	constexpr uintptr_t current_freezing = 0x28;
	constexpr uintptr_t max_freezing = 0x2C;
	// Hunger
	constexpr uintptr_t current_calories = 0x20;
	constexpr uintptr_t max_calories = 0x78;
	// Thirst
	constexpr uintptr_t current_thirst = 0x24;
	constexpr uintptr_t max_thirst = 0x28;
	// Frostbite
	constexpr uintptr_t frostbite_suppress = 0x91;
	// Hypothermia
	constexpr uintptr_t hypothermia_active = 0x60;
	constexpr uintptr_t hypothermia_suppress = 0x79;
	// Infection
	constexpr uintptr_t infection_locations = 0x70;
	constexpr uintptr_t infection_elapsed_hours = 0x78;
	// InfectionRisk
	constexpr uintptr_t infection_risk_locations = 0x88;
	constexpr uintptr_t infection_risk_elapsed_hours = 0x98;
	// SprainedAnkle
	constexpr uintptr_t sprained_ankle_locations = 0xB0;
	constexpr uintptr_t sprained_ankle_elapsed_hours = 0xB8;
	// SprainedWrist
	constexpr uintptr_t sprained_wrist_locations = 0x78;
	constexpr uintptr_t sprained_wrist_no_sprain_forced = 0x98;
	// BloodLoss
	constexpr uintptr_t blood_loss_locations = 0x98;
	constexpr uintptr_t blood_loss_force_no_damage = 0xB1;
	// Burns
	constexpr uintptr_t burns_active = 0x90;
	constexpr uintptr_t burns_electric_active = 0x98;
	// FoodPoisoning
	constexpr uintptr_t food_poisoning_active = 0x60;
	// Dysentery
	constexpr uintptr_t dysentery_active = 0x78;
	// IntestinalParasites
	constexpr uintptr_t parasites_has = 0x50;
	constexpr uintptr_t parasites_risk = 0x51;
	// CabinFever
	constexpr uintptr_t cabin_fever_active = 0x58;
	constexpr uintptr_t cabin_fever_risk_active = 0x59;
	// BrokenRib
	constexpr uintptr_t broken_rib_locations = 0x70;
	// ChemicalPoisoning
	constexpr uintptr_t chem_poison_toxicity = 0xB4;
	// Suffocating
	constexpr uintptr_t suffocating_block = 0x9D;
	// PlayerMovement
	constexpr uintptr_t max_sprint_stamina = 0x7C;
	constexpr uintptr_t sprint_stamina = 0x80;
	constexpr uintptr_t sprint_stamina_usage_per_second = 0x60;
	constexpr uintptr_t sprint_stamina_recover_per_hour = 0x5C;
	// vp_FPSController
	constexpr uintptr_t fps_controller = 0x48;
	constexpr uintptr_t motor_velocity_min = 0x50;
	constexpr uintptr_t motor_velocity_max = 0x54;
	constexpr uintptr_t motor_acceleration = 0x58;
	constexpr uintptr_t motor_jump_force = 0x60;
	constexpr uintptr_t motor_air_speed = 0x64;
	constexpr uintptr_t physics_gravity_modifier = 0x98;
	// FallDamage
	constexpr uintptr_t fall_height_start_damage = 0x20;
	constexpr uintptr_t fall_damage_per_meter = 0x24;
	// PlayerClimbRope
	constexpr uintptr_t climb_speed_up_fully_rested = 0x20;
	constexpr uintptr_t climb_stamina_drain_up = 0x38;
	constexpr uintptr_t climb_slip_chance_initial = 0x68;
	constexpr uintptr_t climb_fall_chance_initial = 0x78;
	// Encumber
	constexpr uintptr_t max_carry_capacity = 0x20;
	constexpr uintptr_t hourly_calorie_burn_per_kg = 0x48;
	// WellFed
	constexpr uintptr_t well_fed_active = 0x50;
	// SprainProtection
	constexpr uintptr_t sprain_protection_has = 0x20;
	// Weather
	constexpr uintptr_t weather_current_temperature = 0x1F0;
	constexpr uintptr_t weather_base_temperature = 0x1EC;
	constexpr uintptr_t weather_indoor_temperature = 0x20;
	constexpr uintptr_t weather_wind_chill = 0x1F8;
	constexpr uintptr_t weather_artificial_temp_increase = 0x208;
	constexpr uintptr_t weather_locked_air_temperature = 0x230;
	// WeatherTransition
	constexpr uintptr_t weather_unmanaged_stage = 0x34;
	// Wind
	constexpr uintptr_t wind_current_mph = 0xF8;
	constexpr uintptr_t wind_chill = 0x130;
	constexpr uintptr_t wind_locked_speed = 0x170;
	constexpr uintptr_t wind_never_calm = 0x174;
	constexpr uintptr_t wind_artificial_speed_increase = 0x180;
	// TimeOfDay
	constexpr uintptr_t tod_day_length_scale = 0x98;
	constexpr uintptr_t tod_locked_tod = 0xE4;
	constexpr uintptr_t tod_speedup_counter = 0x30;
	// FireManager
	constexpr uintptr_t fire_force_start_success = 0x90;
	constexpr uintptr_t fire_start_time_seconds = 0x30;
	constexpr uintptr_t fire_start_time_seconds_wet = 0x34;
	constexpr uintptr_t fire_max_duration_hours = 0x48;
	constexpr uintptr_t fire_wind_blows_out = 0x24;
	constexpr uintptr_t fire_wind_starting_impossible = 0x20;
	constexpr uintptr_t fire_max_heat_increase = 0x44;
	// Fire
	constexpr uintptr_t fire_is_perpetual = 0x2A;
	constexpr uintptr_t fire_start_lit = 0x29;
	constexpr uintptr_t fire_elapsed_on_tod = 0xCC;
	constexpr uintptr_t fire_max_on_tod = 0xD4;
	// Inventory
	constexpr uintptr_t inv_force_override_weight = 0xD1;
	constexpr uintptr_t inv_overrided_weight = 0xD8;
	constexpr uintptr_t inv_suppress_scent = 0xE8;
	constexpr uintptr_t inv_items = 0x30;
	constexpr uintptr_t inv_total_weight = 0xA8;
	// GearItem
	constexpr uintptr_t gear_current_hp = 0x348;
	constexpr uintptr_t gear_halt_decay = 0x382;
	constexpr uintptr_t gear_decay_scalar = 0x394;
	constexpr uintptr_t gear_in_player_inventory = 0x28;
	// GearItem subcomponents
	constexpr uintptr_t gear_body_harvest = 0x78;
	constexpr uintptr_t gear_clothing_item = 0xB0;
	constexpr uintptr_t gear_cookable = 0xC8;
	constexpr uintptr_t gear_degrade_on_use = 0xD8;
	constexpr uintptr_t gear_fire_starter_item = 0x100;
	constexpr uintptr_t gear_flare_item = 0x120;
	constexpr uintptr_t gear_flashlight_item = 0x128;
	constexpr uintptr_t gear_food_item = 0x130;
	constexpr uintptr_t gear_gun_item = 0x168;
	constexpr uintptr_t gear_kerosene_lamp_item = 0x190;
	constexpr uintptr_t gear_repairable = 0x1E0;
	constexpr uintptr_t gear_sharpenable = 0x210;
	constexpr uintptr_t gear_torch_item = 0x250;
	constexpr uintptr_t gear_water_supply = 0x260;
	constexpr uintptr_t gear_bow_item = 0x80;
	constexpr uintptr_t gear_arrow_item = 0x50;
	constexpr uintptr_t gear_snare_item = 0x220;
	constexpr uintptr_t gear_forage_item = 0x140;
	constexpr uintptr_t gear_break_down_item = 0x88;
	constexpr uintptr_t gear_millable = 0x1B0;
	constexpr uintptr_t gear_smashable_item = 0x218;
	constexpr uintptr_t gear_first_aid_item = 0x108;
	constexpr uintptr_t gear_purify_water = 0x1D8;
	constexpr uintptr_t gear_heat_pad_item = 0x2B0;
	constexpr uintptr_t gear_insulated_flask = 0x2A8;
	constexpr uintptr_t gear_spray_paint_can = 0x228;
	constexpr uintptr_t gear_handheld_shortwave = 0x160;
	constexpr uintptr_t gear_lure_item = 0x290;
	constexpr uintptr_t gear_bait_item = 0x298;
	constexpr uintptr_t gear_travois = 0x258;
	constexpr uintptr_t gear_charcoal_item = 0xA0;
	constexpr uintptr_t gear_can_opening_item = 0x90;
	constexpr uintptr_t gear_emergency_stim = 0xE0;
	constexpr uintptr_t gear_energy_boost = 0xE8;
	constexpr uintptr_t gear_fuel_source_item = 0x158;
	constexpr uintptr_t gear_first_person_item = 0x110;
	constexpr uintptr_t gear_inspect = 0x188;
	constexpr uintptr_t gear_matches_item = 0x1A8;
	constexpr uintptr_t gear_research_item = 0x1E8;
	constexpr uintptr_t gear_stackable_item = 0x230;
	constexpr uintptr_t gear_struggle_bonus = 0x240;
	constexpr uintptr_t gear_tools_item = 0x248;
	constexpr uintptr_t gear_cooking_pot_item = 0xD0;
	// StackableItem
	constexpr uintptr_t stackable_count = 0x20;
	// BowItem
	constexpr uintptr_t bow_arrow_references = 0x40;
	constexpr uintptr_t bow_damage_multiplier = 0x64;
	constexpr uintptr_t bow_gear_arrow = 0x68;
	constexpr uintptr_t bow_gear_bow = 0x70;
	constexpr uintptr_t bow_state = 0x78;
	constexpr uintptr_t bow_selected_arrow_index = 0xA0;
	// FireStarterItem
	constexpr uintptr_t fire_starter_ignite_tinder = 0x20;
	constexpr uintptr_t fire_starter_ignite_torch = 0x24;
	// PlayerMovement stealth
	constexpr uintptr_t detection_range_scale_crouched = 0x4C;
	constexpr uintptr_t foot_step_range_scale_crouched = 0x50;
	constexpr uintptr_t foot_step_range_scale_walking = 0x54;
	// Sprains
	constexpr uintptr_t sprain_chance_moving_wrist = 0x2C;
	constexpr uintptr_t sprain_base_chance_slope = 0x34;
	constexpr uintptr_t sprain_chance_encumbered = 0x40;
	constexpr uintptr_t sprain_chance_exhausted = 0x44;
	constexpr uintptr_t sprain_chance_sprinting = 0x48;
	// PlayerStruggle
	constexpr uintptr_t struggle_bear_condition_loss = 0x38;
	constexpr uintptr_t struggle_moose_condition_loss = 0x3C;
	constexpr uintptr_t struggle_wolf_damage_per_second = 0x90;
	constexpr uintptr_t struggle_wolf_clothing_damage_min = 0x94;
	constexpr uintptr_t struggle_wolf_clothing_damage_max = 0x98;
	constexpr uintptr_t struggle_bear_clothing_damage_min = 0x9C;
	constexpr uintptr_t struggle_bear_clothing_damage_max = 0xA0;
	constexpr uintptr_t struggle_cougar_damage_per_second = 0xA4;
	constexpr uintptr_t struggle_cougar_clothing_damage_min = 0xA8;
	constexpr uintptr_t struggle_cougar_clothing_damage_max = 0xAC;
	constexpr uintptr_t struggle_flee_chance_on_hit = 0xB0;
	constexpr uintptr_t struggle_flee_chance_on_shot = 0xB4;
	constexpr uintptr_t struggle_stunned_after_bear = 0x50;
	constexpr uintptr_t struggle_stunned_after_wolf = 0x54;
	constexpr uintptr_t struggle_system_enabled = 0x132;
	constexpr uintptr_t struggle_stunned_after_cougar = 0x48;
	// ClothingItem damage
	constexpr uintptr_t clothing_decay_worn_outside = 0x30;
	constexpr uintptr_t clothing_decay_worn_inside = 0x34;
	// Headache
	constexpr uintptr_t headache_instances = 0x30;
	// SprainPain
	constexpr uintptr_t sprain_pain_instances = 0x50;
	// TimeOfDay durations
	constexpr uintptr_t tod_day_duration_minutes = 0x3C;
	constexpr uintptr_t tod_night_duration_minutes = 0x40;
	// PlayerManager wetness rates
	constexpr uintptr_t player_wetness_light_snow = 0xA8;
	constexpr uintptr_t player_wetness_heavy_snow = 0xAC;
	constexpr uintptr_t player_wetness_blizzard = 0xB0;
	// IceFishingHole
	constexpr uintptr_t ice_freeze_percent_per_hour = 0x28;
	constexpr uintptr_t ice_min_minutes_catch = 0x2C;
	constexpr uintptr_t ice_max_minutes_catch = 0x30;
	constexpr uintptr_t ice_line_snap_decay = 0x44;
	constexpr uintptr_t ice_overfishing_limit = 0x4C;
	constexpr uintptr_t ice_pause_freezing = 0x128;
	// Repairable / Sharpenable
	constexpr uintptr_t repairable_duration_minutes = 0x40;
	constexpr uintptr_t sharpen_duration_minutes_min = 0x38;
	constexpr uintptr_t sharpen_duration_minutes_max = 0x3C;
	// Rest
	constexpr uintptr_t rest_reduce_fatigue_per_hour = 0x20;
	constexpr uintptr_t rest_max_hours_sleep_per_day = 0x24;
	constexpr uintptr_t rest_predator_interruption_chance = 0x40;
	constexpr uintptr_t rest_predator_interruption_chance_shelter = 0x44;
	constexpr uintptr_t rest_wake_up_at_full_rest = 0x60;
	// Anxiety / Fear
	constexpr uintptr_t mental_has_affliction = 0x78;
	constexpr uintptr_t mental_health_loss_per_minute = 0x64;
	// ToxicFog
	constexpr uintptr_t toxic_fog_has_affliction = 0x6C;
	constexpr uintptr_t toxic_fog_health_loss_per_minute = 0x48;
	constexpr uintptr_t toxic_fog_allow_headache = 0x6D;
	// Willpower
	constexpr uintptr_t willpower_time_remaining_seconds = 0x20;
	constexpr uintptr_t willpower_condition_bonus_per_second = 0x24;
	constexpr uintptr_t willpower_condition_bonus_cap = 0x28;
	constexpr uintptr_t willpower_condition_damage_scale = 0x2C;
	// Condition extras
	constexpr uintptr_t condition_critical_hp = 0x28;
	constexpr uintptr_t condition_override_blur_level = 0xDC;
	// Weather extras
	constexpr uintptr_t weather_blizzard_degrees_drop = 0x34;
	constexpr uintptr_t weather_blizzard_change_per_second = 0x38;
	constexpr uintptr_t weather_degrees_per_second_low = 0x58;
	constexpr uintptr_t weather_degrees_per_second_medium = 0x5C;
	constexpr uintptr_t weather_degrees_per_second_high = 0x60;
	constexpr uintptr_t weather_min_wind_for_blowing_snow = 0x68;
	constexpr uintptr_t weather_clothing_damage_in_blizzard = 0x138;
	// Wind extras
	constexpr uintptr_t wind_max_mph = 0x28;
	// Campfire / FireplaceInteraction
	constexpr uintptr_t campfire_burned_out = 0xB8;
	constexpr uintptr_t fireplace_fire = 0x60;
	// MapDetail
	constexpr uintptr_t map_detail_unlocked = 0x88;
	constexpr uintptr_t map_detail_discovered = 0x98;
	constexpr uintptr_t map_detail_surveyed = 0x99;
	// Harvestable
	constexpr uintptr_t harvestable_harvested = 0x90;
	constexpr uintptr_t harvestable_num_primary = 0x88;
	constexpr uintptr_t harvestable_num_secondary = 0x8C;
	constexpr uintptr_t harvestable_refresh_min = 0x74;
	constexpr uintptr_t harvestable_refresh_max = 0x78;
	// InsomniaManager
	constexpr uintptr_t insomnia_resist_hours = 0x40;
	constexpr uintptr_t insomnia_resist_multiplier = 0x44;
	// ScurvyManager
	constexpr uintptr_t scurvy_risk_threshold = 0x30;
	constexpr uintptr_t scurvy_cure_threshold = 0x34;
	constexpr uintptr_t scurvy_stamina_drain_multiplier = 0x48;
	constexpr uintptr_t scurvy_fatigue_multiplier = 0x4C;
	// Aurora wildlife scales
	constexpr uintptr_t aurora_wildlife_detection_scale = 0x34;
	constexpr uintptr_t aurora_wildlife_flee_scale = 0x38;
	constexpr uintptr_t aurora_damage_to_predators_scale = 0x3C;
	constexpr uintptr_t aurora_predator_inflict_damage_scale = 0x40;
	constexpr uintptr_t aurora_predator_flee_chance_scale = 0x44;
	constexpr uintptr_t aurora_predator_attack_distance_scale = 0x48;
	// CharcoalItem
	constexpr uintptr_t charcoal_survey_game_minutes = 0x20;
	constexpr uintptr_t charcoal_survey_real_seconds = 0x24;
	// HandheldShortwaveItem
	constexpr uintptr_t shortwave_intensity = 0x38;
	constexpr uintptr_t shortwave_full_signal_range = 0x40;
	constexpr uintptr_t shortwave_max_range = 0x44;
	// Repairable
	constexpr uintptr_t repair_never_fail = 0x59;
	constexpr uintptr_t repair_condition_increase = 0x38;
	// Sharpenable
	constexpr uintptr_t sharpen_condition_increase_min = 0x30;
	// ClothingItem
	constexpr uintptr_t clothing_percent_wet = 0xA0;
	constexpr uintptr_t clothing_percent_frozen = 0xA4;
	constexpr uintptr_t clothing_warmth = 0x38;
	constexpr uintptr_t clothing_windproof = 0x40;
	constexpr uintptr_t clothing_waterproofness = 0x4C;
	// TorchItem
	constexpr uintptr_t torch_elapsed_burn = 0xC4;
	constexpr uintptr_t torch_burn_lifetime = 0x20;
	constexpr uintptr_t torch_wind_extinguish = 0x8C;
	// KeroseneLampItem
	constexpr uintptr_t lamp_current_fuel = 0x70;
	constexpr uintptr_t lamp_max_fuel = 0x20;
	// FlashlightItem
	constexpr uintptr_t flashlight_battery = 0xB4;
	// FlareItem
	constexpr uintptr_t flare_elapsed_burn = 0xAC;
	constexpr uintptr_t flare_burn_lifetime = 0x24;
	// FoodItem
	constexpr uintptr_t food_calories_remaining = 0x28;
	constexpr uintptr_t food_calories_total = 0x2C;
	constexpr uintptr_t food_chance_poisoning = 0x3C;
	constexpr uintptr_t food_heat_percent = 0x98;
	// WaterSupply
	constexpr uintptr_t water_volume = 0x28;
	// Cookable
	constexpr uintptr_t cook_time_minutes = 0x30;
	// CookingPotItem
	constexpr uintptr_t pot_cooking_time_multiplier = 0x40;
	// DegradeOnUse
	constexpr uintptr_t degrade_hp = 0x20;
	// GunItem
	constexpr uintptr_t gun_rounds_in_clip = 0x3C;
	constexpr uintptr_t gun_clip_size = 0x40;
	constexpr uintptr_t gun_damage_hp = 0x48;
	constexpr uintptr_t gun_accuracy_range = 0x5C;
	constexpr uintptr_t gun_pitch_recoil_min = 0x120;
	constexpr uintptr_t gun_yaw_recoil_min = 0x128;
	constexpr uintptr_t gun_sway_zero_fatigue = 0x100;
	constexpr uintptr_t gun_sway_max_fatigue = 0x104;
	constexpr uintptr_t gun_firing_rate = 0x4C;
	constexpr uintptr_t gun_reload_cooldown = 0x50;
	constexpr uintptr_t gun_pitch_recoil_max = 0x124;
	constexpr uintptr_t gun_yaw_recoil_max = 0x12C;
	constexpr uintptr_t gun_force_no_jam_static = 0x8;
	constexpr uintptr_t gun_clip_list = 0xD0;
	constexpr uintptr_t gun_type = 0x20;
	constexpr uintptr_t gun_min_distance_for_aim_assist = 0x60;
	constexpr uintptr_t gun_impact_audio = 0x88;
	// vp_Bullet
	constexpr uintptr_t bullet_damage = 0x28;
	constexpr uintptr_t bullet_accuracy = 0x2C;
	constexpr uintptr_t bullet_min_distance_for_aim_assist = 0x30;
	constexpr uintptr_t bullet_impact_audio = 0x48;
	constexpr uintptr_t bullet_gun_type = 0x50;
	// BodyHarvest (carcass)
	constexpr uintptr_t corpse_frozen = 0x120;
	constexpr uintptr_t corpse_allow_freezing = 0x14E;
	constexpr uintptr_t corpse_percent_frozen = 0x150;
	constexpr uintptr_t corpse_allow_decay = 0x14D;
	constexpr uintptr_t corpse_decay_per_hour = 0xA8;
	constexpr uintptr_t corpse_condition = 0x148;
	// Skill
	constexpr uintptr_t skill_current_points = 0x60;
	// SkillsManager skill instance fields
	constexpr uintptr_t skills_mgr_firestarting = 0x78;
	constexpr uintptr_t skills_mgr_carcass_harvesting = 0x80;
	constexpr uintptr_t skills_mgr_cooking = 0x88;
	constexpr uintptr_t skills_mgr_ice_fishing = 0x90;
	constexpr uintptr_t skills_mgr_rifle = 0x98;
	constexpr uintptr_t skills_mgr_archery = 0xA0;
	constexpr uintptr_t skills_mgr_clothing_repair = 0xA8;
	constexpr uintptr_t skills_mgr_revolver = 0xB0;
	constexpr uintptr_t skills_mgr_gunsmithing = 0xB8;
	// vp_FPSPlayer
	constexpr uintptr_t fps_player_camera = 0x28;
	constexpr uintptr_t fps_player_controller = 0x30;
	constexpr uintptr_t fps_player_crouch_toggle = 0x50;
	constexpr uintptr_t fps_player_in_zoom = 0x55;
	constexpr uintptr_t fps_player_auto_walking = 0x75;
	// vp_FPSCamera
	constexpr uintptr_t camera_mouse_sensitivity = 0xB8;
	constexpr uintptr_t camera_zoomed_sensitivity = 0xC0;
	constexpr uintptr_t camera_rendering_fov = 0xE8;
	constexpr uintptr_t camera_unzoomed_fov = 0xEC;
	constexpr uintptr_t camera_near_clip = 0x290;
	constexpr uintptr_t camera_ambient_sway_angle = 0x98;
	constexpr uintptr_t camera_ambient_sway_speed = 0x9C;
	constexpr uintptr_t camera_disable_ambient_sway_static = 0x2;
	constexpr uintptr_t camera_current_weapon = 0x248;
	constexpr uintptr_t camera_current_shooter = 0x250;
	// vp_FPSWeapon / vp_FPSShooter
	constexpr uintptr_t weapon_gun_item = 0x210;
	constexpr uintptr_t weapon_bow_item = 0x218;
	constexpr uintptr_t shooter_bullet_emission_locator = 0x58;
	constexpr uintptr_t shooter_projectile_prefab = 0x60;
	constexpr uintptr_t shooter_projectile_custom_prefab = 0x68;
	constexpr uintptr_t shooter_projectile_scale = 0x6C;
	constexpr uintptr_t shooter_projectile_count = 0x70;
	constexpr uintptr_t shooter_projectile_spread = 0x74;
	// extra FallDamage
	constexpr uintptr_t fall_rope_damage_per_meter = 0x28;
	constexpr uintptr_t fall_clothing_damage_per_meter = 0x34;
	// extra PlayerMovement
	constexpr uintptr_t player_forced_movement = 0xA4;
	constexpr uintptr_t player_force_no_random_sprain = 0xA8;
	constexpr uintptr_t player_movement_unlimited_sprint = 0x0;
	constexpr uintptr_t player_movement_forced_mobility_reduction = 0x4;
	// extra PlayerClimbRope
	constexpr uintptr_t climb_speed_down_fully_rested = 0x28;
	constexpr uintptr_t climb_stamina_drain_down = 0x3C;
	constexpr uintptr_t climb_slip_increase_per_roll = 0x6C;
	constexpr uintptr_t climb_fall_increase_per_roll = 0x7C;
	// static fields (written through klass->static_fields)
	constexpr uintptr_t aurora_force_disable = 0x0;
	constexpr uintptr_t weather_suppress_blizzards = 0x4;
	constexpr uintptr_t weather_transition_time_scalar = 0x0;
}

// ---- resolved pointers ----

extern uintptr_t g_game_assembly_base;
extern bool g_game_ready;

// RVAs relative to GameAssembly.dll base (sdk/dump.cs, The Long Dark 2.61, Metadata v31).
namespace rva
{
	// GameManager
	constexpr uintptr_t get_vp_fps_camera = 0xC6FAC0;
	constexpr uintptr_t get_main_camera = 0xC6F8E0;
	constexpr uintptr_t get_player_manager_component = 0xC71EE0;
	constexpr uintptr_t get_condition_component = 0xC705F0;
	constexpr uintptr_t get_fatigue_component = 0xC70B40;
	constexpr uintptr_t get_freezing_component = 0xC70CC0;
	constexpr uintptr_t get_hunger_component = 0xC70EA0;
	constexpr uintptr_t get_thirst_component = 0xC72FA0;
	// vp_FPSCamera
	constexpr uintptr_t get_camera_component = 0x5644B0;
	constexpr uintptr_t set_angle = 0x56BE80;
	constexpr uintptr_t vp_fps_camera_late_update = 0x565A30;
	// UnityEngine
	constexpr uintptr_t component_get_transform = 0x3D25AF0;
	constexpr uintptr_t transform_get_position = 0x3D46A00;
	constexpr uintptr_t transform_get_rotation = 0x3D47B80;
	constexpr uintptr_t transform_get_local_position = 0x3D46B70;
	constexpr uintptr_t transform_get_local_rotation = 0x3D47CF0;
	constexpr uintptr_t transform_transform_point = 0x3D4BB30;
	constexpr uintptr_t component_get_game_object = 0x3D25BB0;
	constexpr uintptr_t game_object_get_active_in_hierarchy = 0x3D2BB80;
	constexpr uintptr_t game_object_get_transform = 0x3D2B6D0;
	constexpr uintptr_t object_instantiate_game_object = 0x7930;
	constexpr uintptr_t game_object_get_component_vp_bullet = 0x19623E0;
	constexpr uintptr_t metadata_initialize = 0x36E3E0;
	constexpr uintptr_t metadata_slot_vp_bullet = 0x522C7D0;
	constexpr uintptr_t metadata_slot_flare_gun_round = 0x522C7D8;
	constexpr uintptr_t metadata_slot_gear_item = 0x52335F8;
	constexpr uintptr_t transform_set_local_scale = 0x3D48070;
	constexpr uintptr_t object_set_hide_flags = 0x3D35EF0;
	constexpr uintptr_t transform_rotate = 0x3D49670;
	constexpr uintptr_t camera_get_main = 0x3C8CC80;
	constexpr uintptr_t camera_get_field_of_view = 0x3C85DD0;
	constexpr uintptr_t camera_world_to_screen_point = 0x3C8B720;
	constexpr uintptr_t render_settings_set_fog = 0x3CB9890;
	constexpr uintptr_t render_settings_set_ambient_intensity = 0x3CB9790;
	constexpr uintptr_t render_settings_set_fog_density = 0x3CB9BE0;
	constexpr uintptr_t render_settings_set_fog_start_distance = 0x3CB9930;
	constexpr uintptr_t render_settings_set_fog_end_distance = 0x3CB99E0;
	constexpr uintptr_t render_settings_get_fog = 0x3CB9840;
	constexpr uintptr_t render_settings_get_ambient_intensity = 0x3CB9740;
	constexpr uintptr_t render_settings_get_fog_density = 0x3CB9B90;
	constexpr uintptr_t render_settings_get_fog_start_distance = 0x3CB98E0;
	constexpr uintptr_t render_settings_get_fog_end_distance = 0x3CB9990;
	// game
	constexpr uintptr_t gear_item_get_display_name = 0x858660;
	constexpr uintptr_t gear_item_set_current_hp = 0x858B40;
	constexpr uintptr_t base_ai_get_eye_pos = 0x5B6B90;
	constexpr uintptr_t player_animation_is_aiming = 0xE01840;
	constexpr uintptr_t base_ai_get_line_of_sight_mask = 0x5A31D0;
	constexpr uintptr_t physics_linecast = 0x3E434B0;
	constexpr uintptr_t vp_fps_player_pull_trigger = 0x5786F0;
	constexpr uintptr_t skill_rifle_get_effective_range = 0xEB0DD0;
	constexpr uintptr_t arrow_item_set_placement_helper_enabled = 0x81F170;
	constexpr uintptr_t arrow_item_fire = 0x81DA10;
	constexpr uintptr_t utils_change_layers_for_gear_item = 0xF2EF50;
	constexpr uintptr_t flare_gun_round_spawn_and_fire = 0x8502C0;
	constexpr uintptr_t gun_item_fired = 0x87BDF0;
	constexpr uintptr_t bow_item_update = 0x829730;
	constexpr uintptr_t bow_item_shoot_arrow = 0x82BB70;
	// manager hooks (tracking.cpp)
	constexpr uintptr_t base_ai_manager_add = 0xC330F0;
	constexpr uintptr_t base_ai_manager_remove = 0xC33510;
	constexpr uintptr_t gear_manager_add = 0xC83FE0;
	constexpr uintptr_t gear_manager_remove = 0xC851A0;
	// roll hooks (features/always_succeed.cpp)
	constexpr uintptr_t fire_manager_calculate_fire_start_success = 0xC53D50;
	constexpr uintptr_t panel_repair_get_chance_success = 0xB752A0;
	constexpr uintptr_t examine_roll_for_action_success = 0xABF2F0;
	constexpr uintptr_t ice_fishing_hole_on_active_fishing_complete = 0x92DD80;

	// ---- GameManager component getters ----
	constexpr uintptr_t gm_get_vp_fps_player = 0xC6FB20;
	constexpr uintptr_t gm_get_player_transform = 0xC6FF60;
	constexpr uintptr_t gm_get_uni_storm = 0xC70160;
	constexpr uintptr_t gm_get_aurora_manager = 0xC701D0;
	constexpr uintptr_t gm_get_achievement_manager = 0xC70230;
	constexpr uintptr_t gm_get_burns = 0xC70290;
	constexpr uintptr_t gm_get_burns_electric = 0xC702F0;
	constexpr uintptr_t gm_get_blood_loss = 0xC70350;
	constexpr uintptr_t gm_get_body_harvest_manager = 0xC703B0;
	constexpr uintptr_t gm_get_breath = 0xC70410;
	constexpr uintptr_t gm_get_broken_rib = 0xC704D0;
	constexpr uintptr_t gm_get_cabin_fever = 0xC70530;
	constexpr uintptr_t gm_get_cheat_death_affliction = 0xC70590;
	constexpr uintptr_t gm_get_dysentery = 0xC70900;
	constexpr uintptr_t gm_get_emergency_stim = 0xC709C0;
	constexpr uintptr_t gm_get_encumber = 0xC70A20;
	constexpr uintptr_t gm_get_energy_boost = 0xC70A80;
	constexpr uintptr_t gm_get_experience_mode_manager = 0xC70AE0;
	constexpr uintptr_t gm_get_fire_manager = 0xC70BA0;
	constexpr uintptr_t gm_get_food_poisoning = 0xC70C00;
	constexpr uintptr_t gm_get_foot_step_sounds = 0xC70C60;
	constexpr uintptr_t gm_get_frostbite = 0xC70D20;
	constexpr uintptr_t gm_get_suffocating = 0xC70D80;
	constexpr uintptr_t gm_get_heat_source_manager = 0xC70DE0;
	constexpr uintptr_t gm_get_headache = 0xC70E40;
	constexpr uintptr_t gm_get_hypothermia = 0xC70F00;
	constexpr uintptr_t gm_get_infection = 0xC70F60;
	constexpr uintptr_t gm_get_infection_risk = 0xC70FC0;
	constexpr uintptr_t gm_get_intestinal_parasites = 0xC71020;
	constexpr uintptr_t gm_get_fall_damage = 0xC71080;
	constexpr uintptr_t gm_get_fly_over = 0xC71680;
	constexpr uintptr_t gm_get_inventory = 0xC718C0;
	constexpr uintptr_t gm_get_log = 0xC71920;
	constexpr uintptr_t gm_get_player_climb_rope = 0xC71CA0;
	constexpr uintptr_t gm_get_player_game_stats = 0xC71D00;
	constexpr uintptr_t gm_get_player_knowledge = 0xC71E20;
	constexpr uintptr_t gm_get_player_animation = 0xC71E80;
	constexpr uintptr_t gm_get_player_movement = 0xC71F40;
	constexpr uintptr_t gm_get_player_skills = 0xC71FA0;
	constexpr uintptr_t gm_get_player_struggle = 0xC72000;
	constexpr uintptr_t gm_get_player_stunned = 0xC72060;
	constexpr uintptr_t gm_get_player_swing = 0xC720C0;
	constexpr uintptr_t gm_get_player_voice = 0xC72120;
	constexpr uintptr_t gm_get_rest = 0xC72300;
	constexpr uintptr_t gm_get_skill_archery = 0xC72480;
	constexpr uintptr_t gm_get_skill_carcass_harvesting = 0xC724F0;
	constexpr uintptr_t gm_get_skill_clothing_repair = 0xC72560;
	constexpr uintptr_t gm_get_skill_cooking = 0xC725D0;
	constexpr uintptr_t gm_get_skill_fire_starting = 0xC72640;
	constexpr uintptr_t gm_get_skill_ice_fishing = 0xC726B0;
	constexpr uintptr_t gm_get_skill_rifle = 0xC72720;
	constexpr uintptr_t gm_get_skill_revolver = 0xC72790;
	constexpr uintptr_t gm_get_skill_gunsmithing = 0xC72800;
	constexpr uintptr_t gm_get_skills_manager = 0xC72940;
	constexpr uintptr_t gm_get_sprained_ankle = 0xC72B20;
	constexpr uintptr_t gm_get_sprained_wrist = 0xC72B80;
	constexpr uintptr_t gm_get_sprain_pain = 0xC72BE0;
	constexpr uintptr_t gm_get_sprains = 0xC72C40;
	constexpr uintptr_t gm_get_anxiety = 0xC72D00;
	constexpr uintptr_t gm_get_fear = 0xC72D60;
	constexpr uintptr_t gm_get_toxic_fog = 0xC72DC0;
	constexpr uintptr_t gm_get_stats_manager = 0xC72E80;
	constexpr uintptr_t gm_get_time_of_day = 0xC73060;
	constexpr uintptr_t gm_get_weather = 0xC73240;
	constexpr uintptr_t gm_get_weather_transition = 0xC732A0;
	constexpr uintptr_t gm_get_well_fed = 0xC73300;
	constexpr uintptr_t gm_get_willpower = 0xC73360;
	constexpr uintptr_t gm_get_wind = 0xC733C0;
	constexpr uintptr_t gm_get_sprain_protection = 0xC736C0;
	constexpr uintptr_t gm_get_insomnia = 0xC73A80;
	constexpr uintptr_t gm_get_chemical_poisoning = 0xC73BA0;
	constexpr uintptr_t gm_get_scurvy = 0xC73C00;

	// ---- game methods ----
	constexpr uintptr_t player_manager_add_item_console = 0xD11900;
	constexpr uintptr_t player_manager_teleport_player = 0xCEE050;
	constexpr uintptr_t gear_item_set_normalized_hp = 0x8652D0;
	constexpr uintptr_t gear_item_get_normalized_condition = 0x8699A0;
	constexpr uintptr_t gear_item_set_halt_decay = 0x86A930;
	constexpr uintptr_t gear_item_set_decay_scale = 0x86E310;
	constexpr uintptr_t inventory_set_suppress_scent_indicator = 0xDE95A0;
	constexpr uintptr_t skill_set_points = 0xEAAD90;
	constexpr uintptr_t console_manager_add_all_gear = 0xBD4400;
	constexpr uintptr_t console_manager_buffs_add_all = 0xBD7DC0;
	constexpr uintptr_t console_manager_force_gear_weight = 0xBE2B10;
	constexpr uintptr_t console_manager_reset_forced_gear_weight = 0xBE2D40;
	constexpr uintptr_t console_manager_spawn_bear = 0xBF3080;
	constexpr uintptr_t console_manager_spawn_doe = 0xBF32F0;
	constexpr uintptr_t console_manager_spawn_moose = 0xBF33C0;
	constexpr uintptr_t console_manager_spawn_rabbit = 0xBF3490;
	constexpr uintptr_t console_manager_spawn_stag = 0xBF3560;
	constexpr uintptr_t console_manager_spawn_ptarmigan = 0xBF3630;
	constexpr uintptr_t console_manager_spawn_wolf = 0xBF38D0;
	constexpr uintptr_t console_manager_spawn_wolf_starving = 0xBF39A0;
	constexpr uintptr_t console_manager_spawn_grey_wolf = 0xBF3A70;
	constexpr uintptr_t console_manager_spawn_cougar = 0xBF3C10;
	constexpr uintptr_t console_manager_spawn_aurora_wolf = 0xBF2EE0;
	constexpr uintptr_t console_manager_spawn_aurora_bear = 0xBF2FB0;
	constexpr uintptr_t console_manager_use_best_gear_item = 0xBF7880;
	constexpr uintptr_t console_manager_drop_lit_item_in_hands = 0xBF68C0;
	constexpr uintptr_t game_manager_update = 0xC66AD0;
	constexpr uintptr_t game_manager_save_game = 0xC6B580;
	constexpr uintptr_t game_manager_force_save_game = 0xC6B5F0;
	constexpr uintptr_t weather_transition_activate_stage = 0x762140;
	constexpr uintptr_t weather_transition_force_unmanaged_stage = 0x762BE0;
	constexpr uintptr_t blueprint_manager_get_instance = 0x1256ED0;
	constexpr uintptr_t blueprint_manager_unlock_silent = 0x1258830;
}

extern GameManager_GetVpFPSCamera get_vp_fps_camera;
extern vp_FPSCamera_GetCameraComponent get_camera_component;
extern component_get_transform get_transform;
extern transform_get_position get_position;
extern transform_get_rotation get_rotation;
extern component_get_game_object get_game_object;
extern game_object_get_active_in_hierarchy is_active;
extern game_object_get_transform get_game_object_transform;
extern camera_get_main get_main_camera;
extern camera_get_field_of_view_fn get_camera_field_of_view;
extern camera_world_to_screen_point world_to_screen;
extern gear_item_get_display_name GearItem_GetName;
extern GameManager_GetPlayerManager get_player_manager;
extern GameManager_GetCondition get_condition;
extern GameManager_GetFatigue get_fatigue;
extern GameManager_GetFreezing get_freezing;
extern GameManager_GetHunger get_hunger;
extern GameManager_GetThirst get_thirst;
extern vp_FPSCamera_SetAngle set_camera_angle;
extern base_ai_get_eye_pos get_ai_eye_pos;
extern object_instantiate_fn instantiate_object;
extern metadata_initialize_fn initialize_metadata;
extern game_object_get_component_fn get_component_vp_bullet;
extern transform_set_local_scale_fn set_transform_local_scale;
extern object_set_hide_flags_fn set_object_hide_flags;
extern transform_rotate_fn rotate_transform;
extern skill_rifle_get_effective_range_fn get_rifle_effective_range;
extern gear_item_set_current_hp_fn gear_item_set_current_hp;
extern arrow_item_set_placement_helper_fn arrow_item_set_placement_helper;
extern arrow_item_fire_fn arrow_item_fire;
extern change_layers_for_gear_item_fn change_layers_for_gear_item;
extern flare_gun_round_spawn_and_fire_fn flare_gun_round_spawn_and_fire;
extern gun_item_fired_fn gun_item_fired;
extern transform_get_local_position_fn get_local_position;
extern transform_get_local_rotation_fn get_local_rotation;
extern transform_transform_point_fn transform_point;
extern gm_player_transform_getter get_player_transform;
extern gm_player_animation_getter get_player_animation;
extern player_animation_is_aiming is_aiming;
extern base_ai_get_line_of_sight_mask get_los_mask;
extern physics_linecast linecast;

// ---- GameManager component getter pointers (signature: X* Get(void* method)) ----
using game_component_getter = void* (*)(void*);

extern game_component_getter gm_get_vp_fps_player;
extern game_component_getter gm_get_uni_storm;
extern game_component_getter gm_get_aurora_manager;
extern game_component_getter gm_get_burns;
extern game_component_getter gm_get_burns_electric;
extern game_component_getter gm_get_blood_loss;
extern game_component_getter gm_get_body_harvest_manager;
extern game_component_getter gm_get_breath;
extern game_component_getter gm_get_broken_rib;
extern game_component_getter gm_get_cabin_fever;
extern game_component_getter gm_get_dysentery;
extern game_component_getter gm_get_emergency_stim;
extern game_component_getter gm_get_encumber;
extern game_component_getter gm_get_energy_boost;
extern game_component_getter gm_get_experience_mode_manager;
extern game_component_getter gm_get_fire_manager;
extern game_component_getter gm_get_food_poisoning;
extern game_component_getter gm_get_frostbite;
extern game_component_getter gm_get_suffocating;
extern game_component_getter gm_get_heat_source_manager;
extern game_component_getter gm_get_headache;
extern game_component_getter gm_get_hypothermia;
extern game_component_getter gm_get_infection;
extern game_component_getter gm_get_infection_risk;
extern game_component_getter gm_get_intestinal_parasites;
extern game_component_getter gm_get_fall_damage;
extern game_component_getter gm_get_inventory;
extern game_component_getter gm_get_log;
extern game_component_getter gm_get_player_climb_rope;
extern game_component_getter gm_get_player_game_stats;
extern game_component_getter gm_get_player_knowledge;
extern game_component_getter gm_get_player_movement;
extern game_component_getter gm_get_player_skills;
extern game_component_getter gm_get_player_struggle;
extern game_component_getter gm_get_player_stunned;
extern game_component_getter gm_get_player_swing;
extern game_component_getter gm_get_player_voice;
extern game_component_getter gm_get_rest;
extern game_component_getter gm_get_skill_archery;
extern game_component_getter gm_get_skill_carcass_harvesting;
extern game_component_getter gm_get_skill_clothing_repair;
extern game_component_getter gm_get_skill_cooking;
extern game_component_getter gm_get_skill_fire_starting;
extern game_component_getter gm_get_skill_ice_fishing;
extern game_component_getter gm_get_skill_rifle;
extern game_component_getter gm_get_skill_revolver;
extern game_component_getter gm_get_skill_gunsmithing;
extern game_component_getter gm_get_skills_manager;
extern game_component_getter gm_get_sprained_ankle;
extern game_component_getter gm_get_sprained_wrist;
extern game_component_getter gm_get_sprain_pain;
extern game_component_getter gm_get_sprains;
extern game_component_getter gm_get_anxiety;
extern game_component_getter gm_get_fear;
extern game_component_getter gm_get_toxic_fog;
extern game_component_getter gm_get_stats_manager;
extern game_component_getter gm_get_time_of_day;
extern game_component_getter gm_get_weather;
extern game_component_getter gm_get_weather_transition;
extern game_component_getter gm_get_well_fed;
extern game_component_getter gm_get_willpower;
extern game_component_getter gm_get_wind;
extern game_component_getter gm_get_sprain_protection;
extern game_component_getter gm_get_insomnia;
extern game_component_getter gm_get_chemical_poisoning;
extern game_component_getter gm_get_scurvy;

// ---- game method pointers ----
using PlayerManager_AddItemCONSOLE_fn = void* (*)(void*, System_String*, int, float, void*);
using PlayerManager_TeleportPlayer_fn = void (*)(void*, Vector3, Quaternion, void*);
using GearItem_SetNormalizedHP_fn = void (*)(void*, float, bool, void*);
using GearItem_GetNormalizedCondition_fn = float (*)(void*);
using GearItem_SetHaltDecay_fn = void (*)(void*, bool, void*);
using GearItem_SetDecayScale_fn = void (*)(void*, float, void*);
using Inventory_SetSuppressScentIndicator_fn = void (*)(void*, bool, void*);
using Skill_SetPoints_fn = void (*)(void*, int, int, void*);
using ConsoleCommand_fn = void (*)(void*);

extern PlayerManager_AddItemCONSOLE_fn player_manager_add_item_console;
extern PlayerManager_TeleportPlayer_fn player_manager_teleport_player;
extern GearItem_SetNormalizedHP_fn gear_item_set_normalized_hp;
extern GearItem_GetNormalizedCondition_fn gear_item_get_normalized_condition;
extern GearItem_SetHaltDecay_fn gear_item_set_halt_decay;
extern GearItem_SetDecayScale_fn gear_item_set_decay_scale;
extern Inventory_SetSuppressScentIndicator_fn Inventory_SetSuppressScent;
extern Skill_SetPoints_fn skill_set_points;
extern ConsoleCommand_fn Console_AddAllGear;
extern ConsoleCommand_fn Console_BuffsAddAll;
extern ConsoleCommand_fn Console_ForceGearWeight;
extern ConsoleCommand_fn Console_ResetForcedGearWeight;
extern ConsoleCommand_fn Console_SpawnBear;
extern ConsoleCommand_fn Console_SpawnDoe;
extern ConsoleCommand_fn Console_SpawnMoose;
extern ConsoleCommand_fn Console_SpawnRabbit;
extern ConsoleCommand_fn Console_SpawnStag;
extern ConsoleCommand_fn Console_SpawnPtarmigan;
extern ConsoleCommand_fn Console_SpawnWolf;
extern ConsoleCommand_fn Console_SpawnWolfStarving;
extern ConsoleCommand_fn Console_SpawnGreyWolf;
extern ConsoleCommand_fn Console_SpawnCougar;
extern ConsoleCommand_fn Console_SpawnAuroraWolf;
extern ConsoleCommand_fn Console_SpawnAuroraBear;
extern ConsoleCommand_fn Console_UseBestGearItem;
extern ConsoleCommand_fn Console_DropLitItemInHands;
extern ConsoleCommand_fn game_manager_save_game;
extern ConsoleCommand_fn game_manager_force_save_game;

bool resolve_game_functions();
void reset_game_functions();

using WeatherTransition_SetStage_fn = void (*)(void*, int, void*);
using WeatherTransition_ForceStage_fn = void (*)(void*, int, float, void*);
extern WeatherTransition_SetStage_fn WeatherTransition_SetStage;
extern WeatherTransition_ForceStage_fn WeatherTransition_ForceStage;

using ObjectGetter_fn = void* (*)(void*);
using UnlockBlueprint_fn = void (*)(void*, void*, void*);
extern ObjectGetter_fn blueprint_manager_get_instance;
extern UnlockBlueprint_fn blueprint_manager_unlock_silent;

using RenderBool_fn = void (*)(bool, void*);
using RenderFloat_fn = void (*)(float, void*);
using RenderBoolGetter_fn = bool (*)(void*);
using RenderFloatGetter_fn = float (*)(void*);
extern RenderBool_fn render_settings_set_fog;
extern RenderFloat_fn render_settings_set_ambient_intensity;
extern RenderFloat_fn render_settings_set_fog_density;
extern RenderFloat_fn render_settings_set_fog_start_distance;
extern RenderFloat_fn render_settings_set_fog_end_distance;
extern RenderBoolGetter_fn render_settings_get_fog;
extern RenderFloatGetter_fn render_settings_get_ambient_intensity;
extern RenderFloatGetter_fn render_settings_get_fog_density;
extern RenderFloatGetter_fn render_settings_get_fog_start_distance;
extern RenderFloatGetter_fn render_settings_get_fog_end_distance;

// ---- il2cpp runtime API ----

using il2cpp_string_new_fn = System_String* (*)(const char*);
extern il2cpp_string_new_fn il2cpp_string_new;

System_String* make_string(const char* utf8);

// ---- typed field/memory helpers ----

using write_observer_fn = void (*)(uintptr_t address, const void* value, size_t size);
inline write_observer_fn g_write_observer = nullptr;

inline void notify_write(uintptr_t address, const void* value, size_t size)
{
	if (g_write_observer) g_write_observer(address, value, size);
}

inline float read_float(uintptr_t obj, uintptr_t offset)
{
	return *reinterpret_cast<float*>(obj + offset);
}

inline void write_float(uintptr_t obj, uintptr_t offset, float value)
{
	notify_write(obj + offset, &value, sizeof(value));
	*reinterpret_cast<float*>(obj + offset) = value;
}

inline void write_bool(uintptr_t obj, uintptr_t offset, bool value)
{
	notify_write(obj + offset, &value, sizeof(value));
	*reinterpret_cast<bool*>(obj + offset) = value;
}

inline int read_int(uintptr_t obj, uintptr_t offset)
{
	return *reinterpret_cast<int*>(obj + offset);
}

inline void write_int(uintptr_t obj, uintptr_t offset, int value)
{
	notify_write(obj + offset, &value, sizeof(value));
	*reinterpret_cast<int*>(obj + offset) = value;
}

inline void write_int64(uintptr_t obj, uintptr_t offset, long long value)
{
	notify_write(obj + offset, &value, sizeof(value));
	*reinterpret_cast<long long*>(obj + offset) = value;
}

inline bool read_bool(uintptr_t obj, uintptr_t offset)
{
	return *reinterpret_cast<bool*>(obj + offset);
}

inline void* read_ptr(uintptr_t obj, uintptr_t offset)
{
	return *reinterpret_cast<void**>(obj + offset);
}

// System.Collections.Generic.List<T> layout in il2cpp:
//   klass(0x00) monitor(0x08) _items(0x10) _size(0x18) _version(0x1C)
// Setting _size to 0 empties the list (elements remain but are unreachable).
inline void clear_managed_list(void* list)
{
	if (!list) return;
	write_int(reinterpret_cast<uintptr_t>(list), 0x18, 0);
}

inline int managed_list_count(void* list)
{
	if (!list) return 0;
	return read_int(reinterpret_cast<uintptr_t>(list), 0x18);
}

inline void* managed_list_items(void* list)
{
	if (!list) return 0;
	return read_ptr(reinterpret_cast<uintptr_t>(list), 0x10);
}

// Il2CppArray layout: klass(0x00) monitor(0x08) bounds(0x10: length,lower)
// then elements at 0x20.
inline void* managed_array_at(void* array, int index)
{
	if (!array || index < 0) return nullptr;
	return read_ptr(reinterpret_cast<uintptr_t>(array), 0x20 + static_cast<uintptr_t>(index) * sizeof(void*));
}

// ---- BaseAi accessors ----

inline float ai_hp(void* ai) { return read_float(reinterpret_cast<uintptr_t>(ai), offsets::ai_current_hp); }
inline float ai_max_hp(void* ai) { return read_float(reinterpret_cast<uintptr_t>(ai), offsets::ai_max_hp); }
inline int ai_mode(void* ai) { return read_int(reinterpret_cast<uintptr_t>(ai), offsets::ai_mode); }
inline int ai_sub_type(void* ai) { return read_int(reinterpret_cast<uintptr_t>(ai), offsets::ai_sub_type); }
inline System_String* ai_display_name(void* ai) { return *reinterpret_cast<System_String**>(reinterpret_cast<uintptr_t>(ai) + offsets::ai_display_name); }

inline float Vector3_Distance(const Vector3& a, const Vector3& b)
{
	float dx = a.x - b.x, dy = a.y - b.y, dz = a.z - b.z;
	return std::sqrtf(dx * dx + dy * dy + dz * dz);
}

inline Vector3 quaternion_forward(const Quaternion& q)
{
	return Vector3{
		2.0f * (q.x * q.z + q.w * q.y),
		2.0f * (q.y * q.z - q.w * q.x),
		1.0f - 2.0f * (q.x * q.x + q.y * q.y)
	};
}

const char* ai_sub_type_name(int sub_type);
bool ai_mode_is_hostile(int mode);

Vector3 get_world_position(void* component);
Vector3 get_gear_item_world_position(void* gear_item);

// Convenience wrappers that null-check the getter pointer itself.
inline void* component(game_component_getter getter)
{
	return (g_game_ready && getter) ? getter(nullptr) : nullptr;
}

// ---- static field helpers ----
// Il2CppObject::klass sits at offset 0; Il2CppClass::static_fields at 0xB8.
inline void* static_fields(void* obj)
{
	if (!obj) return nullptr;
	void* klass = read_ptr(reinterpret_cast<uintptr_t>(obj), 0);
	if (!klass) return nullptr;
	return read_ptr(reinterpret_cast<uintptr_t>(klass), 0xB8);
}

inline void write_static_bool(void* obj, uintptr_t offset, bool value)
{
	if (void* sf = static_fields(obj)) write_bool(reinterpret_cast<uintptr_t>(sf), offset, value);
}

inline void write_static_float(void* obj, uintptr_t offset, float value)
{
	if (void* sf = static_fields(obj)) write_float(reinterpret_cast<uintptr_t>(sf), offset, value);
}
