#if !defined(AFX_MSG2051_H__INCLUDED_)
#define AFX_MSG2051_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"
#include "NetStringPacker.h"

class CMsg2051 : public CNetMsg
{
	friend struct Msg2051Probe;
public:
	CMsg2051();
	virtual ~CMsg2051();

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	bool			Create		(USHORT usAction, DWORD dwData8, DWORD dwData0C);
	void			Process		(void* pInfo);

protected:
	typedef struct
	{
		USHORT		unMsgSize;
		USHORT		unMsgType;
		USHORT		usAction;
		USHORT		usReserved;
		DWORD		dwData8;
		DWORD		dwData0C;
		DWORD		dwData10;
		char		szBuf[1];
	}MSG_Info;

	MSG_Info*			m_pInfo;
	CNetStringPacker	m_StrPacker;
};

#endif
