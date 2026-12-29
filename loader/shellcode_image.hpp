#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

struct shellcode_image
{
	std::vector<std::uint8_t> image;
	std::uint32_t entry_rva = 0;
	std::uint64_t preferred_base = 0;
	std::uint32_t exception_rva = 0;
	std::uint32_t exception_count = 0;
	std::vector<std::uint32_t> relocations;
};

bool parse_shellcode_image(const std::uint8_t* data, std::size_t size, shellcode_image& result,
	std::wstring& error);
bool relocate_shellcode_image(const shellcode_image& source, std::uintptr_t remote_base,
	std::vector<std::uint8_t>& result, std::wstring& error);
