#include "stdafx.hpp"
#include "services/services.hpp"

#include "services/hotkeys.hpp"

void services::tick()
{
	hotkeys::update();
}
