#if !defined(AFX_MSG2057_H__INCLUDED_)
#define AFX_MSG2057_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include <string>
#include "NetMsg.h"

class CMsg2057 : public CNetMsg
{
	friend struct Msg2057Probe;
public:
	CMsg2057();
	virtual ~CMsg2057();

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

protected:
	typedef struct
	{
		DWORD		dwData0;
		DWORD		dwData4;
		DWORD		dwData8;
		DWORD		dwDataC;
		DWORD		dwData10;
		DWORD		dwData14;
		int			nData18;
		DWORD		dwData1C;
		char		szName20[16];
		char		szName30[16];
	}MSG_Record0;

	typedef struct
	{
		DWORD		dwData0;
		DWORD		idKey;
		DWORD		dwData8;
		DWORD		dwDataC;
		DWORD		dwData10;
		DWORD		dwData14;
		BYTE		ucData18;
	}MSG_Record1;

	typedef struct
	{
		USHORT		unMsgSize;
		USHORT		unMsgType;
		USHORT		usAction;
		USHORT		usData6;
		DWORD		dwData8;
		DWORD		dwDataC;
		USHORT		usData10;
		short		sAmount;
		DWORD		dwData14;
		OBJID		idSyndicate;
		union
		{
			MSG_Record0	setRecord0[1];
			MSG_Record1	setRecord1[1];
		};
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
