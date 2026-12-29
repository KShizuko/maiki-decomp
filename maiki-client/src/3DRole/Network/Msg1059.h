#if !defined(AFX_MSG1059_H__INCLUDED_)
#define AFX_MSG1059_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

class CMsg1059 : public CNetMsg
{
	friend struct Msg1059Probe;
public:
	CMsg1059();
	virtual ~CMsg1059();

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

protected:
	typedef struct
	{
		USHORT		unMsgSize;
		USHORT		unMsgType;
		DWORD		dwSeed;
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
