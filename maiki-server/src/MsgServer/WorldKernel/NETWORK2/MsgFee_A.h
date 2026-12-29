#ifndef	MSGFEE_HA
#define MSGFEE_HA

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

class CMsgFee_A : public world_kernel::CNetMsg
{
public:
	CMsgFee_A();
	virtual ~CMsgFee_A();

	BOOL	Create	(OBJID idAccount, unsigned char ucType);

public:
	void			Process		(void* pInfo);

	enum {FEE_BEGIN=0, FEE_END, FEE_POINT, HEARTBEAT, FEE_KICKOUT,
				FEE_OFFLINE, SERVER_BUSY, SERVER_FULL, SERVER_CLOSE, FEE_TICK };
	typedef struct{
		MSGHEAD_DEFINE

		OBJID			idAccount;
		unsigned char	ucType;
	}MSG_Info;

	MSG_Info*	m_pInfo;

};

#endif
