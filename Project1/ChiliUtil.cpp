#include "ChiliUtil.h"
#include <sstream>
#include <iomanip>
#include "ChiliWin.h"

std::vector<std::string> TokenizeQuoted(const std::string& input)
{
	std::istringstream stream;
	stream.str(input);
	std::vector<std::string> tokens;
	std::string token;

	while (stream >> std::quoted(token))
	{
		tokens.push_back(std::move(token));
	}
	return tokens;
}

std::wstring ToWide(const std::string& narrow)
{
	if (narrow.empty()) return {};
	int size = MultiByteToWideChar(CP_UTF8, 0, narrow.data(), (int)narrow.size(), nullptr, 0);
	std::wstring wide(size, 0);
	MultiByteToWideChar(CP_UTF8, 0, narrow.data(), (int)narrow.size(), wide.data(), size);
	return wide;
}

std::string ToNarrow(const std::wstring& wide)
{
	if (wide.empty()) return {};
	int size = WideCharToMultiByte(CP_UTF8, 0, wide.data(), (int)wide.size(), nullptr, 0, nullptr, nullptr);
	std::string narrow(size, 0);
	WideCharToMultiByte(CP_UTF8, 0, wide.data(), (int)wide.size(), narrow.data(), size, nullptr, nullptr);
	return narrow;
}

std::vector<std::string> SplitString(const std::string& s, const std::string& delim)
{
	std::vector<std::string> strings;
	SplitStringIter(s, delim, std::back_inserter(strings));
	return strings;
}

bool StringContains(std::string_view haystack, std::string_view needle)
{
	return std::search(haystack.begin(), haystack.end(), needle.begin(), needle.end()) != haystack.end();
}
