cmake_minimum_required(VERSION 3.20)

# Dependencies that still declare an old cmake_minimum_required.
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

# The DLL is loaded into a process built by another toolchain, so it links its own
# runtime rather than expecting the game to provide a matching vcruntime.
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

project(tld CXX)

# Merging sources into fewer translation units. Measured on this machine it is
# not a win at the current size, so it is off by default.
option(TLD_UNITY_BUILD "Compile the target as a unity build" OFF)

# The target is a 64 bit Windows DLL loaded into an MSVC built game. A MinGW
# style cross build (the CI job) is allowed, anything else is not.
if (NOT MSVC AND NOT CMAKE_SYSTEM_NAME STREQUAL "Windows")
  message(FATAL_ERROR "tld targets The Long Dark (x64 Windows).")
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Everything else the build needs - the feature macros and the system libraries -
# is set in src/stdafx.hpp. The commit only exists in git, so cmake/git.cmake
# generates it into src/version.cpp.
include(cmake/git.cmake)

include(cmake/imgui.cmake)
include(cmake/minhook.cmake)
include(cmake/json.cmake)
include(cmake/translations.cmake)

# CONFIGURE_DEPENDS re-runs the glob at build time, so a new source file is
# picked up without touching this file.
file(GLOB_RECURSE SRC_MAIN CONFIGURE_DEPENDS
    "${PROJECT_SOURCE_DIR}/src/*.h"
    "${PROJECT_SOURCE_DIR}/src/*.hpp"
    "${PROJECT_SOURCE_DIR}/src/*.cpp"
)

list(LENGTH SRC_MAIN SRC_COUNT)
message(STATUS "tld sources: ${SRC_COUNT}")

# Two sources with the same file name would compile into one object file and
# MSB8027 would stop the build, so the object keeps the folder it came from.
foreach (source ${SRC_MAIN})
  get_filename_component(extension "${source}" EXT)
  if (NOT extension STREQUAL ".cpp")
    continue()
  endif()

  file(RELATIVE_PATH relative "${PROJECT_SOURCE_DIR}/src" "${source}")
  get_filename_component(folder "${relative}" DIRECTORY)
  get_filename_component(name "${source}" NAME_WE)

  if (folder)
    set_source_files_properties("${source}" PROPERTIES OBJECT_NAME "${folder}/${name}")
  endif()
endforeach()

add_library(tld MODULE ${SRC_MAIN} ${TLD_BUILTIN_TRANSLATIONS_SOURCE})

if (TLD_UNITY_BUILD)
  set_target_properties(tld PROPERTIES UNITY_BUILD ON)
endif()

# Dear ImGui's include directories arrive through the linked imgui target.
target_include_directories(tld PRIVATE "${PROJECT_SOURCE_DIR}/src")

target_precompile_headers(tld PRIVATE "${PROJECT_SOURCE_DIR}/src/stdafx.hpp")

target_compile_options(tld PRIVATE
    $<$<COMPILE_LANG_AND_ID:CXX,MSVC>:/permissive-;/utf-8;/MP;/bigobj;/W3;/WX>
    # The cross toolchain gets no -Werror yet: it surfaces warnings that have not
    # been burned down, and they cannot be enumerated without a CI run.
    $<$<COMPILE_LANG_AND_ID:CXX,GNU,Clang>:-Wall>
)

target_link_libraries(tld PRIVATE
    imgui
    minhook
    nlohmann_json::nlohmann_json
)

# The system libraries come from '#pragma comment(lib, ...)' in stdafx.hpp, which the
# cross toolchain does not understand.
if (NOT MSVC)
  target_link_libraries(tld PRIVATE winhttp winmm psapi d3d11 d3dcompiler dxgi)
endif()

# Gives the project's own sources a folder tree in the Visual Studio solution
# explorer instead of one flat list.
set_property(GLOBAL PROPERTY USE_FOLDERS ON)
source_group(TREE "${PROJECT_SOURCE_DIR}/src" PREFIX "src" FILES ${SRC_MAIN})

if (MSVC AND WIN32 AND CMAKE_SIZEOF_VOID_P EQUAL 8)
  add_subdirectory(loader)
endif()
