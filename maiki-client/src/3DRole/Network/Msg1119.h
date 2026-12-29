#if !defined(AFX_MSG1119_H__INCLUDED_)
#define AFX_MSG1119_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

class CMsg1119 : public CNetMsg
{
	friend struct Msg1119Probe;
public:
	CMsg1119();
	virtual ~CMsg1119();

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	BOOL			Create		(OBJID id, USHORT usAction, DWORD dwData, DWORD dwData2);

protected:
	typedef struct
	{
		USHORT		unMsgSize;
		USHORT		unMsgType;
		USHORT		usAction;
		USHORT		usUnknown6;
		OBJID		id;
		DWORD		dwData;
		DWORD		dwUnknown10[3];
		DWORD		dwData2;
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
