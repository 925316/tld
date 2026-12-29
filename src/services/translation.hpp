#pragma once

#include <string>
#include <utility>
#include <vector>

namespace services::translation
{
	enum class LoadStatus
	{
		IDLE,
		LOADING,
		LOADED,
		FAILED,
	};

	// Translates a menu label, falling back to the english text when nothing is
	// loaded or the table has no entry. English is the default, so an untouched
	// menu never talks to the network.
	const char* tr(const char* english);

	void request_index();

	// Built-in languages load from the embedded table synchronously; every other
	// code is fetched.
	void request_language(const std::string& code);
	void reset_to_english();

	LoadStatus status();
	std::string status_text();

	// Language code -> display name; built-ins are present from startup and remote
	// entries are merged in once the index has been fetched.
	std::vector<std::pair<std::string, std::string>> languages();
	std::string current_language();

	// Keys of the embedded tables, used to build the translation template.
	std::vector<std::string> all_keys();

	void shutdown();
}
