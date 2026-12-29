#if !defined(AFX_SERVERSOCKET_H__44A9ACE7_FE12_4CDC_9492_F39CD1423D77__INCLUDED_)
#define AFX_SERVERSOCKET_H__44A9ACE7_FE12_4CDC_9492_F39CD1423D77__INCLUDED_

#pragma warning(disable:4786)
#include <time.h>
#include "define.h"
#include <vector>
#include <map>
using namespace std;

#if _MSC_VER > 1000
#pragma once
#endif

class	CNetConnect;
class	CClientSocket;

class CSocketKernel : ISocketKernel
{
public:
	CSocketKernel() {}
	virtual ~CSocketKernel() {}

public:
	ISocketKernel*	GetInterface() { return (ISocketKernel*)this; }

public:
	virtual bool	Create(IMessagePort* pPort);
	virtual bool	ProcessMsg(OBJID idPacket, void* buf, int nType, int nFrom);
	virtual bool	ProcessNewComing();
	virtual bool	ProcessSocket();
	virtual bool	OnTimer(time_t tCurr);
	virtual bool	Release();

public:
	bool	SendCloseNotify(SOCKET_ID idSocket, int nReason);

protected:
	SOCKET_ID		AcceptNewSocket();

protected:
	IListenSocket*	m_pListen;
	CNetConnect*	m_pConnectMgr;
	IMessagePort*	m_pMsgPort;
	SOCKET_ID		m_idNpcSocket;
	typedef map<OBJID, PROCESS_ID>	NPCPROCESSID_MAP;
	NPCPROCESSID_MAP	m_setNpcProcessID;
	CClientSocket*	m_pAccSocket;
	void*			m_pUnused24;
	int				m_nAccountState;
	DWORD			m_dwUnused2C[3];
	void*			m_pUnused38;

	enum { ACCSTATE_NONE = 0, ACCSTATE_CONNECT = 1, ACCSTATE_LOGIN = 3, };
};

#endif
