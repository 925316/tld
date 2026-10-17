#include "pch.h"
#include "core/camera.h"

CameraState g_camera;

void CameraState::update()
{
	if (!g_gameReady)
	{
		valid = false;
		return;
	}

	void* fps_camera = get_vp_fps_camera(nullptr);
	if (!fps_camera) { valid = false; return; }

	void* camera_obj = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(fps_camera) + offsets::camera_in_fps);
	if (!camera_obj) { valid = false; return; }

	void* transform = GetTransform(camera_obj);
	if (!transform) { valid = false; return; }

	position = GetPosition(transform);
	rotation = GetRotation(transform);
	valid = true;
}
