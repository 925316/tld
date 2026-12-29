if(NOT DEFINED INPUT OR NOT DEFINED OUTPUT)
  message(FATAL_ERROR "embed_translations.cmake requires -DINPUT=<json> and -DOUTPUT=<cpp>")
endif()

if(NOT EXISTS "${INPUT}")
  message(FATAL_ERROR "translation source does not exist: ${INPUT}")
endif()

# A byte array instead of a string literal: the merged json can outgrow
# MSVC's string literal limit, and no delimiter has to be escaped.
file(READ "${INPUT}" hex HEX)
string(LENGTH "${hex}" hex_length)
math(EXPR byte_count "${hex_length} / 2")

set(bytes "")
set(column 0)
set(index 0)
while(index LESS byte_count)
  math(EXPR offset "${index} * 2")
  string(SUBSTRING "${hex}" ${offset} 2 byte)
  string(APPEND bytes "0x${byte}, ")
  math(EXPR column "${column} + 1")
  if(column EQUAL 16)
    string(APPEND bytes "\n\t\t\t")
    set(column 0)
  endif()
  math(EXPR index "${index} + 1")
endwhile()
string(APPEND bytes "0x00,")

get_filename_component(output_directory "${OUTPUT}" DIRECTORY)
file(MAKE_DIRECTORY "${output_directory}")

file(WRITE "${OUTPUT}"
"#include \"stdafx.hpp\"\n"
"\n"
"namespace services::translation::detail\n"
"{\n"
"\tconst char* builtin_zh_hans_json()\n"
"\t{\n"
"\t\tstatic const unsigned char json[] = {\n"
"\t\t\t${bytes}\n"
"\t\t};\n"
"\t\treturn reinterpret_cast<const char*>(json);\n"
"\t}\n"
"}\n")
