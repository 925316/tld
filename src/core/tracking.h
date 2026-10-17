#pragma once

#include "core/object_list.h"

namespace tracking
{
	const object_list<void*>& ai_list();
	const object_list<void*>& gear_list();

	void install();
}
