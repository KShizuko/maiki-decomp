#if !defined(_MSGMESSAGELIST_H_)
#define _MSGMESSAGELIST_H_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

const unsigned short _MSG_MESSAGELIST	=_MSG_GENERAL+128;

typedef struct
{
	OBJID		idMsg;
	DWORD		dwIndex;
	OBJID		idUser;
	char		szName[_MAX_NAMESIZE];
	DWORD		dwAddition;
	char		szWords[84];
}MESSAGELIST_INFO;

class CMsgMessageList : public CNetMsg
{
public:
	CMsgMessageList();
	virtual ~CMsgMessageList();

public:
	BOOL	Create	(char* pMsgBuf, DWORD dwSize);
	bool	Create	(DWORD nPage, WORD nPart);
	bool	Append	(const MESSAGELIST_INFO* pInfo);
	void	Process	(void* pInfo);

protected:
	typedef struct
	{
		MSGHEAD_DEFINE

		DWORD				nPage;
		USHORT				usPart;
		SHORT				sAmount;
		MESSAGELIST_INFO	setInfo[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
