#include "stdafx.hpp"
#include "services/services.hpp"

#include "services/hotkeys.hpp"
#include "services/translation.hpp"

void services::tick()
{
	hotkeys::update();
}

void services::shutdown()
{
	hotkeys::reset();
	translation::shutdown();
}
