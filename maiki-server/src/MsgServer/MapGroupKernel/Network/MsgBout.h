#if !defined(_MSGBOUT_H_)
#define _MSGBOUT_H_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

const unsigned short _MSG_BOUT		=_MSG_GENERAL+30;

enum
{
	BOUT_MSG_INVITE		= 1,
	BOUT_MSG_ACCEPT		= 2,
	BOUT_MSG_REFUSE		= 3,
	BOUT_MSG_START		= 4,
	BOUT_MSG_GIVEUP		= 5,
	BOUT_MSG_HALT		= 6,
	BOUT_MSG_EUDEMON	= 7,
	BOUT_MSG_RESULT		= 8,
};

class CMsgBout : public CNetMsg
{
public:
	CMsgBout();
	virtual ~CMsgBout();

public:
	BOOL	Create	(char* pMsgBuf, DWORD dwSize);
	bool	Create	(OBJID idInviter, OBJID idBeInviter, UCHAR ucAction, int nPos00X = 0, int nPos00Y = 0, int nPos11X = 0, int nPos11Y = 0);
	void	Process	(void* pInfo);

protected:
	typedef struct
	{
		MSGHEAD_DEFINE

		OBJID		idInviter;
		OBJID		idBeInviter;
		UCHAR		ucAction;
		int			nPos00X;
		int			nPos00Y;
		int			nPos11X;
		int			nPos11Y;
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
