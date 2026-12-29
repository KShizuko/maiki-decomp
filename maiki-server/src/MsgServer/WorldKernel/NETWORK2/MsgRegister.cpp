#include "AllMsg.h"
#include "basefunc.h"
using namespace world_kernel;
#include "worldkernel.h"

static DWORD	s_setLegalLook[]	= { 170001, 1, 10001, 20001, 30001, 40001, 50001, 60001, 70001, 80001, 90001, 100001,
									110001, 120001, 130001, 140001, 170002, 90002, 2, 100002, 110002, 120002, 130002,
									140002, 10002, 20002, 30002, 40002, 50002, 60002, 70002, 80002, 150002, 150001,
									160001, 160002, 180001, 180002 };
static bool	IsLegalLook(DWORD dwLook)
{
	for(int i = 0; i < sizeof(s_setLegalLook)/sizeof(s_setLegalLook[0]); i++)
	{
		if(s_setLegalLook[i] == dwLook)
			return true;
	}
	return false;
}

CMsgRegister::CMsgRegister()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgRegister::~CMsgRegister()
{

}

BOOL CMsgRegister::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_REGISTER != this->GetType())
		return false;

	return true;
}

void CMsgRegister::Process(void *pInfo)
{
	if(!StringCheck(m_pInfo->szAccount))
	{
		CMsgTalk	msg;
		if(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, STR_ERROR_ILLEGAL_ACCOUNT, NULL, _COLOR_WHITE, _TXTATR_REGISTER))
			SendMsg(&msg);
		return;
	}

	if(!StringCheck(m_pInfo->szPassword))
	{
		CMsgTalk	msg;
		if(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, STR_ERROR_ILLEGAL_PASSWORD, NULL, _COLOR_WHITE, _TXTATR_REGISTER))
			SendMsg(&msg);
		return;
	}

	if(!GameWorld()->QueryStrChecker()->IsLegal(m_pInfo->szName))
	{
		CMsgTalk	msg;
		if(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, "Error: your name contains forbidden words.\nPlease try another name!", NULL, _COLOR_WHITE, _TXTATR_REGISTER))
			SendMsg(&msg);
		return;
	}

	if(!NameStrCheck(m_pInfo->szName))
	{
		CMsgTalk	msg;
		if(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, STR_ERROR_ILLEGAL_NAME, NULL, _COLOR_WHITE, _TXTATR_REGISTER))
			SendMsg(&msg);
		return;
	}

	if(!IsLegalLook(m_pInfo->dwLook))
		return;

	if(g_UserList.CreateNewPlayer(GetSocketID(), m_pInfo->szAccount, m_pInfo->szName, m_pInfo->szPassword,
					m_pInfo->dwLook, m_pInfo->unData, m_pInfo->idAccount, m_pInfo->cLength, m_pInfo->cFat, 0, m_dwClientIP, ID_NONE))
	{
		GameWorld()->SendPCNumber(m_pInfo->idAccount, "");
	}
}
