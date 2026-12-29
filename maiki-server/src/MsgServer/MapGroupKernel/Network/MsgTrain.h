#if !defined(MK_MSGTRAIN_H)
#define MK_MSGTRAIN_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

const unsigned short _MSG_TRAIN	=_MSG_GENERAL+42;

enum
{
	MSG_TRAIN_NONE		= 0,
	MSG_TRAIN_ATTACK	= 1,
	MSG_TRAIN_STOP		= 2,
};

class CMsgTrain : public CNetMsg
{
public:
	CMsgTrain();
	virtual ~CMsgTrain();

public:
	bool	Create		(UCHAR ucType, OBJID idRole, OBJID idMagicType, UCHAR ucLevel, OBJID idTarget);
	BOOL	Create		(char* pbufMsg, DWORD dwMsgSize);
	void	Process		(void* pInfo);

protected:
	typedef struct
	{
		MSGHEAD_DEFINE

		UCHAR		ucType;
		UCHAR		ucLevel;
		USHORT		usReserved;
		OBJID		idRole;
		OBJID		idMagicType;
		OBJID		idTarget;
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
