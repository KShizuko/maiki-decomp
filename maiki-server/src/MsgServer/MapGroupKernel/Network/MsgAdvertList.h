#if !defined(_MSGADVERTLIST_H_)
#define _MSGADVERTLIST_H_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

const unsigned short _MSG_ADVERTLIST	=_MSG_GENERAL+130;

typedef struct
{
	OBJID		id;
	DWORD		dwType;
	DWORD		dwIndex;
	OBJID		idOwner;
	char		szName[_MAX_NAMESIZE];
	DWORD		dwData;
	char		szWords[84];
}ADVERTLIST_INFO;

class CMsgAdvertList : public CNetMsg
{
public:
	CMsgAdvertList();
	virtual ~CMsgAdvertList();

public:
	BOOL	Create	(char* pMsgBuf, DWORD dwSize);
	bool	Create	(DWORD nPage, WORD nPart, WORD nBoard);
	bool	Append	(const ADVERTLIST_INFO* pInfo);
	void	Process	(void* pInfo);

protected:
	typedef struct
	{
		MSGHEAD_DEFINE

		USHORT				usBoard;
		USHORT				usReserved;
		DWORD				nPage;
		USHORT				usPart;
		SHORT				sAmount;
		ADVERTLIST_INFO		setInfo[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
