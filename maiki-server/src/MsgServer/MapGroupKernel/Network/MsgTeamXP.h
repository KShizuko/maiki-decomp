#if !defined(_MSGTEAMXP_H_)
#define _MSGTEAMXP_H_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

const unsigned short _MSG_TEAMXP		=_MSG_GENERAL+119;

enum {
	TEAMXP_ASK_JOIN_TEAMXP		= 0,
	TEAMXP_ANSWER_JOIN_TEAMXP	= 1,
	TEAMXP_LEAVE_TEAMXP			= 2,
	TEAMXP_KILL_MOMSTER_AMOUNT	= 3,
	TEAMXP_DISMISS_TEAMXP		= 4,
	TEAMXP_MOVE_MEMBER			= 7,
	TEAMXP_TO_LEADER			= 8,
	TEAMXP_MOVE_FAIL			= 9,
	TEAMXP_OTHER_MAP			= 10,
};

class CMsgTeamXP : public CNetMsg
{
public:
	CMsgTeamXP();
	virtual ~CMsgTeamXP();

public:
	BOOL	Create	(OBJID idUser, USHORT usAction, DWORD dwData, DWORD dwStampTimes = 0);

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

protected:
	typedef struct
	{
		MSGHEAD_DEFINE

		USHORT		usAction;
		OBJID		idUser;
		DWORD		dwData;
		int			nDir;
		int			nPosX;
		int			nPosY;
		DWORD		dwStampTimes;
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
