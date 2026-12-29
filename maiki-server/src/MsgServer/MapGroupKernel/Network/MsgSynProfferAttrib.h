#if !defined(MK_MSGSYNPROFFERATTRIB_H)
#define MK_MSGSYNPROFFERATTRIB_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

const unsigned short _MSG_SYNPROFFERATTRIB	=_MSG_GENERAL+1056;

enum
{
	SYN_PROFFER_NONE			= 0,
	SYN_PROFFER_TOTAL			= 1,
	SYN_PROFFER_EXPLOIT			= 2,
	SYN_PROFFER_MONEY			= 3,
	SYN_PROFFER_TRAIN			= 4,
	SYN_PROFFER_EUDEMON			= 5,
	SYN_PROFFER_EMONEY			= 6,
	SYN_PROFFER_REDFLOWER		= 7,
	SYN_PROFFER_WHITEFLOWER		= 8,
};

typedef struct
{
	USHORT		usType;
	USHORT		usReserved;
	DWORD		dwData;
}ST_SYNPROFFERATTRIB;

class CMsgSynProfferAttrib : public CNetMsg
{
public:
	CMsgSynProfferAttrib();
	virtual ~CMsgSynProfferAttrib();

public:
	BOOL	Create		(OBJID idUser, USHORT usType, DWORD dwData);
	BOOL	Append		(USHORT usType, DWORD dwData);
	BOOL	Create		(char* pbufMsg, DWORD dwMsgSize);
	void	Process		(void* pInfo);

protected:
	typedef struct
	{
		MSGHEAD_DEFINE

		OBJID		idUser;
		DWORD		dwAmount;
		ST_SYNPROFFERATTRIB	setAttrib[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
