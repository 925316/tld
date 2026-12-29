if(NOT DEFINED DLL OR NOT DEFINED OUT)
  message(FATAL_ERROR "embed_payload.cmake requires DLL and OUT")
endif()

if(NOT EXISTS "${DLL}")
  message(FATAL_ERROR "payload DLL does not exist: ${DLL}")
endif()

file(TO_NATIVE_PATH "${DLL}" native_path)
string(REPLACE "\\" "\\\\" escaped_path "${native_path}")
file(WRITE "${OUT}" "101 RCDATA \"${escaped_path}\"\n")
