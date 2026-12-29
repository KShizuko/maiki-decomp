#if !defined(_MSGLIFESKILLINFO_H_)
#define _MSGLIFESKILLINFO_H_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

const unsigned short _MSG_LIFESKILLINFO	=_MSG_GENERAL+132;

class CMsgLifeSkillInfo : public CNetMsg
{
public:
	CMsgLifeSkillInfo();
	virtual ~CMsgLifeSkillInfo();

public:
	BOOL	Create	(char* pMsgBuf, DWORD dwSize);
	bool	Create	(OBJID idUser, int nType, int nLevel, DWORD dwExp, int nExpReward = 0);
	void	Process	(void* pInfo);

protected:
	typedef struct
	{
		MSGHEAD_DEFINE

		OBJID		idUser;
		DWORD		dwExp;
		USHORT		usType;
		USHORT		usLevel;
		UCHAR		ucExpReward;
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
