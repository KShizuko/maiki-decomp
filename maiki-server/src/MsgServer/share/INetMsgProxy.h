#ifndef	INTERFACE_NETMSGPROXY_HEAD_FILE
#define	INTERFACE_NETMSGPROXY_HEAD_FILE

#include "define.h"

class INetMsgProxy
{
public:
	virtual DWORD	GetPlayerData(SOCKET_ID idSocket)		PURE_VIRTUAL_FUNCTION_0
};

#endif
