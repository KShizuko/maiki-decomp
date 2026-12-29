#if !defined(AFX_MSGTEAMMEMBERINFO_H__INCLUDED_)
#define AFX_MSGTEAMMEMBERINFO_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

class CMsgTeamMemberInfo : public CNetMsg
{
	friend struct MsgTeamMemberInfoProbe;
public:
	CMsgTeamMemberInfo();
	virtual ~CMsgTeamMemberInfo();

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

protected:
	typedef struct
	{
		USHORT		unMsgSize;
		USHORT		unMsgType;
		USHORT		usAction;
		USHORT		usReserved;
		OBJID		idMember;
		DWORD		dwData;
		UCHAR		ucData;
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
