#if !defined(AFX_MSG1042_H__INCLUDED_)
#define AFX_MSG1042_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

class CMsg1042 : public CNetMsg
{
	friend struct Msg1042Probe;
public:
	CMsg1042();
	virtual ~CMsg1042();

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

protected:
	typedef struct
	{
		USHORT		unMsgSize;
		USHORT		unMsgType;
		UCHAR		ucAction;
		UCHAR		ucLevel;
		USHORT		usData6;
		OBJID		idUser;
		OBJID		idMagicType;
		OBJID		idTarget;
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
