#if !defined(AFX_MSG1037_H__INCLUDED_)
#define AFX_MSG1037_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

class CMsg1037 : public CNetMsg
{
	friend struct Msg1037Probe;
public:
	CMsg1037();
	virtual ~CMsg1037();

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

protected:
	typedef struct
	{
		USHORT		unMsgSize;
		USHORT		unMsgType;
		OBJID		id;
		DWORD		dwLook;
		UCHAR		ucLevel;
		UCHAR		ucProfession;
		short		sPk;
		OBJID		idSyndicate;
		UCHAR		ucData14;
		UCHAR		ucData15;
		USHORT		usData16;
		char		szName[_MAX_NAMESIZE];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
