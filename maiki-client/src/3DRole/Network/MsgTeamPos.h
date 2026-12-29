#if !defined(MK_MSGTEAMPOS_H__INCLUDED_)
#define MK_MSGTEAMPOS_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

class CMsgTeamPos : public CNetMsg
{
	friend struct MsgTeamPosProbe;
public:
	CMsgTeamPos();
	virtual ~CMsgTeamPos();

	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

protected:
	typedef struct {
		OBJID		idMember;
		USHORT		usPosX;
		USHORT		usPosY;
	}MemberPos;

	typedef struct {
		USHORT		unMsgSize;
		USHORT		unMsgType;
		USHORT		usAmount;
		USHORT		usReserved;
		MemberPos	setPos[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
