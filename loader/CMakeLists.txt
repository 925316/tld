enable_language(C)
enable_language(RC)

add_executable(tld_shellcode shellcode.c)
if (MSVC)
    target_compile_options(tld_shellcode PRIVATE /GS- /GR- /Zl /Oi- /W3 /WX /utf-8)
    target_link_options(tld_shellcode PRIVATE
        /NODEFAULTLIB /ENTRY:tld_shellcode_entry /SUBSYSTEM:WINDOWS
        /INCREMENTAL:NO /FIXED:NO /DYNAMICBASE /OPT:REF /OPT:ICF /MANIFEST:NO
    )
endif()

set(payload_rc "${CMAKE_CURRENT_BINARY_DIR}/tld_payload_$<CONFIG>.rc")

add_custom_command(
    OUTPUT "${payload_rc}"
    COMMAND "${CMAKE_COMMAND}"
        "-DDLL=$<TARGET_FILE:tld>"
        "-DSHELLCODE=$<TARGET_FILE:tld_shellcode>"
        "-DOUT=${payload_rc}"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/embed_payload.cmake"
    DEPENDS "$<TARGET_FILE:tld>" "$<TARGET_FILE:tld_shellcode>" "${CMAKE_CURRENT_SOURCE_DIR}/embed_payload.cmake"
    COMMENT "Embedding tld.dll and shellcode payloads for $<CONFIG>"
    VERBATIM
)

add_executable(tld_loader main.cpp shellcode_image.cpp shellcode_image.hpp "${payload_rc}")
add_dependencies(tld_loader tld tld_shellcode)
set_target_properties(tld_loader PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
    PDB_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
)

if (MSVC)
    target_compile_options(tld_loader PRIVATE /utf-8 /W3 /WX)
    if (CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
        target_compile_options(tld_loader PRIVATE /permissive- /MP)
    endif()
endif()

target_link_libraries(tld_loader PRIVATE user32 advapi32)
