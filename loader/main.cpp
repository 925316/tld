#define WIN32_LEAN_AND_MEAN
#define NOMINMAX

#include <fcntl.h>
#include <io.h>
#include <windows.h>
#include <tlhelp32.h>

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>

#include "shellcode_contract.h"
#include "tld_shellcode_blob.hpp"

namespace
{
	constexpr DWORD kPayloadResourceId = 101;
	constexpr DWORD kInjectionWaitMilliseconds = 30000;
	constexpr DWORD kReadyWaitMilliseconds = 60000;

	class handle
	{
	public:
		explicit handle(HANDLE value = nullptr) : m_value(value) {}

		~handle()
		{
			reset();
		}

		handle(const handle&) = delete;
		handle& operator=(const handle&) = delete;

		HANDLE get() const
		{
			return m_value;
		}

		bool valid() const
		{
			return m_value && m_value != INVALID_HANDLE_VALUE;
		}

		void reset(HANDLE value = nullptr)
		{
			if (valid()) CloseHandle(m_value);
			m_value = value;
		}

	private:
		HANDLE m_value;
	};

	struct options
	{
		std::wstring game_exe;
		bool attach_only = false;
		bool unload = false;
		bool reload = false;
		bool help = false;
	};

	struct module_info
	{
		std::uintptr_t base = 0;
		std::wstring path;
	};

	std::wstring win_error(DWORD code)
	{
		wchar_t* buffer = nullptr;
		const DWORD length = FormatMessageW(
			FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
			nullptr, code, 0, reinterpret_cast<wchar_t*>(&buffer), 0, nullptr);
		std::wstring message = length && buffer ? std::wstring(buffer, length) : L"unknown error";
		if (buffer) LocalFree(buffer);
		while (!message.empty() && (message.back() == L'\r' || message.back() == L'\n')) message.pop_back();
		return message + L" (error " + std::to_wstring(code) + L")";
	}

	std::wstring hex_value(std::uintptr_t value)
	{
		wchar_t buffer[32]{};
		swprintf(buffer, sizeof(buffer) / sizeof(buffer[0]), L"0x%llX", static_cast<unsigned long long>(value));
		return buffer;
	}

	std::wstring file_name(const std::wstring& path)
	{
		const size_t position = path.find_last_of(L"\\/");
		return position == std::wstring::npos ? path : path.substr(position + 1);
	}

	std::wstring parent_dir(const std::wstring& path)
	{
		const size_t position = path.find_last_of(L"\\/");
		if (position == std::wstring::npos) return {};
		std::wstring parent = path.substr(0, position);
		if (parent.size() == 2 && parent[1] == L':') parent.push_back(L'\\');
		return parent;
	}

	std::wstring join_path(const std::wstring& directory, const std::wstring& leaf)
	{
		if (directory.empty()) return leaf;
		const wchar_t last = directory.back();
		if (last == L'\\' || last == L'/') return directory + leaf;
		return directory + L'\\' + leaf;
	}

	bool file_exists(const std::wstring& path)
	{
		const DWORD attributes = GetFileAttributesW(path.c_str());
		return attributes != INVALID_FILE_ATTRIBUTES && !(attributes & FILE_ATTRIBUTE_DIRECTORY);
	}

	std::wstring current_module_path()
	{
		std::vector<wchar_t> buffer(MAX_PATH);
		for (;;)
		{
			const DWORD length = GetModuleFileNameW(nullptr, buffer.data(), static_cast<DWORD>(buffer.size()));
			if (length == 0) return {};
			if (length < buffer.size()) return std::wstring(buffer.data(), length);
			if (buffer.size() >= 65536) return {};
			buffer.resize(buffer.size() * 2);
		}
	}

	std::wstring current_directory()
	{
		std::vector<wchar_t> buffer(MAX_PATH);
		for (;;)
		{
			const DWORD length = GetCurrentDirectoryW(static_cast<DWORD>(buffer.size()), buffer.data());
			if (length == 0) return {};
			if (length < buffer.size()) return std::wstring(buffer.data(), length);
			if (buffer.size() >= 65536) return {};
			buffer.resize(buffer.size() * 2);
		}
	}

	std::wstring environment_value(const wchar_t* name)
	{
		const DWORD required = GetEnvironmentVariableW(name, nullptr, 0);
		if (required == 0) return {};
		std::vector<wchar_t> buffer(required);
		const DWORD length = GetEnvironmentVariableW(name, buffer.data(), required);
		return length ? std::wstring(buffer.data(), length) : std::wstring();
	}

	std::wstring widen(const std::string& value)
	{
		if (value.empty()) return {};
		UINT code_page = CP_UTF8;
		DWORD flags = MB_ERR_INVALID_CHARS;
		int length = MultiByteToWideChar(code_page, flags, value.data(), static_cast<int>(value.size()), nullptr, 0);
		if (length <= 0)
		{
			code_page = CP_ACP;
			flags = 0;
			length = MultiByteToWideChar(code_page, flags, value.data(), static_cast<int>(value.size()), nullptr, 0);
		}
		if (length <= 0) return {};
		std::wstring result(static_cast<size_t>(length), L'\0');
		MultiByteToWideChar(code_page, flags, value.data(), static_cast<int>(value.size()), result.data(), length);
		return result;
	}

	bool read_text_file(const std::wstring& path, std::string& contents)
	{
		handle file(CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
			nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr));
		if (!file.valid()) return false;
		LARGE_INTEGER size{};
		if (!GetFileSizeEx(file.get(), &size) || size.QuadPart < 0 || size.QuadPart > 16LL * 1024 * 1024) return false;
		contents.resize(static_cast<size_t>(size.QuadPart));
		size_t offset = 0;
		while (offset < contents.size())
		{
			const DWORD chunk = static_cast<DWORD>(std::min<size_t>(contents.size() - offset, 1024 * 1024));
			DWORD read = 0;
			if (!ReadFile(file.get(), contents.data() + offset, chunk, &read, nullptr) || read == 0) return false;
			offset += read;
		}
		return true;
	}

	std::vector<std::string> vdf_values(const std::string& text, const char* key)
	{
		std::vector<std::string> tokens;
		size_t index = text.size() >= 3 && static_cast<unsigned char>(text[0]) == 0xEF &&
			static_cast<unsigned char>(text[1]) == 0xBB && static_cast<unsigned char>(text[2]) == 0xBF ? 3 : 0;
		while (index < text.size())
		{
			if (text[index] != '"')
			{
				++index;
				continue;
			}
			++index;
			std::string token;
			while (index < text.size() && text[index] != '"')
			{
				if (text[index] == '\\' && index + 1 < text.size())
				{
					token.push_back(text[index + 1]);
					index += 2;
					continue;
				}
				token.push_back(text[index++]);
			}
			if (index < text.size()) ++index;
			tokens.push_back(std::move(token));
		}

		std::vector<std::string> values;
		for (size_t position = 0; position + 1 < tokens.size(); ++position)
		{
			if (_stricmp(tokens[position].c_str(), key) == 0) values.push_back(tokens[position + 1]);
		}
		return values;
	}

	std::wstring registry_string(HKEY root, const wchar_t* key_path, const wchar_t* value_name)
	{
		HKEY key = nullptr;
		if (RegOpenKeyExW(root, key_path, 0, KEY_READ, &key) != ERROR_SUCCESS) return {};
		DWORD type = 0;
		DWORD bytes = 0;
		LSTATUS status = RegQueryValueExW(key, value_name, nullptr, &type, nullptr, &bytes);
		if (status != ERROR_SUCCESS || (type != REG_SZ && type != REG_EXPAND_SZ) || bytes < sizeof(wchar_t) || bytes > 65536)
		{
			RegCloseKey(key);
			return {};
		}
		std::vector<wchar_t> buffer(bytes / sizeof(wchar_t) + 1, L'\0');
		status = RegQueryValueExW(key, value_name, nullptr, &type, reinterpret_cast<BYTE*>(buffer.data()), &bytes);
		RegCloseKey(key);
		if (status != ERROR_SUCCESS) return {};
		std::wstring value(buffer.data());
		if (type != REG_EXPAND_SZ) return value;
		std::vector<wchar_t> expanded(32768, L'\0');
		const DWORD length = ExpandEnvironmentStringsW(value.c_str(), expanded.data(), static_cast<DWORD>(expanded.size()));
		if (length == 0 || length > expanded.size()) return value;
		return std::wstring(expanded.data(), length - 1);
	}

	void add_candidate(std::vector<std::wstring>& candidates, const std::wstring& path)
	{
		if (path.empty()) return;
		for (const std::wstring& existing : candidates)
		{
			if (_wcsicmp(existing.c_str(), path.c_str()) == 0) return;
		}
		candidates.push_back(path);
	}

	void add_steam_candidates(std::vector<std::wstring>& candidates)
	{
		std::vector<std::wstring> roots;
		const std::wstring user_steam = registry_string(HKEY_CURRENT_USER, L"Software\\Valve\\Steam", L"SteamPath");
		const std::wstring machine_steam = registry_string(HKEY_LOCAL_MACHINE, L"SOFTWARE\\WOW6432Node\\Valve\\Steam", L"InstallPath");
		if (!user_steam.empty()) roots.push_back(user_steam);
		if (!machine_steam.empty() && _wcsicmp(machine_steam.c_str(), user_steam.c_str()) != 0) roots.push_back(machine_steam);

		std::vector<std::wstring> libraries = roots;
		for (const std::wstring& root : roots)
		{
			std::string text;
			if (!read_text_file(join_path(root, L"steamapps\\libraryfolders.vdf"), text)) continue;
			for (const std::string& value : vdf_values(text, "path"))
			{
				const std::wstring library = widen(value);
				if (!library.empty()) libraries.push_back(library);
			}
		}

		for (const std::wstring& library : libraries)
		{
			std::string manifest;
			if (read_text_file(join_path(library, L"steamapps\\appmanifest_305620.acf"), manifest))
			{
				for (const std::string& value : vdf_values(manifest, "installdir"))
				{
					const std::wstring folder = widen(value);
					if (!folder.empty()) add_candidate(candidates, join_path(library, L"steamapps\\common\\" + folder + L"\\tld.exe"));
				}
			}
			add_candidate(candidates, join_path(library, L"steamapps\\common\\TheLongDark\\tld.exe"));
		}
	}

	void add_drive_candidates(std::vector<std::wstring>& candidates)
	{
		wchar_t drives[512]{};
		if (GetLogicalDriveStringsW(static_cast<DWORD>(std::size(drives)), drives) == 0) return;
		for (const wchar_t* drive = drives; *drive; drive += std::wcslen(drive) + 1)
		{
			if (GetDriveTypeW(drive) != DRIVE_FIXED) continue;
			const std::wstring root(drive);
			add_candidate(candidates, join_path(root, L"Games\\TheLongDark\\tld.exe"));
			add_candidate(candidates, join_path(root, L"Games\\The Long Dark\\tld.exe"));
			add_candidate(candidates, join_path(root, L"TheLongDark\\tld.exe"));
			add_candidate(candidates, join_path(root, L"SteamLibrary\\steamapps\\common\\TheLongDark\\tld.exe"));
			add_candidate(candidates, join_path(root, L"Program Files (x86)\\Steam\\steamapps\\common\\TheLongDark\\tld.exe"));
		}
	}

	bool locate_game(const options& opts, std::wstring& result)
	{
		if (!opts.game_exe.empty())
		{
			if (!file_exists(opts.game_exe)) return false;
			result = opts.game_exe;
			return true;
		}

		std::vector<std::wstring> candidates;
		const std::wstring loader_path = current_module_path();
		if (!loader_path.empty()) add_candidate(candidates, join_path(parent_dir(loader_path), L"tld.exe"));
		const std::wstring working_directory = current_directory();
		if (!working_directory.empty()) add_candidate(candidates, join_path(working_directory, L"tld.exe"));
		const std::wstring environment_dir = environment_value(L"TLD_GAME_DIR");
		if (!environment_dir.empty()) add_candidate(candidates, join_path(environment_dir, L"tld.exe"));
		add_steam_candidates(candidates);
		add_drive_candidates(candidates);

		for (const std::wstring& candidate : candidates)
		{
			if (!file_exists(candidate)) continue;
			result = candidate;
			return true;
		}
		return false;
	}

	DWORD find_game_process()
	{
		handle snapshot(CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0));
		if (!snapshot.valid()) return 0;
		PROCESSENTRY32W entry{};
		entry.dwSize = sizeof(entry);
		DWORD pid = 0;
		if (Process32FirstW(snapshot.get(), &entry))
		{
			do
			{
				if (_wcsicmp(entry.szExeFile, L"tld.exe") == 0)
				{
					pid = entry.th32ProcessID;
					break;
				}
			} while (Process32NextW(snapshot.get(), &entry));
		}
		return pid;
	}

	bool find_module(DWORD pid, const wchar_t* name, module_info& info)
	{
		for (int attempt = 0; attempt < 10; ++attempt)
		{
			handle snapshot(CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, pid));
			if (!snapshot.valid())
			{
				if (GetLastError() == ERROR_BAD_LENGTH) Sleep(10);
				else return false;
				continue;
			}
			MODULEENTRY32W entry{};
			entry.dwSize = sizeof(entry);
			if (Module32FirstW(snapshot.get(), &entry))
			{
				do
				{
					if (_wcsicmp(entry.szModule, name) == 0 || _wcsicmp(file_name(entry.szExePath).c_str(), name) == 0)
					{
						info.base = reinterpret_cast<std::uintptr_t>(entry.modBaseAddr);
						info.path = entry.szExePath;
						return true;
					}
				} while (Module32NextW(snapshot.get(), &entry));
			}
			if (GetLastError() != ERROR_BAD_LENGTH) return false;
			Sleep(10);
		}
		return false;
	}

	struct window_search
	{
		DWORD pid;
		HWND window;
	};

	BOOL CALLBACK find_visible_window(HWND window, LPARAM parameter)
	{
		window_search* search = reinterpret_cast<window_search*>(parameter);
		DWORD pid = 0;
		GetWindowThreadProcessId(window, &pid);
		if (pid != search->pid || !IsWindowVisible(window)) return TRUE;
		search->window = window;
		return FALSE;
	}

	bool process_running(DWORD pid)
	{
		handle process(OpenProcess(SYNCHRONIZE, FALSE, pid));
		if (!process.valid()) return GetLastError() == ERROR_ACCESS_DENIED;
		return WaitForSingleObject(process.get(), 0) == WAIT_TIMEOUT;
	}

	enum class ready_wait
	{
		ready,
		exited,
		timed_out
	};

	ready_wait wait_for_game_ready(DWORD pid, DWORD timeout_ms)
	{
		const ULONGLONG started = GetTickCount64();
		for (;;)
		{
			module_info assembly;
			const bool assembly_loaded = find_module(pid, L"GameAssembly.dll", assembly);
			window_search search{ pid, nullptr };
			if (assembly_loaded)
			{
				EnumWindows(find_visible_window, reinterpret_cast<LPARAM>(&search));
				if (search.window) return ready_wait::ready;
			}
			if (!process_running(pid)) return ready_wait::exited;
			if (GetTickCount64() - started >= timeout_ms) return ready_wait::timed_out;
			Sleep(200);
		}
	}

	bool valid_x64_pe(const std::uint8_t* data, size_t size)
	{
		if (!data || size < sizeof(IMAGE_DOS_HEADER)) return false;
		IMAGE_DOS_HEADER dos{};
		std::memcpy(&dos, data, sizeof(dos));
		if (dos.e_magic != IMAGE_DOS_SIGNATURE || dos.e_lfanew <= 0) return false;
		const size_t nt_offset = static_cast<size_t>(dos.e_lfanew);
		const size_t fixed_nt_size = sizeof(DWORD) + sizeof(IMAGE_FILE_HEADER) + sizeof(WORD);
		if (nt_offset > size || size - nt_offset < fixed_nt_size) return false;
		DWORD signature = 0;
		IMAGE_FILE_HEADER header{};
		WORD magic = 0;
		std::memcpy(&signature, data + nt_offset, sizeof(signature));
		std::memcpy(&header, data + nt_offset + sizeof(DWORD), sizeof(header));
		std::memcpy(&magic, data + nt_offset + sizeof(DWORD) + sizeof(IMAGE_FILE_HEADER), sizeof(magic));
		return signature == IMAGE_NT_SIGNATURE && header.Machine == IMAGE_FILE_MACHINE_AMD64 &&
			magic == IMAGE_NT_OPTIONAL_HDR64_MAGIC;
	}

	struct payload_view
	{
		const std::uint8_t* data = nullptr;
		DWORD size = 0;
	};

	bool load_embedded_payload(payload_view& view, std::wstring& error)
	{
		const HRSRC resource = FindResourceW(nullptr, MAKEINTRESOURCEW(kPayloadResourceId), MAKEINTRESOURCEW(10));
		if (!resource)
		{
			error = L"embedded payload resource is missing: " + win_error(GetLastError());
			return false;
		}
		const HGLOBAL loaded_resource = LoadResource(nullptr, resource);
		view.size = SizeofResource(nullptr, resource);
		view.data = loaded_resource ? static_cast<const std::uint8_t*>(LockResource(loaded_resource)) : nullptr;
		if (!view.data || view.size == 0)
		{
			error = L"embedded payload resource is empty";
			return false;
		}
		if (!valid_x64_pe(view.data, view.size))
		{
			error = L"embedded payload is not a valid x64 DLL image";
			return false;
		}
		return true;
	}

	bool resolve_remote_proc(DWORD pid, FARPROC local_proc, std::uintptr_t& address, std::wstring& error)
	{
		HMODULE owner = nullptr;
		if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
			reinterpret_cast<LPCWSTR>(local_proc), &owner))
		{
			error = L"GetModuleHandleExW failed: " + win_error(GetLastError());
			return false;
		}
		wchar_t path_buffer[32768]{};
		const DWORD path_length = GetModuleFileNameW(owner, path_buffer, static_cast<DWORD>(std::size(path_buffer)));
		if (path_length == 0 || path_length >= std::size(path_buffer))
		{
			error = L"GetModuleFileNameW failed: " + win_error(GetLastError());
			return false;
		}
		const std::wstring owner_name = file_name(std::wstring(path_buffer, path_length));
		module_info remote_owner;
		if (!find_module(pid, owner_name.c_str(), remote_owner))
		{
			error = L"module " + owner_name + L" is not loaded in the target process";
			return false;
		}
		const std::uintptr_t offset = reinterpret_cast<std::uintptr_t>(local_proc) - reinterpret_cast<std::uintptr_t>(owner);
		address = remote_owner.base + offset;
		return true;
	}

	struct remote_apis
	{
		std::uintptr_t load_library_a = 0;
		std::uintptr_t get_proc_address = 0;
		std::uintptr_t get_last_error = 0;
		std::uintptr_t virtual_alloc = 0;
		std::uintptr_t virtual_protect = 0;
		std::uintptr_t virtual_free = 0;
		std::uintptr_t flush_instruction_cache = 0;
		std::uintptr_t rtl_add_function_table = 0;
		std::uintptr_t rtl_delete_function_table = 0;
	};

	bool resolve_remote_api(DWORD pid, HMODULE local_module, const char* name, std::uintptr_t& address, std::wstring& error)
	{
		const FARPROC local_proc = GetProcAddress(local_module, name);
		const std::wstring label = widen(std::string(name));
		if (!local_proc)
		{
			error = L"GetProcAddress failed for " + label + L": " + win_error(GetLastError());
			return false;
		}
		std::wstring resolve_error;
		if (!resolve_remote_proc(pid, local_proc, address, resolve_error))
		{
			error = L"cannot locate " + label + L" in the target process: " + resolve_error;
			return false;
		}
		return true;
	}

	bool resolve_remote_apis(DWORD pid, remote_apis& apis, std::wstring& error)
	{
		HMODULE kernel = GetModuleHandleW(L"KERNEL32.dll");
		HMODULE ntdll = GetModuleHandleW(L"ntdll.dll");
		if (!kernel || !ntdll)
		{
			error = L"cannot resolve local system modules: " + win_error(GetLastError());
			return false;
		}
		return resolve_remote_api(pid, kernel, "LoadLibraryA", apis.load_library_a, error) &&
			resolve_remote_api(pid, kernel, "GetProcAddress", apis.get_proc_address, error) &&
			resolve_remote_api(pid, kernel, "GetLastError", apis.get_last_error, error) &&
			resolve_remote_api(pid, kernel, "VirtualAlloc", apis.virtual_alloc, error) &&
			resolve_remote_api(pid, kernel, "VirtualProtect", apis.virtual_protect, error) &&
			resolve_remote_api(pid, kernel, "VirtualFree", apis.virtual_free, error) &&
			resolve_remote_api(pid, kernel, "FlushInstructionCache", apis.flush_instruction_cache, error) &&
			resolve_remote_api(pid, ntdll, "RtlAddFunctionTable", apis.rtl_add_function_table, error) &&
			resolve_remote_api(pid, ntdll, "RtlDeleteFunctionTable", apis.rtl_delete_function_table, error);
	}

	std::wstring stage_name(std::uint32_t stage)
	{
		switch (stage)
		{
		case TLD_SC_STAGE_ENTER: return L"request validation";
		case TLD_SC_STAGE_ALLOC_IMAGE: return L"payload image allocation";
		case TLD_SC_STAGE_COPY_IMAGE: return L"payload image copy";
		case TLD_SC_STAGE_RELOCATE: return L"payload relocation";
		case TLD_SC_STAGE_IMPORT_LOAD: return L"import module load";
		case TLD_SC_STAGE_IMPORT_RESOLVE: return L"import resolution";
		case TLD_SC_STAGE_PROTECT: return L"section protection";
		case TLD_SC_STAGE_FLUSH: return L"instruction cache flush";
		case TLD_SC_STAGE_REGISTER_TABLE: return L"payload exception registration";
		case TLD_SC_STAGE_CALL_ENTRY: return L"payload entry call";
		case TLD_SC_STAGE_UNLOAD_ENTRY: return L"payload detach entry call";
		case TLD_SC_STAGE_UNLOAD_DELETE_TABLE: return L"payload exception removal";
		case TLD_SC_STAGE_UNLOAD_FREE: return L"payload image release";
		case TLD_SC_STAGE_DONE: return L"completion";
		default: return L"stage " + std::to_wstring(stage);
		}
	}

	std::wstring shellcode_failure(const tld_sc_request& result, DWORD exit_code)
	{
		if (result.magic != TLD_SC_MAGIC || result.size != static_cast<std::uint32_t>(sizeof(tld_sc_request)))
		{
			return L"shellcode did not leave a valid request block (thread exit code " +
				std::to_wstring(exit_code) + L")";
		}
		if (result.status == TLD_SC_STATUS_NONE)
		{
			return L"shellcode returned without reporting a result (thread exit code " +
				std::to_wstring(exit_code) + L")";
		}
		const std::wstring action = result.mode == TLD_SC_MODE_UNLOAD ? L"unload" : L"load";
		std::wstring message = L"shellcode " + action + L" failed during " + stage_name(result.stage) +
			L" (stage " + std::to_wstring(result.stage) + L", thread exit code " +
			std::to_wstring(exit_code) + L")";
		if (result.last_error != 0)
		{
			message += L", last_error " + hex_value(static_cast<std::uintptr_t>(result.last_error));
			if (result.last_error < 0x10000) message += L": " + win_error(result.last_error);
		}
		return message;
	}

	bool relocate_shellcode(std::uintptr_t remote_base, std::vector<std::uint8_t>& image, std::wstring& error)
	{
		if (tld_shellcode_image_size == 0 || !tld_shellcode_image)
		{
			error = L"embedded shellcode image is empty";
			return false;
		}
		image.assign(tld_shellcode_image, tld_shellcode_image + tld_shellcode_image_size);
		const std::int64_t delta = static_cast<std::int64_t>(remote_base) -
			static_cast<std::int64_t>(tld_shellcode_preferred_base);
		for (std::uint32_t index = 0; index < tld_shellcode_relocation_count; ++index)
		{
			const std::uint32_t offset = tld_shellcode_relocations[index];
			if (offset > image.size() || sizeof(std::uint64_t) > image.size() - offset)
			{
				error = L"embedded shellcode relocation is out of range";
				return false;
			}
			std::uint64_t value = 0;
			std::memcpy(&value, image.data() + offset, sizeof(value));
			value += static_cast<std::uint64_t>(delta);
			std::memcpy(image.data() + offset, &value, sizeof(value));
		}
		return true;
	}

	std::wstring run_shellcode(DWORD pid, tld_sc_request request, const payload_view* payload,
		tld_sc_request& result)
	{
		handle process(OpenProcess(PROCESS_CREATE_THREAD | PROCESS_VM_OPERATION | PROCESS_VM_WRITE | PROCESS_VM_READ |
			PROCESS_QUERY_INFORMATION | SYNCHRONIZE, FALSE, pid));
		if (!process.valid())
		{
			const DWORD code = GetLastError();
			std::wstring message = L"OpenProcess failed: " + win_error(code);
			if (code == ERROR_ACCESS_DENIED) message += L". Run tld_loader with the same privilege level as the game.";
			return message;
		}

		remote_apis apis;
		std::wstring error;
		if (!resolve_remote_apis(pid, apis, error)) return error;

		std::uintptr_t remote_shellcode = 0;
		std::uintptr_t remote_payload = 0;
		std::uintptr_t remote_request = 0;
		bool abandoned = false;
		auto cleanup = [&]()
		{
			if (abandoned) return;
			if (remote_request)
			{
				VirtualFreeEx(process.get(), reinterpret_cast<LPVOID>(remote_request), 0, MEM_RELEASE);
				remote_request = 0;
			}
			if (remote_payload)
			{
				VirtualFreeEx(process.get(), reinterpret_cast<LPVOID>(remote_payload), 0, MEM_RELEASE);
				remote_payload = 0;
			}
			if (remote_shellcode)
			{
				VirtualFreeEx(process.get(), reinterpret_cast<LPVOID>(remote_shellcode), 0, MEM_RELEASE);
				remote_shellcode = 0;
			}
		};
		auto fail = [&](const std::wstring& message)
		{
			cleanup();
			return message;
		};

		void* shellcode_allocation = VirtualAllocEx(process.get(),
			reinterpret_cast<LPVOID>(static_cast<std::uintptr_t>(tld_shellcode_preferred_base)),
			tld_shellcode_image_size, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
		if (!shellcode_allocation)
		{
			shellcode_allocation = VirtualAllocEx(process.get(), nullptr, tld_shellcode_image_size,
				MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
		}
		if (!shellcode_allocation) return fail(L"VirtualAllocEx failed for shellcode: " + win_error(GetLastError()));
		remote_shellcode = reinterpret_cast<std::uintptr_t>(shellcode_allocation);

		std::vector<std::uint8_t> relocated;
		if (!relocate_shellcode(remote_shellcode, relocated, error)) return fail(error);
		SIZE_T written = 0;
		if (!WriteProcessMemory(process.get(), reinterpret_cast<LPVOID>(remote_shellcode), relocated.data(),
			relocated.size(), &written) || written != relocated.size())
		{
			return fail(L"cannot write shellcode into the target process: " + win_error(GetLastError()));
		}
		if (!FlushInstructionCache(process.get(), reinterpret_cast<LPCVOID>(remote_shellcode), relocated.size()))
		{
			return fail(L"cannot flush shellcode instruction cache: " + win_error(GetLastError()));
		}

		if (request.mode == TLD_SC_MODE_LOAD)
		{
			if (!payload || !payload->data || payload->size == 0) return fail(L"embedded payload is missing");
			void* payload_allocation = VirtualAllocEx(process.get(), nullptr, payload->size,
				MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
			if (!payload_allocation)
			{
				return fail(L"VirtualAllocEx failed for raw payload staging: " + win_error(GetLastError()));
			}
			remote_payload = reinterpret_cast<std::uintptr_t>(payload_allocation);
			written = 0;
			if (!WriteProcessMemory(process.get(), reinterpret_cast<LPVOID>(remote_payload), payload->data,
				payload->size, &written) || written != payload->size)
			{
				return fail(L"cannot write raw payload into the target process: " + win_error(GetLastError()));
			}
			request.payload_file = remote_payload;
			request.payload_size = payload->size;
		}

		request.magic = TLD_SC_MAGIC;
		request.size = static_cast<std::uint32_t>(sizeof(request));
		request.version = TLD_SC_VERSION;
		request.status = TLD_SC_STATUS_NONE;
		request.stage = 0;
		request.last_error = 0;
		request.mapped_base = 0;
		request.entry_result = 0;
		request.load_library_a = apis.load_library_a;
		request.get_proc_address = apis.get_proc_address;
		request.get_last_error = apis.get_last_error;
		request.virtual_alloc = apis.virtual_alloc;
		request.virtual_protect = apis.virtual_protect;
		request.virtual_free = apis.virtual_free;
		request.flush_instruction_cache = apis.flush_instruction_cache;
		request.rtl_add_function_table = apis.rtl_add_function_table;
		request.rtl_delete_function_table = apis.rtl_delete_function_table;
		request.shellcode_base = remote_shellcode;
		request.shellcode_exception = remote_shellcode + tld_shellcode_exception_rva;
		request.shellcode_exception_count = tld_shellcode_exception_count;

		void* request_allocation = VirtualAllocEx(process.get(), nullptr, 0x1000,
			MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
		if (!request_allocation) return fail(L"VirtualAllocEx failed for request block: " + win_error(GetLastError()));
		remote_request = reinterpret_cast<std::uintptr_t>(request_allocation);
		written = 0;
		if (!WriteProcessMemory(process.get(), reinterpret_cast<LPVOID>(remote_request), &request,
			sizeof(request), &written) || written != sizeof(request))
		{
			return fail(L"cannot write request block into the target process: " + win_error(GetLastError()));
		}

		handle thread(CreateRemoteThread(process.get(), nullptr, 0,
			reinterpret_cast<LPTHREAD_START_ROUTINE>(remote_shellcode + tld_shellcode_entry_rva),
			reinterpret_cast<LPVOID>(remote_request), 0, nullptr));
		if (!thread.valid()) return fail(L"CreateRemoteThread failed: " + win_error(GetLastError()));

		const DWORD wait_result = WaitForSingleObject(thread.get(), kInjectionWaitMilliseconds);
		if (wait_result == WAIT_TIMEOUT)
		{
			abandoned = true;
			return L"shellcode did not finish within 30 seconds; remote shellcode, payload staging and request allocations were left in place";
		}
		if (wait_result != WAIT_OBJECT_0)
		{
			abandoned = true;
			return L"waiting for the shellcode thread failed: " + win_error(GetLastError()) +
				L"; remote shellcode, payload staging and request allocations were left in place";
		}

		DWORD exit_code = 0;
		if (!GetExitCodeThread(thread.get(), &exit_code))
		{
			abandoned = true;
			return L"GetExitCodeThread failed: " + win_error(GetLastError()) +
				L"; remote shellcode, payload staging and request allocations were left in place";
		}

		std::memset(&result, 0, sizeof(result));
		SIZE_T read = 0;
		const bool read_result = ReadProcessMemory(process.get(), reinterpret_cast<LPCVOID>(remote_request),
			&result, sizeof(result), &read) && read == sizeof(result);
		const DWORD read_error = read_result ? 0 : GetLastError();
		cleanup();
		if (!read_result)
		{
			return L"cannot read the request block back from the target process: " + win_error(read_error);
		}
		if (result.status != TLD_SC_STATUS_OK || result.stage != TLD_SC_STAGE_DONE)
		{
			return shellcode_failure(result, exit_code);
		}
		return {};
	}

	bool find_manual_image(DWORD pid, const std::uint8_t* payload, size_t payload_size, std::uintptr_t& base_out)
	{
		if (!valid_x64_pe(payload, payload_size)) return false;
		const IMAGE_DOS_HEADER* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(payload);
		const std::size_t nt_offset = static_cast<std::size_t>(dos->e_lfanew);
		if (nt_offset > payload_size || payload_size - nt_offset < sizeof(IMAGE_NT_HEADERS64)) return false;
		const IMAGE_NT_HEADERS64* nt = reinterpret_cast<const IMAGE_NT_HEADERS64*>(payload + nt_offset);
		const std::size_t header_check = std::min<std::size_t>(nt->OptionalHeader.SizeOfHeaders, payload_size);
		if (header_check < sizeof(IMAGE_NT_HEADERS64)) return false;

		handle process(OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, pid));
		if (!process.valid()) return false;

		SYSTEM_INFO system_info{};
		GetNativeSystemInfo(&system_info);
		std::uintptr_t cursor = reinterpret_cast<std::uintptr_t>(system_info.lpMinimumApplicationAddress);
		const std::uintptr_t maximum = reinterpret_cast<std::uintptr_t>(system_info.lpMaximumApplicationAddress);
		while (cursor < maximum)
		{
			MEMORY_BASIC_INFORMATION region{};
			if (VirtualQueryEx(process.get(), reinterpret_cast<LPCVOID>(cursor), &region, sizeof(region)) != sizeof(region))
				break;
			const std::uintptr_t region_base = reinterpret_cast<std::uintptr_t>(region.BaseAddress);
			const std::uintptr_t region_end = region_base + region.RegionSize;
			const DWORD readable = PAGE_READONLY | PAGE_READWRITE | PAGE_WRITECOPY | PAGE_EXECUTE_READ |
				PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY;
			if (region.State == MEM_COMMIT && region.Type == MEM_PRIVATE &&
				(region.Protect & (PAGE_NOACCESS | PAGE_GUARD)) == 0 && (region.Protect & readable) != 0)
			{
				std::vector<std::uint8_t> header(header_check);
				SIZE_T read = 0;
				if (ReadProcessMemory(process.get(), region.BaseAddress, header.data(), header.size(), &read) &&
					read == header.size() && std::memcmp(header.data(), payload, header_check) == 0)
				{
					base_out = region_base;
					return true;
				}
			}
			if (region_end <= cursor) break;
			cursor = region_end;
		}
		return false;
	}

	std::wstring inject_load(DWORD pid, const payload_view& payload, tld_sc_request& result)
	{
		tld_sc_request request{};
		request.mode = TLD_SC_MODE_LOAD;
		return run_shellcode(pid, request, &payload, result);
	}

	std::wstring inject_unload(DWORD pid, const payload_view& payload, std::uintptr_t mapped_base,
		tld_sc_request& result)
	{
		if (!valid_x64_pe(payload.data, payload.size)) return L"embedded payload is not a valid x64 DLL image";
		const IMAGE_DOS_HEADER* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(payload.data);
		const std::size_t nt_offset = static_cast<std::size_t>(dos->e_lfanew);
		if (nt_offset > payload.size || payload.size - nt_offset < sizeof(IMAGE_NT_HEADERS64))
			return L"embedded payload has an invalid NT header";
		const IMAGE_NT_HEADERS64* nt = reinterpret_cast<const IMAGE_NT_HEADERS64*>(payload.data + nt_offset);
		const IMAGE_OPTIONAL_HEADER64& optional = nt->OptionalHeader;
		if (optional.SizeOfImage == 0 || optional.AddressOfEntryPoint >= optional.SizeOfImage)
			return L"embedded payload has an invalid image layout for unload";
		tld_sc_request request{};
		request.mode = TLD_SC_MODE_UNLOAD;
		request.target_base = mapped_base;
		request.target_image_size = optional.SizeOfImage;
		request.target_entry_rva = optional.AddressOfEntryPoint;
		const IMAGE_DATA_DIRECTORY exception_dir = optional.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXCEPTION];
		if (exception_dir.Size != 0)
		{
			if (exception_dir.VirtualAddress > optional.SizeOfImage ||
				exception_dir.Size > optional.SizeOfImage - exception_dir.VirtualAddress ||
				exception_dir.Size % sizeof(RUNTIME_FUNCTION) != 0)
				return L"embedded payload has an invalid exception directory";
			request.target_exception = mapped_base + exception_dir.VirtualAddress;
			request.target_exception_count = static_cast<std::uint32_t>(exception_dir.Size / sizeof(RUNTIME_FUNCTION));
		}
		return run_shellcode(pid, request, nullptr, result);
	}

	void print_usage()
	{
		std::wcout
			<< L"tld_loader - self-contained The Long Dark overlay loader\n"
			<< L"\n"
			<< L"Usage:\n"
			<< L"  tld_loader.exe [--game-dir <path>] [--game <path-to-tld.exe>] [--attach-only]\n"
			<< L"                 [--unload | --reload]\n"
			<< L"\n"
			<< L"Without arguments it loads the embedded tld.dll into a running tld.exe or launches the game first.\n"
			<< L"Only a position-independent x64 shellcode and the raw payload are placed in the target process.\n"
			<< L"The shellcode maps the DLL in memory; no temporary DLL is written to disk.\n"
			<< L"  --game-dir <path>   game directory containing tld.exe\n"
			<< L"  --game <path>       full path to tld.exe\n"
			<< L"  --attach-only       only inject into an already running tld.exe\n"
			<< L"  --unload            detach the mapped tld.dll, remove its exception table and release its image\n"
			<< L"  --reload            unload the mapped tld.dll if present, then load it again\n"
			<< L"  -h, --help          show this help\n"
			<< L"\n"
			<< L"The environment variable TLD_GAME_DIR is consulted when no explicit game path is given.\n";
	}

	bool parse_options(int argc, wchar_t** argv, options& result, std::wstring& error)
	{
		for (int index = 1; index < argc; ++index)
		{
			const std::wstring argument = argv[index];
			if (argument == L"-h" || argument == L"--help" || argument == L"/?")
			{
				result.help = true;
				continue;
			}
			if (argument == L"--attach-only" || argument == L"--attach")
			{
				result.attach_only = true;
				continue;
			}
			if (argument == L"--unload")
			{
				result.unload = true;
				continue;
			}
			if (argument == L"--reload")
			{
				result.reload = true;
				continue;
			}
			if (argument == L"--game-dir" || argument == L"--game")
			{
				if (index + 1 >= argc)
				{
					error = argument + L" requires a path";
					return false;
				}
				const std::wstring value = argv[++index];
				if (value.empty())
				{
					error = argument + L" requires a non-empty path";
					return false;
				}
				result.game_exe = argument == L"--game-dir" ? join_path(value, L"tld.exe") : value;
				continue;
			}
			if (argument.rfind(L"--game-dir=", 0) == 0 || argument.rfind(L"--game=", 0) == 0)
			{
				const size_t separator = argument.find(L'=');
				const std::wstring value = argument.substr(separator + 1);
				if (value.empty())
				{
					error = argument.substr(0, separator) + L" requires a non-empty path";
					return false;
				}
				result.game_exe = argument.rfind(L"--game-dir=", 0) == 0 ? join_path(value, L"tld.exe") : value;
				continue;
			}
			if (!argument.empty() && argument[0] != L'-' && result.game_exe.empty())
			{
				result.game_exe = join_path(argument, L"tld.exe");
				continue;
			}
			error = L"unknown argument: " + argument;
			return false;
		}
		return true;
	}

	void report_error(const std::wstring& message)
	{
		std::wcerr << L"[-] " << message << std::endl;
		DWORD processes[4]{};
		const DWORD count = GetConsoleProcessList(processes, static_cast<DWORD>(std::size(processes)));
		if (count == 1) MessageBoxW(nullptr, message.c_str(), L"tld_loader", MB_OK | MB_ICONERROR);
	}

	int run(const options& opts)
	{
		if (opts.help)
		{
			print_usage();
			return 0;
		}
		if (!opts.game_exe.empty() && !file_exists(opts.game_exe))
		{
			report_error(L"game executable not found: " + opts.game_exe);
			return 2;
		}

		const bool unload_only = opts.unload && !opts.reload;
		DWORD pid = find_game_process();
		if (pid == 0)
		{
			if (opts.attach_only || unload_only)
			{
				report_error(L"tld.exe is not running");
				return 2;
			}
			std::wstring game_exe;
			if (!locate_game(opts, game_exe))
			{
				report_error(L"Could not locate tld.exe. Pass --game-dir <path> or set TLD_GAME_DIR.");
				return 2;
			}

			std::wcout << L"[*] launching " << game_exe << std::endl;
			const std::wstring command_line = L"\"" + game_exe + L"\"";
			std::vector<wchar_t> mutable_command(command_line.begin(), command_line.end());
			mutable_command.push_back(L'\0');
			const std::wstring workdir = parent_dir(game_exe);
			STARTUPINFOW startup{};
			startup.cb = sizeof(startup);
			PROCESS_INFORMATION process{};
			if (!CreateProcessW(game_exe.c_str(), mutable_command.data(), nullptr, nullptr, FALSE, 0, nullptr,
				workdir.empty() ? nullptr : workdir.c_str(), &startup, &process))
			{
				report_error(L"CreateProcessW failed: " + win_error(GetLastError()));
				return 2;
			}
			CloseHandle(process.hThread);
			CloseHandle(process.hProcess);
			pid = process.dwProcessId;
			std::wcout << L"[*] game started, pid " << pid << std::endl;
		}
		else
		{
			std::wcout << L"[*] found running tld.exe, pid " << pid << std::endl;
		}

		payload_view payload;
		std::wstring payload_error;
		if (!load_embedded_payload(payload, payload_error))
		{
			report_error(payload_error);
			return 1;
		}

		if (opts.unload || opts.reload)
		{
			std::uintptr_t mapped_base = 0;
			if (find_manual_image(pid, payload.data, payload.size, mapped_base))
			{
				tld_sc_request unload_result{};
				const std::wstring unload_error = inject_unload(pid, payload, mapped_base, unload_result);
				if (!unload_error.empty())
				{
					report_error(unload_error);
					return 1;
				}
				std::wcout << L"[+] tld.dll detached and unmapped from pid " << pid << L" at " <<
					hex_value(mapped_base) << std::endl;
				std::uintptr_t remaining_base = 0;
				if (find_manual_image(pid, payload.data, payload.size, remaining_base))
				{
					report_error(L"unload returned success but the image is still mapped at " +
						hex_value(remaining_base));
					return 1;
				}
			}
			else if (unload_only)
			{
				std::wcout << L"[*] tld.dll is not mapped in pid " << pid << L"; nothing to unload" << std::endl;
				return 0;
			}
			else
			{
				std::wcout << L"[*] tld.dll is not currently mapped; nothing to unload" << std::endl;
			}
			if (unload_only) return 0;
		}

		std::wcout << L"[*] waiting for GameAssembly.dll and the game window" << std::endl;
		const ready_wait ready = wait_for_game_ready(pid, kReadyWaitMilliseconds);
		if (ready == ready_wait::exited)
		{
			report_error(L"tld.exe exited before the game became ready");
			return 2;
		}
		if (ready == ready_wait::timed_out)
		{
			report_error(L"GameAssembly.dll or the game window was not ready after 60 seconds; "
				L"wait for the main menu, then run tld_loader --attach-only");
			return 2;
		}

		module_info existing;
		if (find_module(pid, L"tld.dll", existing))
		{
			report_error(L"an older tld.dll build is already loaded in this game process: " + existing.path +
				L". Fully exit the game, then run this loader again.");
			return 1;
		}
		{
			std::uintptr_t mapped_base = 0;
			if (find_manual_image(pid, payload.data, payload.size, mapped_base))
			{
				std::wcout << L"[*] this tld.dll build is already mapped in memory at " << hex_value(mapped_base) << std::endl;
				return 0;
			}
		}

		tld_sc_request load_result{};
		const std::wstring error = inject_load(pid, payload, load_result);
		if (!error.empty())
		{
			report_error(error);
			return 1;
		}

		std::wcout << L"[+] tld.dll loaded in memory in pid " << pid << L" at " <<
			hex_value(static_cast<std::uintptr_t>(load_result.mapped_base)) << std::endl;
		std::wcout << L"[+] no temporary file was written" << std::endl;
		return 0;
	}
}

int wmain(int argc, wchar_t** argv)
{
	_setmode(_fileno(stdout), _O_U8TEXT);
	_setmode(_fileno(stderr), _O_U8TEXT);
	std::wcout << std::flush;

	options opts;
	std::wstring parse_error;
	if (!parse_options(argc, argv, opts, parse_error))
	{
		report_error(parse_error);
		print_usage();
		return 2;
	}
	return run(opts);
}
