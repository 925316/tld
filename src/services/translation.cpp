#include "pch.h"
#include "services/translation.hpp"

#include <nlohmann/json.hpp>

#include <atomic>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <unordered_map>

#include "services/http_client.hpp"

namespace
{
	// Where the language files live. Fetched, never written: the DLL keeps no
	// files of its own.
	constexpr const char* g_base_url = "https://raw.githubusercontent.com/925316/tld/main/Languages/";

	using string_table = std::unordered_map<std::string, std::string>;
	using table_pointer = std::shared_ptr<const string_table>;

	// Read on the render thread without a lock, replaced by the fetch thread.
	table_pointer g_table;

	// Once a language is applied, a label pointer handed to imgui must stay
	// valid. Swapping the table while a frame still uses the previous strings
	// would dangle, so old tables are retired instead of freed.
	std::mutex g_retired_mutex;
	std::vector<table_pointer> g_retired_tables;

	std::atomic<services::translation::LoadStatus> g_status{ services::translation::LoadStatus::IDLE };
	std::atomic<bool> g_request_running{ false };

	std::mutex g_info_mutex;
	std::string g_status_text = "English (default)";
	std::string g_language;
	std::vector<std::pair<std::string, std::string>> g_languages;


	void set_status(services::translation::LoadStatus status, std::string text)
	{
		{
			std::lock_guard lock(g_info_mutex);
			g_status_text = std::move(text);
		}

		g_status.store(status);
	}

	void apply_table(table_pointer table, const std::string& code)
	{
		const table_pointer previous = std::atomic_exchange(&g_table, std::move(table));
		if (previous)
		{
			std::lock_guard lock(g_retired_mutex);
			g_retired_tables.push_back(previous);
		}

		{
			std::lock_guard lock(g_info_mutex);
			g_language = code;
		}
	}

	// Runs the blocking request on a worker thread so the game never stalls.
	// Only one request is in flight at a time.
	void run_request(std::string url, const std::string& what, std::function<void(const std::string&)> on_success)
	{
		if (g_request_running.exchange(true)) return;

		set_status(services::translation::LoadStatus::LOADING, "fetching " + what + "...");

		std::thread([url = std::move(url), what, on_success = std::move(on_success)]()
			{
				std::string body;
				std::string error;
				const bool ok = services::http_client::get(url, body, error);

				g_request_running.store(false);

				if (!ok)
				{
					set_status(services::translation::LoadStatus::FAILED, what + " failed: " + error);
					return;
				}

				on_success(body);
			}).detach();
	}
}

const char* services::translation::tr(const char* english)
{
	if (!english) return "";

	const table_pointer table = std::atomic_load(&g_table);
	if (!table) return english;

	const string_table::const_iterator found = table->find(english);
	return found == table->end() ? english : found->second.c_str();
}

void services::translation::request_index()
{
	run_request(std::string(g_base_url) + "index.json", "index.json", [](const std::string& body)
		{
			const nlohmann::json parsed = nlohmann::json::parse(body, nullptr, false);
			if (parsed.is_discarded() || !parsed.is_object())
			{
				set_status(LoadStatus::FAILED, "index.json is not a json object");
				return;
			}

			std::vector<std::pair<std::string, std::string>> languages;
			for (const auto& entry : parsed.items())
				languages.emplace_back(entry.key(), entry.value().is_string() ? entry.value().get<std::string>() : entry.key());

			const size_t count = languages.size();
			{
				std::lock_guard lock(g_info_mutex);
				g_languages = std::move(languages);
			}

			set_status(count ? LoadStatus::IDLE : LoadStatus::FAILED,
				count ? std::to_string(count) + " languages available" : "index.json lists no language");
		});
}

void services::translation::request_language(const std::string& code)
{
	run_request(std::string(g_base_url) + code + ".json", code + ".json", [code](const std::string& body)
		{
			const nlohmann::json parsed = nlohmann::json::parse(body, nullptr, false);
			if (parsed.is_discarded() || !parsed.contains("strings") || !parsed["strings"].is_object())
			{
				set_status(LoadStatus::FAILED, code + ": no \"strings\" object");
				return;
			}

			auto table = std::make_shared<string_table>();
			for (const auto& entry : parsed["strings"].items())
			{
				if (!entry.value().is_string()) continue;

				std::string translated = entry.value().get<std::string>();
				if (translated.empty()) continue;

				table->emplace(entry.key(), std::move(translated));
			}

			const size_t count = table->size();
			apply_table(std::move(table), code);
			set_status(LoadStatus::LOADED, code + ": " + std::to_string(count) + " strings");
		});
}

void services::translation::reset_to_english()
{
	apply_table(table_pointer(), std::string());
	set_status(LoadStatus::IDLE, "English (default)");
}

services::translation::LoadStatus services::translation::status()
{
	return g_status.load();
}

const char* services::translation::status_text()
{
	std::lock_guard lock(g_info_mutex);
	return g_status_text.c_str();
}

std::vector<std::pair<std::string, std::string>> services::translation::languages()
{
	std::lock_guard lock(g_info_mutex);
	return g_languages;
}

const char* services::translation::current_language()
{
	std::lock_guard lock(g_info_mutex);
	return g_language.c_str();
}
