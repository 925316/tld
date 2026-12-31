#include "stdafx.hpp"
#include "backend/commands.hpp"
#include "game/static_list.hpp"
#include "game/tracking.hpp"
#include "game/weapon_projectile.hpp"
#include "hooking/hook.hpp"

namespace
{
	template<typename F>
	void for_each_gun(F&& func)
	{
		if (for_each_static_list("GearManager", "m_Gear", [&](void* gi)
			{
				if (!gi) return;
				void* gun = read_ptr(reinterpret_cast<uintptr_t>(gi), offsets::gear_gun_item);
				if (gun) func(gun);
			}))
		{
			return;
		}

		tracking::gear_list().for_each([&](void* gi)
			{
				if (!gi) return;
				void* gun = read_ptr(reinterpret_cast<uintptr_t>(gi), offsets::gear_gun_item);
				if (gun) func(gun);
			});
	}

	void refill_clip(void* gun)
	{
		constexpr int max_clip_rounds = 4096;
		const uintptr_t a = reinterpret_cast<uintptr_t>(gun);
		const int clip_size = read_int(a, offsets::gun_clip_size);
		if (clip_size <= 0 || clip_size > max_clip_rounds) return;

		void* list = read_ptr(a, offsets::gun_clip_list);
		if (!list) return;
		const uintptr_t list_addr = reinterpret_cast<uintptr_t>(list);

		void* items = read_ptr(list_addr, 0x10);
		if (!items) return;
		const uintptr_t items_addr = reinterpret_cast<uintptr_t>(items);
		const int capacity = read_int(items_addr, 0x18);
		if (capacity <= 0) return;

		const int target = clip_size < capacity ? clip_size : capacity;
		int condition = read_int(items_addr, 0x20);
		if (condition <= 0 || condition > 100) condition = 100;
		const uintptr_t data = items_addr + 0x20;
		for (int i = 0; i < target; ++i)
			write_int(data, static_cast<uintptr_t>(i) * sizeof(int), condition);

		write_int(list_addr, 0x18, target);
		write_int(a, offsets::gun_rounds_in_clip, target);
	}

	class no_recoil : public command
	{
	public:
		bool restores_writes() const override { return true; }

		no_recoil() : command("Weapons", "No Recoil") {}

		void on_tick() override
		{
			for_each_gun([](void* gun)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(gun);
					write_float(a, offsets::gun_pitch_recoil_min, 0.0f);
					write_float(a, offsets::gun_pitch_recoil_max, 0.0f);
					write_float(a, offsets::gun_yaw_recoil_min, 0.0f);
					write_float(a, offsets::gun_yaw_recoil_max, 0.0f);
				});
		}

		const char* hint() const override { return "zeroes all pitch and yaw recoil on every loaded firearm"; }
	};

	class no_sway : public command
	{
	public:
		bool restores_writes() const override { return true; }

		no_sway() : command("Weapons", "No Sway") {}

		void on_tick() override
		{
			for_each_gun([](void* gun)
				{
					uintptr_t a = reinterpret_cast<uintptr_t>(gun);
					write_float(a, offsets::gun_sway_zero_fatigue, 0.0f);
					write_float(a, offsets::gun_sway_max_fatigue, 0.0f);
				});
		}

		const char* hint() const override { return "zeroes firearm sway at zero and maximum fatigue"; }
	};

	class no_jam : public command
	{
	public:
		bool restores_writes() const override { return true; }

		no_jam() : command("Weapons", "No Misfire") {}

		void on_tick() override
		{
			for_each_gun([](void* gun)
				{
					write_static_bool(gun, offsets::gun_force_no_jam_static, true);
				});
		}

		const char* hint() const override { return "forces every loaded firearm to never jam"; }
	};

	class infinite_clip : public command
	{
	public:
		infinite_clip() : command("Weapons", "Infinite Clip") {}

		void on_tick() override
		{
			for_each_gun([](void* gun)
				{
					refill_clip(gun);
				});
		}

		const char* hint() const override { return "refills every loaded firearm's real clip list to its full size every frame"; }
	};

	using pull_trigger_fn = void(__fastcall*)(void*, void*);
	pull_trigger_fn o_pull_trigger = nullptr;
	using get_fire_pressed_fn = bool(__fastcall*)(void*, void*);
	get_fire_pressed_fn o_get_fire_pressed = nullptr;
	constexpr uintptr_t rva_input_manager_get_fire_pressed = 0xCA1830;
	constexpr uintptr_t rva_input_manager_get_button = 0xCAE760;
	constexpr uintptr_t rva_input_manager_class_global = 0x5229A60;
	constexpr uintptr_t rva_player_manager_get_control_mode = 0xCEE3E0;
	constexpr uintptr_t rva_process_fire_action_return = 0xC948B3;

	void __fastcall hk_pull_trigger(void* self, void* method);
	bool __fastcall hk_get_fire_pressed(void* context, void* method);
	using bow_update_fn = void(__fastcall*)(void*, void*);
	bow_update_fn o_bow_update = nullptr;
	using bow_shoot_arrow_fn = void(__fastcall*)(void*, void*);
	bow_shoot_arrow_fn o_bow_shoot_arrow = nullptr;
	using bow_press_fire_fn = void(__fastcall*)(void*, void*);
	bow_press_fire_fn o_bow_press_fire = nullptr;
	using bow_release_fire_fn = void(__fastcall*)(void*, void*);
	bow_release_fire_fn o_bow_release_fire = nullptr;
	constexpr uintptr_t rva_bow_press_fire = 0x829960;
	constexpr uintptr_t rva_bow_release_fire = 0x82A220;
	void __fastcall hk_bow_update(void* self, void* method);
	void __fastcall hk_bow_shoot_arrow(void* self, void* method);
	void __fastcall hk_bow_press_fire(void* self, void* method);
	void __fastcall hk_bow_release_fire(void* self, void* method);

	class rapid_fire;
	rapid_fire* g_rapid = nullptr;

	enum class projectile_kind
	{
		none = 0,
		bullet = 1,
		flare = 2,
		bow = 3,
	};

	void* get_component_from_slot(void* game_object, uintptr_t slot_rva)
	{
		if (!game_object || !g_game_assembly_base || !initialize_metadata || !get_component_vp_bullet) return nullptr;
		void* slot = reinterpret_cast<void*>(g_game_assembly_base + slot_rva);
		void* method = initialize_metadata(slot);
		if (!method) method = *reinterpret_cast<void**>(slot);
		if (!method) return nullptr;
		return get_component_vp_bullet(game_object, method);
	}

	struct fire_target
	{
		void* fps_camera = nullptr;
		void* weapon = nullptr;
		void* shooter = nullptr;
		void* gun = nullptr;
		void* bow = nullptr;
		void* gear_arrow = nullptr;
		void* prefab = nullptr;
		bool custom_prefab = false;
		projectile_kind kind = projectile_kind::none;
	};

	bool resolve_fire_target(void* player, fire_target& target)
	{
		if (!player) return false;

		target.fps_camera = read_ptr(reinterpret_cast<uintptr_t>(player), offsets::fps_player_camera);
		if (!target.fps_camera) return false;

		const uintptr_t camera = reinterpret_cast<uintptr_t>(target.fps_camera);
		target.weapon = read_ptr(camera, offsets::camera_current_weapon);
		if (!target.weapon) return false;

		target.bow = read_ptr(reinterpret_cast<uintptr_t>(target.weapon), offsets::weapon_bow_item);
		if (target.bow)
		{
			target.gear_arrow = read_ptr(reinterpret_cast<uintptr_t>(target.bow), offsets::bow_gear_arrow);
			if (!target.gear_arrow) return false;
			target.kind = projectile_kind::bow;
			return true;
		}

		target.gun = read_ptr(reinterpret_cast<uintptr_t>(target.weapon), offsets::weapon_gun_item);
		if (!target.gun) return false;

		target.shooter = read_ptr(camera, offsets::camera_current_shooter);
		if (!target.shooter) return false;

		const uintptr_t shooter = reinterpret_cast<uintptr_t>(target.shooter);
		target.custom_prefab = read_bool(shooter, offsets::shooter_projectile_custom_prefab);

		target.prefab = read_ptr(shooter, offsets::shooter_projectile_prefab);
		if (!target.prefab) return false;

		const int gun_type = read_int(reinterpret_cast<uintptr_t>(target.gun), offsets::gun_type);
		if (gun_type == 2)
		{
			if (!target.custom_prefab) return false;
			if (!get_component_from_slot(target.prefab, rva::metadata_slot_flare_gun_round)) return false;
			target.kind = projectile_kind::flare;
			return true;
		}

		if (target.custom_prefab) return false;
		target.kind = projectile_kind::bullet;
		return true;
	}

	bool can_spawn_native_bullet()
	{
		return g_game_ready && get_transform && get_position && get_rotation &&
			get_game_object_transform && instantiate_object && initialize_metadata &&
			get_component_vp_bullet && set_transform_local_scale && set_object_hide_flags &&
			rotate_transform;
	}

	bool can_spawn_native_flare()
	{
		return g_game_ready && get_transform && get_position && get_rotation &&
			flare_gun_round_spawn_and_fire && gun_item_fired;
	}

	bool can_spawn_arrow_clone()
	{
		return g_game_ready && get_game_object && instantiate_object && initialize_metadata && get_component_vp_bullet &&
			gear_item_set_current_hp && arrow_item_set_placement_helper && arrow_item_fire &&
			change_layers_for_gear_item;
	}

	bool can_spawn_native_arrow()
	{
		return can_spawn_arrow_clone() && get_transform && get_position && get_rotation &&
			get_local_position && get_local_rotation && transform_point &&
			get_player_transform && get_player_animation;
	}

	bool is_fire_button_held()
	{
		void* player_manager = comp(&get_player_manager);
		if (!player_manager || !g_game_assembly_base) return false;

		using get_control_mode_fn = int(__fastcall*)(void*, void*);
		auto get_control_mode = reinterpret_cast<get_control_mode_fn>(
			g_game_assembly_base + rva_player_manager_get_control_mode);
		const int action = get_control_mode(player_manager, nullptr) == 2 ? 34 : 5;

		void* input_manager_class = *reinterpret_cast<void**>(
			g_game_assembly_base + rva_input_manager_class_global);
		if (!input_manager_class) return false;
		const uintptr_t class_address = reinterpret_cast<uintptr_t>(input_manager_class);
		if (*reinterpret_cast<uint32_t*>(class_address + 0xe4) == 0) return false;
		void* static_fields = *reinterpret_cast<void**>(class_address + 0xb8);
		if (!static_fields) return false;
		void* input_manager = *reinterpret_cast<void**>(
			reinterpret_cast<uintptr_t>(static_fields) + 0x30);
		if (!input_manager) return false;

		using get_button_fn = bool(__fastcall*)(void*, int, void*);
		auto get_button = reinterpret_cast<get_button_fn>(
			g_game_assembly_base + rva_input_manager_get_button);
		return get_button(input_manager, action, nullptr);
	}

	uint32_t g_shot_rng_state = 0x9E3779B9u;

	uint32_t next_shot_random()
	{
		uint32_t state = g_shot_rng_state;
		state ^= state << 13;
		state ^= state >> 17;
		state ^= state << 5;
		g_shot_rng_state = state;
		return state;
	}

	float random_range(float min_value, float max_value)
	{
		if (!(max_value > min_value)) return min_value;
		const float unit = static_cast<float>(next_shot_random() >> 8) * (1.0f / 16777216.0f);
		return min_value + (max_value - min_value) * unit;
	}

	bool spawn_native_bullet(const fire_target& target, const Vector3& position, const Quaternion& rotation, bool apply_spread)
	{
		const uintptr_t gun = reinterpret_cast<uintptr_t>(target.gun);

		void* slot = reinterpret_cast<void*>(g_game_assembly_base + rva::metadata_slot_vp_bullet);
		void* method = initialize_metadata(slot);
		if (!method) method = *reinterpret_cast<void**>(slot);
		if (!method) return false;

		const uintptr_t shooter = reinterpret_cast<uintptr_t>(target.shooter);
		int count = read_int(shooter, offsets::shooter_projectile_count);
		if (count <= 0) return false;
		if (count > 64) count = 64;

		float scale = read_float(shooter, offsets::shooter_projectile_scale);
		if (!std::isfinite(scale)) scale = 1.0f;
		const Vector3 local_scale{ scale, scale, scale };

		float spread = std::fabs(read_float(shooter, offsets::shooter_projectile_spread));
		if (!std::isfinite(spread)) spread = 0.0f;
		if (spread > 180.0f) spread = 180.0f;

		const int gun_type = read_int(gun, offsets::gun_type);
		float accuracy = read_float(gun, offsets::gun_accuracy_range);
		if (gun_type == 1 && gm_get_skill_rifle && get_rifle_effective_range)
		{
			if (void* rifle_skill = gm_get_skill_rifle(nullptr))
				accuracy = get_rifle_effective_range(rifle_skill, nullptr);
		}

		const float min_aim_distance = read_float(gun, offsets::gun_min_distance_for_aim_assist);
		const float damage = read_float(gun, offsets::gun_damage_hp);
		void* impact_audio = read_ptr(gun, offsets::gun_impact_audio);

		int spawned = 0;
		for (int i = 0; i < count; ++i)
		{
			void* instance = instantiate_object(target.prefab, &position, &rotation, nullptr);
			if (!instance) continue;
			void* instance_transform = get_game_object_transform(instance);
			if (!instance_transform) continue;

			set_transform_local_scale(instance_transform, &local_scale, nullptr);
			set_object_hide_flags(instance, 1, nullptr);
			rotate_transform(instance_transform, 0.0f, 0.0f, random_range(0.0f, 360.0f));
			if (apply_spread) rotate_transform(instance_transform, 0.0f, random_range(-spread, spread), 0.0f);

			void* bullet = get_component_vp_bullet(instance, method);
			if (!bullet) continue;

			const uintptr_t b = reinterpret_cast<uintptr_t>(bullet);
			write_int(b, offsets::bullet_gun_type, gun_type);
			write_float(b, offsets::bullet_min_distance_for_aim_assist, min_aim_distance);
			write_float(b, offsets::bullet_damage, damage);
			write_float(b, offsets::bullet_accuracy, accuracy);
			*reinterpret_cast<void**>(b + offsets::bullet_impact_audio) = impact_audio;
			++spawned;
		}
		return spawned > 0;
	}

	bool spawn_native_flare(const fire_target& target, const Vector3& position, const Quaternion& rotation)
	{
		if (!target.gun || !target.prefab || !can_spawn_native_flare()) return false;

		alignas(16) Vector3 aligned_position = position;
		alignas(16) Quaternion aligned_rotation = rotation;
		void* projectile = flare_gun_round_spawn_and_fire(target.prefab, &aligned_position, &aligned_rotation, nullptr);
		if (!projectile) return false;
		gun_item_fired(target.gun, projectile, nullptr);
		return true;
	}

	Quaternion multiply_quaternions(const Quaternion& lhs, const Quaternion& rhs)
	{
		return {
			lhs.w * rhs.x + lhs.x * rhs.w + lhs.y * rhs.z - lhs.z * rhs.y,
			lhs.w * rhs.y - lhs.x * rhs.z + lhs.y * rhs.w + lhs.z * rhs.x,
			lhs.w * rhs.z + lhs.x * rhs.y - lhs.y * rhs.x + lhs.z * rhs.w,
			lhs.w * rhs.w - lhs.x * rhs.x - lhs.y * rhs.y - lhs.z * rhs.z
		};
	}

	void* spawn_native_arrow_at(void* bow, void* gear_arrow, const Vector3& spawn_position, const Quaternion& spawn_rotation)
	{
		if (!bow || !gear_arrow || !can_spawn_arrow_clone()) return nullptr;
		const uintptr_t gear = reinterpret_cast<uintptr_t>(gear_arrow);
		void* arrow_component = read_ptr(gear, offsets::gear_arrow_item);
		void* original_go = get_game_object(gear_arrow);
		if (!arrow_component || !original_go) return nullptr;

		alignas(16) Vector3 aligned_position = spawn_position;
		alignas(16) Quaternion aligned_rotation = spawn_rotation;
		void* clone_go = instantiate_object(original_go, &aligned_position, &aligned_rotation, nullptr);
		if (!clone_go) return nullptr;

		void* clone_gear = get_component_from_slot(clone_go, rva::metadata_slot_gear_item);
		if (!clone_gear) return nullptr;
		const uintptr_t clone = reinterpret_cast<uintptr_t>(clone_gear);
		void* stackable = read_ptr(clone, offsets::gear_stackable_item);
		if (stackable) write_int(reinterpret_cast<uintptr_t>(stackable), offsets::stackable_count, 1);
		write_bool(clone, offsets::gear_in_player_inventory, false);
		gear_item_set_current_hp(clone_gear, read_float(gear, offsets::gear_current_hp), nullptr);

		void* clone_arrow = read_ptr(clone, offsets::gear_arrow_item);
		if (!clone_arrow) return nullptr;
		arrow_item_set_placement_helper(clone_arrow, true, nullptr);
		change_layers_for_gear_item(clone_go, 17, nullptr);
		const float damage_multiplier = read_float(reinterpret_cast<uintptr_t>(bow), offsets::bow_damage_multiplier);
		arrow_item_fire(clone_arrow, damage_multiplier, nullptr);
		return clone_go;
	}

	void* spawn_native_arrow(void* bow, void* gear_arrow)
	{
		if (!bow || !gear_arrow || !can_spawn_native_arrow()) return nullptr;
		const uintptr_t gear = reinterpret_cast<uintptr_t>(gear_arrow);
		void* arrow_component = read_ptr(gear, offsets::gear_arrow_item);
		if (!arrow_component || !get_game_object(gear_arrow)) return nullptr;
		void* player_animation = get_player_animation();
		void* fire_prop = player_animation ? read_ptr(reinterpret_cast<uintptr_t>(player_animation), 0x100) : nullptr;
		void* player_transform = get_player_transform();
		void* prop_transform = fire_prop ? get_game_object_transform(fire_prop) : nullptr;
		if (!prop_transform || !player_transform) return nullptr;

		alignas(16) Vector3 local_position = get_local_position(prop_transform);
		alignas(16) Vector3 spawn_position = transform_point(player_transform, &local_position);
		alignas(16) Quaternion player_rotation = get_rotation(player_transform);
		alignas(16) Quaternion prop_local_rotation = get_local_rotation(prop_transform);
		alignas(16) Quaternion spawn_rotation = multiply_quaternions(player_rotation, prop_local_rotation);

		void* player = fps_player();
		void* fps_camera = player ? read_ptr(reinterpret_cast<uintptr_t>(player), offsets::fps_player_camera) : nullptr;
		void* camera = fps_camera ? read_ptr(reinterpret_cast<uintptr_t>(fps_camera), offsets::camera_in_fps) : nullptr;
		void* camera_transform = (camera && get_transform) ? get_transform(camera) : nullptr;
		if (camera_transform)
		{
			const Vector3 camera_position = get_position(camera_transform);
			spawn_rotation = get_rotation(camera_transform);
			const Vector3 camera_forward = quaternion_forward(spawn_rotation);
			constexpr float camera_forward_offset = 0.5f;
			spawn_position = Vector3{
				camera_position.x + camera_forward.x * camera_forward_offset,
				camera_position.y + camera_forward.y * camera_forward_offset,
				camera_position.z + camera_forward.z * camera_forward_offset
			};
		}

		return spawn_native_arrow_at(bow, gear_arrow, spawn_position, spawn_rotation);
	}

	class rapid_fire : public command
	{
	public:
		rapid_fire() : command("Weapons", "Rapid Fire")
		{
			g_rapid = this;
		}

		void on_startup(uintptr_t) override
		{
			g_rapid = this;
			install_hook(rva::vp_fps_player_pull_trigger, hk_pull_trigger,
				reinterpret_cast<void**>(&o_pull_trigger), "vp_FPSPlayer.PullTrigger");
			install_hook(rva_input_manager_get_fire_pressed, hk_get_fire_pressed,
				reinterpret_cast<void**>(&o_get_fire_pressed), "InputManager.GetFirePressed");
			install_hook(rva::bow_item_update, hk_bow_update,
				reinterpret_cast<void**>(&o_bow_update), "BowItem.Update");
			install_hook(rva::bow_item_shoot_arrow, hk_bow_shoot_arrow,
				reinterpret_cast<void**>(&o_bow_shoot_arrow), "BowItem.ShootArrow");
			install_hook(rva_bow_press_fire, hk_bow_press_fire,
				reinterpret_cast<void**>(&o_bow_press_fire), "BowItem.PressFire");
			install_hook(rva_bow_release_fire, hk_bow_release_fire,
				reinterpret_cast<void**>(&o_bow_release_fire), "BowItem.ReleaseFire");
		}

		void on_disable() override
		{
			m_has_shot = false;
			m_last_shot_ms = 0;
			m_bow_shot_fired = false;
			m_bow_release_pending = false;
		}

		void on_shutdown() override
		{
			if (g_rapid == this) g_rapid = nullptr;
			o_pull_trigger = nullptr;
			o_get_fire_pressed = nullptr;
			o_bow_update = nullptr;
			o_bow_shoot_arrow = nullptr;
			o_bow_press_fire = nullptr;
			o_bow_release_fire = nullptr;
		}

		void collect_options(std::vector<command_option>& options) override
		{
			options.push_back(float_slider_option("Min Interval", &m_interval, 0.05f, 1.0f, "%.2f s"));
		}

		const char* hint() const override
		{
			return "spawns a native bullet toward the crosshair every interval while the trigger is held, without weapon animation or consuming the clip";
		}

		bool can_fire_now()
		{
			float interval = m_interval;
			if (!std::isfinite(interval) || interval < 0.01f) interval = 0.01f;
			if (interval > 10.0f) interval = 10.0f;

			const ULONGLONG now = GetTickCount64();
			const ULONGLONG interval_ms = static_cast<ULONGLONG>(interval * 1000.0f);
			if (m_has_shot && now - m_last_shot_ms < interval_ms) return false;
			m_has_shot = true;
			m_last_shot_ms = now;
			return true;
		}

		void mark_bow_shot_fired() { m_bow_shot_fired = true; }
		bool bow_shot_fired() const { return m_bow_shot_fired; }
		void reset_bow_shot_fired() { m_bow_shot_fired = false; }
		void mark_bow_release_pending() { m_bow_release_pending = true; }
		bool bow_release_pending() const { return m_bow_release_pending; }
		void clear_bow_release_pending() { m_bow_release_pending = false; }

	private:
		float m_interval = 0.15f;
		ULONGLONG m_last_shot_ms = 0;
		bool m_has_shot = false;
		bool m_bow_shot_fired = false;
		bool m_bow_release_pending = false;
	};

	bool read_camera_pose(const fire_target& target, Vector3& position, Quaternion& rotation)
	{
		void* camera = read_ptr(reinterpret_cast<uintptr_t>(target.fps_camera), offsets::camera_in_fps);
		void* camera_transform = camera ? get_transform(camera) : nullptr;
		if (!camera_transform) return false;
		rotation = get_rotation(camera_transform);
		position = get_position(camera_transform);
		return true;
	}

	void __fastcall hk_pull_trigger(void* self, void* method)
	{
		hook_scope scope;
		rapid_fire* feature = g_rapid;
		if (feature && feature->is_enabled())
		{
			fire_target target;
			if (resolve_fire_target(self, target))
			{
				if (target.kind == projectile_kind::flare)
				{
					if (can_spawn_native_flare())
					{
						alignas(16) Vector3 position{};
						alignas(16) Quaternion rotation{};
						if (read_camera_pose(target, position, rotation) && feature->can_fire_now())
							spawn_native_flare(target, position, rotation);
						return;
					}
				}
				else if (target.kind == projectile_kind::bullet && can_spawn_native_bullet())
				{
					if (feature->can_fire_now())
					{
						alignas(16) Vector3 position{};
						alignas(16) Quaternion rotation{};
						if (read_camera_pose(target, position, rotation))
							spawn_native_bullet(target, position, rotation, true);
					}
					return;
				}
			}
		}
		if (o_pull_trigger) o_pull_trigger(self, method);
	}

	bool __fastcall hk_get_fire_pressed(void* context, void* method)
	{
		hook_scope scope;
		if (o_get_fire_pressed && o_get_fire_pressed(context, method)) return true;

		rapid_fire* feature = g_rapid;
		if (!feature || !feature->is_enabled()) return false;
		if (reinterpret_cast<uintptr_t>(_ReturnAddress()) !=
			g_game_assembly_base + rva_process_fire_action_return) return false;

		fire_target target;
		if (!resolve_fire_target(fps_player(), target)) return false;
		if (target.kind == projectile_kind::flare)
		{
			if (!can_spawn_native_flare()) return false;
		}
		else if (target.kind == projectile_kind::bullet)
		{
			if (!can_spawn_native_bullet()) return false;
		}
		else
		{
			return false;
		}
		return is_fire_button_held();
	}

	void __fastcall hk_bow_update(void* self, void* method)
	{
		if (o_bow_update) o_bow_update(self, method);
		hook_scope scope;
		rapid_fire* feature = g_rapid;
		if (!feature || !self) return;
		const uintptr_t bow = reinterpret_cast<uintptr_t>(self);
		if (feature->bow_release_pending())
		{
			feature->clear_bow_release_pending();
			write_int(bow, offsets::bow_state, 1);
		}
		const int state = read_int(bow, offsets::bow_state);
		if (state != 3)
		{
			feature->reset_bow_shot_fired();
			return;
		}
		if (!feature->is_enabled() || !can_spawn_native_arrow()) return;
		void* gear_arrow = read_ptr(bow, offsets::bow_gear_arrow);
		if (!gear_arrow || !is_fire_button_held()) return;
		if (!feature->can_fire_now()) return;
		if (spawn_native_arrow(self, gear_arrow))
			feature->mark_bow_shot_fired();
	}

	void __fastcall hk_bow_shoot_arrow(void* self, void* method)
	{
		hook_scope scope;
		rapid_fire* feature = g_rapid;
		if (feature && feature->is_enabled() && self && can_spawn_native_arrow())
		{
			void* gear_arrow = read_ptr(reinterpret_cast<uintptr_t>(self), offsets::bow_gear_arrow);
			if (gear_arrow)
			{
				if (feature->bow_shot_fired())
				{
					feature->reset_bow_shot_fired();
					feature->mark_bow_release_pending();
					return;
				}
				if (spawn_native_arrow(self, gear_arrow))
				{
					feature->reset_bow_shot_fired();
					feature->mark_bow_release_pending();
					return;
				}
			}
		}
		if (feature) feature->reset_bow_shot_fired();
		if (o_bow_shoot_arrow) o_bow_shoot_arrow(self, method);
	}

	void __fastcall hk_bow_press_fire(void* self, void* method)
	{
		hook_scope scope;
		rapid_fire* feature = g_rapid;
		if (feature && feature->is_enabled() && self)
		{
			const uintptr_t bow = reinterpret_cast<uintptr_t>(self);
			if (read_int(bow, offsets::bow_state) == 1 && read_ptr(bow, offsets::bow_gear_arrow))
			{
				write_int(bow, offsets::bow_state, 3);
				return;
			}
		}
		if (o_bow_press_fire) o_bow_press_fire(self, method);
	}

	void __fastcall hk_bow_release_fire(void* self, void* method)
	{
		hook_scope scope;
		rapid_fire* feature = g_rapid;
		if (feature && feature->is_enabled() && self)
		{
			const uintptr_t bow = reinterpret_cast<uintptr_t>(self);
			if (read_int(bow, offsets::bow_state) == 3)
			{
				feature->reset_bow_shot_fired();
				feature->clear_bow_release_pending();
				write_int(bow, offsets::bow_state, 1);
				return;
			}
		}
		if (feature) feature->reset_bow_shot_fired();
		if (o_bow_release_fire) o_bow_release_fire(self, method);
	}

	class gun_damage : public command
	{
	public:
		bool restores_writes() const override { return true; }

		gun_damage() : command("Weapons", "Gun Damage") {}

		void on_tick() override
		{
			for_each_gun([&](void* gun)
				{
					write_float(reinterpret_cast<uintptr_t>(gun), offsets::gun_damage_hp, m_damage);
				});
		}

		void collect_options(std::vector<command_option>& options) override
		{
			options.push_back(float_slider_option("Damage", &m_damage, 1.0f, 1000.0f, "%.0f"));
		}

		const char* hint() const override { return "overrides every loaded firearm's damage with the slider value"; }

	private:
		float m_damage = 100.0f;
	};

	class gun_accuracy : public command
	{
	public:
		bool restores_writes() const override { return true; }

		gun_accuracy() : command("Weapons", "Gun Accuracy Range") {}

		void on_tick() override
		{
			for_each_gun([&](void* gun)
				{
					write_float(reinterpret_cast<uintptr_t>(gun), offsets::gun_accuracy_range, m_range);
				});
		}

		void collect_options(std::vector<command_option>& options) override
		{
			options.push_back(float_slider_option("Effective Range", &m_range, 1.0f, 1000.0f, "%.0f m"));
		}

		const char* hint() const override { return "overrides the effective range of every loaded firearm with the slider value"; }

	private:
		float m_range = 200.0f;
	};

	REGISTER_COMMAND(no_recoil)
	REGISTER_COMMAND(no_sway)
	REGISTER_COMMAND(no_jam)
	REGISTER_COMMAND(infinite_clip)
	REGISTER_COMMAND(rapid_fire)
	REGISTER_COMMAND(gun_damage)
	REGISTER_COMMAND(gun_accuracy)
}

namespace weapon_projectile
{
	int spawn_overhead(const Vector3& target_position, float height)
	{
		fire_target target;
		if (!resolve_fire_target(fps_player(), target)) return 0;

		alignas(16) Vector3 position{ target_position.x, target_position.y + height, target_position.z };
		constexpr float half_sqrt_two = 0.70710678f;
		alignas(16) Quaternion rotation{ half_sqrt_two, 0.0f, 0.0f, half_sqrt_two };
		switch (target.kind)
		{
		case projectile_kind::bullet:
			return can_spawn_native_bullet() && spawn_native_bullet(target, position, rotation, false) ? 1 : 0;
		case projectile_kind::flare:
			return spawn_native_flare(target, position, rotation) ? 2 : 0;
		case projectile_kind::bow:
			return spawn_native_arrow_at(target.bow, target.gear_arrow, position, rotation) != nullptr ? 3 : 0;
		default:
			return 0;
		}
	}
}
