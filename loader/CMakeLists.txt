enable_language(C)
enable_language(RC)

set(payload_rc "${CMAKE_CURRENT_BINARY_DIR}/tld_payload_$<CONFIG>.rc")

add_custom_command(
    OUTPUT "${payload_rc}"
    COMMAND "${CMAKE_COMMAND}"
        "-DDLL=$<TARGET_FILE:tld>"
        "-DOUT=${payload_rc}"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/embed_payload.cmake"
    DEPENDS "$<TARGET_FILE:tld>" "${CMAKE_CURRENT_SOURCE_DIR}/embed_payload.cmake"
    COMMENT "Embedding tld.dll payload for $<CONFIG>"
    VERBATIM
)

add_executable(tld_shellcode shellcode.c)
target_compile_options(tld_shellcode PRIVATE
    $<$<COMPILE_LANG_AND_ID:C,MSVC>:/GS-;/GR-;/Zl;/Oi-;/W3;/WX;/utf-8>
)
target_link_options(tld_shellcode PRIVATE
    $<$<LINK_LANG_AND_ID:C,MSVC>:/NODEFAULTLIB;/ENTRY:tld_shellcode_entry;/SUBSYSTEM:WINDOWS;/INCREMENTAL:NO;/FIXED:NO;/DYNAMICBASE;/OPT:REF;/OPT:ICF;/MANIFEST:NO>
)

add_executable(tld_shellcode_tool shellcode_tool.cpp)
target_compile_options(tld_shellcode_tool PRIVATE
    $<$<COMPILE_LANG_AND_ID:CXX,MSVC>:/permissive-;/utf-8;/MP;/W3;/WX>
)

set(shellcode_generated_dir "${CMAKE_CURRENT_BINARY_DIR}/generated/$<CONFIG>")
set(shellcode_blob_source "${shellcode_generated_dir}/tld_shellcode_blob.cpp")
set(shellcode_blob_header "${shellcode_generated_dir}/tld_shellcode_blob.hpp")

add_custom_command(
    OUTPUT "${shellcode_blob_source}" "${shellcode_blob_header}"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${shellcode_generated_dir}"
    COMMAND "$<TARGET_FILE:tld_shellcode_tool>" "$<TARGET_FILE:tld_shellcode>" "${shellcode_blob_source}" "${shellcode_blob_header}"
    DEPENDS tld_shellcode_tool tld_shellcode
    COMMENT "Generating embedded shellcode blob for $<CONFIG>"
    VERBATIM
)

add_executable(tld_loader main.cpp "${payload_rc}" "${shellcode_blob_source}")
add_dependencies(tld_loader tld tld_shellcode_tool tld_shellcode)
target_include_directories(tld_loader PRIVATE "${shellcode_generated_dir}")
set_target_properties(tld_loader PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
    PDB_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
)

target_compile_options(tld_loader PRIVATE
    $<$<COMPILE_LANG_AND_ID:CXX,MSVC>:/permissive-;/utf-8;/MP;/W3;/WX>
)

target_link_libraries(tld_loader PRIVATE user32 advapi32)
