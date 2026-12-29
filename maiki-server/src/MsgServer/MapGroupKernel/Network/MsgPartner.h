#if !defined(MK_MSGPARTNER_H)
#define MK_MSGPARTNER_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"
#include "BizPartner.h"

class CUser;

const unsigned short _MSG_PARTNER	=_MSG_GENERAL+1059;

enum
{
	actionPartnerNone			= 0,
	actionPartnerInvite			= 1,
	actionPartnerAccept			= 2,
	actionPartnerRefuse			= 3,
	actionPartnerBreak			= 4,
	actionQueryPartnerData		= 5,
	actionQueryPartnerInfo		= 6,
	actionPartnerOnline			= 7,
	actionPartnerOffline		= 8,
	actionPartnerRoleDel		= 9,
};
const int	APPLY_BIZ_PARTNER	= 13;

class CMsgPartner : public CNetMsg
{
public:
	CMsgPartner();
	virtual ~CMsgPartner();

public:
	BOOL	Create		(char* pbufMsg, DWORD dwMsgSize);
	void	Process		(void* pInfo);
	bool	Create		(USHORT usAction, PARTNERINFO* pInfo);
	bool	Create2		(USHORT usAction, OBJID idTarget);
	bool	Create3		(USHORT usAction, OBJID idTarget, LPCTSTR lpcszName);

protected:
	bool	CheckProtect(CUser* pUser, CUser* pTarget);

protected:
	typedef struct
	{
		MSGHEAD_DEFINE

		USHORT		usAction;
		USHORT		usPart66;
		union
		{
			OBJID		idTarget;
			PARTNERINFO	info;
		};
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
