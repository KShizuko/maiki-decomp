#if !defined(_MSGTEAMPOS_H_)
#define _MSGTEAMPOS_H_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

const unsigned short _MSG_TEAMPOS		=_MSG_GENERAL+125;
const int	MAX_TEAM_XP_MEMBER_AMOUNT	= 5;

typedef struct
{
	OBJID		id;
	USHORT		usPosX;
	USHORT		usPosY;
}TeamPosInfo;

class CMsgTeamPos : public CNetMsg
{
public:
	CMsgTeamPos();
	virtual ~CMsgTeamPos();

public:
	BOOL	Create	();
	BOOL	Append	(OBJID id, USHORT usPosX, USHORT usPosY);

public:
	BOOL	Create	(char* pMsgBuf, DWORD dwSize);
	void	Process	(void* pInfo);

protected:
	typedef struct
	{
		MSGHEAD_DEFINE

		USHORT		usAmount;
		TeamPosInfo	setTeamPos[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
