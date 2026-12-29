#if !defined(MK_CHAT_CHATLINK_H)
#define MK_CHAT_CHATLINK_H

#if _MSC_VER > 1000
#pragma once
#endif

#include <string>

enum
{
	CHATLINK_NONE		= 0,
	CHATLINK_BROWSER	= 1,
	CHATLINK_SHELL		= 2,
};

int		ChatLinkTarget(const char* pszLink, std::string& strTarget);

std::string	ChatLinkLocalHost(const char* pszLink);

#endif
