#if !defined(AFX_MSG1033_H__INCLUDED_)
#define AFX_MSG1033_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

class CMsg1033 : public CNetMsg
{
	friend struct Msg1033Probe;
public:
	CMsg1033();
	virtual ~CMsg1033();

public:
	typedef struct
	{
		DWORD		dwData;
		char		szName[16];
	}MSG_Entry;

	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	BOOL			Create		(USHORT usAction);
	BOOL			Create		(USHORT usAction, const MSG_Entry* pEntry);
	void			Process		(void* pInfo);

protected:
	typedef struct
	{
		USHORT		unMsgSize;
		USHORT		unMsgType;
		USHORT		usAction;
		USHORT		usAmount;
		MSG_Entry	setEntry[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
