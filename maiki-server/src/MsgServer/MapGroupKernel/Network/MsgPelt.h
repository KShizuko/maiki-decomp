#if !defined(MSG_PELT_HEAD)
#define MSG_PELT_HEAD

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

class CMsgPelt : public CNetMsg
{
public:
	CMsgPelt();
	virtual ~CMsgPelt();

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void *pInfo);

protected:
	typedef struct {
		MSGHEAD_DEFINE

		OBJID		idRole;
		USHORT		usPosX, usPosY;
		USHORT		usCount;
		UCHAR		ucMode;
		UCHAR		ucReserved;
		USHORT		usEndX, usEndY;
		UCHAR		setDir[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
