#include "AllMsg.h"
#include "Hero.h"

CMsg1123::CMsg1123()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsg1123::~CMsg1123()
{

}

BOOL CMsg1123::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;
	return _MSG_TYPE1123 == this->GetType();
}

BOOL CMsg1123::Create(USHORT usAction)
{
	this->Init();
	m_pInfo->unMsgSize	=sizeof(MSG_Info);
	m_pInfo->unMsgType	=_MSG_TYPE1123;
	m_pInfo->usAction	=usAction;
	return true;
}

void CMsg1123::Process(void* pInfo)
{
	if (m_pInfo->usAction == 0)
	{
		g_dwPingServerBias		=m_pInfo->dwData0C;
		g_dwPingServerSecond	=m_pInfo->dwData;
		g_dwPingLocalSecond		=::TimeGetSecond();
		g_objHero.SetPing(m_pInfo->dwData);
	}
}
