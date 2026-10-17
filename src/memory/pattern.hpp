#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>
#include <vector>

namespace memory
{
	// An IDA style signature, e.g. "48 8B 05 ? ? ? ?". '?' and '??' are
	// wildcards; the bytes are stored with a parallel mask so the scanner can
	// memcmp-free compare known bytes only.
	class pattern
	{
	public:
		pattern(std::string_view ida_signature);

		const std::vector<uint8_t>& bytes() const { return m_bytes; }
		const std::vector<uint8_t>& mask() const { return m_mask; }
		size_t size() const { return m_bytes.size(); }
		bool valid() const { return !m_bytes.empty(); }

	private:
		std::vector<uint8_t> m_bytes;
		std::vector<uint8_t> m_mask;
	};
}
