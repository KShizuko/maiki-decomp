#if !defined(MK_MSGCASTLEATTRIB_H)
#define MK_MSGCASTLEATTRIB_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

const unsigned short _MSG_CASTLEATTRIB	=_MSG_GENERAL+140;

#pragma pack(push, 1)
typedef struct
{
	UCHAR		ucType;
	DWORD		dwValue;
}CastleAttrib_t;
#pragma pack(pop)

class CMsgCastleAttrib : public CNetMsg
{
public:
	CMsgCastleAttrib();
	virtual ~CMsgCastleAttrib();

public:
	BOOL	Create		(char* pbufMsg, DWORD dwMsgSize);
	void	Process		(void* pInfo);
	bool	Create		(OBJID idCastle);
	bool	Append		(int nType, DWORD dwValue);

protected:
	#pragma pack(push, 1)
	typedef struct
	{
		MSGHEAD_DEFINE

		OBJID		idCastle;
		UCHAR		ucAmount;
		CastleAttrib_t	setAttrib[1];
	}MSG_Info;
	#pragma pack(pop)

	MSG_Info*	m_pInfo;
};

#endif
