#include "stdafx.hpp"
#include "game/camera.hpp"

camera_state g_camera;

bool is_unity_object_alive(void* object)
{
	return object && read_ptr(reinterpret_cast<uintptr_t>(object), offsets::unity_object_cached_ptr) != nullptr;
}

bool read_camera_state(void* fps_camera, camera_state& out)
{
	out.valid = false;
	if (!g_game_ready || !is_unity_object_alive(fps_camera)) return false;

	void* camera_obj = read_ptr(reinterpret_cast<uintptr_t>(fps_camera), offsets::camera_in_fps);
	if (!is_unity_object_alive(camera_obj)) return false;

	void* transform = get_transform(camera_obj);
	if (!is_unity_object_alive(transform)) return false;

	out.position = get_position(transform);
	out.rotation = get_rotation(transform);
	out.valid = true;
	return true;
}

void camera_state::update()
{
	valid = false;
	if (!g_game_ready || !get_vp_fps_camera) return;
	read_camera_state(get_vp_fps_camera(nullptr), *this);
}

void* get_game_camera()
{
	if (!g_game_ready || !get_vp_fps_camera) return nullptr;
	void* fps_camera = get_vp_fps_camera(nullptr);
	if (!is_unity_object_alive(fps_camera)) return nullptr;
	void* camera_obj = read_ptr(reinterpret_cast<uintptr_t>(fps_camera), offsets::camera_in_fps);
	return is_unity_object_alive(camera_obj) ? camera_obj : nullptr;
}
