#if !defined(_MSGEFFECTINFO_H_)
#define _MSGEFFECTINFO_H_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

const unsigned short _MSG_EFFECTINFO	=_MSG_GENERAL+127;

class CMsgEffectInfo : public CNetMsg
{
public:
	CMsgEffectInfo();
	virtual ~CMsgEffectInfo();

public:
	BOOL	Create	(OBJID idRole, const DWORD* pEffect, DWORD dwSecs, DWORD dwData);

public:
	BOOL	Create	(char* pMsgBuf, DWORD dwSize);
	void	Process	(void* pInfo);

protected:
	typedef struct
	{
		MSGHEAD_DEFINE

		OBJID		idRole;
		DWORD		dwSecs;
		DWORD		dwData;
		DWORD		dwEffect[4];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
