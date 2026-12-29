#include "hero.h"
#include "MsgSyndicateInfo.h"

CMsgSyndicateInfo::CMsgSyndicateInfo()
{
	Init();
	m_pInfo	=(MSG_Info* )m_bufMsg;
}

CMsgSyndicateInfo::~CMsgSyndicateInfo()
{

}

BOOL	CMsgSyndicateInfo::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;

	if(_MSG_SYNINFO != this->GetType())
		return false;
	return true;
}

void	CMsgSyndicateInfo::Process(void* pInfo)
{
	if (m_pInfo->usAction == 0 || m_pInfo->usAction == 1)
	{
		SyndicateInfo* pSynInfo = g_objHero.GetReturnSyndicateInfo();

		if (pSynInfo )
		{
			pSynInfo->i64SyndicateFund = ((__int64)m_pInfo->dwSyndicateFund[1] << 32) | m_pInfo->dwSyndicateFund[0];
			pSynInfo->dwSyndicatePopulation = m_pInfo->dwSyndicatePopulation;
			pSynInfo->idSyn = m_pInfo->idSyn;
			pSynInfo->idFealty = m_pInfo->idFealty;

			strcpy(pSynInfo->szLeader , m_pInfo->szLeader);
			strcpy(pSynInfo->szName, m_pInfo->szName);
			pSynInfo->usRank = m_pInfo->ucRank;
			pSynInfo->dwSyndicateEmoney = m_pInfo->dwSyndicateEmoney;
			pSynInfo->ucSaint = pSynInfo->ucSaint;

			if (m_pInfo->usAction == 0)
				PostCmd(CMD_OPEN_FLASH_SYNINFO, 0);
			else if (m_pInfo->usAction == 1)
				PostCmd(CMD_OPEN_FLASH_SYNINFO, 1);
		}
	}
	else if (m_pInfo->usAction == 2)
	{
		SyndicateInfo* pSynInfo = g_objHero.GetSynInfo6328();

		if (pSynInfo )
		{
			pSynInfo->i64SyndicateFund = ((__int64)m_pInfo->dwSyndicateFund[1] << 32) | m_pInfo->dwSyndicateFund[0];
			pSynInfo->dwSyndicatePopulation = m_pInfo->dwSyndicatePopulation;
			pSynInfo->idSyn = m_pInfo->idSyn;
			pSynInfo->idFealty = m_pInfo->idFealty;
			pSynInfo->dwSyndicateEmoney = m_pInfo->dwSyndicateEmoney;

			strcpy(pSynInfo->szLeader , m_pInfo->szLeader);
			strcpy(pSynInfo->szName, m_pInfo->szName);
			pSynInfo->usRank = m_pInfo->ucRank;
			pSynInfo->ucSaint = m_pInfo->ucSaint;
			pSynInfo->ucData37 = m_pInfo->ucData1E;
			g_objHero.SetData6360(m_pInfo->idSyn);
			PostCmd(CMD_OPEN_FLASH_SYNINFO, 2);
		}
	}
}
