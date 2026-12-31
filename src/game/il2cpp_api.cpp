#include "stdafx.hpp"
#include "game/abi.hpp"
#include "game/il2cpp_api.hpp"
#include "memory/module.hpp"

namespace il2cpp
{
	namespace
	{
		bool image_name_matches(const char* name, const char* assembly_name)
		{
			if (!name || !assembly_name) return false;
			const size_t name_length = std::strlen(name);
			const size_t assembly_length = std::strlen(assembly_name);
			if (name_length == assembly_length) return _strnicmp(name, assembly_name, name_length) == 0;
			return name_length == assembly_length + 4 && _strnicmp(name, assembly_name, assembly_length) == 0 &&
				_stricmp(name + assembly_length, ".dll") == 0;
		}
	}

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

	bool initialize()
	{
		if (initialized) return true;

		memory::module game_assembly("GameAssembly.dll");
		if (!game_assembly.loaded()) return false;

		domain_get = game_assembly.get_export("il2cpp_domain_get").as<domain_get_fn>();
		domain_get_assemblies = game_assembly.get_export("il2cpp_domain_get_assemblies").as<domain_get_assemblies_fn>();
		assembly_get_image = game_assembly.get_export("il2cpp_assembly_get_image").as<assembly_get_image_fn>();
		image_get_name = game_assembly.get_export("il2cpp_image_get_name").as<image_get_name_fn>();
		class_from_name = game_assembly.get_export("il2cpp_class_from_name").as<class_from_name_fn>();
		class_get_field_from_name = game_assembly.get_export("il2cpp_class_get_field_from_name").as<class_get_field_from_name_fn>();
		field_get_offset = game_assembly.get_export("il2cpp_field_get_offset").as<field_get_offset_fn>();
		field_static_get_value = game_assembly.get_export("il2cpp_field_static_get_value").as<field_static_get_value_fn>();

		initialized = domain_get && domain_get_assemblies && assembly_get_image && image_get_name &&
			class_from_name && class_get_field_from_name;

		if (!initialized)
		{
			std::cout << "[ERROR] il2cpp API lookup failed\n";
		}
		return initialized;
	}

	void shutdown()
	{
		domain_get = nullptr;
		domain_get_assemblies = nullptr;
		assembly_get_image = nullptr;
		image_get_name = nullptr;
		class_from_name = nullptr;
		class_get_field_from_name = nullptr;
		field_get_offset = nullptr;
		field_static_get_value = nullptr;
		initialized = false;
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
			if (image_name_matches(name, assembly_name)) return image;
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
