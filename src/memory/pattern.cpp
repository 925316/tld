#include "stdafx.hpp"
#include "memory/pattern.hpp"

namespace
{
	int hex_value(char digit)
	{
		if (digit >= '0' && digit <= '9') return digit - '0';
		if (digit >= 'a' && digit <= 'f') return digit - 'a' + 10;
		if (digit >= 'A' && digit <= 'F') return digit - 'A' + 10;

		return -1;
	}
}

memory::pattern::pattern(std::string_view ida_signature)
{
	m_bytes.reserve(ida_signature.size() / 2);
	m_mask.reserve(ida_signature.size() / 2);

	for (size_t index = 0; index < ida_signature.size(); ++index)
	{
		const char current = ida_signature[index];
		if (current == ' ' || current == '\t') continue;

		if (current == '?')
		{
			m_bytes.push_back(0);
			m_mask.push_back(0);
			continue;
		}

		if (index + 1 >= ida_signature.size()) break;

		const int high = hex_value(current);
		const int low = hex_value(ida_signature[index + 1]);
		if (high < 0 || low < 0)
		{
			// A malformed signature must not look like a shorter valid one.
			m_bytes.clear();
			m_mask.clear();
			return;
		}

		m_bytes.push_back(static_cast<uint8_t>((high << 4) | low));
		m_mask.push_back(0xFF);
		++index;
	}
}
