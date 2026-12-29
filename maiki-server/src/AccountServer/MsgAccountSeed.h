#if !defined(MK_MSGACCOUNTSEED_H__INCLUDED_)
#define MK_MSGACCOUNTSEED_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

const int	ACCOUNTSEED_KEYSIZE		= 16;

class CMsgAccountSeed : public CNetMsg
{
public:
	CMsgAccountSeed();
	virtual ~CMsgAccountSeed();

	BOOL	Create	(DWORD dwSeed);

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);

	static void		MakeKey		(DWORD dwSeed, unsigned char bufKey[ACCOUNTSEED_KEYSIZE]);

	typedef struct{
		unsigned short	unMsgSize;
		unsigned short	unMsgType;
		DWORD			dwSeed;
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
