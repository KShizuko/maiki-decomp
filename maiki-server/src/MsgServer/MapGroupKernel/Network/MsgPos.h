#if !defined(MK_MSGPOS_H)
#define MK_MSGPOS_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

const unsigned short _MSG_POS	=_MSG_GENERAL+34;

enum
{
	MSGPOS_NONE					= 0,
	MSGPOS_SYNWAR_USER_POS		= 1,
	MSGPOS_TUTOR_USER_POS		= 2,
};

struct ROLE_POS_INFO
{
	OBJID	idRole;
	USHORT	usPosX;
	USHORT	usPosY;
};

class CMsgPos : public CNetMsg
{
public:
	CMsgPos();
	virtual ~CMsgPos();

public:
	BOOL	Create		(char* pbufMsg, DWORD dwMsgSize);
	void	Process		(void* pInfo);
	bool	Create		(USHORT usType);
	bool	Append		(OBJID idRole, USHORT usPosX, USHORT usPosY);

protected:
	typedef struct
	{
		MSGHEAD_DEFINE

		USHORT			usType;
		USHORT			usAmount;
		ROLE_POS_INFO	setInfo[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
