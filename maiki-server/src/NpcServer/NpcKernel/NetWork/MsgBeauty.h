#if !defined(MSG_BEAUTY_HEAD)
#define MSG_BEAUTY_HEAD

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

class CMsgBeauty : public CNetMsg
{
public:
	CMsgBeauty();
	virtual ~CMsgBeauty();

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void *pInfo);

public:
	typedef struct {
		DWORD		dwType;
		int			nAmount;
	}BEAUTY_INFO;

	typedef struct {
		MSGHEAD_DEFINE

		OBJID		idOwner;
		OBJID		idMap;
		USHORT		usPosX, usPosY;
		DWORD		dwType;
		int			nAmount;
		BEAUTY_INFO	setInfo[1];
	}MSG_Info;

protected:
	MSG_Info*	m_pInfo;
};

#endif
