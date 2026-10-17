#include "pch.h"
#include "backend/command.hpp"

namespace
{
	std::vector<Feature*>& Features()
	{
		static std::vector<Feature*> instance;
		return instance;
	}
}

Feature::Feature(const char* category, const char* name, int toggleKey)
	: m_category(category)
	, m_name(name)
	, m_toggleKey(toggleKey)
{
}

FeatureRegistrar::FeatureRegistrar(Feature* feature)
{
	Features().push_back(feature);
}

void Feature::PollToggleKey()
{
	if (m_toggleKey == 0) return;

	bool down = (GetAsyncKeyState(m_toggleKey) & 0x8000) != 0;
	if (down && !m_keyWasDown)
	{
		enabled = !enabled;
	}
	m_keyWasDown = down;
}

namespace FeatureRegistry
{
	void Startup(uintptr_t gameAssemblyBase)
	{
		for (Feature* feature : Features())
		{
			feature->OnStartup(gameAssemblyBase);
		}
	}

	void Tick()
	{
		for (Feature* feature : Features())
		{
			bool wasEnabled = feature->enabled;
			feature->PollToggleKey();

			if (!wasEnabled && feature->enabled) feature->OnEnable();
			if (wasEnabled && !feature->enabled) feature->OnDisable();

			if (feature->enabled)
			{
				feature->OnTick();
			}
		}
	}

	const std::vector<Feature*>& Commands()
	{
		return Features();
	}
}
