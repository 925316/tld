#pragma once

#include "game/abi.hpp"
#include "game/il2cpp_api.hpp"

// Iterates every element of a static List<T> field (found by class name).
// Used for systems that expose their instances through a static list
// (HarvestableManager.m_Harvestables, MapDetailManager.s_MapDetails, ...).
inline std::map<std::string, void*>& class_cache()
{
	static std::map<std::string, void*> cache;
	return cache;
}

inline void clear_class_cache()
{
	std::map<std::string, void*>().swap(class_cache());
}

inline void* cached_class(const char* class_name)
{
	std::map<std::string, void*>& cache = class_cache();
	auto it = cache.find(class_name);
	if (it != cache.end()) return it->second;

	void* klass = il2cpp::find_class("", class_name);
	cache[class_name] = klass;
	return klass;
}

template<typename F>
inline bool for_each_static_list(const char* class_name, const char* field_name, F&& func)
{
	void* klass = cached_class(class_name);
	if (!klass) return false;

	void* list = il2cpp::get_static_field_value(klass, field_name);
	if (!list) return false;

	void* items = managed_list_items(list);
	int count = managed_list_count(list);
	if (count > 65536) count = 65536;
	for (int i = 0; i < count; ++i)
	{
		if (void* item = managed_array_at(items, i)) func(item);
	}
	return true;
}
