#if !defined(AFX_MSG1123_H__INCLUDED_)
#define AFX_MSG1123_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

class CMsg1123 : public CNetMsg
{
	friend struct Msg1123Probe;
public:
	CMsg1123();
	virtual ~CMsg1123();

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	BOOL			Create		(USHORT usAction);
	void			Process		(void* pInfo);

protected:
	typedef struct
	{
		USHORT		unMsgSize;
		USHORT		unMsgType;
		USHORT		usAction;
		USHORT		usReserved;
		DWORD		dwData;
		DWORD		dwData0C;
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
