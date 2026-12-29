#define WIN32_LEAN_AND_MEAN
#define NOMINMAX

#include <windows.h>

#include <cstring>

#include "shellcode_image.hpp"

namespace
{
	constexpr std::uint64_t kMaxImageSize = 16ULL * 1024 * 1024;

	bool in_range(std::uint64_t size, std::uint64_t offset, std::uint64_t need)
	{
		return offset <= size && need <= size - offset;
	}
}

bool parse_shellcode_image(const std::uint8_t* data, std::size_t size, shellcode_image& result,
	std::wstring& error)
{
	result = shellcode_image{};
	if (!data || size < sizeof(IMAGE_DOS_HEADER))
	{
		error = L"shellcode input is too small";
		return false;
	}

	IMAGE_DOS_HEADER dos{};
	std::memcpy(&dos, data, sizeof(dos));
	if (dos.e_magic != IMAGE_DOS_SIGNATURE || dos.e_lfanew <= 0)
	{
		error = L"shellcode input is not a PE file";
		return false;
	}
	const std::uint64_t nt_offset = static_cast<std::uint64_t>(dos.e_lfanew);
	if (!in_range(size, nt_offset, sizeof(IMAGE_NT_HEADERS64)))
	{
		error = L"shellcode input has a truncated NT header";
		return false;
	}

	IMAGE_NT_HEADERS64 nt{};
	std::memcpy(&nt, data + nt_offset, sizeof(nt));
	if (nt.Signature != IMAGE_NT_SIGNATURE || nt.FileHeader.Machine != IMAGE_FILE_MACHINE_AMD64 ||
		nt.OptionalHeader.Magic != IMAGE_NT_OPTIONAL_HDR64_MAGIC)
	{
		error = L"shellcode input is not an x64 PE image";
		return false;
	}
	if (nt.FileHeader.SizeOfOptionalHeader < sizeof(IMAGE_OPTIONAL_HEADER64) ||
		nt.OptionalHeader.NumberOfRvaAndSizes < IMAGE_NUMBEROF_DIRECTORY_ENTRIES)
	{
		error = L"shellcode input has an unexpected optional header layout";
		return false;
	}

	const IMAGE_OPTIONAL_HEADER64& optional = nt.OptionalHeader;
	const auto& directories = optional.DataDirectory;
	if (directories[IMAGE_DIRECTORY_ENTRY_IMPORT].Size != 0 ||
		directories[IMAGE_DIRECTORY_ENTRY_IAT].Size != 0 ||
		directories[IMAGE_DIRECTORY_ENTRY_DELAY_IMPORT].Size != 0 ||
		directories[IMAGE_DIRECTORY_ENTRY_TLS].Size != 0)
	{
		error = L"shellcode image must not contain imports, delay imports or TLS";
		return false;
	}

	const std::uint64_t image_size = static_cast<std::uint64_t>(optional.SizeOfImage);
	const std::uint64_t headers_size = static_cast<std::uint64_t>(optional.SizeOfHeaders);
	if (headers_size < nt_offset + sizeof(IMAGE_NT_HEADERS64) || headers_size > size ||
		image_size < headers_size || image_size > kMaxImageSize)
	{
		error = L"shellcode input has invalid image or header sizes";
		return false;
	}
	if (static_cast<std::uint64_t>(optional.AddressOfEntryPoint) >= image_size)
	{
		error = L"shellcode input has an invalid entry point";
		return false;
	}

	const std::uint64_t section_count = static_cast<std::uint64_t>(nt.FileHeader.NumberOfSections);
	if (section_count == 0 || section_count > 128)
	{
		error = L"shellcode input has an invalid section count";
		return false;
	}
	const std::uint64_t section_table = nt_offset + sizeof(DWORD) + sizeof(IMAGE_FILE_HEADER) +
		static_cast<std::uint64_t>(nt.FileHeader.SizeOfOptionalHeader);
	if (!in_range(size, section_table, section_count * sizeof(IMAGE_SECTION_HEADER)))
	{
		error = L"shellcode input has a truncated section table";
		return false;
	}

	result.image.assign(static_cast<std::size_t>(image_size), 0);
	std::memcpy(result.image.data(), data, static_cast<std::size_t>(headers_size));
	for (std::uint64_t index = 0; index < section_count; ++index)
	{
		IMAGE_SECTION_HEADER section{};
		std::memcpy(&section, data + section_table + index * sizeof(IMAGE_SECTION_HEADER), sizeof(section));
		const std::uint64_t virtual_size = static_cast<std::uint64_t>(section.Misc.VirtualSize);
		const std::uint64_t raw_size = static_cast<std::uint64_t>(section.SizeOfRawData);
		const std::uint64_t span = virtual_size > raw_size ? virtual_size : raw_size;
		if (!in_range(image_size, static_cast<std::uint64_t>(section.VirtualAddress), span))
		{
			error = L"shellcode input has a section outside its image";
			return false;
		}
		if (raw_size == 0) continue;
		if (!in_range(size, static_cast<std::uint64_t>(section.PointerToRawData), raw_size))
		{
			error = L"shellcode input has section data outside the file";
			return false;
		}
		std::memcpy(result.image.data() + section.VirtualAddress,
			data + section.PointerToRawData, static_cast<std::size_t>(raw_size));
	}

	const IMAGE_DATA_DIRECTORY relocation_directory = directories[IMAGE_DIRECTORY_ENTRY_BASERELOC];
	if (relocation_directory.Size != 0 &&
		!in_range(image_size, static_cast<std::uint64_t>(relocation_directory.VirtualAddress),
			static_cast<std::uint64_t>(relocation_directory.Size)))
	{
		error = L"shellcode input has an invalid relocation directory";
		return false;
	}
	std::uint64_t position = 0;
	while (position + sizeof(IMAGE_BASE_RELOCATION) <= relocation_directory.Size)
	{
		IMAGE_BASE_RELOCATION block{};
		std::memcpy(&block, result.image.data() + relocation_directory.VirtualAddress + position,
			sizeof(block));
		if (block.SizeOfBlock < sizeof(IMAGE_BASE_RELOCATION) ||
			position + block.SizeOfBlock > relocation_directory.Size)
		{
			error = L"shellcode input has a malformed relocation block";
			return false;
		}
		const std::uint64_t count = (block.SizeOfBlock - sizeof(IMAGE_BASE_RELOCATION)) / sizeof(WORD);
		const WORD* entries = reinterpret_cast<const WORD*>(result.image.data() +
			relocation_directory.VirtualAddress + position + sizeof(IMAGE_BASE_RELOCATION));
		for (std::uint64_t index = 0; index < count; ++index)
		{
			const WORD type = static_cast<WORD>(entries[index] >> 12);
			const std::uint64_t offset = static_cast<std::uint64_t>(block.VirtualAddress) +
				static_cast<std::uint64_t>(entries[index] & 0x0FFF);
			if (type == IMAGE_REL_BASED_ABSOLUTE) continue;
			if (type != IMAGE_REL_BASED_DIR64)
			{
				error = L"shellcode input uses unsupported relocation types";
				return false;
			}
			if (!in_range(image_size, offset, sizeof(std::uint64_t)))
			{
				error = L"shellcode input has a relocation outside its image";
				return false;
			}
			result.relocations.push_back(static_cast<std::uint32_t>(offset));
		}
		position += block.SizeOfBlock;
	}
	if (position != relocation_directory.Size)
	{
		error = L"shellcode input has a truncated relocation directory";
		return false;
	}

	const IMAGE_DATA_DIRECTORY exception_directory = directories[IMAGE_DIRECTORY_ENTRY_EXCEPTION];
	if (exception_directory.Size != 0)
	{
		if (exception_directory.Size % sizeof(RUNTIME_FUNCTION) != 0 ||
			!in_range(image_size, static_cast<std::uint64_t>(exception_directory.VirtualAddress),
				static_cast<std::uint64_t>(exception_directory.Size)))
		{
			error = L"shellcode input has an invalid exception directory";
			return false;
		}
		result.exception_rva = exception_directory.VirtualAddress;
		result.exception_count = static_cast<std::uint32_t>(exception_directory.Size / sizeof(RUNTIME_FUNCTION));
	}

	result.entry_rva = optional.AddressOfEntryPoint;
	result.preferred_base = optional.ImageBase;
	return true;
}

bool relocate_shellcode_image(const shellcode_image& source, std::uintptr_t remote_base,
	std::vector<std::uint8_t>& result, std::wstring& error)
{
	if (source.image.empty())
	{
		error = L"embedded shellcode image is empty";
		return false;
	}
	result = source.image;
	const std::int64_t delta = static_cast<std::int64_t>(remote_base) -
		static_cast<std::int64_t>(source.preferred_base);
	for (const std::uint32_t offset : source.relocations)
	{
		const std::size_t position = static_cast<std::size_t>(offset);
		if (position > result.size() || sizeof(std::uint64_t) > result.size() - position)
		{
			error = L"embedded shellcode relocation is out of range";
			return false;
		}
		std::uint64_t value = 0;
		std::memcpy(&value, result.data() + position, sizeof(value));
		value += static_cast<std::uint64_t>(delta);
		std::memcpy(result.data() + position, &value, sizeof(value));
	}
	return true;
}
