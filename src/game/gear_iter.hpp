#pragma once

#include "game/abi.hpp"
#include "game/tracking.hpp"
#include "game/static_list.hpp"

// Runs func on each tracked gear item that exposes the given subcomponent
// field (see offsets::GearXxx).
template<typename F>
inline void for_each_gear_subcomponent(uintptr_t field_offset, F&& func)
{
	if (for_each_static_list("GearManager", "m_Gear", [&](void* gi)
		{
			if (!gi) return;
			void* component = read_ptr(reinterpret_cast<uintptr_t>(gi), field_offset);
			if (component) func(component);
		}))
	{
		return;
	}

	tracking::gear_list().for_each([&](void* gi)
		{
			if (!gi) return;
			void* component = read_ptr(reinterpret_cast<uintptr_t>(gi), field_offset);
			if (component) func(component);
		});
}
