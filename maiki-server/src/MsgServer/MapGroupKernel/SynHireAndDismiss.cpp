#include "MapGroup.h"
#include "AllMsg.h"
#include "SynHireAndDismiss.h"
#include "User.h"
#include "Syndicate.h"
#include "MsgSynInfo.h"
#include "UserManager.h"
CSynHireAndDismiss::CSynHireAndDismiss()
{
	m_pUser			= NULL;
	m_idProcess		= ID_NONE;
	m_idOfferTarget	= ID_NONE;
	m_nOfferRank	= 0;
	m_dwPart18		= 0;
	m_dwPart80		= 0;
}

CSynHireAndDismiss::~CSynHireAndDismiss()
{
}

bool CSynHireAndDismiss::Create(PROCESS_ID idProcess, CUser* pUser)
{
	CHECKF(pUser);
	CHECKF(idProcess != ID_NONE);

	m_idProcess	= idProcess;
	m_pUser		= pUser;
	return true;
}

bool CSynHireAndDismiss::Hire(CUser* pTarget, int nRank)
{
	if(!pTarget)
		return false;
	switch(nRank)
	{
	case 510:	case 511:	case 610:	case 611:
		return RequestHire(pTarget, nRank);
	case 680:	case 840:	case 880:	case 980:
		return HireOfficial(pTarget, nRank);
	case 990:
		return HireViceLeader(pTarget);
	}
	return false;
}

bool CSynHireAndDismiss::DemiseLeader(CUser* pTarget)
{
	if(!m_pUser || !pTarget)
		return false;
	CSyndicate* pSyn = m_pUser->GetSyndicate();
	if(!pSyn)
		return false;
	if(m_pUser->GetID() == pTarget->GetID())
		return false;
	if(m_pUser->GetSynID() == ID_NONE)
		return false;
	if(m_pUser->GetSynRank() != 1000)
		return false;
	if(((int)pTarget->GetSynRank()/10)%10 == 1)
		return false;
	if(pTarget->GetSynID() != m_pUser->GetSynID())
		return false;

	pSyn->UpdateMemberRank(m_pUser->GetID(), 200);
	pSyn->UpdateMemberRank(pTarget->GetID(), 1000);
	DEBUG_TRY
		pSyn->SetMemberRank(m_pUser->GetID(), 200, 31415926, true);
		pSyn->SetLeader(pTarget->GetID(), pTarget->GetName(), true);
		pSyn->SetMemberRank(pTarget->GetID(), 1000, 31415926, true);
	DEBUG_CATCH("DemiseLeader -- SetMemberRank")

	OBJID idMate = pTarget->GetMateID();
	if(idMate != ID_NONE)
	{
		SYNMEMBER_INFO* pMate = pSyn->QueryMemberSet()->GetById(idMate);
		if(pMate && (pMate->nRank/10)%10 != 2 && pMate->nRank != 1000 && pMate->nRank != 990
				&& !pSyn->IsHenchmanRank(pMate->nRank) && (pMate->nRank/10)%10 != 1)
		{
			pSyn->SetMemberRank(pTarget->GetMateID(), 920, __LINE__, true);
		}
	}

	CMsgSynInfo	msgInfo;
	if(msgInfo.Create(pSyn, 0))
		pSyn->BroadcastSynMsg(&msgInfo, NULL);

	char szMsg[1024];
	sprintf(szMsg, "%s passed the /rank1000 post on to %s", m_pUser->GetName(), pTarget->GetName());
	CMsgTalk	msg;
	IF_OK(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, szMsg, NULL, 0xFFFFFF, _TXTATR_SYNDICATE))
		pSyn->BroadcastSynMsg(&msg, NULL);
	return true;
}

bool CSynHireAndDismiss::HireViceLeader(CUser* pTarget)
{
	if(!m_pUser || !pTarget)	return false;
	CSyndicate* pSyn = m_pUser->GetSyndicate();
	if(!pSyn)	return false;
	if(m_pUser->GetID() == pTarget->GetID())	return false;
	if(m_pUser->GetSynID() == ID_NONE)	return false;
	if(m_pUser->GetSynRank() != 1000)	return false;
	if(pTarget->GetSynRank() == 990)	return false;
	if(pTarget->GetSynID() != m_pUser->GetSynID())
	{
		m_pUser->SendSysMsg("The player is not a member of your /rank9999.");
		return false;
	}
	if(((int)pTarget->GetSynRank()/10)%10 == 1)	return false;
	if(pSyn->IsHenchmanRank(pTarget->GetSynRank()))	return false;
	if(pSyn->GetMemberAmountByRank(990) >= pSyn->GetPostMaxAmount(990))
	{
		m_pUser->SendSysMsg("At the /rank9999's current size, the /rank990 posts are all filled.");
		return false;
	}
	OBJID idMate = pTarget->GetMateID();
	if(idMate != ID_NONE && pTarget->GetSynRank() != 920)
	{
		if(pSyn->IsMember(idMate))
		{
			SYNMEMBER_INFO* pMate = pSyn->QueryMemberSet()->GetById(idMate);
			if(pMate->nRank < 620 && !pSyn->IsHenchmanRank(pMate->nRank) && (pMate->nRank/10)%10 != 1)
				pSyn->SetMemberRank(idMate, 620, __LINE__, true);
		}
	}
	pSyn->SetMemberRank(pTarget->GetID(), 990, __LINE__, true);
	pSyn->UpdateMemberRank(pTarget->GetID(), 990);
	CMsgSyndicate msgHire;
	IF_OK(msgHire.Create(SYN_HIRE_SUCC, pTarget->GetID(), RANK_SecondLeader, pTarget->GetName()))
		m_pUser->SendMsg(&msgHire);
	CMsgSyndicate msgBeHire;
	IF_OK(msgBeHire.Create(SYN_HIRE_SUCC, pTarget->GetID(), RANK_SecondLeader, pTarget->GetName()))
		pTarget->SendMsg(&msgBeHire);

	char szMsg[1024];
	sprintf(szMsg, "%s appointed %s as /rank990.", m_pUser->GetName(), pTarget->GetName());
	CMsgTalk	msg;
	IF_OK(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, szMsg, NULL, 0xFFFFFF, _TXTATR_SYNDICATE))
		pSyn->BroadcastSynMsg(&msg, NULL);
	return true;
}

bool CSynHireAndDismiss::CanHire(CUser* pTarget, int nRank)
{
	if(!pTarget || !m_pUser)
		return false;
	if(m_pUser->GetSynID() == ID_NONE)
		return false;
	if(m_pUser->GetSynID() != pTarget->GetSynID())
		return false;
	CSyndicate* pSyn = m_pUser->GetSyndicate();
	if(!pSyn)
		return false;

	int		nOwnRank, nOwnRank2;
	DWORD	dwRankLimit;
	switch(nRank)
	{
	case 510:	nOwnRank = 890;	nOwnRank2 = 880;	dwRankLimit = 500;	break;
	case 511:	nOwnRank = 850;	nOwnRank2 = 840;	dwRankLimit = 500;	break;
	case 610:	nOwnRank = 920;	nOwnRank2 = 920;	dwRankLimit = 600;	break;
	case 611:	nOwnRank = 990;	nOwnRank2 = 980;	dwRankLimit = 600;	break;
	default:
		return false;
	}
	if(m_pUser->GetSynRank() != nOwnRank && m_pUser->GetSynRank() != nOwnRank2)
		return false;
	CSynAttr* pSynAttr = m_pUser->QuerySynAttr();
	if(!pSynAttr)
		return false;
	if(pSynAttr->GetAssistant() != ID_NONE)
		return false;
	if(pSyn->IsHenchmanRank(pTarget->GetSynRank()))
		return false;
	if(((int)pTarget->GetSynRank()/10)%10 == 1)
		return false;
	if(pTarget->GetSynRank() >= dwRankLimit)
		return false;
	return true;
}

bool CSynHireAndDismiss::RequestHire(CUser* pTarget, int nRank)
{
	if(!m_pUser || !pTarget)
		return false;
	if(!CanHire(pTarget, nRank))
		return false;

	CMsgSyndicate msgAssistant;
	IF_OK(msgAssistant.Create(SYN_HIRE, m_pUser->GetID(), nRank, m_pUser->GetName()))
		pTarget->SendMsg(&msgAssistant);
	m_idOfferTarget	= pTarget->GetID();
	m_nOfferRank	= nRank;
	return true;
}

bool CSynHireAndDismiss::AcceptHire(CUser* pLeader)
{
	if(!m_pUser || !pLeader)
		return false;
	CSyndicate* pSyn = pLeader->GetSyndicate();
	if(!pSyn)
		return false;
	CSynAttr* pSynAttr = pLeader->QuerySynAttr();
	if(!pSynAttr)
		return false;
	OBJID idTarget		= pLeader->QuerySynHireAndDismiss()->m_idOfferTarget;
	int nPensionaryRank	= pLeader->QuerySynHireAndDismiss()->m_nOfferRank;
	if(idTarget != m_pUser->GetID())
		return false;
	if(!pLeader->QuerySynHireAndDismiss()->CanHire(m_pUser, nPensionaryRank))
		return false;
	pSynAttr->SetAssistant(idTarget);
	SYNMEMBER_INFO* pUserInfo = pSyn->QueryMemberSet()->GetById(idTarget);
	pSynAttr->SetAssistantName(pUserInfo ? pUserInfo->GetName() : NULL);
	pSyn->SetMemberRank(idTarget, nPensionaryRank, __LINE__, true);
	pSyn->SetMemberAssistant(pLeader->GetID(), idTarget);

	char szMsg[1024];
	strcpy(szMsg, "");
	switch(nPensionaryRank)
	{
	case 610:
		sprintf(szMsg, "%s appointed %s as /rank610.", pLeader->GetName(), m_pUser->GetName());
		break;
	case 611:
		sprintf(szMsg, "%s appointed %s as /rank611.", pLeader->GetName(), m_pUser->GetName());
		break;
	case 510:
		sprintf(szMsg, "%s appointed %s as /rank510.", pLeader->GetName(), m_pUser->GetName());
		break;
	case 511:
		sprintf(szMsg, "%s appointed %s as /rank511.", pLeader->GetName(), m_pUser->GetName());
		break;
	}
	CMsgTalk	msg;
	IF_OK(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, szMsg, NULL, 0xFFFFFF, _TXTATR_SYNDICATE))
		pSyn->BroadcastSynMsg(&msg, NULL);

	CMsgSyndicate msgHire;
	IF_OK(msgHire.Create(SYN_HIRE_SUCC, m_pUser->GetID(), nPensionaryRank, m_pUser->GetName()))
		pLeader->SendMsg(&msgHire);
	CMsgSyndicate msgBeHire;
	IF_OK(msgBeHire.Create(SYN_HIRE_SUCC, m_pUser->GetID(), nPensionaryRank, m_pUser->GetName()))
		m_pUser->SendMsg(&msgBeHire);
	return true;
}
bool CSynHireAndDismiss::RefuseHire(CUser* pLeader)
{
	if(!pLeader || !m_pUser)
		return false;
	pLeader->SendSysMsg("%s refused your appointment.", m_pUser->GetName());
	return true;
}
bool CSynHireAndDismiss::HireOfficial(CUser* pTarget, int nRank)
{
	CHECKF(m_pUser);
	if(!pTarget)
		return false;
	if(m_pUser->GetID() == pTarget->GetID())
		return false;
	if(m_pUser->GetSynRank() != 1000)
		return false;
	CSyndicate* pSyn = m_pUser->GetSyndicate();
	if(!pSyn)
		return false;
	CSynAttr* pSynAttr = pTarget->QuerySynAttr();
	if(!pSynAttr)
		return false;
	if(m_pUser->GetID() == pTarget->GetID())
		return false;
	SYNMEMBER_INFO* pTargetInfo = pSyn->QueryMemberSet()->GetById(pTarget->GetID());
	if(!pTargetInfo)
		return false;
	if((pTargetInfo->nRank/10)%10 == 1 || pSyn->IsHenchmanRank(pTargetInfo->nRank))
		return false;
	if(pSyn->GetMemberAmountByRank(nRank) >= pSyn->GetPostMaxAmount(nRank))
	{
		CMsgSyndicate msgOfficialIsFull;
		IF_OK(msgOfficialIsFull.Create(SYN_OFFICIALISFULL, m_pUser->GetID()))
			m_pUser->SendMsg(&msgOfficialIsFull);
		return false;
	}
	if(pTargetInfo->nRank == nRank)
		return false;
	int nEMoney = GetHireCost(nRank);
	if(m_pUser->GetEmoney() < nEMoney)
		return false;
	IF_OK(m_pUser->AddAttrib(_USERATTRIB_EMONEY, -nEMoney, SYNCHRO_TRUE))
	{
		::EmoneyTraceLog(22, m_pUser->GetID(), pTargetInfo->idUser, nEMoney);
		::EmoneyCostLog(16, m_pUser->GetID(), nEMoney, pTargetInfo->idUser, nRank, pSyn->GetID(), 0, 0, 0, 0);
	}
	pTargetInfo->idMaster	= ID_NONE;
	pSyn->SetMemberRank(pTargetInfo->idUser, nRank, __LINE__, true);
	DWORD dwEmployTime = ::TimeAddHour(::TimeGet(TIME_MINUTE, 0)/100, 720);
	pTargetInfo->dwEmployTime	= dwEmployTime;
	pSynAttr->SetEmployTime(dwEmployTime);

	CMsgTalk	msgBroadcast;
	char szMsg[1024];
	sprintf(szMsg, "Legion Leader %s, valuing %s's importance to the Legion, appointed them %s with a %d%% share of the totem's battle power, for a term ending %d-%d-%d.",
			m_pUser->GetName(), pTargetInfo->GetName(), pSynAttr->GetRankTitle(nRank), pSyn->GetTotemSharePercent(nRank),
			dwEmployTime/1000000 + 2000, (dwEmployTime/10000)%100, (dwEmployTime/100)%100);
	IF_OK(msgBroadcast.Create(_TXTATR_SYNDICATE, szMsg))
		pSyn->BroadcastSynMsg(&msgBroadcast, NULL);

	CMsgSyndicate msgHire;
	IF_OK(msgHire.Create(SYN_HIRE_SUCC, pTargetInfo->GetUserID(), nRank, pTargetInfo->GetName()))
		m_pUser->SendMsg(&msgHire);
	CMsgSyndicate msgBeHire;
	IF_OK(msgBeHire.Create(SYN_HIRE_SUCC, pTargetInfo->GetUserID(), nRank, pTargetInfo->GetName()))
		pTarget->SendMsg(&msgBeHire);
	return true;
}
bool CSynHireAndDismiss::Renew(OBJID idTarget)
{
	CHECKF(m_pUser);
	CSyndicate* pSyn = m_pUser->GetSyndicate();
	if(!pSyn)
		return false;
	SYNMEMBER_INFO* pTargetInfo = pSyn->QueryMemberSet()->GetById(idTarget);
	if(!pTargetInfo)
		return false;
	CSynAttr* pSynAttr = NULL;
	CUser* pTarget = UserManager()->GetUser(pTargetInfo->idUser);
	if(pTarget)
	{
		pSynAttr = pTarget->QuerySynAttr();
		if(!pSynAttr)
			return false;
	}
	if(m_pUser->GetSynRank() != 1000)
		return false;
	if(!pSyn->IsOfficialRank(pTargetInfo->nRank))
		return false;
	int nEMoney = GetHireCost(pTargetInfo->nRank);
	if(m_pUser->GetEmoney() < nEMoney)
		return false;
	IF_OK(m_pUser->AddAttrib(_USERATTRIB_EMONEY, -nEMoney, SYNCHRO_TRUE))
	{
		::EmoneyTraceLog(22, m_pUser->GetID(), pTargetInfo->idUser, nEMoney);
		::EmoneyCostLog(16, m_pUser->GetID(), nEMoney, pTargetInfo->idUser, pTargetInfo->nRank, pSyn->GetID(), 0, 0, 0, 0);
	}
	DWORD dwEmployTime = ::TimeAddHour(pTargetInfo->dwEmployTime, 720);
	pTargetInfo->dwEmployTime	= dwEmployTime;
	if(pSynAttr)
		pSynAttr->SetEmployTime(dwEmployTime);
	else
		pSyn->UpdateMemberEmployTime(pTargetInfo->idUser, dwEmployTime);

	CMsgTalk	msgBroadcast;
	char szMsg[1024];
	sprintf(szMsg, "Legion Leader %s, valuing %s's importance to the Legion, extended their term to %d-%d-%d.",
			m_pUser->GetName(), pTargetInfo->GetName(), dwEmployTime/1000000 + 2000, (dwEmployTime/10000)%100, (dwEmployTime/100)%100);
	IF_OK(msgBroadcast.Create(_TXTATR_SYNDICATE, szMsg))
		pSyn->BroadcastSynMsg(&msgBroadcast, NULL);

	CMsgSyndicate msgHire;
	IF_OK(msgHire.Create(SYN_RENEWALOFDESIGNATED, pTargetInfo->GetUserID(), pTargetInfo->GetRank(), pTargetInfo->GetName()))
		m_pUser->SendMsg(&msgHire);
	if(pTarget)
	{
		CMsgSyndicate msgBeHire;
		IF_OK(msgBeHire.Create(SYN_RENEWALOFDESIGNATED, pTargetInfo->GetUserID(), pTargetInfo->GetRank(), pTargetInfo->GetName()))
			pTarget->SendMsg(&msgBeHire);
	}
	return true;
}

int CSynHireAndDismiss::GetHireCost(int nRank)
{
	switch(nRank)
	{
	case 680:	return 100;
	case 840:	return 270;
	case 880:	return 320;
	case 980:	return 650;
	}
	return 0;
}

bool CSynHireAndDismiss::HireHenchman(CUser* pTarget, int nRank)
{
	if(!m_pUser || !pTarget)
		return false;
	if(m_pUser->GetMapID() != pTarget->GetMapID())
		return false;
	if(abs(pTarget->GetPosX() - m_pUser->GetPosX()) >= 18)
		return false;
	if(abs(pTarget->GetPosY() - m_pUser->GetPosY()) >= 18)
		return false;
	CSyndicate* pSyn = m_pUser->GetSyndicate();
	if(!pSyn)
		return false;
	SYNMEMBER_INFO* pInfo = pSyn->QueryMemberSet()->GetById(m_pUser->GetID());
	if(!pInfo)
		return false;
	if(!pSyn->IsLeaderRank(pInfo->nRank))
		return false;
	if(pTarget->GetSynID() != pSyn->GetID())
		return false;
	SYNMEMBER_INFO* pTargetInfo = pSyn->QueryMemberSet()->GetById(pTarget->GetID());
	if(!pTargetInfo)
		return false;
	if((pTargetInfo->nRank/10)%10 == 1)
		return false;
	if(pSyn->IsHenchmanRank(pTargetInfo->nRank))
		return false;
	if(pTargetInfo->nRank >= 602)
		return false;
	if(pSyn->CountHenchmen(m_pUser->GetID()) >= pSyn->GetHenchmanLimit(pInfo->nRank))
	{
		m_pUser->SendSysMsg("The Legion's current level allows no more aides.");
		return false;
	}
	CMsgSyndicate msgHire;
	IF_OK(msgHire.Create(SYN_HIRE_HENCHMAN, m_pUser->GetID(), nRank, m_pUser->GetName()))
		pTarget->SendMsg(&msgHire);
	return true;
}

bool CSynHireAndDismiss::AcceptHenchman(CUser* pTarget)
{
	if(!m_pUser || !pTarget)
		return false;
	if(m_pUser->GetMapID() != pTarget->GetMapID())
		return false;
	if(abs(pTarget->GetPosX() - m_pUser->GetPosX()) >= 18)
		return false;
	if(abs(pTarget->GetPosY() - m_pUser->GetPosY()) >= 18)
		return false;
	CSyndicate* pSyn = pTarget->GetSyndicate();
	if(!pSyn)
		return false;
	SYNMEMBER_INFO* pTargetInfo = pSyn->QueryMemberSet()->GetById(pTarget->GetID());
	if(!pTargetInfo)
		return false;
	if(!pSyn->IsLeaderRank(pTargetInfo->nRank))
		return false;
	if(m_pUser->GetSynID() != pSyn->GetID())
		return false;
	SYNMEMBER_INFO* pInfo = pSyn->QueryMemberSet()->GetById(m_pUser->GetID());
	if(!pInfo)
		return false;
	if((pInfo->nRank/10)%10 == 1)
		return false;
	if(pSyn->IsHenchmanRank(pInfo->nRank))
		return false;
	if(pInfo->nRank >= 602)
		return false;
	if(pSyn->CountHenchmen(pTarget->GetID()) >= pSyn->GetHenchmanLimit(pTargetInfo->nRank))
	{
		m_pUser->SendSysMsg("The Legion's current level allows no more aides.");
		return false;
	}

	char szMsg[1024];
	strcpy(szMsg, "");
	int nRank = pInfo->nRank;
	switch(pTargetInfo->nRank)
	{
	case 1000:
		nRank = 602;
		sprintf(szMsg, "%s appointed %s as an aide to the %s.", pTarget->GetName(), m_pUser->GetName(), "/rank1000");
		break;
	case 990:
		nRank = 405;
		sprintf(szMsg, "%s appointed %s as an aide to the %s.", pTarget->GetName(), m_pUser->GetName(), "/rank990");
		break;
	case 980:
		nRank = 404;
		sprintf(szMsg, "%s appointed %s as an aide to the %s.", pTarget->GetName(), m_pUser->GetName(), "/rank980");
		break;
	case 920:
		nRank = 403;
		sprintf(szMsg, "%s appointed %s as an aide to the %s.", pTarget->GetName(), m_pUser->GetName(), "/rank920");
		break;
	case 890:
		nRank = 402;
		sprintf(szMsg, "%s appointed %s as an aide to the %s.", pTarget->GetName(), m_pUser->GetName(), "/rank890");
		break;
	case 880:
		nRank = 401;
		sprintf(szMsg, "%s appointed %s as an aide to the %s.", pTarget->GetName(), m_pUser->GetName(), "/rank880");
		break;
	}
	pInfo->idMaster	= pTarget->GetID();
	pSyn->AddHenchman(m_pUser->GetID(), m_pUser->GetLev(), m_pUser->GetName(), pTarget->GetID());
	pSyn->SetMemberRank(m_pUser->GetID(), nRank, __LINE__, true);
	pSyn->UpdateMemberMaster(m_pUser->GetID(), pTarget->GetID());

	CMsgTalk	msgBroadcast;
	IF_OK(msgBroadcast.Create(_TXTATR_SYNDICATE, szMsg))
		pSyn->BroadcastSynMsg(&msgBroadcast, NULL);
	char strRank[16];
	sprintf(strRank, "%d", nRank);
	CMsgSyndicate msgHire;
	IF_OK(msgHire.Create(SYN_HIRE_HENCHMAN_ACCEPT, pTarget->GetID(), m_pUser->GetID(), strRank))
		pTarget->SendMsg(&msgHire);
	CMsgSyndicate msgBeHire;
	IF_OK(msgBeHire.Create(SYN_HIRE_HENCHMAN_ACCEPT, pTarget->GetID(), m_pUser->GetID(), strRank))
		m_pUser->SendMsg(&msgBeHire);
	return true;
}

bool CSynHireAndDismiss::RefuseHenchman(CUser* pMaster)
{
	if(!pMaster || !m_pUser)
		return true;
	pMaster->SendSysMsg("%s refused your appointment.", m_pUser->GetName());
	return true;
}

bool CSynHireAndDismiss::DismissHenchman(OBJID idHenchman)
{
	if(!m_pUser || !idHenchman)
		return false;
	CSyndicate* pSyn = m_pUser->GetSyndicate();
	if(!pSyn)
		return false;
	SYNMEMBER_INFO* pInfo = pSyn->QueryMemberSet()->GetById(m_pUser->GetID());
	if(!pInfo)
		return false;
	SYNMEMBER_INFO* pTargetInfo = pSyn->QueryMemberSet()->GetById(idHenchman);
	if(!pTargetInfo || pTargetInfo->idMaster != m_pUser->GetID())
		return false;
	pTargetInfo->idMaster	= ID_NONE;
	pSyn->SetMemberRank(idHenchman, 200, __LINE__, true);

	CMsgTalk	msgBroadcast;
	char szMsg[1024];
	strcpy(szMsg, "");
	switch(pInfo->nRank)
	{
	case 1000:
		sprintf(szMsg, "%s was removed from the aide post by %s %s.", pTargetInfo->GetName(), "/rank1000", m_pUser->GetName());
		break;
	case 990:
		sprintf(szMsg, "%s was removed from the aide post by %s %s.", pTargetInfo->GetName(), "/rank990", m_pUser->GetName());
		break;
	case 980:
		sprintf(szMsg, "%s was removed from the aide post by %s %s.", pTargetInfo->GetName(), "/rank980", m_pUser->GetName());
		break;
	case 920:
		sprintf(szMsg, "%s was removed from the aide post by %s %s.", pTargetInfo->GetName(), "/rank920", m_pUser->GetName());
		break;
	case 890:
		sprintf(szMsg, "%s was removed from the aide post by %s %s.", pTargetInfo->GetName(), "/rank890", m_pUser->GetName());
		break;
	case 880:
		sprintf(szMsg, "%s was removed from the aide post by %s %s.", pTargetInfo->GetName(), "/rank880", m_pUser->GetName());
		break;
	}
	IF_OK(msgBroadcast.Create(_TXTATR_SYNDICATE, szMsg))
		pSyn->BroadcastSynMsg(&msgBroadcast, NULL);

	CMsgSyndicate msgDismiss;
	IF_OK(msgDismiss.Create(SYN_HIRE_HENCHMAN_DISMISS, pTargetInfo->GetUserID(), m_pUser->GetID()))
		m_pUser->SendMsg(&msgDismiss);
	CMsgSyndicate msgBeDismiss;
	CUser* pTarget = UserManager()->GetUser(pTargetInfo->idUser);
	if(pTarget)
	{
		IF_OK(msgBeDismiss.Create(SYN_HIRE_HENCHMAN_DISMISS, pTargetInfo->GetUserID(), m_pUser->GetID()))
			pTarget->SendMsg(&msgBeDismiss);
	}
	return true;
}
bool CSynHireAndDismiss::ResignHenchman()
{
	if(!m_pUser)
		return false;
	CSyndicate* pSyn = m_pUser->GetSyndicate();
	if(!pSyn)
		return false;
	SYNMEMBER_INFO* pInfo = pSyn->QueryMemberSet()->GetById(m_pUser->GetID());
	if(!pInfo)
		return false;
	SYNMEMBER_INFO* pTargetInfo = pSyn->QueryMemberSet()->GetById(pInfo->idMaster);
	if(!pTargetInfo)
		return false;
	if(!pSyn->IsHenchmanRank(pInfo->nRank))
		return false;
	pInfo->idMaster	= ID_NONE;
	pSyn->SetMemberRank(m_pUser->GetID(), 200, __LINE__, true);

	CMsgTalk	msgBroadcast;
	char szMsg[1024];
	strcpy(szMsg, "");
	switch(pTargetInfo->nRank)
	{
	case 1000:
		sprintf(szMsg, "%s resigned as aide to the %s.", m_pUser->GetName(), "/rank1000");
		break;
	case 990:
		sprintf(szMsg, "%s resigned as aide to the %s.", m_pUser->GetName(), "/rank990");
		break;
	case 980:
		sprintf(szMsg, "%s resigned as aide to the %s.", m_pUser->GetName(), "/rank980");
		break;
	case 920:
		sprintf(szMsg, "%s resigned as aide to the %s.", m_pUser->GetName(), "/rank920");
		break;
	case 890:
		sprintf(szMsg, "%s resigned as aide to the %s.", m_pUser->GetName(), "/rank890");
		break;
	case 880:
		sprintf(szMsg, "%s resigned as aide to the %s.", m_pUser->GetName(), "/rank880");
		break;
	}
	IF_OK(msgBroadcast.Create(_TXTATR_SYNDICATE, szMsg))
		pSyn->BroadcastSynMsg(&msgBroadcast, NULL);

	CMsgSyndicate msgBeDismiss;
	IF_OK(msgBeDismiss.Create(SYN_HIRE_HENCHMAN_REQDISMISS, m_pUser->GetID(), pTargetInfo->GetUserID()))
		m_pUser->SendMsg(&msgBeDismiss);
	CMsgSyndicate msgDismiss;
	CUser* pTarget = UserManager()->GetUser(pTargetInfo->idUser);
	if(pTarget)
	{
		IF_OK(msgDismiss.Create(SYN_HIRE_HENCHMAN_REQDISMISS, m_pUser->GetID(), pTargetInfo->GetUserID()))
			pTarget->SendMsg(&msgDismiss);
	}
	return true;
}

bool CSynHireAndDismiss::Dismiss(LPCTSTR szName)
{
	if(!m_pUser || !szName)
		return false;
	CSyndicate* pSyn = m_pUser->GetSyndicate();
	if(!pSyn)
		return false;
	if(strcmp(szName, "") == 0)
		return DismissAssistant();
	SYNMEMBER_INFO* pTargetInfo = pSyn->QueryMemberSet()->GetByName(szName);
	if(!pTargetInfo)
		return false;
	switch(pTargetInfo->nRank)
	{
	case 990:
		return DismissViceLeader(szName);
	case 680:	case 840:	case 880:	case 980:
		return DismissOfficial(szName);
	}
	return true;
}

bool CSynHireAndDismiss::DismissViceLeader(LPCTSTR szName)
{
	if(!m_pUser || !szName)
		return false;
	if(m_pUser->GetSynID() == ID_NONE)
		return false;
	if(m_pUser->GetSynRank() != 1000)
		return false;
	CSyndicate* pSyn = m_pUser->GetSyndicate();
	if(!pSyn)
		return false;
	SYNMEMBER_INFO* pTargetInfo = pSyn->QueryMemberSet()->GetByName(szName);
	if(!pTargetInfo)
		return false;
	if(pTargetInfo->nRank != 990)
	{
		m_pUser->SendSysMsg("%s is not a /rank990 of the /rank9999.", m_pUser->GetName());
		return false;
	}
	if(pTargetInfo->GetUserID() == m_pUser->GetID())
		return false;
	OBJID idViceLeader = pTargetInfo->idUser;
	pSyn->SetMemberRank(idViceLeader, 200, __LINE__, true);
	char szMsg[1024];
	sprintf(szMsg, "%s was removed from the /rank990 post.", pTargetInfo->GetName());
	CMsgTalk	msg;
	IF_OK(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, szMsg, NULL, 0xFFFFFF, _TXTATR_SYNDICATE))
		pSyn->BroadcastSynMsg(&msg, NULL);

	CMsgSyndicate msgDismiss;
	IF_OK(msgDismiss.Create(SYN_DISMISS_SUCC, idViceLeader, m_pUser->GetID()))
		m_pUser->SendMsg(&msgDismiss);
	CMsgSyndicate msgBeDismiss;
	CUser* pTarget = UserManager()->GetUser(idViceLeader);
	if(pTarget)
	{
		IF_OK(msgBeDismiss.Create(SYN_DISMISS_SUCC, idViceLeader, m_pUser->GetID()))
			pTarget->SendMsg(&msgBeDismiss);
	}
	return true;
}

bool CSynHireAndDismiss::DismissAssistant()
{
	if(!m_pUser)
		return false;
	CSyndicate* pSyn = m_pUser->GetSyndicate();
	CSynAttr* pSynAttr = m_pUser->QuerySynAttr();
	if(!pSyn || !pSynAttr)
		return false;
	OBJID idAssistant = pSynAttr->GetAssistant();
	if(idAssistant == ID_NONE)
		return false;
	SYNMEMBER_INFO* pTargetInfo = pSyn->QueryMemberSet()->GetById(idAssistant);
	if(!pTargetInfo)
		return false;

	char szMsg[1024];
	strcpy(szMsg, "");
	switch(m_pUser->GetSynRank())
	{
	case 990:	sprintf(szMsg, "%s was removed from the /rank611 post by /rank990 %s.", pTargetInfo->GetName(), m_pUser->GetName());	break;
	case 980:	sprintf(szMsg, "%s was removed from the /rank611 post by /rank980 %s.", pTargetInfo->GetName(), m_pUser->GetName());	break;
	case 920:	sprintf(szMsg, "%s was removed from the /rank610 post by /rank920 %s.", pTargetInfo->GetName(), m_pUser->GetName());	break;
	case 890:	sprintf(szMsg, "%s was removed from the /rank510 post by /rank890 %s.", pTargetInfo->GetName(), m_pUser->GetName());	break;
	case 880:	sprintf(szMsg, "%s was removed from the /rank510 post by /rank880 %s.", pTargetInfo->GetName(), m_pUser->GetName());	break;
	case 850:	sprintf(szMsg, "%s was removed from the /rank511 post by /rank850 %s.", pTargetInfo->GetName(), m_pUser->GetName());	break;
	case 840:	sprintf(szMsg, "%s was removed from the /rank511 post by /rank840 %s.", pTargetInfo->GetName(), m_pUser->GetName());	break;
	}
	pSyn->SetMemberRank(pTargetInfo->idUser, 200, __LINE__, true);
	CMsgTalk	msg;
	IF_OK(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, szMsg, NULL, 0xFFFFFF, _TXTATR_SYNDICATE))
		pSyn->BroadcastSynMsg(&msg, NULL);

	CMsgSyndicate msgDismiss;
	IF_OK(msgDismiss.Create(SYN_DISMISS_SUCC, idAssistant, m_pUser->GetID()))
		m_pUser->SendMsg(&msgDismiss);
	CMsgSyndicate msgBeDismiss;
	CUser* pTarget = UserManager()->GetUser(idAssistant);
	if(pTarget)
	{
		IF_OK(msgBeDismiss.Create(SYN_DISMISS_SUCC, idAssistant, m_pUser->GetID()))
			pTarget->SendMsg(&msgBeDismiss);
	}
	return true;
}

bool CSynHireAndDismiss::ResignAssistant()
{
	if(!m_pUser)	return false;
	CSyndicate* pSyn = m_pUser->GetSyndicate();
	if(!pSyn)	return false;
	int nRank = m_pUser->GetSynRank();
	if((nRank/10)%10 != 1)	return false;
	SYNMEMBER_INFO* pLeaderInfo = pSyn->FindMemberByAssistant(m_pUser->GetID());
	if(!pLeaderInfo)	return false;
	pSyn->SetMemberRank(m_pUser->GetID(), 200, __LINE__, true);

	char szMsg[1024];
	strcpy(szMsg, "");
	switch(nRank)
	{
	case 610:
		sprintf(szMsg, "%s resigned from the /rank610 post.", m_pUser->GetName());
		break;
	case 611:
		sprintf(szMsg, "%s resigned from the /rank611 post.", m_pUser->GetName());
		break;
	case 510:
		sprintf(szMsg, "%s resigned from the /rank510 post.", m_pUser->GetName());
		break;
	case 511:
		sprintf(szMsg, "%s resigned from the /rank511 post.", m_pUser->GetName());
		break;
	}
	CMsgTalk	msg;
	IF_OK(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, szMsg, NULL, 0xFFFFFF, _TXTATR_SYNDICATE))
		pSyn->BroadcastSynMsg(&msg, NULL);

	CMsgSyndicate msgBeDismiss;
	IF_OK(msgBeDismiss.Create(SYN_DISMISS_SUCC, m_pUser->GetID(), pLeaderInfo->GetUserID()))
		m_pUser->SendMsg(&msgBeDismiss);
	CMsgSyndicate msgDismiss;
	CUser* pLeader = UserManager()->GetUser(pLeaderInfo->idUser);
	if(pLeader)
	{
		IF_OK(msgDismiss.Create(SYN_DISMISS_SUCC, m_pUser->GetID(), pLeader->GetID()))
			pLeader->SendMsg(&msgDismiss);
	}
	return true;
}
bool CSynHireAndDismiss::DismissOfficial(LPCTSTR szName)
{
	CHECKF(m_pUser && szName);
	if(m_pUser->GetSynRank() != 1000)
		return false;
	CSyndicate* pSyn = m_pUser->GetSyndicate();
	if(!pSyn)
		return false;
	SYNMEMBER_INFO* pTargetInfo = pSyn->QueryMemberSet()->GetByName(szName);
	if(!pTargetInfo)
		return false;
	CSynAttr* pSynAttr = NULL;
	CUser* pTarget = UserManager()->GetUser(pTargetInfo->idUser);
	if(pTarget)
	{
		pSynAttr = pTarget->QuerySynAttr();
		if(!pSynAttr)
			return false;
	}
	if(!pSyn->IsOfficialRank(pTargetInfo->nRank))
		return false;
	pTargetInfo->dwEmployTime	= 0;
	if(pSynAttr)
		pSynAttr->SetEmployTime(0);
	else
		pSyn->UpdateMemberEmployTime(pTargetInfo->idUser, 0);
	pSyn->SetMemberRank(pTargetInfo->idUser, 200, __LINE__, true);

	CMsgSyndicate msgDismiss;
	IF_OK(msgDismiss.Create(SYN_DISMISS_SUCC, pTargetInfo->GetUserID(), m_pUser->GetID()))
		m_pUser->SendMsg(&msgDismiss);
	if(pTarget)
	{
		CMsgSyndicate msgBeDismiss;
		IF_OK(msgBeDismiss.Create(SYN_DISMISS_SUCC, pTargetInfo->GetUserID(), m_pUser->GetID()))
			pTarget->SendMsg(&msgBeDismiss);
	}
	return true;
}
