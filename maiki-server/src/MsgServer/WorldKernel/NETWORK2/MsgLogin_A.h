#if !defined(AFX_MSGLOGIN_H__63122645_0BCE_11D5_8D37_0010B13A12DB__INCLUDED_A)
#define AFX_MSGLOGIN_H__63122645_0BCE_11D5_8D37_0010B13A12DB__INCLUDED_A

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

class CMsgLogin_A : public CNetMsg
{
public:
	CMsgLogin_A();
	virtual ~CMsgLogin_A();

	BOOL	Create(OBJID idAccount, DWORD dwCheckData, USHORT usVersion, const char* pszName);

public:
	virtual void			Process		(void *pInfo);

	typedef struct {
		MSGHEAD_DEFINE

		OBJID			idAccount;
		DWORD			dwCheckData;
		unsigned short 	usVersion;
		char			szUserName[_MAX_NAMESIZE];
	}MSG_Info;

	MSG_Info* m_pInfo;
};

#endif
