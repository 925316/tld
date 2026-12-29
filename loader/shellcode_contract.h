#ifndef TLD_SHELLCODE_CONTRACT_H
#define TLD_SHELLCODE_CONTRACT_H

#if defined(_MSC_VER)
typedef unsigned __int8 tld_u8;
typedef unsigned __int16 tld_u16;
typedef unsigned __int32 tld_u32;
typedef unsigned __int64 tld_u64;
typedef __int64 tld_i64;
#else
#include <stdint.h>
typedef uint8_t tld_u8;
typedef uint16_t tld_u16;
typedef uint32_t tld_u32;
typedef uint64_t tld_u64;
typedef int64_t tld_i64;
#endif

#define TLD_SC_MAGIC 0x544C4453434C4431ULL
#define TLD_SC_VERSION 1u

#define TLD_SC_MODE_LOAD 1u
#define TLD_SC_MODE_UNLOAD 2u

#define TLD_SC_STATUS_NONE 0u
#define TLD_SC_STATUS_OK 1u
#define TLD_SC_STATUS_FAILED 2u

#define TLD_SC_STAGE_ENTER 1u
#define TLD_SC_STAGE_ALLOC_IMAGE 2u
#define TLD_SC_STAGE_COPY_IMAGE 3u
#define TLD_SC_STAGE_RELOCATE 4u
#define TLD_SC_STAGE_IMPORT_LOAD 5u
#define TLD_SC_STAGE_IMPORT_RESOLVE 6u
#define TLD_SC_STAGE_PROTECT 7u
#define TLD_SC_STAGE_FLUSH 8u
#define TLD_SC_STAGE_REGISTER_TABLE 9u
#define TLD_SC_STAGE_CALL_ENTRY 10u
#define TLD_SC_STAGE_UNLOAD_ENTRY 20u
#define TLD_SC_STAGE_UNLOAD_DELETE_TABLE 21u
#define TLD_SC_STAGE_UNLOAD_FREE 22u
#define TLD_SC_STAGE_DONE 100u

#define TLD_SC_ERROR_INVALID_REQUEST 0xE001u
#define TLD_SC_ERROR_BAD_HEADERS 0xE002u
#define TLD_SC_ERROR_BAD_IMAGE 0xE003u
#define TLD_SC_ERROR_BAD_RELOCS 0xE004u
#define TLD_SC_ERROR_MISSING_API 0xE005u
#define TLD_SC_ERROR_BAD_IMPORT 0xE006u
#define TLD_SC_ERROR_ENTRY_REJECTED 0xE007u
#define TLD_SC_ERROR_REGISTER_TABLE 0xE008u

typedef struct tld_sc_request
{
	tld_u64 magic;
	tld_u64 payload_file;
	tld_u64 load_library_a;
	tld_u64 get_proc_address;
	tld_u64 get_last_error;
	tld_u64 virtual_alloc;
	tld_u64 virtual_protect;
	tld_u64 virtual_free;
	tld_u64 flush_instruction_cache;
	tld_u64 rtl_add_function_table;
	tld_u64 rtl_delete_function_table;
	tld_u64 shellcode_base;
	tld_u64 shellcode_exception;
	tld_u64 target_base;
	tld_u64 target_exception;
	tld_u64 mapped_base;
	tld_u64 entry_result;
	tld_u32 size;
	tld_u32 version;
	tld_u32 mode;
	tld_u32 status;
	tld_u32 stage;
	tld_u32 last_error;
	tld_u32 payload_size;
	tld_u32 target_image_size;
	tld_u32 target_entry_rva;
	tld_u32 shellcode_exception_count;
	tld_u32 target_exception_count;
	tld_u32 reserved;
} tld_sc_request;

#endif
