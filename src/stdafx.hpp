#pragma once

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#define _CRT_SECURE_NO_WARNINGS

#include <windows.h>
#include <Psapi.h>
#include <thread>

#include <sstream>
#include <iostream>
#include <iomanip>

#include <vector>
#include <string>
#include <cmath>
#include <cstring>
#include <functional>
#include <map>
#include <set>
#include <mutex>
#include <algorithm>

#pragma comment(lib, "winhttp.lib")
#pragma comment(lib, "winmm.lib")
#pragma comment(lib, "psapi.lib")

#include <d3d11.h>
#include <imgui.h>
#include <backends/imgui_impl_win32.h>
#include <backends/imgui_impl_dx11.h>

#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "d3dcompiler.lib")
#pragma comment(lib, "dxgi.lib")

#include <MinHook.h>
