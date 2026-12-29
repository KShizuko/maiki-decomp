#include "NetConnect.h"
static void	ClearConnect(CONNECT* pConnect)
{
	SAFE_RELEASE(pConnect->pSocket);
	pConnect->pSocket		= NULL;
	pConnect->idProcess		= PROCESS_NONE;
	pConnect->bNetBreak		= false;
	pConnect->dwPeerIP		= 0;
	pConnect->idSocket		= SOCKET_NONE;
}

CNetConnect::CNetConnect()
{
	m_setConnect	= NULL;
	m_nCount		= 0;
	m_nMax			= 0;
}

CNetConnect::~CNetConnect()
{
	for(int i = 0; i < m_nCount; i++)
		Remove(i);

	free(m_setConnect);
}

bool CNetConnect::Init(int nMax)
{
	m_nMax			= nMax;
	m_setConnect	= (CONNECT*)calloc(nMax, sizeof(CONNECT));
	return m_setConnect != NULL;
}

CONNECT* CNetConnect::Find(int idSocket)
{
	if(idSocket < m_nCount)
		return &m_setConnect[idSocket];

	return NULL;
}

IServerSocket* CNetConnect::GetSocket(int idSocket)
{
	CONNECT* pConnect = Find(idSocket);
	if(pConnect)
		return pConnect->pSocket;

	return NULL;
}

void CNetConnect::Remove(int idSocket)
{
	CONNECT* pConnect = Find(idSocket);
	if(pConnect)
		ClearConnect(pConnect);
}

int CNetConnect::FindFree()
{
	for(int i = 0; i < m_nCount; i++)
	{
		CONNECT* pConnect = Find(i);
		if(pConnect && !pConnect->pSocket)
			return i;
	}

	return m_nCount;
}

SOCKET_ID CNetConnect::Add(IServerSocket* pSocket, PROCESS_ID idProcess)
{
	int	i = FindFree();
	if(i >= m_nMax)
	{
		LOGERROR("The number of player SOCKETs has reached [%d]*", m_nMax);
		return SOCKET_NONE;
	}

	if(i >= m_nCount)
		m_nCount++;

	CONNECT* pConnect = Find(i);
	IF_OK(pConnect)
	{
		pConnect->pSocket		= pSocket;
		pConnect->idProcess		= idProcess;
		pConnect->bNetBreak		= false;
		pConnect->dwPeerIP		= pSocket->GetPeerIP();
		pConnect->idSocket		= i;
		pSocket->SetIDPtr(&pConnect->idSocket);
		return i;
	}

	return SOCKET_NONE;
}

bool CNetConnect::IsNetBreakFlag(int idSocket)
{
	CONNECT* pConnect = Find(idSocket);
	if(pConnect && pConnect->pSocket)
		return pConnect->bNetBreak;

	return true;
}

void CNetConnect::SetNetBreakFlag(int idSocket)
{
	CONNECT* pConnect = Find(idSocket);
	if(pConnect && pConnect->pSocket)
		pConnect->bNetBreak = true;
}
