#pragma once

#include "core/game.h"

struct CameraState
{
	Vector3 position{};
	Quaternion rotation{};
	bool valid = false;

	void update();
	Vector3 Forward() const { return quaternion_forward(rotation); }
};

extern CameraState g_camera;
