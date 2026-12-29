#if !defined(MK_MSGBOOTHOWNERINFO_H)
#define MK_MSGBOOTHOWNERINFO_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"
#include "BoothMgr.h"

const unsigned short _MSG_BOOTHOWNERINFO	=_MSG_GENERAL+1062;

enum
{
	_BOOTHOWNER_USER_BOOTH_INFO		= 0,
	_BOOTHOWNER_SYN_BOOTH_INFO		= 1,
	_BOOTHOWNER_SYN_BOOTH_CLEAR		= 2,
};

class CMsgBoothOwnerInfo : public CNetMsg
{
public:
	CMsgBoothOwnerInfo();
	virtual ~CMsgBoothOwnerInfo();

public:
	bool	Create		(USHORT usAction, OBJID idOwner);
	bool	Append		(const MK_BOOTH_ENTRY* pInfo);
	BOOL	Create		(char* pbufMsg, DWORD dwMsgSize);
	void	Process		(void* pInfo);

protected:
	typedef struct
	{
		OBJID		idNpc;
		DWORD		dwFlags;
	}ENTRY_INFO;

	typedef struct
	{
		MSGHEAD_DEFINE

		USHORT		usAction;
		USHORT		usAmount;
		OBJID		idOwner;
		ENTRY_INFO	setInfo[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
