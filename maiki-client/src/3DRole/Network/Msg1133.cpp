#include "AllMsg.h"
#include "Hero.h"

CMsg1133::CMsg1133()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsg1133::~CMsg1133()
{

}

BOOL CMsg1133::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;
	return _MSG_TYPE1133 == this->GetType();
}

void CMsg1133::Process(void* pInfo)
{
	g_objHero.ClearEudPurchase();

	for (int i = 0; i < m_pInfo->sAmount; i++)
	{
		HeroEudPurchase info;
		info.idData		=m_pInfo->setRecord[i].dwData0;
		info.nData4		=m_pInfo->setRecord[i].nData8 / 100;
		info.nData8		=m_pInfo->setRecord[i].nData8 % 100;
		info.dwData0C	=m_pInfo->setRecord[i].dwDataC;
		info.dwData10	=m_pInfo->setRecord[i].dwData10;
		info.dwData14	=m_pInfo->setRecord[i].dwData14;
		g_objHero.AddEudPurchase(info);
	}

	::PostCmd(CMD_NORMAL + 413, m_pInfo->dwData8);
	::PostCmd(CMD_NORMAL + 411, m_pInfo->setRecord[0].nData8 * 10 + m_pInfo->usData4);
}
