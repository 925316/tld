#pragma once

// Thin wrappers over the IL2CPP runtime API exported by GameAssembly.dll.
// They allow looking up classes and reading static fields by name, which is
// useful when there is no game instance to read a static from.
namespace il2cpp
{
	// Resolves the exported il2cpp_* entry points. Safe to call repeatedly.
	bool initialize();
	void shutdown();

	// Returns the Il2CppImage* of the named assembly (e.g. "Assembly-CSharp").
	void* get_image(const char* assembly_name);

	// Returns the Il2CppClass* for a type, or nullptr.
	void* find_class(const char* namespaze, const char* class_name);

	// Reads a static field by name. For reference-type fields the returned
	// value is the object pointer; returns nullptr when unavailable.
	void* get_static_field_value(void* klass, const char* field_name);

	// Offset of an instance field within its object, or 0 when not found.
	uintptr_t get_field_offset(void* klass, const char* field_name);
}
