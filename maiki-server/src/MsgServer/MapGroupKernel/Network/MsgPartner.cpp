#include "AllMsg.h"
#include "MsgPartner.h"
#include "MapGroup.h"
#include "UserManager.h"
#include "User.h"
#include "BizPartner.h"
#include "LeaveWord.h"
#include "SuspicionMgr.h"
#include "I_mydb.h"
#define	STR_PROTECTED_ACCOUNT_PARTNER_DISABLE	"Unable to make this player your business partner."
CMsgPartner::CMsgPartner()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}
CMsgPartner::~CMsgPartner()
{
}
BOOL CMsgPartner::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_PARTNER != this->GetType())
		return false;

	return true;
}
bool CMsgPartner::Create(USHORT usAction, PARTNERINFO* pInfo)
{
	CHECKF(pInfo);

	m_pInfo->usAction	= usAction;
	memcpy(&m_pInfo->info, pInfo, sizeof(PARTNERINFO));
	m_unMsgType	=_MSG_PARTNER;
	m_unMsgSize	=sizeof(MSG_Info);
	return true;
}
bool CMsgPartner::Create2(USHORT usAction, OBJID idTarget)
{
	CHECKF(usAction != actionPartnerNone);

	m_pInfo->usAction	= usAction;
	m_pInfo->idTarget	= idTarget;
	m_unMsgType	=_MSG_PARTNER;
	m_unMsgSize	=sizeof(MSG_Info);
	return true;
}
bool CMsgPartner::Create3(USHORT usAction, OBJID idTarget, LPCTSTR lpcszName)
{
	CHECKF(usAction != actionPartnerNone);
	CHECKF(lpcszName);

	m_pInfo->usAction	= usAction;
	m_pInfo->idTarget	= idTarget;
	SafeCopy(m_pInfo->info.szName, lpcszName, _MAX_NAMESIZE);
	m_unMsgType	=_MSG_PARTNER;
	m_unMsgSize	=sizeof(MSG_Info);
	return true;
}
void CMsgPartner::Process(void* pInfo)
{
	CUser* pUser = UserManager()->GetUser(this);
	CHECK(pUser);

	if(!pUser->IsAlive())
	{
		pUser->SendSysMsg(STR_DIE);
		return;
	}

	DEBUG_TRY
	switch(m_pInfo->usAction)
	{
	case actionPartnerInvite:
		{
			CHECK(m_pInfo->idTarget);
			CUser* pTarget = UserManager()->GetUser(m_pInfo->idTarget);
			if(!pTarget)
			{
				pUser->SendSysMsg("Sorry, the target is offline. Unable to make partnership.");
				return;
			}
			CBizPartner* pBizU = pUser->QueryBizPartner();
			if(!pBizU)
				return;
			if(pBizU->HasPartner(m_pInfo->idTarget))
			{
				pUser->SendSysMsg("He/she has already been your business partner.");
				return;
			}
			if(!CheckProtect(pUser, pTarget))
				return;
			if(pBizU->QueryPartnerSet() && pBizU->QueryPartnerSet()->Size() >= MAX_PARTNER_AMOUNT)
			{
				pUser->SendSysMsg("Sorry, you have reached the limit of %d business partners.", MAX_PARTNER_AMOUNT);
				return;
			}
			CBizPartner* pBizT = pTarget->QueryBizPartner();
			if(!pBizT)
				return;
			if(pBizT->QueryPartnerSet() && pBizT->QueryPartnerSet()->Size() >= MAX_PARTNER_AMOUNT)
			{
				pUser->SendSysMsg("Sorry, the target has too many business partners. Unable to make partnership.");
				return;
			}
			IF_OK_(Create3( actionPartnerInvite, pUser->GetID(), pUser->GetName() ))
			{
				if(pTarget->SendMsg(this))
				{
					pUser->SetApply(APPLY_BIZ_PARTNER, pTarget->GetID());
					pTarget->SetApply(APPLY_BIZ_PARTNER, pUser->GetID());
				}
				pUser->SendSysMsg("Business partner request sent.");
				return;
			}
		}
		break;
	case actionPartnerAccept:
		{
			CHECK(m_pInfo->idTarget);
			CUser* pTarget = UserManager()->GetUser(m_pInfo->idTarget);
			if(!pTarget)
			{
				pUser->SendSysMsg("Sorry, the target is offline. Unable to make partnership.");
				return;
			}
			if(!pTarget->FetchApply(APPLY_BIZ_PARTNER, pUser->GetID()))
				break;
			if(!pUser->FetchApply(APPLY_BIZ_PARTNER, m_pInfo->idTarget))
				break;
			CBizPartner* pBizU = pUser->QueryBizPartner();
			if(!pBizU)
				return;
			if(pBizU->HasPartner(m_pInfo->idTarget))
			{
				pUser->SendSysMsg("He/she has already been your business partner.");
				return;
			}
			if(!CheckProtect(pUser, pTarget))
				return;
			if(pBizU->QueryPartnerSet() && pBizU->QueryPartnerSet()->Size() >= MAX_PARTNER_AMOUNT)
			{
				pUser->SendSysMsg("Sorry, you have reached the limit of %d business partners.", MAX_PARTNER_AMOUNT);
				return;
			}
			CBizPartner* pBizT = pTarget->QueryBizPartner();
			if(!pBizT)
				return;
			if(pBizT->QueryPartnerSet() && pBizT->QueryPartnerSet()->Size() >= MAX_PARTNER_AMOUNT)
			{
				pUser->SendSysMsg("Sorry, the target has too many business partners. Unable to make partnership.");
				return;
			}
			IF_OK(pBizT->AddPartner( pUser ) && pBizU->AddPartner( pTarget ))
			{
				pBizU->SendInfo(pUser, pTarget->GetID());
				pBizT->SendInfo(pTarget, pUser->GetID());
				pTarget->SendSysMsg("%s accepted your partnership request. After a 3-day trial period, you will be business partners.", pUser->GetName());
				SuspicionMgr()->CheckPartner(pUser, pTarget);
			}
		}
		break;
	case actionPartnerRefuse:
		{
			CHECK(m_pInfo->idTarget);
			CUser* pTarget = UserManager()->GetUser(m_pInfo->idTarget);
			if(!pTarget)
				break;
			pTarget->SendSysMsg("%s refused your partnership request.", pUser->GetName());
		}
		break;
	case actionPartnerBreak:
		{
			CHECK(m_pInfo->idTarget);
			OBJID idPartner = m_pInfo->idTarget;
			CUser* pTarget = UserManager()->GetUser(idPartner);
			if(!CheckProtect(pUser, NULL))
				break;
			CBizPartner* pBizU = pUser->QueryBizPartner();
			if(!pBizU)
				return;
			CPartner* pPartner = pBizU->GetPartner(idPartner);
			if(!pPartner)
				break;
			bool bFormal = pPartner->IsFormal();
			PARTNERINFO	infoT;
			if(!pPartner->GetInfo(&infoT))
				break;
			if(pBizU->DelPartner(idPartner))
			{
				infoT.bOnline	= false;
				CMsgPartner msg;
				IF_OK(msg.Create( actionPartnerBreak, &infoT))
					pUser->SendMsg(&msg);
			}
			if(pTarget)
			{
				CBizPartner* pBizT = pTarget->QueryBizPartner();
				if(!pBizT)
					return;
				PARTNERINFO	infoU;
				if(!pBizT->GetPartnerInfo(pUser->GetID(), &infoU))
					break;
				if(!pBizT->DelPartner(pUser->GetID()))
					break;
				infoT.bOnline	= true;
				CMsgPartner msg;
				IF_OK(msg.Create( actionPartnerBreak, &infoU))
					pTarget->SendMsg(&msg);
				return;
			}
			SQLBUF	szSQL;
			sprintf(szSQL, "DELETE FROM %s WHERE user_id=%u AND partner_id=%u LIMIT 1", _TBL_PARTNER, idPartner, pUser->GetID());
			Database()->ExecuteSQL(szSQL, true);
			CLeaveWord* pLeaveWord = MapGroup(m_idProcess)->GetLeaveWord();
			if(!pLeaveWord)
				break;
			char	szWords[1024];
			sprintf(szWords, bFormal ? "%s has ended the business partnership with you. You now go separate ways." : "%s has ended the trial business partnership with you. You now go separate ways.", pUser->GetName());
			pLeaveWord->InsertWords(pUser->GetName(), infoT.szName, szWords, 0);
		}
		break;
	case actionQueryPartnerData:
		{
			CBizPartner* pBizPartner = pUser->QueryBizPartner();
			CHECK(pBizPartner);
			if(m_pInfo->idTarget == ID_NONE)
			{
				pBizPartner->CheckPartners(false);
				pBizPartner->SendAll(pUser);
				return;
			}
			bool bFormal = pBizPartner->CheckFormalById(m_pInfo->idTarget, false);
			pBizPartner->SendInfo(pUser, m_pInfo->idTarget);
			if(!bFormal)
				break;
			CUser* pTarget = UserManager()->GetUser(m_pInfo->idTarget);
			if(!pTarget)
				break;
			CBizPartner* pBizT = pTarget->QueryBizPartner();
			if(!pBizT)
				return;
			pBizT->CheckFormalById(pUser->GetID(), true);
		}
		break;
	case actionQueryPartnerInfo:
		{
			CBizPartner* pBizU = pUser->QueryBizPartner();
			if(!pBizU)
				return;
			if(!pBizU->HasPartner(m_pInfo->idTarget))
				break;
			CUser* pTarget = UserManager()->GetUser(m_pInfo->idTarget);
			if(!pTarget)
				break;
			int nSendStatus = 0;
			if(pTarget->QueryStatus(152))
				nSendStatus = 1;
			CMsgFriendInfo msg;
			IF_OK(msg.Create( _PARTNER_INFO, pTarget->GetID(), pTarget->GetLookFace(), pTarget->GetLev(), pTarget->GetProfession(), pTarget->GetPk(), pTarget->GetSynID(), pTarget->GetSynRankShow(), pTarget->GetMate(), pTarget->GetNobilityRank(), pTarget->GetMemberTitle(), nSendStatus))
				pUser->SendMsg(&msg);
		}
		break;
	case actionPartnerOnline:
		{
			ASSERT(!"actionPartnerOnline");
		}
		break;
	case actionPartnerOffline:
		{
			ASSERT(!"actionPartnerOffline");
		}
		break;
	}
	DEBUG_CATCH("CMsgPartner::Process()")
}
bool CMsgPartner::CheckProtect(CUser* pUser, CUser* pTarget)
{
	CHECKF(pUser);

	if(pUser->GetStatusMask() & 6)
	{
		CMsgTalk msg;
		IF_OK(msg.Create(_TXTATR_MESSAGEBOX, STR_PROTECTED_ACCOUNT_OPERATE_DISABLE))
			pUser->SendMsg(&msg);
		return false;
	}
	if(pTarget && (pTarget->GetStatusMask() & 6))
	{
		CMsgTalk msg;
		IF_OK(msg.Create(_TXTATR_MESSAGEBOX, STR_PROTECTED_ACCOUNT_PARTNER_DISABLE))
			pUser->SendMsg(&msg);
		return false;
	}
	return true;
}
