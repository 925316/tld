include(FetchContent)

# MinHook publishes no releases, so this is master at the time of writing.
message(STATUS "minhook")
FetchContent_Declare(minhook
    GIT_REPOSITORY https://github.com/TsudaKageyu/minhook.git
    GIT_TAG        8af6b4acae5a9388fd742b56fa79ece89d96f823
)
FetchContent_MakeAvailable(minhook)
