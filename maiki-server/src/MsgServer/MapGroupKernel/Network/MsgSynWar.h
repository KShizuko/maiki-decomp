#if !defined(MK_MSGSYNWAR_H)
#define MK_MSGSYNWAR_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

const unsigned short _MSG_SYNWAR	=_MSG_GENERAL+33;

enum
{
	MSGSYNWAR_NONE					= 0,
	MSGSYNWAR_START					= 1,
	MSGSYNWAR_ENTER					= 2,
	MSGSYNWAR_ENTER_WARMAP			= 3,
	MSGSYNWAR_ENTER_OTHER			= 4,
	MSGSYNWAR_SCORE_LIST			= 5,
	MSGSYNWAR_REVIVE_OTHER			= 6,
	MSGSYNWAR_REVIVE_SELF			= 7,
	MSGSYNWAR_REVIVE_OTHER2			= 8,
	MSGSYNWAR_REVIVE_SELF2			= 9,
	MSGSYNWAR_LEAVE					= 10,
	MSGSYNWAR_MAPANDFLAGMASTER		= 11,
	MSGSYNWAR_KILL_SORT				= 12,
	MSGSYNWAR_QUERY_AMOUNT			= 13,
	MSGSYNWAR_QUERY_MONEY			= 14,
	MSGSYNWAR_QUERY_SYNWAR_SCORE	= 15,
	MSGSYNWAR_END					= 16,
};

struct SYN_WAR_SCORE_INFO
{
	DWORD	dwData;
	char	szName[_MAX_NAMESIZE];
};

class CMsgSynWar : public CNetMsg
{
public:
	CMsgSynWar();
	virtual ~CMsgSynWar();

public:
	BOOL	Create		(char* pbufMsg, DWORD dwMsgSize);
	void	Process		(void* pInfo);
	bool	Create		(USHORT usType, DWORD dwData, LPCTSTR pszName);
	bool	Create		(USHORT usType, const SYN_WAR_SCORE_INFO* pInfo = NULL);
	bool	Append		(DWORD dwData, LPCTSTR pszName);

protected:
	typedef struct
	{
		MSGHEAD_DEFINE

		USHORT				usType;
		USHORT				usAmount;
		SYN_WAR_SCORE_INFO	setInfo[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
