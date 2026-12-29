#if !defined(AFX_MSG2050_H__INCLUDED_)
#define AFX_MSG2050_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

extern DWORD g_dwMsg2050Data[21];

class CMsg2050 : public CNetMsg
{
	friend struct Msg2050Probe;
public:
	CMsg2050();
	virtual ~CMsg2050();

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

protected:
	typedef struct
	{
		USHORT		unMsgSize;
		USHORT		unMsgType;
		OBJID		idItem;
		DWORD		dwAction;
		DWORD		dwData[21];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
