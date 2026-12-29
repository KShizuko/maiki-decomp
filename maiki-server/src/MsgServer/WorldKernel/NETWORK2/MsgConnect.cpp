#include "MessagePort.h"
#include "AllMsg.h"
#include "UserList.h"
#include "logfile.h"
using namespace world_kernel;
#include "WorldKernel.h"
#include "MsgFee_A.h"

extern	int		GetServerVersion();

CMsgConnect::CMsgConnect()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;

}

CMsgConnect::~CMsgConnect()
{

}

BOOL CMsgConnect::Create(OBJID idAccount, DWORD dwData, char* pszInfo)
{
	if (!pszInfo || strlen(pszInfo) >= _MAX_NAMESIZE)
		return false;

	this->Init();

	m_unMsgSize	=sizeof(MSG_Info);
	m_unMsgType	=_MSG_CONNECT;

	m_pInfo->idAccount		=idAccount;
	m_pInfo->dwData			=dwData;
	strcpy(m_pInfo->szInfo, pszInfo);

	return true;
}

BOOL CMsgConnect::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_CONNECT != this->GetType())
		return false;

	return true;
}

void CMsgConnect::Process(void* pSocket)
{
#ifdef _MYDEBUG_X
	::LogSave("Process CMsgConnect, idAccount:%u, Data:%d, Info:%s",
				m_pInfo->idAccount,
				m_pInfo->dwData,
				m_pInfo->szInfo);
#endif

	if (!pSocket || m_pInfo->idAccount == ID_NONE)
		return;

	int nVersion = 0;
	if (1 != sscanf(m_pInfo->szInfo, "%d", &nVersion))
	{
		CMsgTalk msg;
		if(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, STR_ERROR_VERSION, NULL, _COLOR_WHITE, _TXTATR_ENTRANCE))
			SendMsg(&msg);
		return;
	}
#ifdef	PALED_DEBUG
#else
	if (nVersion != GetServerVersion())
	{
		CMsgTalk msg;
		if(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, STR_ERROR_LOWER_VERSION, NULL, _COLOR_WHITE, _TXTATR_ENTRANCE))
			SendMsg(&msg);
		return;
	}
#endif
	if(CMessagePort::GetQueueSize(MSGPORT_MAPGROUP_FIRST) > 5000)
	{
		CMsgTalk msg;
		if(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, STR_ERROR_SERVER_FULL, NULL, _COLOR_WHITE, _TXTATR_ENTRANCE))
			SendMsg(&msg);
		GameWorld()->SendFee(m_pInfo->idAccount, CMsgFee_A::SERVER_BUSY);
		return;
	}

	DWORD dwEncyptCode = (_rotr(m_pInfo->idAccount, 7) + _rotr(m_pInfo->dwData, 11)) ^ 0x6279;
	GameWorld()->ChangeCode(GetSocketID(), m_pInfo->dwData^dwEncyptCode);

	GameWorld()->ClientConnect(m_pInfo->idAccount, m_pInfo->dwData, m_pInfo->szInfo, this->GetSocketID(), m_dwClientIP);
}
