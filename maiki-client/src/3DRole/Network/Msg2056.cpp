#include "AllMsg.h"
#include "Hero.h"
#include "SynPrompt.h"

CMsg2056::CMsg2056()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsg2056::~CMsg2056()
{

}

BOOL CMsg2056::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;
	return _MSG_TYPE2056 == this->GetType();
}

void CMsg2056::Process(void* pInfo)
{
	for (DWORD i = 0; i < m_pInfo->dwAmount; i++)
	{
		switch (m_pInfo->setRecord[i].usType)
		{
		case 2:
			if (m_pInfo->idUser == g_objHero.GetID())
			{	g_objHero.SetData276C(m_pInfo->setRecord[i].dwData);
			}
			else
			{	g_objHero.SetData62D8(m_pInfo->setRecord[i].dwData);
			}
			break;
		case 3:
			if (m_pInfo->idUser == g_objHero.GetID())
			{	g_objHero.SetData2768(m_pInfo->setRecord[i].dwData);
			}
			else
			{	g_objHero.SetData62D4(m_pInfo->setRecord[i].dwData);
			}
			break;
		case 4:
			if (m_pInfo->idUser == g_objHero.GetID())
			{	g_objHero.SetData2774(m_pInfo->setRecord[i].dwData);
			}
			else
			{	g_objHero.SetData62E0(m_pInfo->setRecord[i].dwData);
			}
			break;
		case 5:
			if (m_pInfo->idUser == g_objHero.GetID())
			{	g_objHero.SetData2770(m_pInfo->setRecord[i].dwData);
			}
			else
			{	g_objHero.SetData62DC(m_pInfo->setRecord[i].dwData);
			}
			break;
		case 6:
			if (m_pInfo->idUser == g_objHero.GetID())
			{	g_objHero.SetProfferEmoney(m_pInfo->setRecord[i].dwData);
			}
			else
			{	g_objHero.SetOtherProfferEmoney(m_pInfo->setRecord[i].dwData);
			}
			break;
		case 7:
			if (m_pInfo->idUser == g_objHero.GetID())
			{	g_objHero.SetData2778(m_pInfo->setRecord[i].dwData);
			}
			break;
		case 8:
			if (m_pInfo->idUser == g_objHero.GetID())
			{	g_objHero.SetData277C(m_pInfo->setRecord[i].dwData);
			}
			break;
		}
	}

	if (m_pInfo->idUser == g_objHero.GetID())
	{
		::PostCmd(CMD_NORMAL + 810, 0);
		if (g_objHero.QuerySynPrompt()->IsReady())
			g_objHero.QuerySynPrompt()->CheckRank();
	}
	else
		::PostCmd(CMD_NORMAL + 812, 0);
}
