#pragma once

#include <cstdint>

class hook_scope
{
public:
	hook_scope();
	~hook_scope();

	hook_scope(const hook_scope&) = delete;
	hook_scope& operator=(const hook_scope&) = delete;
};

bool initialize_hooks();
bool install_hook(uintptr_t rva, void* detour, void** original, const char* label);
bool install_hook_at(void* target, void* detour, void** original, const char* label);

template <typename Detour>
bool install_hook_at(void* target, Detour detour, void** original, const char* label)
{
	return install_hook_at(target, reinterpret_cast<void*>(detour), original, label);
}

template <typename Detour>
bool install_hook(uintptr_t rva, Detour detour, void** original, const char* label)
{
	return install_hook(rva, reinterpret_cast<void*>(detour), original, label);
}

void shutdown_hooks();
