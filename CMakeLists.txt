cmake_minimum_required(VERSION 3.20)

# Allow dependencies that still declare an old cmake_minimum_required.
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

project(tld CXX)

# Merging sources into fewer translation units. Measured on this machine it is
# not a win at the current size (the PCH already dominates), so it is off by
# default; flip it on once the source count grows.
option(TLD_UNITY_BUILD "Compile the target as a unity build" OFF)

if (NOT MSVC)
  # A MinGW style cross build (the CI zig job) is allowed, anything else is not:
  # the target is a 64 bit Windows DLL loaded into an MSVC built game.
  if (NOT CMAKE_SYSTEM_NAME STREQUAL "Windows")
    message(FATAL_ERROR "tld targets The Long Dark (x64 Windows).")
  endif()
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SRC_DIR "${PROJECT_SOURCE_DIR}/src")

# Dependencies are fetched into the CMake binary dir (sln/_deps) and are
# intentionally not committed to the repository.
include(cmake/imgui.cmake)
include(cmake/minhook.cmake)
include(cmake/json.cmake)

# CONFIGURE_DEPENDS re-runs the glob at build time, so a newly added feature
# file is picked up without touching any project file.
file(GLOB_RECURSE SRC_MAIN CONFIGURE_DEPENDS
    "${SRC_DIR}/*.h"
    "${SRC_DIR}/*.hpp"
    "${SRC_DIR}/*.cpp"
)

list(LENGTH SRC_MAIN SRC_COUNT)
message(STATUS "tld sources: ${SRC_COUNT}")

add_library(tld MODULE ${SRC_MAIN})

# The build identity (commit/branch/date/dirty) is generated into the binary dir
# on every build; version.cmake only rewrites the header when it changed.
set(VERSION_HEADER "${CMAKE_BINARY_DIR}/generated/version.hpp")
add_custom_target(tld_version ALL
    COMMAND "${CMAKE_COMMAND}" -D "SRC=${PROJECT_SOURCE_DIR}" -D "OUT=${VERSION_HEADER}"
            -P "${PROJECT_SOURCE_DIR}/cmake/version.cmake"
    COMMENT "Embedding the build identity"
    VERBATIM)
add_dependencies(tld tld_version)

if (TLD_UNITY_BUILD)
  set_target_properties(tld PROPERTIES UNITY_BUILD ON)
endif()

target_include_directories(tld PRIVATE
    "${SRC_DIR}"
    "${CMAKE_BINARY_DIR}/generated"
    "${imgui_SOURCE_DIR}"
)

target_precompile_headers(tld PRIVATE "${SRC_DIR}/pch.h")

target_compile_definitions(tld PRIVATE
    _WINDOWS
    _USRDLL
    TLD_EXPORTS
    NOMINMAX
    _CRT_SECURE_NO_WARNINGS
)

target_compile_options(tld PRIVATE
    $<$<COMPILE_LANG_AND_ID:CXX,MSVC>:/permissive-;/utf-8;/MP;/bigobj;/W3;/WX>
    # The cross toolchain gets no -Werror yet: it surfaces warnings that have not
    # been burned down, and they cannot be enumerated without a CI run.
    $<$<COMPILE_LANG_AND_ID:CXX,GNU,Clang>:-Wall>
)

# winmm/psapi/d3d11/d3dcompiler/dxgi are already pulled in by
# '#pragma comment(lib, ...)' in pch.h for MSVC; declaring them here keeps the
# link line explicit and toolchain independent.
target_link_libraries(tld PRIVATE
    imgui
    minhook
    nlohmann_json::nlohmann_json
    winhttp
    winmm
    psapi
    d3d11
    d3dcompiler
    dxgi
)

set_property(GLOBAL PROPERTY USE_FOLDERS ON)
source_group(TREE "${SRC_DIR}" PREFIX "src" FILES ${SRC_MAIN})
