#if !defined(MSG_SERVERINFO_HEAD)
#define MSG_SERVERINFO_HEAD

#if _MSC_VER > 1000
#pragma once
#endif

#include <time.h>
#include "NetMsg.h"

enum {	_SERVERINFO_TIME	= 0, };

class CMsgServerInfo : public CNetMsg
{
public:
	CMsgServerInfo();
	virtual ~CMsgServerInfo();

public:
	BOOL	Create	(char* pbufMsg, DWORD dwMsgSize);
	void	Process	(void* pInfo);
	static long	GetZoneSecs	(time_t tServer);

protected:
	typedef struct {
		MSGHEAD_DEFINE

		USHORT	usAction;
		DWORD	dwServerTime;
		DWORD	dwTimeZone;
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
