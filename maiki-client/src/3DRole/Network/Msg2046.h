#if !defined(AFX_MSG2046_H__INCLUDED_)
#define AFX_MSG2046_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

class CMsg2046 : public CNetMsg
{
	friend struct Msg2046Probe;
public:
	CMsg2046();
	virtual ~CMsg2046();

public:
	BOOL			Create		(USHORT usAction, DWORD dwData);
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

protected:
#pragma pack(push, 1)
	typedef struct
	{
		USHORT		unMsgSize;
		USHORT		unMsgType;
		USHORT		usAction;
		DWORD		dwData[61];
	}MSG_Info;
#pragma pack(pop)

	MSG_Info*	m_pInfo;
};

#endif
