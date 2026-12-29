#if !defined(AFX_MSGCONTACTPERSON_H__INCLUDED_)
#define AFX_MSGCONTACTPERSON_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"
#include "NetStringPacker.h"

class CMsgContactPerson : public CNetMsg
{
	friend struct MsgContactPersonProbe;
public:
	CMsgContactPerson();
	virtual ~CMsgContactPerson();

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	bool			Create		(USHORT usAction, OBJID idTarget, const char* pszName);
	void			Process		(void* pInfo);

protected:
	typedef struct
	{
		USHORT		unMsgSize;
		USHORT		unMsgType;
		OBJID		idTarget;
		USHORT		usAction;
		char		szBuf[1];
	}MSG_Info;

	MSG_Info*			m_pInfo;
	CNetStringPacker	m_StrPacker;
};

#endif
