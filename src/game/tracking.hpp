#pragma once

#include "game/object_list.hpp"

namespace tracking
{
	const object_list<void*>& ai_list();
	const object_list<void*>& gear_list();

	void install();
	void shutdown();
	bool sync_existing();
}
