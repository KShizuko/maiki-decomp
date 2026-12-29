#if !defined(AFX_MSG1127_H__INCLUDED_)
#define AFX_MSG1127_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

class CMsg1127 : public CNetMsg
{
	friend struct Msg1127Probe;
public:
	CMsg1127();
	virtual ~CMsg1127();

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

protected:
	typedef struct
	{
		unsigned short	unMsgSize;
		unsigned short	unMsgType;

		OBJID			idUser;
		DWORD			dwSeconds;
		DWORD			dwData0C;
		DWORD			dwKeyLow;
		DWORD			dwKeyHigh;
		DWORD			dwKey2Low;
		DWORD			dwKey2High;
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
