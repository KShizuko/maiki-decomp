#include "AllMsg.h"
#include "Hero.h"

CMsg1129::CMsg1129()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
	m_StrPacker.SetBuf(m_pInfo->szBuf, _MAX_MSGSIZE-offsetof(MSG_Info, szBuf));
}

CMsg1129::~CMsg1129()
{

}

BOOL CMsg1129::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;
	if(_MSG_TYPE1129 != this->GetType())
		return false;

	return true;
}

void CMsg1129::Process(void* pInfo)
{
	g_objHero.m_dwData5300	= m_pInfo->dwDataC;
	g_objHero.m_dwData5304	= m_pInfo->dwData10;
	g_objHero.m_dwData52F8	= m_pInfo->dwData4;
	g_objHero.m_dwData5308	= m_pInfo->dwData14;
	g_objHero.m_dwData530C	= m_pInfo->dwData18;
	g_objHero.m_dwData52FC	= m_pInfo->dwData8;
	g_objHero.m_dwData5314	= 0;
	g_objHero.m_wData5FAC	= m_pInfo->usData22;

	char szName[16] = "";
	m_StrPacker.GetString(0, szName, sizeof(szName));
	g_objHero.m_str52E8 = szName;

	switch(m_pInfo->usAction)
	{
	case 0:
		g_objHero.m_wData5310 = 4;
		break;
	case 1:
		if(m_pInfo->id == g_objHero.GetID())
		{
			g_objHero.m_wData5310 = 0;
			g_objHero.m_dwData5314 = 1;
		}
		else
			g_objHero.m_wData5310 = 1;
		break;
	case 2:
		if(m_pInfo->id == g_objHero.GetSydicateID())
		{
			g_objHero.m_wData5310 = 2;
			if(g_objHero.GetSyndicateRank() == 1000)
				g_objHero.m_dwData5314 = 1;
		}
		else
			g_objHero.m_wData5310 = 3;
		break;
	default:
		g_objHero.m_wData5310 = 5;
		break;
	}
	::PostCmd(CMD_NORMAL + 232);
}
