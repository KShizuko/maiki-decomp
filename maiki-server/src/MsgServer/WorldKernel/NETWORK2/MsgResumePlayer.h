#if !defined(AFX_MSGRESUMEPLAYER_H__INCLUDED_)
#define AFX_MSGRESUMEPLAYER_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

class CMsgResumePlayer : public CNetMsg
{
public:
	CMsgResumePlayer();
	virtual ~CMsgResumePlayer();

	bool	Create	(OBJID idAccount, USHORT usLev, USHORT usProfession, LPCTSTR pszName);

public:
	BOOL			Create		(char* pMsgBuf, DWORD dwSize);
	void			Process		(void* pInfo);

protected:
	typedef struct {
		MSGHEAD_DEFINE

		OBJID			idAccount;
		USHORT			usLev;
		USHORT			usProfession;
		char			szName[_MAX_NAMESIZE];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
