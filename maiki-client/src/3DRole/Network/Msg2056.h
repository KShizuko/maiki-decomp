#if !defined(AFX_MSG2056_H__INCLUDED_)
#define AFX_MSG2056_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

class CMsg2056 : public CNetMsg
{
	friend struct Msg2056Probe;
public:
	CMsg2056();
	virtual ~CMsg2056();

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

protected:
	typedef struct
	{
		USHORT		usType;
		USHORT		usReserved;
		DWORD		dwData;
	}MSG_Record;

	typedef struct
	{
		USHORT		unMsgSize;
		USHORT		unMsgType;
		OBJID		idUser;
		DWORD		dwAmount;
		MSG_Record	setRecord[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
