#if !defined(MK_CLUSTERMSG_H__INCLUDED_)
#define MK_CLUSTERMSG_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetMsg.h"

struct ClusterMsg_t
{
	OBJID	type;
	int		numSockets;
	int		msgSize;
	char	body[1];
};

class CClusterMsg
{
public:
	CClusterMsg()						{ m_pMsg = (ClusterMsg_t*)m_buffer; memset(m_buffer, 0, sizeof(m_buffer)); }

public:
	bool	Create		(CNetMsg* pMsg);
	bool	AddSocket	(SOCKET_ID idSocket);
	void	Send		();
	int		GetSocketAmount	()					{ return m_pMsg->numSockets; }

protected:
	ClusterMsg_t*	m_pMsg;
	SOCKET_ID*		m_pSocket;
	char			m_buffer[4096];
};

#endif
