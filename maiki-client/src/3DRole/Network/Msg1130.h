#if !defined(AFX_MSG1130_H__INCLUDED_)
#define AFX_MSG1130_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

class CMsg1130 : public CNetMsg
{
	friend struct Msg1130Probe;
public:
	CMsg1130();
	virtual ~CMsg1130();

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

protected:
	typedef struct
	{
		DWORD		dwID;
		DWORD		dwUnknown4;
		USHORT		usData8;
		USHORT		usUnknownA;
		DWORD		dwData0C;
		char		szText10[16];
		USHORT		usData20;
		USHORT		usUnknown22;
		char		szText24[0x50];
		DWORD		dwUnknown74;
	}RecordInfo;

	typedef struct
	{
		USHORT		unMsgSize;
		USHORT		unMsgType;
		USHORT		usType;
		USHORT		usUnknown6;
		DWORD		dwData;
		USHORT		usPage;
		short		sAmount;
		RecordInfo	setRecord[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
