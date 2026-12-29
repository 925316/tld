#include "stdafx.hpp"
#include "services/translation.hpp"

#include <nlohmann/json.hpp>

#include <atomic>
#include <cstdint>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>

#include "services/http_client.hpp"

namespace services::translation::detail
{
	const char* builtin_zh_hans_json();
}

namespace
{
	// Mirror routes for the language files, tried in order until one answers.
	struct route
	{
		const char* m_name;
		const char* m_base;
	};

	constexpr route g_routes[] = {
		{ "raw", "https://raw.githubusercontent.com/925316/tld/main/docs/languages/" },
		{ "jsdelivr", "https://cdn.jsdelivr.net/gh/925316/tld@main/docs/languages/" },
	};

	using string_table = std::unordered_map<std::string, std::string>;
	using table_pointer = std::shared_ptr<const string_table>;

	struct builtin_language
	{
		const char* m_code;
		const char* m_name;
		const char* (*m_json)();
	};

	// Generated from docs/languages/zh-Hans.json by cmake/embed_translations.cmake.
	constexpr builtin_language g_builtins[] = {
		{ "zh-Hans", "简体中文", &services::translation::detail::builtin_zh_hans_json },
	};

	// Bumped on every table change. A remote response may only take effect and
	// report status while the selection it started with is still current.
	using selection_generation = std::uint64_t;
	selection_generation g_selection = 0;
	std::mutex g_selection_mutex;

	// Read on the render thread without a lock, replaced by the fetch thread.
	table_pointer g_table;

	// A label pointer handed to imgui must stay valid, so replaced tables are
	// retired instead of freed.
	std::mutex g_retired_mutex;
	std::vector<table_pointer> g_retired_tables;

	std::atomic<services::translation::LoadStatus> g_status{ services::translation::LoadStatus::IDLE };
	std::atomic<bool> g_request_running{ false };
	std::atomic<bool> g_shutdown{ false };

	std::mutex g_worker_mutex;
	std::thread g_worker_thread;

	std::mutex g_info_mutex;
	std::string g_status_text = "English (default)";
	std::string g_language;

	std::vector<std::pair<std::string, std::string>> builtin_languages()
	{
		std::vector<std::pair<std::string, std::string>> languages;
		for (const builtin_language& builtin : g_builtins)
		{
			languages.emplace_back(builtin.m_code, builtin.m_name);
		}
		return languages;
	}

	std::vector<std::pair<std::string, std::string>> g_languages = builtin_languages();

	const builtin_language* find_builtin(const std::string& code)
	{
		for (const builtin_language& builtin : g_builtins)
		{
			if (code == builtin.m_code) return &builtin;
		}
		return nullptr;
	}

	table_pointer parse_table(const std::string& body, std::string& error)
	{
		const nlohmann::json parsed = nlohmann::json::parse(body, nullptr, false);
		if (parsed.is_discarded() || !parsed.contains("strings") || !parsed["strings"].is_object())
		{
			error = "no \"strings\" object";
			return nullptr;
		}

		auto table = std::make_shared<string_table>();
		for (const auto& entry : parsed["strings"].items())
		{
			if (!entry.value().is_string()) continue;

			std::string translated = entry.value().get<std::string>();
			if (translated.empty()) continue;

			table->emplace(entry.key(), std::move(translated));
		}

		return table;
	}

	void set_status(services::translation::LoadStatus status, std::string text)
	{
		{
			std::lock_guard lock(g_info_mutex);
			g_status_text = std::move(text);
		}

		g_status.store(status);
	}

	void commit_table(table_pointer table, const std::string& code)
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

	void select_table(table_pointer table, const std::string& code)
	{
		std::lock_guard lock(g_selection_mutex);
		++g_selection;
		commit_table(std::move(table), code);
	}

	void finish_remote_table(table_pointer table, const std::string& code, selection_generation generation,
		const std::string& loaded_text)
	{
		std::lock_guard lock(g_selection_mutex);
		if (g_selection != generation) return;

		++g_selection;
		commit_table(std::move(table), code);
		set_status(services::translation::LoadStatus::LOADED, loaded_text);
	}

	void set_status_if_selected(selection_generation generation, services::translation::LoadStatus status, std::string text)
	{
		std::lock_guard lock(g_selection_mutex);
		if (g_selection != generation) return;

		set_status(status, std::move(text));
	}

	selection_generation capture_selection()
	{
		std::lock_guard lock(g_selection_mutex);
		return g_selection;
	}

	bool fetch_file(const std::string& path, std::string& body, std::string& used_route, std::string& error)
	{
		for (const route& current : g_routes)
		{
			if (g_shutdown.load(std::memory_order_acquire))
			{
				error = "cancelled";
				return false;
			}

			error.clear();
			if (services::http_client::get(std::string(current.m_base) + path, body, error))
			{
				used_route = current.m_name;
				return true;
			}
		}

		return false;
	}

	// Runs the blocking request on a worker thread so the game never stalls.
	// Only one request is in flight at a time.
	void run_request(std::string path, const std::string& what,
		std::function<void(const std::string& body, const std::string& route, selection_generation)> on_success)
	{
		std::lock_guard<std::mutex> worker_lock(g_worker_mutex);
		if (g_shutdown.load(std::memory_order_acquire)) return;
		if (g_request_running.exchange(true)) return;

		if (g_worker_thread.joinable())
		{
			g_worker_thread.join();
		}

		const selection_generation generation = capture_selection();
		set_status(services::translation::LoadStatus::LOADING, "fetching " + what + "...");

		g_worker_thread = std::thread([path = std::move(path), what, generation, on_success = std::move(on_success)]()
			{
				std::string body;
				std::string used_route;
				std::string error;
				const bool ok = fetch_file(path, body, used_route, error);

				if (!ok)
				{
					set_status_if_selected(generation, services::translation::LoadStatus::FAILED, what + " failed: " + error);
					g_request_running.store(false);
					return;
				}

				on_success(body, used_route, generation);
				g_request_running.store(false);
			});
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
	run_request("index.json", "index.json", [](const std::string& body, const std::string& route, selection_generation generation)
		{
			const nlohmann::json parsed = nlohmann::json::parse(body, nullptr, false);
			if (parsed.is_discarded() || !parsed.is_object())
			{
				set_status_if_selected(generation, LoadStatus::FAILED, "index.json is not a json object (via " + route + ")");
				return;
			}

			std::vector<std::pair<std::string, std::string>> languages = builtin_languages();
			for (const auto& entry : parsed.items())
			{
				if (find_builtin(entry.key())) continue;

				languages.emplace_back(entry.key(), entry.value().is_string() ? entry.value().get<std::string>() : entry.key());
			}

			const bool listed = !parsed.empty();
			const size_t count = languages.size();
			{
				std::lock_guard lock(g_info_mutex);
				g_languages = std::move(languages);
			}

			set_status_if_selected(generation, listed ? LoadStatus::IDLE : LoadStatus::FAILED,
				listed ? std::to_string(count) + " languages available (via " + route + ")"
					: "index.json lists no language");
		});
}

void services::translation::request_language(const std::string& code)
{
	if (const builtin_language* builtin = find_builtin(code))
	{
		std::string error;
		table_pointer table = parse_table(builtin->m_json(), error);
		if (!table)
		{
			set_status(LoadStatus::FAILED, code + ": " + error + " (built-in)");
			return;
		}

		const size_t count = table->size();
		select_table(std::move(table), code);
		set_status(LoadStatus::LOADED, code + ": " + std::to_string(count) + " strings (built-in)");
		return;
	}

	run_request(code + ".json", code + ".json", [code](const std::string& body, const std::string& route, selection_generation generation)
		{
			std::string error;
			table_pointer table = parse_table(body, error);
			if (!table)
			{
				set_status_if_selected(generation, LoadStatus::FAILED, code + ": " + error + " (via " + route + ")");
				return;
			}

			const size_t count = table->size();
			finish_remote_table(std::move(table), code, generation,
				code + ": " + std::to_string(count) + " strings (via " + route + ")");
		});
}

void services::translation::reset_to_english()
{
	select_table(table_pointer(), std::string());
	set_status(LoadStatus::IDLE, "English (default)");
}

services::translation::LoadStatus services::translation::status()
{
	return g_status.load();
}

// Both of these hand out a copy: the fetch thread rewrites the strings under the
// mutex, so returning c_str() would leave the render thread reading freed memory.
std::string services::translation::status_text()
{
	std::lock_guard lock(g_info_mutex);
	return g_status_text;
}

std::vector<std::pair<std::string, std::string>> services::translation::languages()
{
	std::lock_guard lock(g_info_mutex);
	return g_languages;
}

std::string services::translation::current_language()
{
	std::lock_guard lock(g_info_mutex);
	return g_language;
}

std::vector<std::string> services::translation::all_keys()
{
	std::vector<std::string> keys;

	for (const builtin_language& builtin : g_builtins)
	{
		const nlohmann::json parsed = nlohmann::json::parse(builtin.m_json(), nullptr, false);
		if (parsed.is_discarded() || !parsed.contains("strings") || !parsed["strings"].is_object()) continue;

		for (const auto& entry : parsed["strings"].items())
		{
			keys.push_back(entry.key());
		}
	}

	return keys;
}

void services::translation::shutdown()
{
	g_shutdown.store(true, std::memory_order_release);

	std::thread worker;
	{
		std::lock_guard<std::mutex> lock(g_worker_mutex);
		worker = std::move(g_worker_thread);
	}
	if (worker.joinable())
	{
		worker.join();
	}

	table_pointer previous;
	{
		std::lock_guard<std::mutex> lock(g_selection_mutex);
		++g_selection;
		previous = std::atomic_exchange(&g_table, table_pointer());
	}
	previous.reset();

	{
		std::lock_guard<std::mutex> lock(g_retired_mutex);
		g_retired_tables.clear();
	}

	{
		std::lock_guard<std::mutex> lock(g_info_mutex);
		g_languages = builtin_languages();
		g_language.clear();
		g_status_text = "English (default)";
	}

	g_request_running.store(false);
	g_status.store(services::translation::LoadStatus::IDLE);
}
