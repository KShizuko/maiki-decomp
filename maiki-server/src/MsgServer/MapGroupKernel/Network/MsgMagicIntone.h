#if !defined(_MSGMAGICINTONE_H_)
#define _MSGMAGICINTONE_H_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

const unsigned short _MSG_MAGICINTONE	=_MSG_GENERAL+115;

typedef struct
{
	OBJID		idEudemon;
	USHORT		usPosX;
	USHORT		usPosY;
}EudemonPos_ST;

class CMsgMagicIntone : public CNetMsg
{
public:
	CMsgMagicIntone();
	virtual ~CMsgMagicIntone();

public:
	BOOL	Create	(OBJID idUser, UCHAR ucAction, USHORT usType, USHORT usLevel, USHORT usPosX, USHORT usPosY, UCHAR ucDir);
	BOOL	Append	(const EudemonPos_ST& info);

public:
	BOOL	Create	(char* pMsgBuf, DWORD dwSize);
	void	Process	(void* pInfo);

protected:
	typedef struct
	{
		MSGHEAD_DEFINE

		OBJID		idUser;
		USHORT		usPosX;
		USHORT		usPosY;
		USHORT		usType;
		USHORT		usLevel;
		UCHAR		ucAction;
		UCHAR		ucDir;
		UCHAR		ucAmount;
		EudemonPos_ST	setEudemon[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
