#ifndef	NETCONNECT_H
#define	NETCONNECT_H

#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <assert.h>
#include "LinkCipher.h"
#include "SSocket.h"
#include "define.h"

struct	CONNECT
{
	IServerSocket*	pSocket;
	PROCESS_ID		idProcess;
	bool			bNetBreak;
	DWORD			dwPeerIP;
	SOCKET_ID		idSocket;
};

class	CNetConnect
{
public:
	CNetConnect();
	~CNetConnect();
	void			Release()					{ delete this; }

public:
	bool			Init			(int nMax);
	CONNECT*		Find			(int idSocket);
	IServerSocket*	GetSocket		(int idSocket);
	void			Remove			(int idSocket);
	int				FindFree		();
	SOCKET_ID		Add				(IServerSocket* pSocket, PROCESS_ID idProcess);
	bool			IsNetBreakFlag	(int idSocket);
	void			SetNetBreakFlag	(int idSocket);
	int				GetCount		()			{ return m_nCount; }

protected:
	CONNECT*		m_setConnect;
	int				m_nCount;
	int				m_nMax;
};

#endif
