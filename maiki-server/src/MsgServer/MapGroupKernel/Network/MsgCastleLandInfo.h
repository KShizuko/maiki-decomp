#if !defined(MK_MSGCASTLELANDINFO_H)
#define MK_MSGCASTLELANDINFO_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"
#include "NetStringPacker.h"

const unsigned short _MSG_CASTLELANDINFO	=_MSG_GENERAL+139;

class CNpc;
class CMsgCastleLandInfo : public CNetMsg
{
public:
	CMsgCastleLandInfo();
	virtual ~CMsgCastleLandInfo();

public:
	BOOL	Create		(char* pbufMsg, DWORD dwMsgSize);
	void	Process		(void* pInfo);
	bool	Create		(CNpc* pNpc);

protected:
	typedef struct
	{
		MSGHEAD_DEFINE

		DWORD		dwInitialPrice;
		DWORD		dwPriceLow;
		DWORD		dwPriceHigh;
		DWORD		dwValueLow;
		DWORD		dwValueHigh;
		DWORD		dwDepositLow;
		DWORD		dwDepositHigh;
		OBJID		idOwner;
		USHORT		usOwnerType;
		char		szBuf[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;

protected:
	CNetStringPacker	m_StrPacker;
};

#endif
