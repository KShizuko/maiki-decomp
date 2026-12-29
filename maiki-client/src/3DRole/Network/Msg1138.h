#if !defined(AFX_MSG1138_H__INCLUDED_)
#define AFX_MSG1138_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

class CMsg1138 : public CNetMsg
{
	friend struct Msg1138Probe;
public:
	CMsg1138();
	virtual ~CMsg1138();

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

protected:
	typedef struct
	{
		DWORD		dwData;
		DWORD		dwReserved;
		USHORT		usData0;
		USHORT		usData1;
		USHORT		usData2;
		USHORT		usReserved;
		DWORD		dwReserved2;
	}MSG_Entry;

	typedef struct
	{
		USHORT		unMsgSize;
		USHORT		unMsgType;
		USHORT		usAmount;
		UCHAR		ucIndex;
		UCHAR		ucLast;
		MSG_Entry	setEntry[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
