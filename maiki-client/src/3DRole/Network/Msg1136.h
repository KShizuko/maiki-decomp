#if !defined(AFX_MSG1136_H__INCLUDED_)
#define AFX_MSG1136_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

class CMsg1136 : public CNetMsg
{
	friend struct Msg1136Probe;
public:
	CMsg1136();
	virtual ~CMsg1136();

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

protected:
	typedef struct
	{
		USHORT		unMsgSize;
		USHORT		unMsgType;
		DWORD		dwReserved;
		DWORD		dwData[22];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
