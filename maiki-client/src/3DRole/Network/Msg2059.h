#if !defined(AFX_MSG2059_H__INCLUDED_)
#define AFX_MSG2059_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

class CMsg2059 : public CNetMsg
{
	friend struct Msg2059Probe;
public:
	CMsg2059();
	virtual ~CMsg2059();

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Create		(USHORT usAction, OBJID idFriend);
	void			Process		(void* pInfo);

protected:
	typedef struct
	{
		OBJID		idFriend;
		DWORD		dwData04;
		DWORD		dwLookFace;
		char		szName[16];
		UCHAR		ucOnline;
		UCHAR		ucReserved[3];
	}MSG_Friend;

	typedef struct
	{
		USHORT		unMsgSize;
		USHORT		unMsgType;
		USHORT		usAction;
		USHORT		usReserved;
		MSG_Friend	info;
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
