#if !defined(AFX_MSG1040_H__INCLUDED_)
#define AFX_MSG1040_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

class CMsg1040 : public CNetMsg
{
	friend struct Msg1040Probe;
public:
	CMsg1040();
	virtual ~CMsg1040();

public:
	typedef struct
	{
		OBJID		id;
		DWORD		dwData4;
		DWORD		dwData8;
		DWORD		dwData0C;
		DWORD		dwData10;
		int			nData14;
		UCHAR		ucData18;
		UCHAR		ucData19;
		char		szName[18];
	}MSG_Entry;

	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	bool			Create		(USHORT usAction, const MSG_Entry* pEntry);
	void			Process		(void* pInfo);

protected:
	typedef struct
	{
		USHORT		unMsgSize;
		USHORT		unMsgType;
		int			nData;
		USHORT		usAction;
		USHORT		usAmount;
		MSG_Entry	setEntry[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
