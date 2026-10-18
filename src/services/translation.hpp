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

	// Fetches the list of languages available in the repository.
	void request_index();
	// Fetches and applies one of them.
	void request_language(const std::string& code);
	void reset_to_english();

	LoadStatus status();
	const char* status_text();

	// Language code -> display name; empty until the index has been fetched.
	std::vector<std::pair<std::string, std::string>> languages();
	const char* current_language();
}
