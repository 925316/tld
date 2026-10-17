#pragma once

#include <cstddef>
#include <optional>
#include <vector>

#include "memory/handle.hpp"

namespace memory
{
	class pattern;

	// A contiguous block of memory to scan: usually a module, but any
	// base + size pair works.
	class range
	{
	public:
		range() = default;
		range(handle base, size_t size) : m_base(base), m_size(size) {}

		handle begin() const { return m_base; }
		handle end() const { return handle(m_base.address() + m_size); }
		size_t size() const { return m_size; }

		bool contains(handle address) const
		{
			return address.address() >= m_base.address() && address.address() < m_base.address() + m_size;
		}

		std::optional<handle> scan(const pattern& signature) const;
		std::vector<handle> scan_all(const pattern& signature) const;

	protected:
		handle m_base;
		size_t m_size = 0;
	};
}
