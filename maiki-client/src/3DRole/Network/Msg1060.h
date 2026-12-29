#if !defined(AFX_MSG1060_H__INCLUDED_)
#define AFX_MSG1060_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

class CMsg1060 : public CNetMsg
{
	friend struct Msg1060Probe;
public:
	CMsg1060();
	virtual ~CMsg1060();

	BOOL	Create	(const char* pszAccount, const char* pszPsw, const char* pszServer);

public:
	BOOL	Create		(char* pMsgBuf, DWORD dwSize);
	void	Process		(void* pInfo);

private:
	typedef struct{
		unsigned short	unMsgSize;
		unsigned short	unMsgType;
		char			szAccount[128];
		char			szPassword[128];
		char			szServer[_MAX_NAMESIZE];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
