#pragma once

#include "game/abi.hpp"

struct camera_state
{
	Vector3 position{};
	Quaternion rotation{};
	bool valid = false;

	void update();
	Vector3 forward() const { return quaternion_forward(rotation); }
};

bool read_camera_state(void* fps_camera, camera_state& out);
bool is_unity_object_alive(void* object);
void* get_game_camera();

extern camera_state g_camera;
