#if !defined(AFX_MSG2054_H__INCLUDED_)
#define AFX_MSG2054_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

class CMsg2054 : public CNetMsg
{
	friend struct Msg2054Probe;
public:
	CMsg2054();
	virtual ~CMsg2054();

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

protected:
	typedef struct
	{
		USHORT		unMsgSize;
		USHORT		unMsgType;
		DWORD		dwData[13];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
