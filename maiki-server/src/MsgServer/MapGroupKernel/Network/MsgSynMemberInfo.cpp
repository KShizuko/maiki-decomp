#include "AllMsg.h"
#include "MapGroup.h"
#include "SynAttr.h"
#include "UserManager.h"
#include "SynProfferSort.h"
#include "MsgSynMemberInfo.h"
CMsgSynMemberInfo::CMsgSynMemberInfo()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgSynMemberInfo::~CMsgSynMemberInfo()
{

}

BOOL CMsgSynMemberInfo::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_SYNMEMBERINFO != this->GetType())
		return false;

	return true;
}

BOOL CMsgSynMemberInfo::Create(CUser* pUser)
{
	CHECKF(pUser);

	this->Init();

	SafeCopy(m_pInfo->szName, pUser->GetName(), _MAX_NAMESIZE);
	SafeCopy(m_pInfo->szMate, pUser->GetMate(), _MAX_NAMESIZE);

	if (pUser->QuerySynAttr())
	{
		m_pInfo->usRank			= pUser->QuerySynAttr()->GetSynRankShow();
		m_pInfo->sPk			= pUser->GetPk();
		m_pInfo->ucProfession	= pUser->GetProfession();
		m_pInfo->ucNobilityRank	= pUser->GetNobilityRank();
		m_pInfo->ucLevel		= pUser->GetLev();
		m_pInfo->dwLookFace		= pUser->GetLookFace();
		m_pInfo->dwGodBless		= pUser->QueryStatus(152) ? 1 : 0;
		m_pInfo->ucTotemProfferRank	= 0;
		m_pInfo->ucTotalProfferRank	= 0;
		CSyndicate* pSyn = pUser->GetSyndicate();
		if (pSyn)
		{
			m_pInfo->ucTotemProfferRank	= pSyn->GetProfferRank(SYNPROFFERSORT_TOTEM, pUser->GetID());
			m_pInfo->ucTotalProfferRank	= pSyn->GetProfferRank(SYNPROFFERSORT_TOTAL, pUser->GetID());
		}
	}
	m_unMsgType	=_MSG_SYNMEMBERINFO;
	m_unMsgSize	=sizeof(MSG_Info);

	return true;
}

void CMsgSynMemberInfo::Process(void *pInfo)
{
	CUser* pUser = UserManager()->GetUser(this);
	if(!pUser)
		return ;

	if(pUser->GetSynID() == ID_NONE)
		return ;

	CUser* pTargetUser = UserManager()->GetUser(m_pInfo->szName);
	if(pTargetUser)
	{
		IF_NOT(pTargetUser->GetSynID() != ID_NONE)
		{
			LOGWARNING("The client sent CMsgSynMemberInfo for player[%s], who is in no Legion.", m_pInfo->szName);
			return ;
		}

		IF_OK(Create(pTargetUser))
			SendMsg(this);

		if(pUser->QuerySynAttr())
			pUser->QuerySynAttr()->SendProfferAttrib(0, pTargetUser);
		if(pTargetUser->GetID() != pUser->GetID())
			pTargetUser->SendSysMsg("Your Legion info is being viewed by an outsider.");
	}
	else
	{
		MapGroup(PID)->QueryIntraMsg()->TransmitMsg(this, GetSocketID(), GetNpcID());
	}
}
