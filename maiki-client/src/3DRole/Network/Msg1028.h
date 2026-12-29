#if !defined(AFX_MSG1028_H__INCLUDED_)
#define AFX_MSG1028_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

class CMsg1028 : public CNetMsg
{
	friend struct Msg1028Probe;
public:
	CMsg1028();
	virtual ~CMsg1028();

public:
	BOOL			Create		(DWORD idUser, DWORD idEntry, DWORD dwData, UCHAR ucAction, USHORT usData);
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

protected:
	typedef struct
	{
		DWORD		idEntry;
		DWORD		dwData;
	}MSG_Entry;

	typedef struct
	{
		USHORT		unMsgSize;
		USHORT		unMsgType;
		DWORD		idUser;
		UCHAR		ucAction;
		UCHAR		ucAmount;
		USHORT		usData;
		MSG_Entry	setEntry[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
