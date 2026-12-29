#if !defined(AFX_MSG2062_H__INCLUDED_)
#define AFX_MSG2062_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

class CMsg2062 : public CNetMsg
{
	friend struct Msg2062Probe;
public:
	CMsg2062();
	virtual ~CMsg2062();

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

protected:
	typedef struct
	{
		OBJID		idData;
		UCHAR		ucFlag;
		UCHAR		ucReserved[3];
	}MSG_Entry;

	typedef struct
	{
		USHORT		unMsgSize;
		USHORT		unMsgType;
		USHORT		usAction;
		USHORT		usAmount;
		DWORD		dwData8;
		MSG_Entry	setEntry[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
