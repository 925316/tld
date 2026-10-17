#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <type_traits>

namespace memory
{
	// A chainable pointer. A scan returns one, then add/sub/rip walk it to the
	// thing you actually want, and as<T>() or read<T>() gets it out:
	//
	//     auto fn = module.scan(pattern("48 8B 05 ? ? ? ?"));
	//     if (fn) some_global = fn->add(3).rip().as<fn_type>();
	class handle
	{
	public:
		handle() = default;
		explicit handle(uintptr_t address) : m_address(address) {}

		template<typename T>
		T as() const
		{
			if constexpr (std::is_lvalue_reference_v<T>)
				return *reinterpret_cast<std::remove_reference_t<T>*>(m_address);
			else if constexpr (std::is_pointer_v<T>)
				return reinterpret_cast<T>(m_address);
			else
				return static_cast<T>(m_address);
		}

		template<typename T>
		T read() const
		{
			return *reinterpret_cast<const T*>(m_address);
		}

		template<typename T>
		void write(T value) const
		{
			*reinterpret_cast<T*>(m_address) = value;
		}

		handle add(ptrdiff_t offset) const { return handle(m_address + offset); }
		handle sub(ptrdiff_t offset) const { return handle(m_address - offset); }

		// Follows a rip-relative operand: the 4 byte displacement sitting at this
		// address is relative to the byte after it.
		handle rip() const
		{
			if (!valid()) return handle();

			return add(read<int32_t>()).add(4);
		}

		bool valid() const { return m_address != 0; }
		uintptr_t address() const { return m_address; }

		explicit operator bool() const { return valid(); }

		friend bool operator==(handle left, handle right) { return left.m_address == right.m_address; }
		friend bool operator!=(handle left, handle right) { return left.m_address != right.m_address; }

	private:
		uintptr_t m_address = 0;
	};
}
