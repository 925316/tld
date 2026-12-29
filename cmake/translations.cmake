# Embeds docs/languages/zh-Hans.json into tld as the built-in Chinese table.
# The json stays the single source of truth: the custom command reruns whenever
# the file changes, so the DLL always carries the current working tree copy.

set(TLD_BUILTIN_TRANSLATIONS_SOURCE "${CMAKE_CURRENT_BINARY_DIR}/generated/builtin_translations.cpp")
set(TLD_BUILTIN_TRANSLATIONS_JSON "${PROJECT_SOURCE_DIR}/docs/languages/zh-Hans.json")
set(TLD_EMBED_TRANSLATIONS_SCRIPT "${PROJECT_SOURCE_DIR}/cmake/embed_translations.cmake")

add_custom_command(
    OUTPUT "${TLD_BUILTIN_TRANSLATIONS_SOURCE}"
    COMMAND "${CMAKE_COMMAND}"
        "-DINPUT=${TLD_BUILTIN_TRANSLATIONS_JSON}"
        "-DOUTPUT=${TLD_BUILTIN_TRANSLATIONS_SOURCE}"
        -P "${TLD_EMBED_TRANSLATIONS_SCRIPT}"
    DEPENDS "${TLD_BUILTIN_TRANSLATIONS_JSON}" "${TLD_EMBED_TRANSLATIONS_SCRIPT}"
    COMMENT "Embedding built-in translations into tld"
    VERBATIM
)
