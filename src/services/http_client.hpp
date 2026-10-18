#pragma once

#include <string>

namespace services::http_client
{
	// Blocking GET over WinHTTP (a system library, so nothing ships with us).
	// Returns false and fills error on any failure. Nothing is written to disk
	// and no state is kept between calls.
	bool get(const std::string& url, std::string& body, std::string& error);
}
