#pragma once

#include "core/object_list.h"

namespace tracking
{
	const ObjectList<void*>& ai_list();
	const ObjectList<void*>& gear_list();

	void install();
}
