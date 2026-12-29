#if !defined(MK_MSGSTATISTICEVENT_H)
#define MK_MSGSTATISTICEVENT_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

const unsigned short _MSG_STATISTICEVENT	=_MSG_GENERAL+28;

struct ST_STATT_EVENT
{
	OBJID	idEvent;
	int		nData;
};

class CMsgStatisticEvent : public CNetMsg
{
public:
	CMsgStatisticEvent();
	virtual ~CMsgStatisticEvent();

public:
	BOOL	Create		(OBJID idUser, OBJID idEvent, int nData, UCHAR ucAction, USHORT usPage = 1);
	BOOL	Append		(OBJID idEvent, int nData);
	BOOL	Create		(char* pbufMsg, DWORD dwMsgSize);
	void	Process		(void* pInfo);

protected:
	typedef struct
	{
		MSGHEAD_DEFINE

		OBJID			idUser;
		UCHAR			ucAction;
		UCHAR			ucAmount;
		USHORT			usPage;
		ST_STATT_EVENT	setEvent[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
