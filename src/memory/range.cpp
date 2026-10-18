#include "stdafx.hpp"
#include "memory/range.hpp"

#include "memory/pattern.hpp"

namespace
{
	constexpr size_t no_anchor = static_cast<size_t>(-1);

	// The last known byte of a signature. Anchoring on it lets the scanner skip
	// whole windows instead of comparing every offset.
	size_t find_anchor(const std::vector<uint8_t>& mask)
	{
		for (size_t index = mask.size(); index > 0; --index)
		{
			if (mask[index - 1]) return index - 1;
		}

		return no_anchor;
	}
}

std::optional<memory::handle> memory::range::scan(const pattern& signature) const
{
	const std::vector<uint8_t>& bytes = signature.bytes();
	const std::vector<uint8_t>& mask = signature.mask();
	const size_t length = bytes.size();

	if (!length || m_size < length) return std::nullopt;

	const size_t anchor = find_anchor(mask);
	if (anchor == no_anchor) return std::nullopt;

	size_t skip[256];
	for (size_t value = 0; value < 256; ++value)
	{
		skip[value] = anchor + 1;
	}
	for (size_t index = 0; index < anchor; ++index)
	{
		if (mask[index]) skip[bytes[index]] = anchor - index;
	}

	const uint8_t* cursor = reinterpret_cast<const uint8_t*>(m_base.address());
	const uint8_t* const last = cursor + m_size - length;

	while (cursor <= last)
	{
		if (cursor[anchor] == bytes[anchor])
		{
			bool matched = true;
			for (size_t index = 0; index < length; ++index)
			{
				if (mask[index] && cursor[index] != bytes[index])
				{
					matched = false;
					break;
				}
			}

			if (matched) return handle(reinterpret_cast<uintptr_t>(cursor));
		}

		cursor += skip[cursor[anchor]];
	}

	return std::nullopt;
}

std::vector<memory::handle> memory::range::scan_all(const pattern& signature) const
{
	std::vector<handle> matches;
	const uintptr_t end = m_base.address() + m_size;

	range remaining(*this);
	while (true)
	{
		const std::optional<handle> found = remaining.scan(signature);
		if (!found) break;

		matches.push_back(*found);

		const uintptr_t next = found->address() + 1;
		remaining = range(handle(next), end - next);
	}

	return matches;
}
