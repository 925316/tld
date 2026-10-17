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

extern camera_state g_camera;
