#include "define.h"
#include "windows.h"
#include "ConnectUser.h"

MYHEAP_IMPLEMENTATION(CConnectUser,s_heap)
CConnectUser::CConnectUser()
{
	m_dwIP	= 0;
}

CConnectUser::~CConnectUser()
{

}

bool CConnectUser::Create(OBJID id, DWORD dw, LPCTSTR szInfo, SOCKET_ID idSocket, int nVipLevel, int nState, DWORD dwIP)
{
	m_idAccount		= id;
	m_dwCheckData	= dw;
	SafeCopy(m_szInfo, szInfo, _MAX_NAMESIZE);
	m_idSocket		= idSocket;
	m_nVipLevel		= nVipLevel;
	m_nState		= nState;
	m_dwIP			= dwIP;

	m_tDelete.SetInterval(DELETECONNECTUSER_SECS);
	m_tDelete.Update();
	return true;
}
