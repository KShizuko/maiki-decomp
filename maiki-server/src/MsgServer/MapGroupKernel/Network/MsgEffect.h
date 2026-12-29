#if !defined(MK_MSGEFFECT_H)
#define MK_MSGEFFECT_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"
#include "NetStringPacker.h"

enum
{
	EFFECT_EquipAddition1			= 3,
	EFFECT_EquipAddition12			= 2,
	EFFECT_EquipAddition9			= 1,
	EFFECT_EUD_ToThunder			= 4,
	EFFECT_EUD_UseExpSpar			= 5,
	EFFECT_DonationNobilityRank		= 17,
	EFFECT_USER_BEKILL_IN_SYNWAR	= 18,
	EFFECT_EUD_BEKILL_IN_SYNWAR		= 19,
};

class CMsgEffect : public CNetMsg
{
public:
	CMsgEffect();
	virtual ~CMsgEffect();

public:
	bool	Create		(USHORT usType, OBJID idRole);
	bool	CreateA		(USHORT usType, OBJID idRole, USHORT usStrIndex);
	bool	Create		(USHORT usType, OBJID idRole, USHORT usStrIndex, const char* pszStr1 = NULL, const char* pszStr2 = NULL);
	bool	AppendString(const char* szStr);
	BOOL	Create		(char* pbufMsg, DWORD dwMsgSize);
	void	Process		(void* pInfo);

protected:
	typedef struct
	{
		MSGHEAD_DEFINE

		USHORT		usType;
		USHORT		usStrIndex;
		OBJID		idRole;
		char		szBuf[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;

protected:
	CNetStringPacker	m_StrPacker;
};

#endif
