#if !defined(_MSGEUDEMONCHART_H_)
#define _MSGEUDEMONCHART_H_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

const unsigned short _MSG_EUDEMONCHART	=_MSG_GENERAL+126;

class CEudemon;
class CMsgEudemonChart : public CNetMsg
{
public:
	CMsgEudemonChart();
	virtual ~CMsgEudemonChart();

public:
	BOOL	Create	(CEudemon* pEudemon);

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

protected:
	typedef struct
	{
		MSGHEAD_DEFINE

		OBJID		idItem;
		OBJID		idOwner;
		UCHAR		setRank[17];
		UCHAR		ucOfficialRank;
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
