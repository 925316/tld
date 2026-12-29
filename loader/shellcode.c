#define WIN32_LEAN_AND_MEAN
#define NOMINMAX

#include <windows.h>

#include "shellcode_contract.h"

#pragma optimize("", off)
void* __cdecl memcpy(void* dst, const void* src, size_t size)
{
	unsigned char* out = (unsigned char*)dst;
	const unsigned char* in = (const unsigned char*)src;
	size_t index;
	for (index = 0; index < size; ++index) out[index] = in[index];
	return dst;
}

void* __cdecl memset(void* dst, int value, size_t size)
{
	unsigned char* out = (unsigned char*)dst;
	size_t index;
	for (index = 0; index < size; ++index) out[index] = (unsigned char)value;
	return dst;
}
#pragma optimize("", on)

typedef BOOL (WINAPI *sc_entry_fn)(HMODULE, DWORD, LPVOID);
typedef HMODULE (WINAPI *sc_load_library_fn)(LPCSTR);
typedef FARPROC (WINAPI *sc_get_proc_fn)(HMODULE, LPCSTR);
typedef DWORD (WINAPI *sc_get_last_error_fn)(void);
typedef LPVOID (WINAPI *sc_virtual_alloc_fn)(LPVOID, SIZE_T, DWORD, DWORD);
typedef BOOL (WINAPI *sc_virtual_protect_fn)(LPVOID, SIZE_T, DWORD, PDWORD);
typedef BOOL (WINAPI *sc_virtual_free_fn)(LPVOID, SIZE_T, DWORD);
typedef BOOL (WINAPI *sc_flush_fn)(HANDLE, LPCVOID, SIZE_T);
typedef BOOLEAN (WINAPI *sc_add_table_fn)(PRUNTIME_FUNCTION, DWORD, DWORD64);
typedef BOOLEAN (WINAPI *sc_delete_table_fn)(PRUNTIME_FUNCTION);

static int sc_range(tld_u64 size, tld_u64 offset, tld_u64 need)
{
	return offset <= size && need <= size - offset;
}

static tld_u32 sc_api_error(tld_sc_request* request)
{
	sc_get_last_error_fn get_last_error = (sc_get_last_error_fn)(ULONG_PTR)request->get_last_error;
	if (!get_last_error) return 0;
	return (tld_u32)get_last_error();
}

static tld_u32 sc_failed(tld_sc_request* request, tld_u32 stage, tld_u32 error)
{
	request->status = TLD_SC_STATUS_FAILED;
	request->stage = stage;
	request->last_error = error;
	return 0;
}

static IMAGE_DATA_DIRECTORY sc_directory(const IMAGE_OPTIONAL_HEADER64* optional, DWORD index)
{
	IMAGE_DATA_DIRECTORY empty = { 0, 0 };
	if (index >= IMAGE_NUMBEROF_DIRECTORY_ENTRIES) return empty;
	if (index >= optional->NumberOfRvaAndSizes) return empty;
	return optional->DataDirectory[index];
}

static int sc_relocate(unsigned char* image, tld_u64 size, const IMAGE_DATA_DIRECTORY* directory, tld_i64 delta)
{
	tld_u64 position = 0;
	if (delta == 0) return 1;
	if (directory->Size == 0) return 0;
	if (!sc_range(size, (tld_u64)directory->VirtualAddress, (tld_u64)directory->Size)) return 0;
	while (position + sizeof(IMAGE_BASE_RELOCATION) <= directory->Size)
	{
		IMAGE_BASE_RELOCATION block;
		memcpy(&block, image + directory->VirtualAddress + position, sizeof(block));
		if (block.SizeOfBlock < sizeof(IMAGE_BASE_RELOCATION) || block.SizeOfBlock > directory->Size - position) return 0;
		tld_u64 index;
		const tld_u64 count = (tld_u64)(block.SizeOfBlock - sizeof(IMAGE_BASE_RELOCATION)) / sizeof(WORD);
		const WORD* entries = (const WORD*)(image + directory->VirtualAddress + position + sizeof(IMAGE_BASE_RELOCATION));
		for (index = 0; index < count; ++index)
		{
			const WORD type = (WORD)(entries[index] >> 12);
			const tld_u64 offset = (tld_u64)block.VirtualAddress + (tld_u64)(entries[index] & 0x0FFF);
			if (type == IMAGE_REL_BASED_ABSOLUTE) continue;
			if (type == IMAGE_REL_BASED_DIR64)
			{
				tld_u64 value = 0;
				if (!sc_range(size, offset, sizeof(value))) return 0;
				memcpy(&value, image + offset, sizeof(value));
				value += (tld_u64)delta;
				memcpy(image + offset, &value, sizeof(value));
				continue;
			}
			if (type == IMAGE_REL_BASED_HIGHLOW)
			{
				tld_u32 value = 0;
				if (!sc_range(size, offset, sizeof(value))) return 0;
				memcpy(&value, image + offset, sizeof(value));
				value += (tld_u32)delta;
				memcpy(image + offset, &value, sizeof(value));
				continue;
			}
			return 0;
		}
		position += block.SizeOfBlock;
	}
	return position == directory->Size;
}

static int sc_resolve_imports(tld_sc_request* request, unsigned char* image, tld_u64 size,
	const IMAGE_DATA_DIRECTORY* directory)
{
	sc_load_library_fn load_library = (sc_load_library_fn)(ULONG_PTR)request->load_library_a;
	sc_get_proc_fn get_proc = (sc_get_proc_fn)(ULONG_PTR)request->get_proc_address;
	tld_u64 position = 0;
	if (directory->Size == 0) return 1;
	if (!load_library || !get_proc)
	{
		request->stage = TLD_SC_STAGE_IMPORT_LOAD;
		request->last_error = TLD_SC_ERROR_MISSING_API;
		return 0;
	}
	if (!sc_range(size, (tld_u64)directory->VirtualAddress, (tld_u64)directory->Size))
	{
		request->stage = TLD_SC_STAGE_IMPORT_LOAD;
		request->last_error = TLD_SC_ERROR_BAD_IMPORT;
		return 0;
	}
	while (position + sizeof(IMAGE_IMPORT_DESCRIPTOR) <= directory->Size)
	{
		IMAGE_IMPORT_DESCRIPTOR descriptor;
		memcpy(&descriptor, image + directory->VirtualAddress + position, sizeof(descriptor));
		if (descriptor.Name == 0 && descriptor.FirstThunk == 0 && descriptor.OriginalFirstThunk == 0) return 1;
		if (!sc_range(size, (tld_u64)descriptor.Name, 1) || !sc_range(size, (tld_u64)descriptor.FirstThunk, sizeof(IMAGE_THUNK_DATA64)))
		{
			request->stage = TLD_SC_STAGE_IMPORT_LOAD;
			request->last_error = TLD_SC_ERROR_BAD_IMPORT;
			return 0;
		}
		const char* module_name = (const char*)(image + descriptor.Name);
		tld_u64 length = 0;
		const tld_u64 limit = size - descriptor.Name;
		while (length < limit && module_name[length] != 0) ++length;
		if (length == limit || length == 0)
		{
			request->stage = TLD_SC_STAGE_IMPORT_LOAD;
			request->last_error = TLD_SC_ERROR_BAD_IMPORT;
			return 0;
		}
		request->stage = TLD_SC_STAGE_IMPORT_LOAD;
		HMODULE module = load_library(module_name);
		if (!module)
		{
			request->last_error = sc_api_error(request);
			return 0;
		}
		const tld_u64 source_rva = descriptor.OriginalFirstThunk ? descriptor.OriginalFirstThunk : descriptor.FirstThunk;
		tld_u64 index = 0;
		for (;;)
		{
			const tld_u64 source_offset = source_rva + index * sizeof(IMAGE_THUNK_DATA64);
			const tld_u64 target_offset = (tld_u64)descriptor.FirstThunk + index * sizeof(IMAGE_THUNK_DATA64);
			if (!sc_range(size, source_offset, sizeof(IMAGE_THUNK_DATA64)) || !sc_range(size, target_offset, sizeof(IMAGE_THUNK_DATA64)))
			{
				request->stage = TLD_SC_STAGE_IMPORT_RESOLVE;
				request->last_error = TLD_SC_ERROR_BAD_IMPORT;
				return 0;
			}
			IMAGE_THUNK_DATA64 thunk;
			memcpy(&thunk, image + source_offset, sizeof(thunk));
			if (thunk.u1.AddressOfData == 0) break;
			request->stage = TLD_SC_STAGE_IMPORT_RESOLVE;
			FARPROC proc = (FARPROC)0;
			if (IMAGE_SNAP_BY_ORDINAL64(thunk.u1.Ordinal))
			{
				proc = get_proc(module, (LPCSTR)(ULONG_PTR)IMAGE_ORDINAL64(thunk.u1.Ordinal));
			}
			else
			{
				const tld_u64 name_rva = (tld_u64)thunk.u1.AddressOfData;
				if (!sc_range(size, name_rva, sizeof(WORD) + 1))
				{
					request->last_error = TLD_SC_ERROR_BAD_IMPORT;
					return 0;
				}
				const char* function_name = (const char*)(image + name_rva + sizeof(WORD));
				tld_u64 function_length = 0;
				const tld_u64 function_limit = size - name_rva - sizeof(WORD);
				while (function_length < function_limit && function_name[function_length] != 0) ++function_length;
				if (function_length == function_limit || function_length == 0)
				{
					request->last_error = TLD_SC_ERROR_BAD_IMPORT;
					return 0;
				}
				proc = get_proc(module, function_name);
			}
			if (!proc)
			{
				request->last_error = sc_api_error(request);
				return 0;
			}
			tld_u64 value = (tld_u64)(ULONG_PTR)proc;
			memcpy(image + target_offset, &value, sizeof(value));
			++index;
		}
		position += sizeof(IMAGE_IMPORT_DESCRIPTOR);
	}
	request->stage = TLD_SC_STAGE_IMPORT_RESOLVE;
	request->last_error = TLD_SC_ERROR_BAD_IMPORT;
	return 0;
}

static tld_u32 sc_load(tld_sc_request* request)
{
	sc_virtual_alloc_fn virtual_alloc = (sc_virtual_alloc_fn)(ULONG_PTR)request->virtual_alloc;
	sc_virtual_protect_fn virtual_protect = (sc_virtual_protect_fn)(ULONG_PTR)request->virtual_protect;
	sc_virtual_free_fn virtual_free = (sc_virtual_free_fn)(ULONG_PTR)request->virtual_free;
	sc_flush_fn flush_instruction_cache = (sc_flush_fn)(ULONG_PTR)request->flush_instruction_cache;
	sc_add_table_fn add_function_table = (sc_add_table_fn)(ULONG_PTR)request->rtl_add_function_table;
	sc_delete_table_fn delete_function_table = (sc_delete_table_fn)(ULONG_PTR)request->rtl_delete_function_table;
	const unsigned char* file = (const unsigned char*)(ULONG_PTR)request->payload_file;
	const tld_u64 file_size = (tld_u64)request->payload_size;

	request->status = TLD_SC_STATUS_FAILED;
	request->stage = TLD_SC_STAGE_ALLOC_IMAGE;
	request->last_error = 0;
	request->mapped_base = 0;
	request->entry_result = 0;
	if (!virtual_alloc || !virtual_protect || !virtual_free || !flush_instruction_cache)
		return sc_failed(request, TLD_SC_STAGE_ALLOC_IMAGE, TLD_SC_ERROR_MISSING_API);
	if (!file || file_size < sizeof(IMAGE_DOS_HEADER))
		return sc_failed(request, TLD_SC_STAGE_ALLOC_IMAGE, TLD_SC_ERROR_BAD_HEADERS);

	IMAGE_DOS_HEADER dos;
	memcpy(&dos, file, sizeof(dos));
	if (dos.e_magic != IMAGE_DOS_SIGNATURE || dos.e_lfanew < 0)
		return sc_failed(request, TLD_SC_STAGE_ALLOC_IMAGE, TLD_SC_ERROR_BAD_HEADERS);
	const tld_u64 nt_offset = (tld_u64)dos.e_lfanew;
	if (!sc_range(file_size, nt_offset, sizeof(IMAGE_NT_HEADERS64)))
		return sc_failed(request, TLD_SC_STAGE_ALLOC_IMAGE, TLD_SC_ERROR_BAD_HEADERS);
	IMAGE_NT_HEADERS64 nt;
	memcpy(&nt, file + nt_offset, sizeof(nt));
	if (nt.Signature != IMAGE_NT_SIGNATURE || nt.FileHeader.Machine != IMAGE_FILE_MACHINE_AMD64 ||
		nt.OptionalHeader.Magic != IMAGE_NT_OPTIONAL_HDR64_MAGIC)
		return sc_failed(request, TLD_SC_STAGE_ALLOC_IMAGE, TLD_SC_ERROR_BAD_HEADERS);
	if (nt.FileHeader.SizeOfOptionalHeader < sizeof(IMAGE_OPTIONAL_HEADER64) ||
		nt.FileHeader.NumberOfSections == 0 || nt.FileHeader.NumberOfSections > 128)
		return sc_failed(request, TLD_SC_STAGE_ALLOC_IMAGE, TLD_SC_ERROR_BAD_HEADERS);
	if (!sc_range(file_size, nt_offset + sizeof(DWORD) + sizeof(IMAGE_FILE_HEADER),
		(tld_u64)nt.FileHeader.SizeOfOptionalHeader))
		return sc_failed(request, TLD_SC_STAGE_ALLOC_IMAGE, TLD_SC_ERROR_BAD_HEADERS);

	const IMAGE_OPTIONAL_HEADER64* optional = &nt.OptionalHeader;
	const tld_u64 image_size = (tld_u64)optional->SizeOfImage;
	const tld_u64 headers_size = (tld_u64)optional->SizeOfHeaders;
	if (headers_size < sizeof(IMAGE_NT_HEADERS64) || headers_size > file_size || image_size < headers_size)
		return sc_failed(request, TLD_SC_STAGE_ALLOC_IMAGE, TLD_SC_ERROR_BAD_IMAGE);
	if ((tld_u64)optional->AddressOfEntryPoint >= image_size)
		return sc_failed(request, TLD_SC_STAGE_ALLOC_IMAGE, TLD_SC_ERROR_BAD_IMAGE);

	const tld_u64 section_offset = nt_offset + sizeof(DWORD) + sizeof(IMAGE_FILE_HEADER) +
		(tld_u64)nt.FileHeader.SizeOfOptionalHeader;
	const tld_u64 section_count = (tld_u64)nt.FileHeader.NumberOfSections;
	if (!sc_range(file_size, section_offset, section_count * sizeof(IMAGE_SECTION_HEADER)))
		return sc_failed(request, TLD_SC_STAGE_ALLOC_IMAGE, TLD_SC_ERROR_BAD_HEADERS);
	const IMAGE_SECTION_HEADER* sections = (const IMAGE_SECTION_HEADER*)(file + section_offset);
	tld_u64 index;
	for (index = 0; index < section_count; ++index)
	{
		IMAGE_SECTION_HEADER section;
		memcpy(&section, &sections[index], sizeof(section));
		const tld_u64 virtual_size = (tld_u64)section.Misc.VirtualSize;
		const tld_u64 raw_size = (tld_u64)section.SizeOfRawData;
		const tld_u64 span = virtual_size > raw_size ? virtual_size : raw_size;
		if (!sc_range(image_size, (tld_u64)section.VirtualAddress, span))
			return sc_failed(request, TLD_SC_STAGE_ALLOC_IMAGE, TLD_SC_ERROR_BAD_IMAGE);
		if (raw_size != 0 && !sc_range(file_size, (tld_u64)section.PointerToRawData, raw_size))
			return sc_failed(request, TLD_SC_STAGE_ALLOC_IMAGE, TLD_SC_ERROR_BAD_IMAGE);
	}

	LPVOID allocation = virtual_alloc((LPVOID)(ULONG_PTR)optional->ImageBase, (SIZE_T)image_size,
		MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
	if (!allocation)
	{
		allocation = virtual_alloc((LPVOID)0, (SIZE_T)image_size, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
	}
	if (!allocation)
		return sc_failed(request, TLD_SC_STAGE_ALLOC_IMAGE, sc_api_error(request));
	unsigned char* image = (unsigned char*)allocation;
	const tld_u64 image_base = (tld_u64)(ULONG_PTR)allocation;

	request->stage = TLD_SC_STAGE_COPY_IMAGE;
	memcpy(image, file, (size_t)headers_size);
	for (index = 0; index < section_count; ++index)
	{
		IMAGE_SECTION_HEADER section;
		memcpy(&section, &sections[index], sizeof(section));
		if (section.SizeOfRawData == 0) continue;
		memcpy(image + section.VirtualAddress, file + section.PointerToRawData, (size_t)section.SizeOfRawData);
	}

	request->stage = TLD_SC_STAGE_RELOCATE;
	const IMAGE_DATA_DIRECTORY relocation_directory = sc_directory(optional, IMAGE_DIRECTORY_ENTRY_BASERELOC);
	if (relocation_directory.Size != 0 &&
		!sc_range(image_size, (tld_u64)relocation_directory.VirtualAddress, (tld_u64)relocation_directory.Size))
	{
		virtual_free(allocation, 0, MEM_RELEASE);
		return sc_failed(request, TLD_SC_STAGE_RELOCATE, TLD_SC_ERROR_BAD_RELOCS);
	}
	const tld_i64 delta = (tld_i64)(image_base - (tld_u64)optional->ImageBase);
	if (delta != 0 && !sc_relocate(image, image_size, &relocation_directory, delta))
	{
		virtual_free(allocation, 0, MEM_RELEASE);
		return sc_failed(request, TLD_SC_STAGE_RELOCATE, TLD_SC_ERROR_BAD_RELOCS);
	}

	const IMAGE_DATA_DIRECTORY import_directory = sc_directory(optional, IMAGE_DIRECTORY_ENTRY_IMPORT);
	if (!sc_resolve_imports(request, image, image_size, &import_directory))
	{
		const tld_u32 stage = request->stage;
		const tld_u32 error = request->last_error;
		virtual_free(allocation, 0, MEM_RELEASE);
		return sc_failed(request, stage, error);
	}

	request->stage = TLD_SC_STAGE_PROTECT;
	DWORD old_protection = 0;
	if (!virtual_protect(image, (SIZE_T)headers_size, PAGE_READONLY, &old_protection))
	{
		const tld_u32 error = sc_api_error(request);
		virtual_free(allocation, 0, MEM_RELEASE);
		return sc_failed(request, TLD_SC_STAGE_PROTECT, error);
	}
	for (index = 0; index < section_count; ++index)
	{
		IMAGE_SECTION_HEADER section;
		memcpy(&section, &sections[index], sizeof(section));
		const tld_u64 virtual_size = (tld_u64)section.Misc.VirtualSize;
		const tld_u64 raw_size = (tld_u64)section.SizeOfRawData;
		const tld_u64 section_size = virtual_size > raw_size ? virtual_size : raw_size;
		if (section_size == 0 || (tld_u64)section.VirtualAddress >= image_size) continue;
		tld_u64 protect_size = image_size - (tld_u64)section.VirtualAddress;
		if (protect_size > section_size) protect_size = section_size;
		const int executable = (section.Characteristics & IMAGE_SCN_MEM_EXECUTE) != 0;
		const int writable = (section.Characteristics & IMAGE_SCN_MEM_WRITE) != 0;
		const DWORD protection = executable
			? (writable ? PAGE_EXECUTE_READWRITE : PAGE_EXECUTE_READ)
			: (writable ? PAGE_READWRITE : PAGE_READONLY);
		if (!virtual_protect(image + section.VirtualAddress, (SIZE_T)protect_size, protection, &old_protection))
		{
			const tld_u32 error = sc_api_error(request);
			virtual_free(allocation, 0, MEM_RELEASE);
			return sc_failed(request, TLD_SC_STAGE_PROTECT, error);
		}
	}

	request->stage = TLD_SC_STAGE_FLUSH;
	if (!flush_instruction_cache((HANDLE)(LONG_PTR)-1, image, (SIZE_T)image_size))
	{
		const tld_u32 error = sc_api_error(request);
		virtual_free(allocation, 0, MEM_RELEASE);
		return sc_failed(request, TLD_SC_STAGE_FLUSH, error);
	}

	request->stage = TLD_SC_STAGE_REGISTER_TABLE;
	const IMAGE_DATA_DIRECTORY exception_directory = sc_directory(optional, IMAGE_DIRECTORY_ENTRY_EXCEPTION);
	const int has_exception_table = exception_directory.Size != 0;
	if (has_exception_table)
	{
		if (exception_directory.Size % sizeof(RUNTIME_FUNCTION) != 0 ||
			!sc_range(image_size, (tld_u64)exception_directory.VirtualAddress, (tld_u64)exception_directory.Size))
		{
			virtual_free(allocation, 0, MEM_RELEASE);
			return sc_failed(request, TLD_SC_STAGE_REGISTER_TABLE, TLD_SC_ERROR_BAD_IMAGE);
		}
		if (!add_function_table)
		{
			virtual_free(allocation, 0, MEM_RELEASE);
			return sc_failed(request, TLD_SC_STAGE_REGISTER_TABLE, TLD_SC_ERROR_MISSING_API);
		}
		if (!add_function_table((PRUNTIME_FUNCTION)(image + exception_directory.VirtualAddress),
			(DWORD)(exception_directory.Size / sizeof(RUNTIME_FUNCTION)), (DWORD64)image_base))
		{
			tld_u32 error = sc_api_error(request);
			if (error == 0) error = TLD_SC_ERROR_REGISTER_TABLE;
			virtual_free(allocation, 0, MEM_RELEASE);
			return sc_failed(request, TLD_SC_STAGE_REGISTER_TABLE, error);
		}
	}

	request->stage = TLD_SC_STAGE_CALL_ENTRY;
	request->mapped_base = image_base;
	sc_entry_fn entry = (sc_entry_fn)(image + optional->AddressOfEntryPoint);
	const BOOL entry_result = entry((HMODULE)allocation, DLL_PROCESS_ATTACH, (LPVOID)0);
	request->entry_result = (tld_u64)(tld_u32)entry_result;
	if (!entry_result)
	{
		if (has_exception_table && delete_function_table)
			delete_function_table((PRUNTIME_FUNCTION)(image + exception_directory.VirtualAddress));
		virtual_free(allocation, 0, MEM_RELEASE);
		request->mapped_base = 0;
		return sc_failed(request, TLD_SC_STAGE_CALL_ENTRY, TLD_SC_ERROR_ENTRY_REJECTED);
	}

	request->status = TLD_SC_STATUS_OK;
	request->stage = TLD_SC_STAGE_DONE;
	request->last_error = 0;
	return 0;
}

static tld_u32 sc_unload(tld_sc_request* request)
{
	sc_virtual_free_fn virtual_free = (sc_virtual_free_fn)(ULONG_PTR)request->virtual_free;
	sc_delete_table_fn delete_function_table = (sc_delete_table_fn)(ULONG_PTR)request->rtl_delete_function_table;
	const tld_u64 base = request->target_base;

	request->status = TLD_SC_STATUS_FAILED;
	request->stage = TLD_SC_STAGE_UNLOAD_ENTRY;
	request->last_error = 0;
	request->mapped_base = 0;
	request->entry_result = 0;
	if (!base || !virtual_free || request->target_image_size == 0 ||
		(tld_u64)request->target_entry_rva >= (tld_u64)request->target_image_size)
		return sc_failed(request, TLD_SC_STAGE_UNLOAD_ENTRY, TLD_SC_ERROR_INVALID_REQUEST);

	sc_entry_fn entry = (sc_entry_fn)(base + (tld_u64)request->target_entry_rva);
	const BOOL entry_result = entry((HMODULE)(ULONG_PTR)base, DLL_PROCESS_DETACH, (LPVOID)0);
	request->entry_result = (tld_u64)(tld_u32)entry_result;

	request->stage = TLD_SC_STAGE_UNLOAD_DELETE_TABLE;
	if (request->target_exception && request->target_exception_count)
	{
		if (!delete_function_table)
			return sc_failed(request, TLD_SC_STAGE_UNLOAD_DELETE_TABLE, TLD_SC_ERROR_MISSING_API);
		delete_function_table((PRUNTIME_FUNCTION)(ULONG_PTR)request->target_exception);
	}

	request->stage = TLD_SC_STAGE_UNLOAD_FREE;
	if (!virtual_free((LPVOID)(ULONG_PTR)base, 0, MEM_RELEASE))
		return sc_failed(request, TLD_SC_STAGE_UNLOAD_FREE, sc_api_error(request));

	request->status = TLD_SC_STATUS_OK;
	request->stage = TLD_SC_STAGE_DONE;
	request->last_error = 0;
	return 0;
}

tld_u32 __cdecl tld_shellcode_entry(tld_sc_request* request)
{
	if (!request)
		return 0;
	if (request->magic != TLD_SC_MAGIC || request->size != (tld_u32)sizeof(tld_sc_request) ||
		request->version != TLD_SC_VERSION)
		return sc_failed(request, TLD_SC_STAGE_ENTER, TLD_SC_ERROR_INVALID_REQUEST);

	request->status = TLD_SC_STATUS_FAILED;
	request->stage = TLD_SC_STAGE_ENTER;
	request->last_error = 0;
	request->mapped_base = 0;
	request->entry_result = 0;

	int registered = 0;
	if (request->shellcode_base && request->shellcode_exception && request->shellcode_exception_count &&
		request->rtl_add_function_table)
	{
		sc_add_table_fn add_function_table = (sc_add_table_fn)(ULONG_PTR)request->rtl_add_function_table;
		registered = add_function_table((PRUNTIME_FUNCTION)(ULONG_PTR)request->shellcode_exception,
			request->shellcode_exception_count, (DWORD64)request->shellcode_base) ? 1 : 0;
	}

	if (request->mode == TLD_SC_MODE_LOAD) sc_load(request);
	else if (request->mode == TLD_SC_MODE_UNLOAD) sc_unload(request);
	else sc_failed(request, TLD_SC_STAGE_ENTER, TLD_SC_ERROR_INVALID_REQUEST);

	if (registered && request->rtl_delete_function_table)
	{
		sc_delete_table_fn delete_function_table = (sc_delete_table_fn)(ULONG_PTR)request->rtl_delete_function_table;
		delete_function_table((PRUNTIME_FUNCTION)(ULONG_PTR)request->shellcode_exception);
	}
	return request->status == TLD_SC_STATUS_OK ? 1u : 0u;
}
