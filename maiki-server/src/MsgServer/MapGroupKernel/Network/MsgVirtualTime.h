#if !defined(MK_MSGVIRTUALTIME_H)
#define MK_MSGVIRTUALTIME_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"
#include "VirtualTime.h"

const unsigned short _MSG_VIRTUALTIME	=_MSG_GENERAL+1065;

enum
{
	VTIME_LOGIN		= 1,
	VTIME_UPDATE	= 2,
	VTIME_SUNRISE	= 3,
	VTIME_SUNSET	= 4,
};

class CMsgVirtualTime : public CNetMsg
{
public:
	CMsgVirtualTime();
	virtual ~CMsgVirtualTime();

public:
	BOOL	Create		(char* pbufMsg, DWORD dwMsgSize);
	bool	Create		(USHORT usAction, const VTIME_DAY* pVTime, USHORT usData);
	void	Process		(void* pInfo);

protected:
	typedef struct
	{
		MSGHEAD_DEFINE

		USHORT		usAction;
		USHORT		usData;
		USHORT		usYear;
		UCHAR		ucMonth;
		UCHAR		ucDay;
		UCHAR		ucSolarTerm;
		USHORT		usSunrise;
		USHORT		usSunset;
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
