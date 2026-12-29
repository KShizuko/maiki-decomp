#if !defined(AFX_MSG1031_H__INCLUDED_)
#define AFX_MSG1031_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

class CMsg1031 : public CNetMsg
{
	friend struct Msg1031Probe;
public:
	CMsg1031();
	virtual ~CMsg1031();

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	BOOL			Create		(USHORT usAction);
	void			Process		(void* pInfo);

protected:
	typedef struct
	{
		DWORD		dwData0;
		DWORD		dwData4;
		char		szName[16];
	}MSG_Record;

	typedef struct
	{
		DWORD		dwData0;
		DWORD		dwData4;
		DWORD		dwData8;
		DWORD		dwDataC;
	}MSG_Data;

	typedef struct
	{
		USHORT		unMsgSize;
		USHORT		unMsgType;
		USHORT		usAction;
		USHORT		usData6;
		USHORT		usData8;
		USHORT		usAmount;
		union
		{
			MSG_Record	setRecord[1];
			MSG_Data	data;
		};
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
