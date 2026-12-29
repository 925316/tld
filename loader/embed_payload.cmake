if(NOT DEFINED DLL OR NOT DEFINED SHELLCODE OR NOT DEFINED OUT)
  message(FATAL_ERROR "embed_payload.cmake requires DLL, SHELLCODE and OUT")
endif()

if(NOT EXISTS "${DLL}")
  message(FATAL_ERROR "payload DLL does not exist: ${DLL}")
endif()

if(NOT EXISTS "${SHELLCODE}")
  message(FATAL_ERROR "shellcode image does not exist: ${SHELLCODE}")
endif()

file(TO_NATIVE_PATH "${DLL}" native_dll)
file(TO_NATIVE_PATH "${SHELLCODE}" native_shellcode)
string(REPLACE "\\" "\\\\" escaped_dll "${native_dll}")
string(REPLACE "\\" "\\\\" escaped_shellcode "${native_shellcode}")
file(WRITE "${OUT}"
  "101 RCDATA \"${escaped_dll}\"\n"
  "102 RCDATA \"${escaped_shellcode}\"\n"
)
