#include "AllMsg.h"
#include "User.h"
#include "MapGroup.h"
#pragma	warning(disable:4786)
#include "MsgSynAttrInfo.h"
CMsgSynAttrInfo::CMsgSynAttrInfo()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgSynAttrInfo::~CMsgSynAttrInfo()
{

}

BOOL CMsgSynAttrInfo::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_SYNATTRINFO != this->GetType())
		return false;

	return true;
}

BOOL CMsgSynAttrInfo::Create(SynAttrInfoStruct* pInfo, CSyndicate* pSyn)
{
	this->Init();

	m_pInfo->idSyn			= pInfo->idSyn;
	m_pInfo->usRankShow		= pInfo->usRankShow;
	m_pInfo->nProffer		= pInfo->nProffer;
	m_pInfo->usMantle		= pInfo->usMantle;
	m_pInfo->ucLevel		= pInfo->ucLevel;

	if(pSyn)
	{
		m_pInfo->i64SyndicateFund	= pSyn->GetInt64(SYNDATA_MONEY);
		m_pInfo->dwSyndicatePopulation	= pSyn->QueryMemberSet()->GetAmount();
		m_pInfo->dwSyndicateRepute	 = pSyn->GetInt(SYNDATA_REPUTE);
		m_pInfo->ucSynRank = pSyn->GetInt(SYNDATA_RANK);
		SafeCopy(m_pInfo->szLeader, pSyn->GetStr(SYNDATA_LEADERNAME), _MAX_NAMESIZE);
		m_pInfo->ucMemberTitle	= pSyn->GetInt(SYNDATA_MEMBERTITLE);
		m_pInfo->dwSyndicateEmoney	= pSyn->GetInt(SYNDATA_EMONEY);
	}
	else
	{
		m_pInfo->i64SyndicateFund		= 0;
		m_pInfo->dwSyndicatePopulation	= 0;
		m_pInfo->szLeader[0]			= 0;
		m_pInfo->dwSyndicateRepute = 0;
		m_pInfo->ucSynRank = 0;
		m_pInfo->ucMemberTitle = 0;
		m_pInfo->dwSyndicateEmoney = 0;
	}

	m_unMsgType	=_MSG_SYNATTRINFO;
	m_unMsgSize	=sizeof(MSG_Info);

	return true;
}

void CMsgSynAttrInfo::Process(void *pInfo)
{
	ASSERT(!"CMsgSynAttrInfo::Process()");
	return;

#ifdef _MSGDEBUG
	::LogMsg("Process CMsgSynAttrInfo, id:%u", m_info.id);
#endif
}
