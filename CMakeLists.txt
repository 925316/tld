cmake_minimum_required(VERSION 3.20)

# Dependencies that still declare an old cmake_minimum_required.
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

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

# Everything else the build needs - feature macros and the system libraries - is
# set in src/stdafx.hpp. The build identity is the exception: it can only come from
# git, so it is handed to the compiler here.
find_package(Git QUIET)
set(TLD_COMMIT "unknown")
set(TLD_COMMIT_DATE "unknown")
set(TLD_DIRTY 0)

if (Git_FOUND)
  execute_process(COMMAND "${GIT_EXECUTABLE}" rev-parse --short HEAD
                  WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
                  OUTPUT_VARIABLE TLD_COMMIT OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_QUIET)
  execute_process(COMMAND "${GIT_EXECUTABLE}" log -1 --format=%cd --date=short
                  WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
                  OUTPUT_VARIABLE TLD_COMMIT_DATE OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_QUIET)
  execute_process(COMMAND "${GIT_EXECUTABLE}" status --porcelain
                  WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
                  OUTPUT_VARIABLE TLD_WORKTREE OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_QUIET)

  if (TLD_WORKTREE)
    set(TLD_DIRTY 1)
  endif()
  if (TLD_COMMIT STREQUAL "")
    set(TLD_COMMIT "unknown")
  endif()
  if (TLD_COMMIT_DATE STREQUAL "")
    set(TLD_COMMIT_DATE "unknown")
  endif()
endif()

add_compile_definitions(
    TLD_COMMIT="${TLD_COMMIT}"
    TLD_COMMIT_DATE="${TLD_COMMIT_DATE}"
    TLD_DIRTY=${TLD_DIRTY}
)

include(FetchContent)

FetchContent_Declare(imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG        v1.93.0
    GIT_SHALLOW    TRUE
)

# MinHook publishes no releases; this commit is master at the time of writing.
FetchContent_Declare(minhook
    GIT_REPOSITORY https://github.com/TsudaKageyu/minhook.git
    GIT_TAG        8af6b4acae5a9388fd742b56fa79ece89d96f823
)

FetchContent_Declare(json
    URL https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

set(JSON_BuildTests OFF CACHE INTERNAL "")
set(JSON_Install OFF CACHE INTERNAL "")

FetchContent_MakeAvailable(imgui minhook json)

# Dear ImGui ships no CMakeLists.txt, so its target is created here out of the
# renderer core and the two backends this project uses.
if (NOT TARGET imgui)
  set(SRC_IMGUI
      "${imgui_SOURCE_DIR}/imgui.cpp"
      "${imgui_SOURCE_DIR}/imgui_draw.cpp"
      "${imgui_SOURCE_DIR}/imgui_tables.cpp"
      "${imgui_SOURCE_DIR}/imgui_widgets.cpp"
      "${imgui_SOURCE_DIR}/backends/imgui_impl_win32.cpp"
      "${imgui_SOURCE_DIR}/backends/imgui_impl_dx11.cpp"
  )

  add_library(imgui STATIC ${SRC_IMGUI})

  target_include_directories(imgui PUBLIC
      "${imgui_SOURCE_DIR}"
      "${imgui_SOURCE_DIR}/backends"
  )

  target_compile_definitions(imgui PRIVATE
      WIN32_LEAN_AND_MEAN
      NOMINMAX
      _CRT_SECURE_NO_WARNINGS
  )

  source_group(TREE "${imgui_SOURCE_DIR}" PREFIX "imgui" FILES ${SRC_IMGUI})
endif()

# CONFIGURE_DEPENDS re-runs the glob at build time, so a new source file is
# picked up without touching this file.
file(GLOB_RECURSE SRC_MAIN CONFIGURE_DEPENDS
    "${PROJECT_SOURCE_DIR}/src/*.h"
    "${PROJECT_SOURCE_DIR}/src/*.hpp"
    "${PROJECT_SOURCE_DIR}/src/*.cpp"
)

list(LENGTH SRC_MAIN SRC_COUNT)
message(STATUS "tld sources: ${SRC_COUNT}")

add_library(tld MODULE ${SRC_MAIN})

if (TLD_UNITY_BUILD)
  set_target_properties(tld PROPERTIES UNITY_BUILD ON)
endif()

target_include_directories(tld PRIVATE
    "${PROJECT_SOURCE_DIR}/src"
    "${imgui_SOURCE_DIR}"
)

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

set_property(GLOBAL PROPERTY USE_FOLDERS ON)
set_target_properties(imgui minhook PROPERTIES FOLDER "deps")
source_group(TREE "${PROJECT_SOURCE_DIR}/src" PREFIX "src" FILES ${SRC_MAIN})
