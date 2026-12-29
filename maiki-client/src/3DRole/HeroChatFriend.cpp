#include "basefunc.h"
#include "Hero.h"

const int _MAX_CHATFRIEND	= 50;
const int _MAX_CHATCUR		= 20;

void CHero::ClearChatFriend()
{
	for (DWORD i = 0; i < m_setChatFriend.size(); i++)
	{
		char* pszName = m_setChatFriend[i];
		if (pszName)
			delete [] pszName;
	}
	m_setChatFriend.clear();
}

void CHero::AddChatFriend(const char* pszName, bool bLoad)
{
	if (!bLoad)
	{
		if (m_strChatFriendLast.compare(pszName) == 0)
			return;
		m_strChatFriendLast = pszName;
		if (m_setChatFriend.size() >= _MAX_CHATFRIEND)
		{
			char* pszLast = m_setChatFriend.back();
			m_setChatFriend.pop_back();
			if (pszLast)
				delete [] pszLast;
		}
		for (DWORD i = 0; i < m_setChatFriend.size(); i++)
		{
			char* pszFriend = m_setChatFriend[i];
			if (pszFriend && strcmp(pszFriend, pszName) == 0)
			{
				::PostCmd(CMD_FLASHFRIENDLIST, 10);
				return;
			}
		}
	}
	char* pszNew = new char[_MAX_NAMESIZE + 1];
	strcpy(pszNew, pszName);
	pszNew[_MAX_NAMESIZE] = 0;
	m_setChatFriend.push_front(pszNew);
	if (!bLoad)
		::PostCmd(CMD_FLASHFRIENDLIST, 10);
}

int CHero::GetChatFriendAmount()
{
	return m_setChatFriend.size();
}

char* CHero::GetChatFriendByIndex(int nIndex)
{
	if ((DWORD)nIndex >= m_setChatFriend.size())
		return NULL;
	return m_setChatFriend[nIndex];
}

char* CHero::FindChatFriend(const char* pszName)
{
	DWORD dwAmount = m_setChatFriend.size();
	for (DWORD i = 0; i < dwAmount; i++)
	{
		char* pszFriend = m_setChatFriend[i];
		if (pszFriend && strcmp(pszFriend, pszName) == 0)
			return m_setChatFriend[i];
	}
	return NULL;
}

void CHero::DelChatFriend(const char* pszName)
{
	if (strcmp(pszName, "") == 0)
		return;
	for (DWORD i = 0; i < m_setChatFriend.size(); i++)
	{
		char* pszFriend = m_setChatFriend[i];
		if (pszFriend && strcmp(pszFriend, pszName) == 0)
		{
			if (pszFriend)
				delete [] pszFriend;
			m_setChatFriend.erase(m_setChatFriend.begin() + i);
			return;
		}
	}
}

void CHero::AddChatCur(const char* pszName, bool bLoad)
{
	if (!bLoad)
	{
		if (m_setChatCur.size() >= _MAX_CHATCUR)
		{
			char* pszLast = m_setChatCur.back();
			m_setChatCur.pop_back();
			if (pszLast)
				delete [] pszLast;
		}
		for (DWORD i = 0; i < m_setChatCur.size(); i++)
		{
			char* pszCur = m_setChatCur[i];
			if (pszCur && strcmp(pszCur, pszName) == 0)
			{
				m_setChatCur.erase(m_setChatCur.begin() + i);
				m_setChatCur.push_front(pszCur);
				::PostCmd(CMD_FLASHFRIENDLIST, 20);
				return;
			}
		}
	}
	char* pszNew = new char[_MAX_NAMESIZE + 1];
	strcpy(pszNew, pszName);
	pszNew[_MAX_NAMESIZE] = 0;
	m_setChatCur.push_front(pszNew);
	if (!bLoad)
		::PostCmd(CMD_FLASHFRIENDLIST, 20);
}

void CHero::ClearChatCur()
{
	for (DWORD i = 0; i < m_setChatCur.size(); i++)
	{
		char* pszName = m_setChatCur[i];
		if (pszName)
			delete [] pszName;
	}
	m_setChatCur.clear();
}

int CHero::GetChatCurAmount()
{
	return m_setChatCur.size();
}

char* CHero::GetChatCurByIndex(int nIndex)
{
	if ((DWORD)nIndex >= m_setChatCur.size())
		return NULL;
	return m_setChatCur[nIndex];
}

void CHero::AddChatNear(const char* pszName)
{
	if (strcmp(pszName, "") == 0)
		return;
	char* pszNew = new char[_MAX_NAMESIZE + 1];
	strcpy(pszNew, pszName);
	m_setChatNear.push_front(pszNew);
}

char* CHero::GetChatNearByIndex(int nIndex)
{
	int nAmount = m_setChatNear.size();
	if (nIndex >= nAmount || nIndex < 0)
		return NULL;
	return m_setChatNear[nIndex];
}

void CHero::ClearChatNear()
{
	m_setChatNear.clear();
}

int CHero::GetChatNearAmount()
{
	return m_setChatNear.size();
}
