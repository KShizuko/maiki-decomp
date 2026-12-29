#include "AllMsg.h"
#include "Hero.h"
#include "PkGame.h"

CMsg1031::CMsg1031()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsg1031::~CMsg1031()
{

}

BOOL CMsg1031::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;
	return _MSG_TYPE1031 == this->GetType();
}

BOOL CMsg1031::Create(USHORT usAction)
{
	this->Init();
	m_pInfo->unMsgSize	=sizeof(MSG_Info);
	m_pInfo->unMsgType	=_MSG_TYPE1031;
	m_pInfo->usAction	=usAction;
	return true;
}

void CMsg1031::Process(void* pInfo)
{
	switch (m_pInfo->usAction)
	{
	case 1:
		g_objHero.Ping(true);
		::PostCmd(CMD_NORMAL + 603);
		break;

	case 3:
		g_objHero.QueryPkGame()->Begin();
		::PostCmd(CMD_NORMAL + 876);
		break;

	case 4:
		if (m_pInfo->usAmount == 0)
		{
			for (int i = 0; i < 3; i++)
			{
				g_objHero.QueryPkGame()->SetRank(i, "", 0);
			}
		}
		else
		{
			for (int i = 0; i < m_pInfo->usAmount; i++)
			{
				g_objHero.QueryPkGame()->SetRank(i, m_pInfo->setRecord[i].szName, m_pInfo->setRecord[i].dwData0);
			}
		}
		{
			DWORD	dwData8	=m_pInfo->usData8;
			DWORD	dwData6	=m_pInfo->usData6;
			g_objHero.QueryPkGame()->SetSurvival(&dwData6, &dwData8);
		}
		g_objHero.Ping(true);
		break;

	case 5:
		if (m_pInfo->usData8 != 0)
		{
			g_objHero.QueryPkGame()->End();
		}
		g_objHero.QueryPkGame()->ShowLeaveMsg(m_pInfo->setRecord[0].szName, m_pInfo->usData6);
		break;

	case 6:
		{
			g_objHero.QueryPkGame()->End();
			__int64	i64Exp	=((__int64)m_pInfo->data.dwDataC << 32) | m_pInfo->data.dwData8;
			g_objHero.QueryPkGame()->SetResult(&m_pInfo->data.dwData0, &i64Exp);
		}
		::PostCmd(CMD_NORMAL + 604);
		break;

	case 7:
		g_objHero.QueryPkGame()->End();
		break;

	default:
		break;
	}
}
