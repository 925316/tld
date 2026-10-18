#include "stdafx.hpp"
#include "services/http_client.hpp"

#include <winhttp.h>

namespace
{
	// Closes whatever handle was opened, so the request path has no cleanup
	// branches at all.
	struct winhttp_handle
	{
		HINTERNET m_handle = nullptr;

		winhttp_handle() = default;
		explicit winhttp_handle(HINTERNET handle) : m_handle(handle) {}
		~winhttp_handle()
		{
			if (m_handle) WinHttpCloseHandle(m_handle);
		}

		winhttp_handle(const winhttp_handle&) = delete;
		winhttp_handle& operator=(const winhttp_handle&) = delete;

		explicit operator bool() const { return m_handle != nullptr; }
	};

	std::wstring widen(const std::string& text)
	{
		if (text.empty()) return {};

		const int size = MultiByteToWideChar(CP_UTF8, 0, text.c_str(), static_cast<int>(text.size()), nullptr, 0);
		if (size <= 0) return {};

		std::wstring wide(static_cast<size_t>(size), L'\0');
		MultiByteToWideChar(CP_UTF8, 0, text.c_str(), static_cast<int>(text.size()), wide.data(), size);
		return wide;
	}
}

bool services::http_client::get(const std::string& url, std::string& body, std::string& error)
{
	const std::wstring wide_url = widen(url);
	if (wide_url.empty())
	{
		error = "empty url";
		return false;
	}

	URL_COMPONENTS parts{};
	parts.dwStructSize = sizeof(parts);
	parts.dwSchemeLength = static_cast<DWORD>(-1);
	parts.dwHostNameLength = static_cast<DWORD>(-1);
	parts.dwUrlPathLength = static_cast<DWORD>(-1);
	parts.dwExtraInfoLength = static_cast<DWORD>(-1);

	if (!WinHttpCrackUrl(wide_url.c_str(), static_cast<DWORD>(wide_url.size()), 0, &parts))
	{
		error = "malformed url";
		return false;
	}

	const std::wstring host(parts.lpszHostName, parts.dwHostNameLength);
	const std::wstring path = std::wstring(parts.lpszUrlPath, parts.dwUrlPathLength) +
		std::wstring(parts.lpszExtraInfo, parts.dwExtraInfoLength);

	winhttp_handle session(WinHttpOpen(L"tld", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
		WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0));
	if (!session)
	{
		error = "WinHttpOpen failed";
		return false;
	}

	WinHttpSetTimeouts(session.m_handle, 5000, 5000, 5000, 5000);

	winhttp_handle connection(WinHttpConnect(session.m_handle, host.c_str(), parts.nPort, 0));
	if (!connection)
	{
		error = "WinHttpConnect failed";
		return false;
	}

	const DWORD flags = parts.nScheme == INTERNET_SCHEME_HTTPS ? WINHTTP_FLAG_SECURE : 0;
	winhttp_handle request(WinHttpOpenRequest(connection.m_handle, L"GET", path.c_str(), nullptr,
		WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, flags));
	if (!request)
	{
		error = "WinHttpOpenRequest failed";
		return false;
	}

	if (!WinHttpSendRequest(request.m_handle, WINHTTP_NO_ADDITIONAL_HEADERS, 0,
			WINHTTP_NO_REQUEST_DATA, 0, 0, 0) ||
		!WinHttpReceiveResponse(request.m_handle, nullptr))
	{
		error = "request failed";
		return false;
	}

	DWORD status = 0;
	DWORD status_size = sizeof(status);
	WinHttpQueryHeaders(request.m_handle, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
		WINHTTP_HEADER_NAME_BY_INDEX, &status, &status_size, WINHTTP_NO_HEADER_INDEX);

	if (status != 200)
	{
		error = "http " + std::to_string(status);
		return false;
	}

	std::string data;
	DWORD available = 0;
	while (true)
	{
		if (!WinHttpQueryDataAvailable(request.m_handle, &available))
		{
			error = "read failed";
			return false;
		}

		if (available == 0) break;
		if (data.size() + available > 4u * 1024u * 1024u)
		{
			error = "response too large";
			return false;
		}

		const size_t offset = data.size();
		data.resize(offset + available);

		DWORD read = 0;
		if (!WinHttpReadData(request.m_handle, data.data() + offset, available, &read))
		{
			error = "read failed";
			return false;
		}

		data.resize(offset + read);
	}

	body = std::move(data);
	return true;
}
