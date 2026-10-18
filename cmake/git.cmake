# Bakes the commit into the binary as real constants. Kept out of CMakeLists so
# that file stays about the build, and generated into a single .cpp so a new
# commit only recompiles that one translation unit.

find_package(Git QUIET)

if (Git_FOUND)
  # --always falls back to a hash outside a repository, --dirty appends the
  # marker when the worktree has uncommitted changes.
  execute_process(COMMAND "${GIT_EXECUTABLE}" describe --match=NeVeRmAtCh --always --abbrev=7 --dirty
                  WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
                  OUTPUT_VARIABLE GIT_SHA1
                  ERROR_QUIET OUTPUT_STRIP_TRAILING_WHITESPACE)

  execute_process(COMMAND "${GIT_EXECUTABLE}" log -1 --format=%ad --date=short
                  WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
                  OUTPUT_VARIABLE GIT_DATE
                  ERROR_QUIET OUTPUT_STRIP_TRAILING_WHITESPACE)

  execute_process(COMMAND "${GIT_EXECUTABLE}" log -1 --format=%s
                  WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
                  OUTPUT_VARIABLE GIT_SUBJECT
                  ERROR_QUIET OUTPUT_STRIP_TRAILING_WHITESPACE)

  execute_process(COMMAND "${GIT_EXECUTABLE}" branch --show-current
                  WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
                  OUTPUT_VARIABLE GIT_BRANCH
                  ERROR_QUIET OUTPUT_STRIP_TRAILING_WHITESPACE)

  # A commit subject can contain quotes, which would break the string literal.
  string(REPLACE "\"" "\\\"" GIT_SUBJECT "${GIT_SUBJECT}")
endif()

foreach (entry GIT_SHA1 GIT_DATE GIT_SUBJECT GIT_BRANCH)
  if (NOT ${entry})
    set(${entry} "unknown")
  endif()
endforeach()

configure_file("${CMAKE_SOURCE_DIR}/src/version.cpp.in" "${CMAKE_SOURCE_DIR}/src/version.cpp" @ONLY)
