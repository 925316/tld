#pragma once

#include "game/abi.hpp"

namespace weapon_projectile
{
	// Returns 0 on failure, 1 for a bullet, 2 for a flare and 3 for an arrow.
	int spawn_overhead(const Vector3& target_position, float height);
}
