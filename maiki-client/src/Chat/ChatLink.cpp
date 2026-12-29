#include "ChatLink.h"
#include <string.h>

static const char* const s_pszLocalHost = "localhost";

static size_t ChatLinkHostEnd(const std::string& str, size_t nStart)
{
	size_t n = str.find_first_of(":/\\?#", nStart);
	return n == std::string::npos ? str.size() : n;
}

std::string ChatLinkLocalHost(const char* pszLink)
{
	std::string str = pszLink ? pszLink : "";

	size_t nUnc = str.find("\\\\");
	if (nUnc != std::string::npos)
	{
		size_t nStart = nUnc + 2;
		size_t nEnd = str.find_first_of("\\/", nStart);
		if (nEnd == std::string::npos)
			nEnd = str.size();
		if (nEnd > nStart)
			str.replace(nStart, nEnd - nStart, s_pszLocalHost);
		return str;
	}

	size_t nColon = str.find(':');
	if (nColon != std::string::npos && nColon > 0 && str.compare(nColon, 3, "://") == 0)
	{
		size_t nStart = nColon + 3;
		size_t nAuthEnd = str.find_first_of("/\\?#", nStart);
		if (nAuthEnd == std::string::npos)
			nAuthEnd = str.size();
		size_t nAt = str.rfind('@', nAuthEnd);
		if (nAt != std::string::npos && nAt >= nStart && nAt < nAuthEnd)
			nStart = nAt + 1;
		size_t nEnd = ChatLinkHostEnd(str, nStart);
		if (nEnd > nAuthEnd)
			nEnd = nAuthEnd;
		if (nEnd > nStart)
			str.replace(nStart, nEnd - nStart, s_pszLocalHost);
		return str;
	}

	if (_strnicmp(str.c_str(), "www.", 4) == 0)
	{
		str.replace(0, ChatLinkHostEnd(str, 0), s_pszLocalHost);
		return str;
	}

	if (_strnicmp(str.c_str(), "mailto:", 7) == 0)
	{
		size_t nAt = str.find('@', 7);
		if (nAt != std::string::npos)
		{
			size_t nEnd = str.find('?', nAt + 1);
			if (nEnd == std::string::npos)
				nEnd = str.size();
			str.replace(nAt + 1, nEnd - nAt - 1, s_pszLocalHost);
		}
		return str;
	}

	return str;
}

int ChatLinkTarget(const char* pszLink, std::string& strTarget)
{
	strTarget.erase();
	if (!pszLink || pszLink[0] == 0)
		return CHATLINK_NONE;

	strTarget = ChatLinkLocalHost(pszLink);
	if (strncmp(pszLink, "http:", 5) == 0
		|| strncmp(pszLink, "ftp:", 4) == 0
		|| strncmp(pszLink, "www.", 4) == 0)
		return CHATLINK_BROWSER;
	return CHATLINK_SHELL;
}
