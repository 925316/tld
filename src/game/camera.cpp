#include "stdafx.hpp"
#include "game/camera.hpp"

camera_state g_camera;

void camera_state::update()
{
	if (!g_game_ready)
	{
		valid = false;
		return;
	}

	void* fps_camera = get_vp_fps_camera(nullptr);
	if (!fps_camera) { valid = false; return; }

	void* camera_obj = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(fps_camera) + offsets::camera_in_fps);
	if (!camera_obj) { valid = false; return; }

	void* transform = get_transform(camera_obj);
	if (!transform) { valid = false; return; }

	position = get_position(transform);
	rotation = get_rotation(transform);
	valid = true;
}
