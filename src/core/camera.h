#pragma once

#include "core/game.h"

struct camera_state
{
	Vector3 position{};
	Quaternion rotation{};
	bool valid = false;

	void update();
	Vector3 Forward() const { return quaternion_forward(rotation); }
};

extern camera_state g_camera;
