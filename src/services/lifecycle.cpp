#include "stdafx.hpp"
#include "services/lifecycle.hpp"

#include <atomic>
#include <cstdint>

namespace
{
	std::atomic<uintptr_t> g_module_base{ 0 };
	std::atomic<bool> g_unload_started{ false };

	struct code_buffer
	{
		unsigned char data[256]{};
		size_t size = 0;

		void bytes(std::initializer_list<unsigned char> values)
		{
			for (unsigned char value : values) data[size++] = value;
		}

		void u32(std::uint32_t value)
		{
			std::memcpy(data + size, &value, sizeof(value));
			size += sizeof(value);
		}

		void u64(std::uint64_t value)
		{
			std::memcpy(data + size, &value, sizeof(value));
			size += sizeof(value);
		}

		void mov_rax(std::uint64_t value)
		{
			bytes({ 0x48, 0xB8 });
			u64(value);
		}

		void mov_rcx(std::uint64_t value)
		{
			bytes({ 0x48, 0xB9 });
			u64(value);
		}
	};

	void emit_call_rax(code_buffer& code)
	{
		code.bytes({ 0xFF, 0xD0 });
	}

	bool build_stub(uintptr_t base, unsigned char*& stub)
	{
		const IMAGE_DOS_HEADER* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
		if (dos->e_magic != IMAGE_DOS_SIGNATURE || dos->e_lfanew <= 0) return false;
		const IMAGE_NT_HEADERS64* nt = reinterpret_cast<const IMAGE_NT_HEADERS64*>(
			base + static_cast<uintptr_t>(dos->e_lfanew));
		if (nt->Signature != IMAGE_NT_SIGNATURE ||
			nt->FileHeader.Machine != IMAGE_FILE_MACHINE_AMD64 ||
			nt->OptionalHeader.Magic != IMAGE_NT_OPTIONAL_HDR64_MAGIC)
			return false;

		const IMAGE_OPTIONAL_HEADER64& optional = nt->OptionalHeader;
		if (optional.SizeOfImage == 0 || optional.AddressOfEntryPoint >= optional.SizeOfImage)
			return false;

		const IMAGE_DATA_DIRECTORY exception_dir =
			optional.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXCEPTION];
		const uintptr_t exception_table = exception_dir.Size != 0 &&
			exception_dir.VirtualAddress <= optional.SizeOfImage &&
			exception_dir.Size <= optional.SizeOfImage - exception_dir.VirtualAddress
			? base + exception_dir.VirtualAddress : 0;
		const auto delete_table = reinterpret_cast<uintptr_t>(
			GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "RtlDeleteFunctionTable"));

		code_buffer code;
		code.bytes({ 0x48, 0x83, 0xEC, 0x28 });
		code.bytes({ 0xB9, 0x64, 0x00, 0x00, 0x00 });
		code.mov_rax(reinterpret_cast<uintptr_t>(&Sleep));
		emit_call_rax(code);

		code.mov_rcx(base);
		code.bytes({ 0x33, 0xD2 });
		code.bytes({ 0x45, 0x33, 0xC0 });
		code.mov_rax(base + optional.AddressOfEntryPoint);
		emit_call_rax(code);

		if (exception_table != 0 && delete_table != 0)
		{
			code.mov_rcx(exception_table);
			code.mov_rax(delete_table);
			emit_call_rax(code);
		}

		code.mov_rcx(base);
		code.bytes({ 0x33, 0xD2 });
		code.bytes({ 0x41, 0xB8, 0x00, 0x80, 0x00, 0x00 });
		code.mov_rax(reinterpret_cast<uintptr_t>(&VirtualFree));
		emit_call_rax(code);
		code.bytes({ 0x48, 0x83, 0xC4, 0x28, 0xC3 });

		unsigned char* page = static_cast<unsigned char*>(VirtualAlloc(nullptr, 4096,
			MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
		if (!page) return false;
		std::memcpy(page, code.data, code.size);
		FlushInstructionCache(GetCurrentProcess(), page, code.size);
		DWORD old_protection = 0;
		VirtualProtect(page, 4096, PAGE_EXECUTE_READ, &old_protection);
		stub = page;
		return true;
	}
}

namespace lifecycle
{
	void set_module(void* module)
	{
		g_module_base.store(reinterpret_cast<uintptr_t>(module), std::memory_order_release);
	}

	bool request_unload()
	{
		if (g_unload_started.exchange(true, std::memory_order_acq_rel)) return false;
		const uintptr_t base = g_module_base.load(std::memory_order_acquire);
		unsigned char* stub = nullptr;
		if (base == 0 || !build_stub(base, stub))
		{
			g_unload_started.store(false, std::memory_order_release);
			return false;
		}

		const HANDLE thread = CreateThread(nullptr, 0,
			reinterpret_cast<LPTHREAD_START_ROUTINE>(stub), nullptr, 0, nullptr);
		if (!thread)
		{
			VirtualFree(stub, 0, MEM_RELEASE);
			g_unload_started.store(false, std::memory_order_release);
			return false;
		}
		CloseHandle(thread);
		return true;
	}
}
