#if !defined(_MSGTEAMMEMBERINFO_H_)
#define _MSGTEAMMEMBERINFO_H_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

const unsigned short _MSG_TEAMMEMBERINFO	=_MSG_GENERAL+122;

enum {
	TEAMMEMBERINFO_TEAMSHAREEXP			= 0,
	TEAMMEMBERINFO_TEAMMAGIC			= 1,
	TEAMMEMBERINFO_MEMBERAMOUNT			= 2,
	TEAMMEMBERINFO_TEAMSTATUS			= 3,
	TEAMMEMBERINFO_TEAMPROFITSHARESTATUS	= 4,
};

class CMsgTeamMemberInfo : public CNetMsg
{
public:
	CMsgTeamMemberInfo();
	virtual ~CMsgTeamMemberInfo();

public:
	BOOL	Create	(USHORT usAction, OBJID id, DWORD dwData);
	BOOL	Create	(USHORT usAction, OBJID id, DWORD dwData, UCHAR ucData2);

public:
	BOOL	Create	(char* pMsgBuf, DWORD dwSize);
	void	Process	(void* pInfo);

protected:
	typedef struct
	{
		MSGHEAD_DEFINE

		USHORT		usAction;
		OBJID		id;
		DWORD		dwData;
		union {
			UCHAR	ucData2;
			DWORD	dwData2;
		};
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
