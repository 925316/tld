#pragma once

bool install_hook(uintptr_t rva, void* detour, void** original, const char* label);
