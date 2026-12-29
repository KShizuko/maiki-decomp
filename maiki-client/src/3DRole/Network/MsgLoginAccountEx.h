#ifndef _MSG_LOGINACCOUNTEX_H
#define _MSG_LOGINACCOUNTEX_H

#include "NetMsg.h"

class CMsgLoginAccountEx : public CNetMsg
{
public:
	CMsgLoginAccountEx();
	virtual ~CMsgLoginAccountEx();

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
	friend struct MsgLoginAccountExProbe;

};

#endif
