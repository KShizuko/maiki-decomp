#include "windows.h"
#include "ClusterMsg.h"
#include "MapGroup.h"
extern IIntraMsg*	g_pMapGroupMsg;
bool CClusterMsg::Create(CNetMsg* pMsg)
{
	m_pMsg->type		= pMsg->GetType();
	m_pMsg->msgSize		= pMsg->GetSize();
	m_pMsg->numSockets	= 0;
	m_pSocket			= (SOCKET_ID*)(m_pMsg->body + m_pMsg->msgSize);
	memcpy(m_pMsg->body, pMsg->GetBuf(), pMsg->GetSize());		return true;
}
bool CClusterMsg::AddSocket(SOCKET_ID idSocket)
{	int numSockets = m_pMsg->numSockets;
	CHECKF(sizeof(SOCKET_ID)*numSockets < sizeof(m_buffer)-sizeof(ClusterMsg_t)-m_pMsg->msgSize);
	m_pSocket[numSockets]	= idSocket;
	m_pMsg->numSockets++;
	return true;
}

void CClusterMsg::Send()
{
	if(m_pMsg->numSockets > 0)
		g_pMapGroupMsg->SendClientMsgList(this);
}
