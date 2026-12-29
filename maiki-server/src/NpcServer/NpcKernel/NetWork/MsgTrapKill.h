#if !defined(MSG_TRAPKILL_HEAD)
#define MSG_TRAPKILL_HEAD

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

class CMsgTrapKill : public CNetMsg
{
public:
	CMsgTrapKill();
	virtual ~CMsgTrapKill();

public:
	void			Process		(void *pInfo);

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
