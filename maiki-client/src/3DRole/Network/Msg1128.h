#if !defined(AFX_MSG1128_H__INCLUDED_)
#define AFX_MSG1128_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

class CMsg1128 : public CNetMsg
{
	friend struct Msg1128Probe;
public:
	CMsg1128();
	virtual ~CMsg1128();

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

protected:
	typedef struct
	{
		DWORD		dwID;
		USHORT		usData4;
		USHORT		usUnknown6;
		DWORD		dwData8;
		char		szData0C[16];
		USHORT		usData1C;
		USHORT		usUnknown1E;
		char		szData20[80];
		DWORD		dwUnknown70;
	}RecordInfo;

	typedef struct
	{
		USHORT		unMsgSize;
		USHORT		unMsgType;
		DWORD		dwData;
		USHORT		usPage;
		SHORT		sAmount;
		RecordInfo	setRecord[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
