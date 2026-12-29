#if !defined(AFX_MSG1134_H__INCLUDED_)
#define AFX_MSG1134_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include <string>
#include <vector>
#include "NetMsg.h"
#include "RecordMap.h"

class CMsg1134 : public CNetMsg
{
	friend struct Msg1134Probe;
public:
	CMsg1134();
	virtual ~CMsg1134();

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

protected:
	typedef struct
	{
		DWORD		dwData0;
		char		szName4[16];
		char		szName14[16];
		DWORD		dwData24;
		DWORD		dwData28;
	}MSG_Record;

	typedef struct
	{
		USHORT		unMsgSize;
		USHORT		unMsgType;
		DWORD		dwData4;
		DWORD		dwData8;
		DWORD		dwDataC;
		USHORT		usData10;
		short		sAmount;
		MSG_Record	setRecord[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
