#define WIN32_LEAN_AND_MEAN
#define NOMINMAX

#include <windows.h>

#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

namespace
{
	bool in_range(std::uint64_t size, std::uint64_t offset, std::uint64_t need)
	{
		return offset <= size && need <= size - offset;
	}

	bool read_file(const wchar_t* path, std::vector<std::uint8_t>& data, std::wstring& error)
	{
		std::ifstream input(path, std::ios::binary);
		if (!input)
		{
			error = L"cannot open input PE";
			return false;
		}
		input.seekg(0, std::ios::end);
		const std::streamoff length = input.tellg();
		if (length <= 0 || length > 16LL * 1024 * 1024)
		{
			error = L"input PE has an invalid size";
			return false;
		}
		input.seekg(0, std::ios::beg);
		data.resize(static_cast<size_t>(length));
		input.read(reinterpret_cast<char*>(data.data()), length);
		if (!input)
		{
			error = L"cannot read input PE";
			return false;
		}
		return true;
	}

	bool write_text(const wchar_t* path, const std::string& text, std::wstring& error)
	{
		std::ofstream output(path, std::ios::binary | std::ios::trunc);
		if (!output)
		{
			error = L"cannot open output file";
			return false;
		}
		output.write(text.data(), static_cast<std::streamsize>(text.size()));
		if (!output)
		{
			error = L"cannot write output file";
			return false;
		}
		return true;
	}

	std::string hex_u64(std::uint64_t value)
	{
		char buffer[32]{};
		std::snprintf(buffer, sizeof(buffer), "%llX", static_cast<unsigned long long>(value));
		return buffer;
	}

	std::string hex_byte(std::uint8_t value, bool upper)
	{
		static const char lower_digits[] = "0123456789abcdef";
		static const char upper_digits[] = "0123456789ABCDEF";
		const char* digits = upper ? upper_digits : lower_digits;
		std::string result;
		result.push_back('0');
		result.push_back('x');
		result.push_back(digits[(value >> 4) & 0xF]);
		result.push_back(digits[value & 0xF]);
		return result;
	}

	bool convert(const std::vector<std::uint8_t>& file, std::vector<std::uint8_t>& image,
		std::uint32_t& entry_rva, std::uint64_t& preferred_base, std::uint32_t& exception_rva,
		std::uint32_t& exception_count, std::vector<std::uint32_t>& relocations, std::wstring& error)
	{
		if (file.size() < sizeof(IMAGE_DOS_HEADER))
		{
			error = L"input PE is too small";
			return false;
		}
		IMAGE_DOS_HEADER dos{};
		std::memcpy(&dos, file.data(), sizeof(dos));
		if (dos.e_magic != IMAGE_DOS_SIGNATURE || dos.e_lfanew <= 0)
		{
			error = L"input is not a PE image";
			return false;
		}
		const std::uint64_t nt_offset = static_cast<std::uint64_t>(dos.e_lfanew);
		if (!in_range(file.size(), nt_offset, sizeof(IMAGE_NT_HEADERS64)))
		{
			error = L"input PE has a truncated NT header";
			return false;
		}
		IMAGE_NT_HEADERS64 nt{};
		std::memcpy(&nt, file.data() + nt_offset, sizeof(nt));
		if (nt.Signature != IMAGE_NT_SIGNATURE || nt.FileHeader.Machine != IMAGE_FILE_MACHINE_AMD64 ||
			nt.OptionalHeader.Magic != IMAGE_NT_OPTIONAL_HDR64_MAGIC)
		{
			error = L"input PE is not an x64 image";
			return false;
		}
		if (nt.FileHeader.SizeOfOptionalHeader < sizeof(IMAGE_OPTIONAL_HEADER64) ||
			nt.OptionalHeader.NumberOfRvaAndSizes < IMAGE_NUMBEROF_DIRECTORY_ENTRIES)
		{
			error = L"input PE has an unexpected optional header layout";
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
		if (headers_size < sizeof(IMAGE_NT_HEADERS64) || headers_size > file.size() ||
			image_size < headers_size || image_size > 16ULL * 1024 * 1024)
		{
			error = L"input PE has invalid image or header sizes";
			return false;
		}
		if (static_cast<std::uint64_t>(optional.AddressOfEntryPoint) >= image_size)
		{
			error = L"input PE has an invalid entry point";
			return false;
		}
		const std::uint64_t section_count = static_cast<std::uint64_t>(nt.FileHeader.NumberOfSections);
		if (section_count == 0 || section_count > 128)
		{
			error = L"input PE has an invalid section count";
			return false;
		}
		const std::uint64_t section_offset = nt_offset + sizeof(DWORD) + sizeof(IMAGE_FILE_HEADER) +
			static_cast<std::uint64_t>(nt.FileHeader.SizeOfOptionalHeader);
		if (!in_range(file.size(), section_offset, section_count * sizeof(IMAGE_SECTION_HEADER)))
		{
			error = L"input PE has a truncated section table";
			return false;
		}

		image.assign(static_cast<size_t>(image_size), 0);
		std::memcpy(image.data(), file.data(), static_cast<size_t>(headers_size));
		for (std::uint64_t index = 0; index < section_count; ++index)
		{
			IMAGE_SECTION_HEADER section{};
			std::memcpy(&section, file.data() + section_offset + index * sizeof(IMAGE_SECTION_HEADER), sizeof(section));
			const std::uint64_t virtual_size = static_cast<std::uint64_t>(section.Misc.VirtualSize);
			const std::uint64_t raw_size = static_cast<std::uint64_t>(section.SizeOfRawData);
			const std::uint64_t span = virtual_size > raw_size ? virtual_size : raw_size;
			if (!in_range(image_size, static_cast<std::uint64_t>(section.VirtualAddress), span))
			{
				error = L"input PE has a section outside its image";
				return false;
			}
			if (raw_size != 0)
			{
				if (!in_range(file.size(), static_cast<std::uint64_t>(section.PointerToRawData), raw_size))
				{
					error = L"input PE has section data outside the file";
					return false;
				}
				std::memcpy(image.data() + section.VirtualAddress, file.data() + section.PointerToRawData,
					static_cast<size_t>(raw_size));
			}
		}

		const IMAGE_DATA_DIRECTORY reloc_directory = directories[IMAGE_DIRECTORY_ENTRY_BASERELOC];
		if (reloc_directory.Size != 0 &&
			!in_range(image_size, reloc_directory.VirtualAddress, reloc_directory.Size))
		{
			error = L"input PE has an invalid relocation directory";
			return false;
		}
		relocations.clear();
		std::uint64_t position = 0;
		while (position + sizeof(IMAGE_BASE_RELOCATION) <= reloc_directory.Size)
		{
			IMAGE_BASE_RELOCATION block{};
			std::memcpy(&block, image.data() + reloc_directory.VirtualAddress + position, sizeof(block));
			if (block.SizeOfBlock < sizeof(IMAGE_BASE_RELOCATION) ||
				position + block.SizeOfBlock > reloc_directory.Size)
			{
				error = L"input PE has a malformed relocation block";
				return false;
			}
			const std::uint64_t count = (block.SizeOfBlock - sizeof(IMAGE_BASE_RELOCATION)) / sizeof(WORD);
			const WORD* entries = reinterpret_cast<const WORD*>(image.data() + reloc_directory.VirtualAddress +
				position + sizeof(IMAGE_BASE_RELOCATION));
			for (std::uint64_t entry_index = 0; entry_index < count; ++entry_index)
			{
				const WORD type = static_cast<WORD>(entries[entry_index] >> 12);
				const std::uint64_t offset = static_cast<std::uint64_t>(block.VirtualAddress) +
					(entries[entry_index] & 0x0FFF);
				if (type == IMAGE_REL_BASED_ABSOLUTE) continue;
				if (type != IMAGE_REL_BASED_DIR64)
				{
					error = L"input PE uses unsupported relocation types";
					return false;
				}
				if (!in_range(image_size, offset, sizeof(std::uint64_t)))
				{
					error = L"input PE has a relocation outside its image";
					return false;
				}
				relocations.push_back(static_cast<std::uint32_t>(offset));
			}
			position += block.SizeOfBlock;
		}
		if (position != reloc_directory.Size)
		{
			error = L"input PE has a truncated relocation directory";
			return false;
		}

		const IMAGE_DATA_DIRECTORY exception_directory = directories[IMAGE_DIRECTORY_ENTRY_EXCEPTION];
		if (exception_directory.Size != 0)
		{
			if (exception_directory.Size % sizeof(RUNTIME_FUNCTION) != 0 ||
				!in_range(image_size, exception_directory.VirtualAddress, exception_directory.Size))
			{
				error = L"input PE has an invalid exception directory";
				return false;
			}
			exception_rva = exception_directory.VirtualAddress;
			exception_count = exception_directory.Size / sizeof(RUNTIME_FUNCTION);
		}
		else
		{
			exception_rva = 0;
			exception_count = 0;
		}

		entry_rva = optional.AddressOfEntryPoint;
		preferred_base = optional.ImageBase;
		return true;
	}

	bool emit(const std::vector<std::uint8_t>& image, std::uint32_t entry_rva, std::uint64_t preferred_base,
		std::uint32_t exception_rva, std::uint32_t exception_count, const std::vector<std::uint32_t>& relocations,
		const wchar_t* cpp_path, const wchar_t* hpp_path, std::wstring& error)
	{
		std::string header;
		header += "#pragma once\n\n";
		header += "extern const unsigned char tld_shellcode_image[];\n";
		header += "extern const unsigned int tld_shellcode_relocations[];\n\n";
		header += "constexpr unsigned int tld_shellcode_image_size = " + std::to_string(image.size()) + "u;\n";
		header += "constexpr unsigned int tld_shellcode_entry_rva = " + std::to_string(entry_rva) + "u;\n";
		header += "constexpr unsigned long long tld_shellcode_preferred_base = 0x" + hex_u64(preferred_base) + "ULL;\n";
		header += "constexpr unsigned int tld_shellcode_exception_rva = " + std::to_string(exception_rva) + "u;\n";
		header += "constexpr unsigned int tld_shellcode_exception_count = " + std::to_string(exception_count) + "u;\n";
		header += "constexpr unsigned int tld_shellcode_relocation_count = " + std::to_string(relocations.size()) + "u;\n";

		std::string source;
		source += "#include \"tld_shellcode_blob.hpp\"\n\n";
		source += "extern const unsigned char tld_shellcode_image[] = {\n";
		for (size_t index = 0; index < image.size(); ++index)
		{
			if (index % 16 == 0) source += "\t";
			source += hex_byte(image[index], false);
			if (index + 1 != image.size()) source += ",";
			source += (index % 16 == 15 || index + 1 == image.size()) ? "\n" : " ";
		}
		source += "};\n\n";
		source += "extern const unsigned int tld_shellcode_relocations[] = {\n";
		if (relocations.empty())
		{
			source += "\t0u\n";
		}
		else
		{
			for (size_t index = 0; index < relocations.size(); ++index)
			{
				if (index % 8 == 0) source += "\t";
				char buffer[32]{};
				std::snprintf(buffer, sizeof(buffer), "0x%Xu", relocations[index]);
				source += buffer;
				if (index + 1 != relocations.size()) source += ",";
				source += (index % 8 == 7 || index + 1 == relocations.size()) ? "\n" : " ";
			}
		}
		source += "};\n";

		if (!write_text(hpp_path, header, error)) return false;
		if (!write_text(cpp_path, source, error)) return false;
		return true;
	}
}

int wmain(int argc, wchar_t** argv)
{
	if (argc != 4)
	{
		std::cerr << "usage: tld_shellcode_tool <input.exe> <output.cpp> <output.hpp>" << std::endl;
		return 2;
	}
	std::vector<std::uint8_t> file;
	std::wstring error;
	if (!read_file(argv[1], file, error))
	{
		std::wcerr << L"[-] " << error << std::endl;
		return 1;
	}
	std::vector<std::uint8_t> image;
	std::vector<std::uint32_t> relocations;
	std::uint32_t entry_rva = 0;
	std::uint64_t preferred_base = 0;
	std::uint32_t exception_rva = 0;
	std::uint32_t exception_count = 0;
	if (!convert(file, image, entry_rva, preferred_base, exception_rva, exception_count, relocations, error))
	{
		std::wcerr << L"[-] " << error << std::endl;
		return 1;
	}
	if (!emit(image, entry_rva, preferred_base, exception_rva, exception_count, relocations, argv[2], argv[3], error))
	{
		std::wcerr << L"[-] " << error << std::endl;
		return 1;
	}
	std::cout << "shellcode image " << image.size() << " bytes, entry 0x" << std::hex << entry_rva
		<< ", relocations " << std::dec << relocations.size() << ", exception entries " << exception_count
		<< ", preferred base 0x" << std::hex << preferred_base << std::endl;
	return 0;
}
