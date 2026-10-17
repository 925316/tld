#pragma once

#include <string>
#include <string_view>

#include "memory/handle.hpp"
#include "memory/range.hpp"

namespace memory
{
	// A loaded module, addressed by name. It doubles as the scan range and the
	// export table, so callers never touch GetModuleHandle themselves.
	class module : public range
	{
	public:
		explicit module(std::string_view name);

		handle get_export(std::string_view symbol_name) const;

		bool loaded() const { return m_loaded; }
		std::string_view name() const { return m_name; }

	private:
		std::string m_name;
		bool m_loaded = false;
	};
}
