#if !defined(MK_MSGPKGAME_H)
#define MK_MSGPKGAME_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

const unsigned short _MSG_PKGAME	=_MSG_GENERAL+31;

enum
{
	MSGPKGAME_NONE				= 0,
	MSGPKGAME_START				= 1,
	MSGPKGAME_APPLY_ENTER		= 2,
	MSGPKGAME_ENTERMAP			= 3,
	MSGPKGAME_MAP_FLASH			= 4,
	MSGPKGAME_DEADANDLEAVE		= 5,
	MSGPKGAME_BALANCE			= 6,
	MSGPKGAME_END				= 7,
};

struct PKGAME_KILL_INFO
{
	OBJID	id;
	DWORD	dwPart43;
	char	szName[_MAX_NAMESIZE];
};
struct PKGAME_BALANCE_INFO
{
	DWORD	dwData0;
	DWORD	dwPart43;
	DWORD	dwData1;
	DWORD	dwData2;
	DWORD	dwPart3[2];
};

class CMsgPKGame : public CNetMsg
{
public:
	CMsgPKGame();
	virtual ~CMsgPKGame();

public:
	BOOL	Create		(char* pbufMsg, DWORD dwMsgSize);
	void	Process		(void* pInfo);
	bool	CreateA		(USHORT usType, USHORT usData0, USHORT usData1, USHORT usAmount, const PKGAME_BALANCE_INFO* pstKill);
	bool	Create		(USHORT usType, USHORT usData0 = 0, USHORT usData1 = 0, USHORT usAmount = 0, const PKGAME_KILL_INFO* pstKill = NULL);
	bool	Append		(OBJID id, LPCTSTR pszName);

protected:
	typedef struct
	{
		DWORD		dwData;
		DWORD		dwPart43;
		union
		{
			char	szName[_MAX_NAMESIZE];
			DWORD	dwParam[4];
		};
	}PKGAME_RECORD;

	typedef struct
	{
		MSGHEAD_DEFINE

		USHORT			usType;
		USHORT			usData0;
		USHORT			usData1;
		USHORT			usAmount;
		PKGAME_RECORD	setRecord[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
