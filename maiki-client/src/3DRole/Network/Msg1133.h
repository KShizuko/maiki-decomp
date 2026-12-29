#if !defined(AFX_MSG1133_H__INCLUDED_)
#define AFX_MSG1133_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

class CMsg1133 : public CNetMsg
{
	friend struct Msg1133Probe;
public:
	CMsg1133();
	virtual ~CMsg1133();

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

protected:
	typedef struct
	{
		DWORD		dwData0;
		DWORD		dwData4;
		int			nData8;
		DWORD		dwDataC;
		DWORD		dwData10;
		DWORD		dwData14;
		DWORD		dwData18;
	}MSG_Record;

	typedef struct
	{
		USHORT		unMsgSize;
		USHORT		unMsgType;
		USHORT		usData4;
		USHORT		usData6;
		DWORD		dwData8;
		DWORD		dwDataC;
		short		sAmount;
		USHORT		usData12;
		DWORD		dwData14;
		MSG_Record	setRecord[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
