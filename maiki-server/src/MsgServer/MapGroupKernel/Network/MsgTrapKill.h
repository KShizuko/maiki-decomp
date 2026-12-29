#if !defined(MSG_TRAPKILL_HEAD)
#define MSG_TRAPKILL_HEAD

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

enum { EVENT_CHANGE_CURRENT_TRAP_KILL = 6 };

class CMsgTrapKill : public CNetMsg
{
public:
	CMsgTrapKill();
	virtual ~CMsgTrapKill();

public:
	BOOL	Create	(OBJID idMonster, USHORT usAction, OBJID idTrap, int nPosX, int nPosY);
	BOOL	Create	(char* pbufMsg, DWORD dwMsgSize);
	void	Process	(void *pInfo);

protected:
	typedef struct {
		MSGHEAD_DEFINE

		OBJID		idNpc;
		USHORT		usAction;
		OBJID		idTarget;
		USHORT		usPosX, usPosY;
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
