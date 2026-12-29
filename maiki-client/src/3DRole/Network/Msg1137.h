#if !defined(AFX_MSG1137_H__INCLUDED_)
#define AFX_MSG1137_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

class CMsg1137 : public CNetMsg
{
	friend struct Msg1137Probe;
public:
	CMsg1137();
	virtual ~CMsg1137();

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

protected:
	typedef struct
	{
		USHORT		unMsgSize;
		USHORT		unMsgType;
		DWORD		dwReserved;
		DWORD		dwData;
		USHORT		usAction;
		USHORT		usData0;
		USHORT		usData1;
		USHORT		usData2;
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
