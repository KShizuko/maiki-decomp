#if !defined(_MSGFREEUNIONMAGICINFO_H_)
#define _MSGFREEUNIONMAGICINFO_H_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

const unsigned short _MSG_FREEUNIONMAGICINFO	=_MSG_GENERAL+118;

enum {
	FREEUNIONMAGIC_QUERY		= 0,
	FREEUNIONMAGIC_ADD			= 1,
	FREEUNIONMAGIC_MODIFY		= 2,
	FREEUNIONMAGIC_DEL			= 3,
	FREEUNIONMAGIC_SAVEALL		= 4,
	FREEUNIONMAGIC_ATTACK		= 5,
};

class CMsgFreeUnionMagicInfo : public CNetMsg
{
public:
	CMsgFreeUnionMagicInfo();
	virtual ~CMsgFreeUnionMagicInfo();

public:
	BOOL	Create	(OBJID id, USHORT usAction, OBJID idUser, DWORD dwMagic1, DWORD dwMagic2, DWORD dwMagic3, DWORD dwMagic4);

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

protected:
	typedef struct
	{
		MSGHEAD_DEFINE

		OBJID		idUser;
		USHORT		usAction;
		OBJID		id;
		union {
			DWORD	setMagic[4];
			struct {
				OBJID	idTarget;
				USHORT	usPosX;
				USHORT	usPosY;
				DWORD	dwTimeStamp;
				USHORT	usCheck;
			};
		};
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
