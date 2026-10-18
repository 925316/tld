#include "stdafx.hpp"
#include "memory/module.hpp"

memory::module::module(std::string_view name) : m_name(name)
{
	const HMODULE module_handle = GetModuleHandleA(m_name.c_str());
	if (!module_handle) return;

	MODULEINFO info{};
	if (!GetModuleInformation(GetCurrentProcess(), module_handle, &info, sizeof(info))) return;

	m_base = handle(reinterpret_cast<uintptr_t>(info.lpBaseOfDll));
	m_size = info.SizeOfImage;
	m_loaded = true;
}

memory::handle memory::module::get_export(std::string_view symbol_name) const
{
	if (!m_loaded) return handle();

	const std::string symbol(symbol_name);
	return handle(reinterpret_cast<uintptr_t>(
		GetProcAddress(reinterpret_cast<HMODULE>(m_base.address()), symbol.c_str())));
}
