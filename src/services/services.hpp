#pragma once

// Standalone, always-on subsystems. Unlike commands they have no menu entry of
// their own and no enabled flag; they just get ticked every frame.
namespace services
{
	void tick();
	void shutdown();
}
