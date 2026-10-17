#include "pch.h"
#include "core/game.h"
#include "core/il2cpp_api.h"

namespace il2cpp
{
	using domain_get_fn = void* (*)();
	using domain_get_assemblies_fn = void** (*)(void*, size_t*);
	using assembly_get_image_fn = void* (*)(void*);
	using image_get_name_fn = const char* (*)(void*);
	using class_from_name_fn = void* (*)(void*, const char*, const char*);
	using class_get_field_from_name_fn = void* (*)(void*, const char*);
	using field_get_offset_fn = uintptr_t(*)(void*);
	using field_static_get_value_fn = void (*)(void*, void*);

	domain_get_fn domain_get = nullptr;
	domain_get_assemblies_fn domain_get_assemblies = nullptr;
	assembly_get_image_fn assembly_get_image = nullptr;
	image_get_name_fn image_get_name = nullptr;
	class_from_name_fn class_from_name = nullptr;
	class_get_field_from_name_fn class_get_field_from_name = nullptr;
	field_get_offset_fn field_get_offset = nullptr;
	field_static_get_value_fn field_static_get_value = nullptr;

	bool initialized = false;

	template<typename T>
	T load_export(HMODULE module, const char* name)
	{
		return reinterpret_cast<T>(GetProcAddress(module, name));
	}

	bool initialize()
	{
		if (initialized) return true;

		HMODULE module = GetModuleHandleA("GameAssembly.dll");
		if (!module) return false;

		domain_get = load_export<domain_get_fn>(module, "il2cpp_domain_get");
		domain_get_assemblies = load_export<domain_get_assemblies_fn>(module, "il2cpp_domain_get_assemblies");
		assembly_get_image = load_export<assembly_get_image_fn>(module, "il2cpp_assembly_get_image");
		image_get_name = load_export<image_get_name_fn>(module, "il2cpp_image_get_name");
		class_from_name = load_export<class_from_name_fn>(module, "il2cpp_class_from_name");
		class_get_field_from_name = load_export<class_get_field_from_name_fn>(module, "il2cpp_class_get_field_from_name");
		field_get_offset = load_export<field_get_offset_fn>(module, "il2cpp_field_get_offset");
		field_static_get_value = load_export<field_static_get_value_fn>(module, "il2cpp_field_static_get_value");

		initialized = domain_get && domain_get_assemblies && assembly_get_image && image_get_name &&
			class_from_name && class_get_field_from_name;

		if (!initialized)
		{
			std::cout << "[ERROR] il2cpp API lookup failed\n";
		}
		return initialized;
	}

	void* get_image(const char* assembly_name)
	{
		if (!initialize() || !assembly_name) return nullptr;

		void* domain = domain_get();
		if (!domain) return nullptr;

		size_t count = 0;
		void** assemblies = domain_get_assemblies(domain, &count);
		if (!assemblies) return nullptr;

		for (size_t i = 0; i < count; ++i)
		{
			void* image = assembly_get_image(assemblies[i]);
			if (!image) continue;
			const char* name = image_get_name(image);
			if (name && std::strcmp(name, assembly_name) == 0) return image;
		}
		return nullptr;
	}

	void* find_class(const char* namespaze, const char* class_name)
	{
		if (!initialize()) return nullptr;
		void* image = get_image("Assembly-CSharp");
		if (!image) return nullptr;
		return class_from_name(image, namespaze ? namespaze : "", class_name);
	}

	void* get_static_field_value(void* klass, const char* field_name)
	{
		if (!klass || !field_name || !class_get_field_from_name || !field_static_get_value) return nullptr;

		void* field = class_get_field_from_name(klass, field_name);
		if (!field) return nullptr;

		void* value = nullptr;
		field_static_get_value(field, &value);
		return value;
	}

	uintptr_t get_field_offset(void* klass, const char* field_name)
	{
		if (!klass || !field_name || !class_get_field_from_name || !field_get_offset) return 0;

		void* field = class_get_field_from_name(klass, field_name);
		if (!field) return 0;
		return field_get_offset(field);
	}
}
