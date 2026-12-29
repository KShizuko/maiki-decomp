#if !defined(AFX_MSG1091_H__INCLUDED_)
#define AFX_MSG1091_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

class CMsg1091 : public CNetMsg
{
	friend struct Msg1091Probe;
public:
	CMsg1091();
	virtual ~CMsg1091();

	BOOL	Create	(unsigned long uType, const char* pszAccount, const char* pszPsw, const char* pszServer, const char* szInfo);

public:
	BOOL	Create		(char* pMsgBuf, DWORD dwSize);
	void	Process		(void* pInfo);

private:
	typedef struct{
		unsigned short	unMsgSize;
		unsigned short	unMsgType;
		unsigned long	unType;
		char			szAccount[_MAX_NAMESIZE_CLI];
		char			szPassword[_MAX_NAMESIZE_CLI];
		char			szServer[_MAX_NAMESIZE_CLI];
		char			szInfo[_MAX_NAMESIZE_CLI];
	}MSG_Info;

	MSG_Info*	m_pInfo;
};

#endif
