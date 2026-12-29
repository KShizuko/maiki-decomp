#if !defined(AFX_MSG1132_H__INCLUDED_)
#define AFX_MSG1132_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

class CMsg1132 : public CNetMsg
{
	friend struct Msg1132Probe;
public:
	CMsg1132();
	virtual ~CMsg1132();

public:
	void			Process		(void* pInfo);
	virtual bool	Create		(const char* pMsgBuf, DWORD dwSize);

protected:
	typedef struct
	{
		USHORT		unMsgSize;
		USHORT		unMsgType;
		DWORD		dwUnknown4;
		DWORD		dwExp;
		USHORT		usType;
		USHORT		usLevel;
		UCHAR		ucData10;
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
