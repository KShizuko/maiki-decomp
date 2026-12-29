#include "MsgSyndicateAttributeInfo.h"
#include "Hero.h"
#include "GamePlayerSet.h"

CMsgSyndicateAttributeInfo::CMsgSyndicateAttributeInfo()
{
	Init();
	m_pInfo	=(MSG_Info* )m_bufMsg;
}

CMsgSyndicateAttributeInfo::~CMsgSyndicateAttributeInfo()
{

}

BOOL CMsgSyndicateAttributeInfo::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;

	if(_MSG_SYNATTRINFO != this->GetType())
		return false;
	return true;
}

void CMsgSyndicateAttributeInfo::Process(void* pInfo)
{
	if (g_objHero.m_bData11C0 && g_objHero.GetSydicateID() == ID_NONE)
		::PostCmd(CMD_NORMAL + 307);
	if (g_objHero.GetSydicateID() != ID_NONE && m_pInfo->idSyndicate == ID_NONE)
		::PostCmd(CMD_NORMAL + 321);
	if (g_objHero.GetSyndicateRank() != 1000 && g_objHero.m_bData11C0 && m_pInfo->usRank == 1000)
		::PostCmd(CMD_NORMAL + 322);

	if(g_objHero.GetLastSyndicateID() != ID_NONE && m_pInfo->idSyndicate == ID_NONE)
	{
		g_objPlayerSet.ClearAllSyndicateStatus();
	}

	g_objHero.SetSyndicateID(m_pInfo->idSyndicate);
	g_objHero.SetSyndicateRank(m_pInfo->usRank);
	g_objHero.SetSyndicateProffer(m_pInfo->nProffer);
	g_objHero.SetSyndicateFund(((__int64)m_pInfo->dwSyndicateFund[1] << 32) | m_pInfo->dwSyndicateFund[0]);
	g_objHero.SetSyndicateEmoney(m_pInfo->dwSyndicateEmoney);
	g_objHero.SetSyndicateFamer(m_pInfo->dwSyndicateFamer);
	g_objHero.SetSyndicateSynRank(m_pInfo->ucSynRank);
	g_objHero.SetSyndicateLevel(m_pInfo->ucLevel);
	g_objHero.SetSyndicateLeaderName(m_pInfo->szLeader);
	g_objHero.SetSyndicatePopulation(m_pInfo->dwSyndicatePopulation);
	g_objHero.SetDataEBC(m_pInfo->ucData22);
	if(m_pInfo->usMantle == 0)
	{
		g_objHero.SetMantle(0);
	}
	else
	{
		g_objHero.SetMantle(m_pInfo->usMantle + 999000);
	}

	if(m_pInfo->idSyndicate != ID_NONE)
		g_objPlayerSet.SetSyndicateStatus(m_pInfo->idSyndicate, SYNDICATE_SELF);
	::PostCmd(CMD_NORMAL + 34);
}
