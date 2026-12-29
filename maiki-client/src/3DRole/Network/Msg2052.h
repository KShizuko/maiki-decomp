#if !defined(AFX_MSG2052_H__INCLUDED_)
#define AFX_MSG2052_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

class CMsg2052 : public CNetMsg
{
	friend struct Msg2052Probe;
public:
	CMsg2052();
	virtual ~CMsg2052();

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

protected:
	typedef struct
	{
		USHORT		unMsgSize;
		USHORT		unMsgType;
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
