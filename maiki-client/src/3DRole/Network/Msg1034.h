#if !defined(AFX_MSG1034_H__INCLUDED_)
#define AFX_MSG1034_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

class CMsg1034 : public CNetMsg
{
	friend struct Msg1034Probe;
public:
	CMsg1034();
	virtual ~CMsg1034();

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

protected:
	typedef struct
	{
		OBJID		id;
		USHORT		usPosX;
		USHORT		usPosY;
	}MSG_Entry;

	typedef struct
	{
		USHORT		unMsgSize;
		USHORT		unMsgType;
		USHORT		usAction;
		USHORT		usAmount;
		MSG_Entry	setEntry[1];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
