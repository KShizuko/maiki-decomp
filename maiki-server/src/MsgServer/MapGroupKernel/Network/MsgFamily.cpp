#include "AllMsg.h"
#include "MsgFamily.h"
#include "MapGroup.h"
#include "UserManager.h"
#include "User.h"
#include "Family.h"
#include "FamilyMgr.h"
#include "FamilyAttr.h"
#include "FamilyFightMgr.h"
#include "Npc.h"
#include "MsgFamilyInfo.h"
#include "MsgFamilyAttrInfo.h"
#include "MsgFamilyMemberInfo.h"

CMsgFamily::CMsgFamily()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
	m_StrPacker.SetBuf(m_pInfo->szBuf, _MAX_MSGSIZE-sizeof(MSG_Info)+1);
}
CMsgFamily::~CMsgFamily()
{
}

BOOL CMsgFamily::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_FAMILY != this->GetType())
		return false;

	return true;
}
bool CMsgFamily::AppendString(LPCTSTR pString)
{
	CHECKF(pString);

	m_StrPacker.AddString(pString);
	m_unMsgSize	=sizeof(MSG_Info)-1+m_StrPacker.GetSize();
	return true;
}
bool CMsgFamily::Create(USHORT usAction, OBJID idTarget, DWORD dwData)
{
	this->Init();
	m_pInfo->usAction	= usAction;
	m_pInfo->idTarget	= idTarget;
	m_pInfo->dwData		= dwData;
	m_pInfo->dwData2	= 0;
	m_unMsgType	=_MSG_FAMILY;
	m_unMsgSize	=sizeof(MSG_Info);
	return true;
}
bool CMsgFamily::Create(USHORT usAction, OBJID idTarget, DWORD dwData, DWORD dwData2, LPCTSTR pszString)
{
	this->Init();
	m_pInfo->usAction	= usAction;
	m_pInfo->idTarget	= idTarget;
	m_pInfo->dwData		= dwData;
	m_pInfo->dwData2	= dwData2;
	m_StrPacker.AddString(pszString);
	m_unMsgType	=_MSG_FAMILY;
	m_unMsgSize	=sizeof(MSG_Info)-1+m_StrPacker.GetSize();
	return true;
}
bool CMsgFamily::Create(USHORT usAction, OBJID idTarget, DWORD dwData, DWORD dwData2)
{
	this->Init();
	m_pInfo->usAction	= usAction;
	m_pInfo->idTarget	= idTarget;
	m_pInfo->dwData		= dwData;
	m_pInfo->dwData2	= dwData2;
	m_unMsgType	=_MSG_FAMILY;
	m_unMsgSize	=sizeof(MSG_Info);
	return true;
}
void CMsgFamily::Process(void* pInfo)
{
	CUser* pUser = UserManager()->GetUser(this);
	IF_NOT(pUser)
		return;
	OBJID idUser = pUser->GetID();
	IF_NOT(idUser != ID_NONE)
		return;
	if(!pUser->IsAlive())
	{
		pUser->SendSysMsg(STR_DIE);
		return;
	}

	char szName[_MAX_NAMESIZE] = "";
	if(m_StrPacker.GetStrAmount() > 0)
		m_StrPacker.GetString(0, szName, _MAX_NAMESIZE);

	switch(m_pInfo->usAction)
	{
	case actionFamilyJoinApply:
		{
			DEBUG_TRY
			if(m_pInfo->idTarget == ID_NONE || m_pInfo->idTarget == idUser)
				break;
			if(FamilyMgr()->GetLeaveTimes(pUser->GetID()) > 0)
			{
				pUser->SendSysMsg("You have just left a Family. Please wait a day before joining another one.");
				return;
			}
			CUser* pTarget = UserManager()->GetUser(m_pInfo->idTarget);
			if(!pTarget)
			{
				pUser->SendSysMsg("The target is offline. Unable to accept your application!");
				return;
			}
			if(pTarget->GetFamilyMemberRank() != FAMILY_MBRANK_LEADER)
				break;
			CFamily* pFamily = pTarget->QueryFamily();
			if(!pFamily)
				break;
			if(pFamily->QueryMemberByName(pUser->GetMate(), NULL))
				break;
			if(pUser->GetFamilyID() != ID_NONE)
				break;
			if(pFamily->GetMemberAmount(true) >= 6)
			{
				pUser->SendSysMsg("This Family is full. Unable to join!");
				return;
			}
			IF_OK_(Create( actionFamilyJoinApply, idUser ))
			{
				if(pTarget->SendMsg(this))
				{
					pUser->SetApply(CUser::APPLY_JOIN_FAMILY, pTarget->GetID());
					pTarget->SetApply(CUser::APPLY_JOIN_FAMILY, idUser);
					return;
				}
			}
			DEBUG_CATCH2("CMsgFamily::action[%d]", m_pInfo->usAction)
		}
		break;
	case actionFamilyApplyAgree:
		{
			DEBUG_TRY
			if(m_pInfo->idTarget == ID_NONE || m_pInfo->idTarget == idUser)
				break;
			if(FamilyMgr()->GetLeaveTimes(m_pInfo->idTarget) > 0)
				break;
			CUser* pTarget = UserManager()->GetUser(m_pInfo->idTarget);
			if(pUser->GetFamilyMemberRank() != FAMILY_MBRANK_LEADER)
				break;
			if(!pTarget)
				break;
			if(pTarget->GetFamilyID() != ID_NONE)
				break;
			if(!pTarget->FetchApply(CUser::APPLY_JOIN_FAMILY, idUser))
				break;
			if(!pUser->FetchApply(CUser::APPLY_JOIN_FAMILY, m_pInfo->idTarget))
				break;
			CFamily* pFamily = pUser->QueryFamily();
			if(!pFamily)
				break;
			if(pFamily->QueryMemberByName(pTarget->GetMate(), NULL))
				break;
			if(pFamily->GetMemberAmount(true) >= 6)
			{
				pTarget->SendSysMsg("This Family is full. Unable to join!");
				return;
			}
			if(m_pInfo->dwData == 1)
			{
				CFamilyAttr* pAttr = pTarget->QueryFamilyAttr();
				if(pAttr)
				{
					bool bOK;
					if(pAttr->GetFamilyID() == ID_NONE)
						bOK = pAttr->JoinFamily(pFamily->GetID(), FAMILY_MBRANK_MEMBER, 0);
					else
						bOK = pAttr->ChangeFamily(pFamily->GetID(), FAMILY_MBRANK_MEMBER, 0);
					if(bOK)
					{
						char szMsg[1024];
						sprintf(szMsg, "Welcome! %s has joined %s.", pTarget->GetName(), pFamily->GetStr(FAMILYDATA_family_name));
						pFamily->BroadcastFamilyMsg(szMsg, NULL);
						pFamily->AddMateMember(pTarget, NULL);
					}
				}
			}
			IF_OK_(Create( actionFamilyApplyAgree, idUser, m_pInfo->dwData ))
				pTarget->SendMsg(this);
			DEBUG_CATCH2("CMsgFamily::action[%d]", m_pInfo->usAction)
		}
		break;
	case actionFamilyJoinInvite:
		{
			DEBUG_TRY
			if(m_pInfo->idTarget == ID_NONE || m_pInfo->idTarget == idUser)
				break;
			if(pUser->GetFamilyMemberRank() != FAMILY_MBRANK_LEADER)
				break;
			CUser* pTarget = UserManager()->GetUser(m_pInfo->idTarget);
			if(!pTarget)
			{
				pUser->SendSysMsg("The target is offline. Unable to accept your invitation!");
				return;
			}
			if(FamilyMgr()->GetLeaveTimes(pTarget->GetID()) > 0)
			{
				pUser->SendSysMsg("The target has just left a Family and must wait a day before joining another one.");
				return;
			}
			if(pTarget->GetFamilyID() != ID_NONE && pTarget->GetFamilyMemberRank() != FAMILY_MBRANK_MATE)
			{
				pUser->SendSysMsg("The target already has a Family. Unable to invite!");
				return;
			}
			CFamily* pFamily = pUser->QueryFamily();
			if(!pFamily)
				break;
			if(pFamily->QueryMemberByName(pTarget->GetMate(), NULL))
				break;
			if(pFamily->GetMemberAmount(true) >= 6)
			{
				pUser->SendSysMsg("This Family is full. Unable to join!");
				return;
			}
			IF_OK_(Create( actionFamilyJoinInvite, idUser, pFamily->GetID(), pUser->GetFamilyMemberRank(), pFamily->GetStr(FAMILYDATA_family_name) ))
			{
				if(pTarget->SendMsg(this))
				{
					pUser->SetApply(CUser::APPLY_INVITE_FAMILY, pTarget->GetID());
					pTarget->SetApply(CUser::APPLY_INVITE_FAMILY, idUser);
					return;
				}
			}
			DEBUG_CATCH2("CMsgFamily::action[%d]", m_pInfo->usAction)
		}
		break;
	case actionFamilyInviteAgree:
		{
			DEBUG_TRY
			if(m_pInfo->idTarget == ID_NONE || m_pInfo->idTarget == idUser)
				break;
			if(FamilyMgr()->GetLeaveTimes(pUser->GetID()) > 0)
				break;
			CUser* pTarget = UserManager()->GetUser(m_pInfo->idTarget);
			if(!pTarget)
				break;
			if(pTarget->GetFamilyMemberRank() != FAMILY_MBRANK_LEADER)
				break;
			if(pTarget->GetFamilyID() == ID_NONE)
				break;
			if(pUser->GetFamilyID() != ID_NONE && pUser->GetFamilyMemberRank() != FAMILY_MBRANK_MATE)
				break;
			if(!pTarget->FetchApply(CUser::APPLY_INVITE_FAMILY, idUser))
				break;
			if(!pUser->FetchApply(CUser::APPLY_INVITE_FAMILY, m_pInfo->idTarget))
				break;
			CFamily* pFamily = pTarget->QueryFamily();
			if(!pFamily)
				break;
			if(pFamily->QueryMemberByName(pUser->GetMate(), NULL))
				break;
			if(pFamily->GetMemberAmount(true) >= 6)
			{
				pUser->SendSysMsg("This Family is full. Unable to join!");
				return;
			}
			if(m_pInfo->dwData == 1)
			{
				CFamilyAttr* pAttr = pUser->QueryFamilyAttr();
				if(pAttr)
				{
					bool bOK;
					if(pAttr->GetFamilyID() == ID_NONE)
						bOK = pAttr->JoinFamily(pFamily->GetID(), FAMILY_MBRANK_MEMBER, 0);
					else
						bOK = pAttr->ChangeFamily(pFamily->GetID(), FAMILY_MBRANK_MEMBER, 0);
					if(bOK)
					{
						char szMsg[1024];
						sprintf(szMsg, "Welcome! %s has joined %s.", pUser->GetName(), pFamily->GetStr(FAMILYDATA_family_name));
						pFamily->BroadcastFamilyMsg(szMsg, NULL);
						pFamily->AddMateMember(pUser, NULL);
					}
				}
			}
			IF_OK_(Create( actionFamilyInviteAgree, idUser, m_pInfo->dwData ))
				pTarget->SendMsg(this);
			DEBUG_CATCH2("CMsgFamily::action[%d]", m_pInfo->usAction)
		}
		break;
	case actionFamilyLeave:
		{
			DEBUG_TRY
			if(pUser->GetFamilyID() == ID_NONE)
				break;
			int nRank = pUser->GetFamilyMemberRank();
			if(nRank == FAMILY_MBRANK_LEADER || nRank == FAMILY_MBRANK_MATE)
				break;
			if(pUser->GetStatusMask() & 6)
			{
				CMsgTalk msg;
				IF_OK(msg.Create(_TXTATR_MESSAGEBOX, STR_PROTECTED_ACCOUNT_OPERATE_DISABLE))
					pUser->SendMsg(&msg);
				return;
			}
			CFamilyAttr* pAttr = pUser->QueryFamilyAttr();
			if(!pAttr)
				break;
			CFamily* pFamily = pAttr->QueryFamily();
			pFamily->MemberLeaveWithMate(pUser->GetID(), pUser->GetMate(), false);
			if(!pAttr->LeaveFamily(false, false))
				break;
			if(pFamily)
			{
				char szMsg[1024];
				sprintf(szMsg, "%s has left the Family %s.", pUser->GetName(), pFamily->GetStr(FAMILYDATA_family_name));
				pFamily->BroadcastFamilyMsg(szMsg, NULL);
			}
			if(!pUser->IsMarried())
				break;
			CUser* pMate = UserManager()->GetUser(pUser->GetMate());
			if(pMate && pMate->QueryFamily())
			{
				pMate->QueryFamily()->AddMateMember(pMate, NULL);
				return;
			}
			DEBUG_CATCH2("CMsgFamily::action[%d]", m_pInfo->usAction)
		}
		break;
	case actionFamilyKickOut:
		{
			DEBUG_TRY
			if(pUser->GetFamilyMemberRank() != FAMILY_MBRANK_LEADER)
				break;
			if(pUser->GetStatusMask() & 6)
			{
				CMsgTalk msg;
				IF_OK(msg.Create(_TXTATR_MESSAGEBOX, STR_PROTECTED_ACCOUNT_OPERATE_DISABLE))
					pUser->SendMsg(&msg);
				return;
			}
			CFamily* pFamily = pUser->QueryFamily();
			if(!pFamily)
				break;
			MK_FAMILY_MEMBER info;
			memset(&info, 0, sizeof(info));
			if(!pFamily->QueryMember(m_pInfo->idTarget, &info))
				break;
			if(info.nRank == FAMILY_MBRANK_MATE)
				break;
			CUser* pTarget = UserManager()->GetUser(m_pInfo->idTarget);
			bool bOK;
			if(pTarget)
			{
				pFamily->MemberLeaveWithMate(pTarget->GetID(), pTarget->GetMate(), true);
				::SafeCopy(szName, pTarget->GetName(), _MAX_NAMESIZE);
				pTarget->GetFamilyID();
				CFamilyAttr* pAttr = pTarget->QueryFamilyAttr();
				if(!pAttr)
					break;
				bOK = pAttr->LeaveFamily(true, false);
			}
			else
				bOK = pFamily->RemoveOfflineMember(m_pInfo->idTarget);
			if(!bOK)
				break;
			char szMsg[1024];
			sprintf(szMsg, "Family leader %s has expelled %s from the Family %s.", pUser->GetName(), info.szName, pFamily->GetStr(FAMILYDATA_family_name));
			pFamily->BroadcastFamilyMsg(szMsg, NULL);
			if(!pTarget)
				break;
			if(!pTarget->IsMarried())
				break;
			CUser* pMate = UserManager()->GetUser(pTarget->GetMate());
			if(pMate && pMate->QueryFamily())
			{
				pMate->QueryFamily()->AddMateMember(pMate, NULL);
				return;
			}
			DEBUG_CATCH2("CMsgFamily::action[%d]", m_pInfo->usAction)
		}
		break;
	case actionFamilyDismiss:
		{
			DEBUG_TRY
			FamilyMgr()->DismissFamily(pUser);
			DEBUG_CATCH2("CMsgFamily::action[%d]", m_pInfo->usAction)
		}
		break;
	case actionFamilyQueryInfo:
		{
			DEBUG_TRY
			MK_FAMILY_INFO info;
			memset(&info, 0, sizeof(info));
			CFamily* pFamily = pUser->QueryFamily();
			if(pFamily)
				pFamily->GetInfo(&info);
			CMsgFamilyInfo msg;
			IF_OK(msg.Create(&info))
				pUser->SendMsg(&msg);
			return;
			DEBUG_CATCH2("CMsgFamily::action[%d]", m_pInfo->usAction)
		}
		break;
	case actionFamilyQueryAttr:
		{
			DEBUG_TRY
			if(pUser->QueryFamilyAttr())
			{
				pUser->QueryFamilyAttr()->SendInfoToClient();
				return;
			}
			DEBUG_CATCH2("CMsgFamily::action[%d]", m_pInfo->usAction)
		}
		break;
	case actionFamilyQueryAttrInfo:
		{
			DEBUG_TRY
			CUser* pTarget = UserManager()->GetUser(m_pInfo->idTarget);
			CHECK(pTarget);
			CFamilyAttr* pAttr = pTarget->QueryFamilyAttr();
			CHECK(pAttr);
			MK_FAMILYATTR_BRIEF info;
			pAttr->GetInfo(&info);
			CMsgFamilyAttrInfo msg;
			IF_OK(msg.Create(&info))
				pUser->SendMsg(&msg);
			return;
			DEBUG_CATCH2("CMsgFamily::action[%d]", m_pInfo->usAction)
		}
		break;
	case actionFamilyQueryMemberList:
		{
			DEBUG_TRY
			CFamily* pFamily = pUser->QueryFamily();
			if(pFamily)
			{
				pFamily->SendMemberList(pUser);
				return;
			}
			DEBUG_CATCH2("CMsgFamily::action[%d]", m_pInfo->usAction)
		}
		break;
	case actionFamilyQueryMemberInfo:
		{
			DEBUG_TRY
			CUser* pTarget = UserManager()->GetUser(m_pInfo->idTarget);
			CHECK(pTarget);
			CFamilyAttr* pAttr = pTarget->QueryFamilyAttr();
			CHECK(pAttr);
			MK_FAMILY_MEMBER_INFO info;
			pAttr->GetMemberInfo(&info);
			CMsgFamilyMemberInfo msg;
			IF_OK(msg.Create(&info))
				pUser->SendMsg(&msg);
			return;
			DEBUG_CATCH2("CMsgFamily::action[%d]", m_pInfo->usAction)
		}
		break;
	case actionFamilyQueryName:
		{
			DEBUG_TRY
			CUser* pTarget = UserManager()->GetUser(m_pInfo->idTarget);
			CHECK(m_pInfo->idTarget != ID_NONE);
			if(!pTarget)
				break;
			CFamilyAttr* pAttr = pTarget->QueryFamilyAttr();
			CHECK(pAttr);
			CFamily* pFamily = pAttr->QueryFamily();
			if(!pFamily)
				break;
			IF_OK(this->Create( actionFamilyNameSet, pTarget->GetID(), pTarget->GetFamilyID(), pTarget->GetFamilyMemberRank(), pFamily->GetStr(FAMILYDATA_family_name) ))
				pUser->SendMsg(this);
			DEBUG_CATCH2("CMsgFamily::action[%d]", m_pInfo->usAction)
		}
		break;
	case actionFamilyQueryAnnounce:
		{
			DEBUG_TRY
			CFamilyAttr* pAttr = pUser->QueryFamilyAttr();
			CHECK(pAttr);
			CFamily* pFamily = pAttr->QueryFamily();
			if(!pFamily)
				break;
			pUser->SendSysMsg(_TXTATR_FAMILY_ANNOUNCE, "%s", pFamily->GetStr(FAMILYDATA_ANNOUNCE));
			return;
			DEBUG_CATCH2("CMsgFamily::action[%d]", m_pInfo->usAction)
		}
		break;
	case actionFamilyDemise:
		{
			DEBUG_TRY
			CFamily* pFamily = pUser->QueryFamily();
			if(!pFamily)
				break;
			if(pUser->GetStatusMask() & 6)
			{
				CMsgTalk msg;
				IF_OK(msg.Create(_TXTATR_MESSAGEBOX, STR_PROTECTED_ACCOUNT_OPERATE_DISABLE))
					pUser->SendMsg(&msg);
				return;
			}
			MK_FAMILY_MEMBER info;
			memset(&info, 0, sizeof(info));
			if(!pFamily->QueryMember(m_pInfo->idTarget, &info))
				break;
			if(info.nRank == FAMILY_MBRANK_MATE)
				break;
			CUser* pTarget = UserManager()->GetUser(m_pInfo->idTarget);
			if(!pTarget)
			{
				CMsgTalk msg;
				IF_OK(msg.Create(_TXTATR_MESSAGEBOX, STR_FAMILY_DEMISE_ERR_OFFLINE))
					pUser->SendMsg(&msg);
				return;
			}
			if(pTarget->GetLev() < 50)
			{
				CMsgTalk msg;
				IF_OK(msg.Create(_TXTATR_MESSAGEBOX, STR_FAMILY_DEMISE_ERR_LEVEL))
					pUser->SendMsg(&msg);
				return;
			}
			pFamily->ChangeLeader(pUser, pTarget);
			return;
			DEBUG_CATCH2("CMsgFamily::action[%d]", m_pInfo->usAction)
		}
		break;
	case actionFamilyDonate:
		{
			DEBUG_TRY
			CHECK(m_pInfo->dwData > 0);
			CFamilyAttr* pAttr = pUser->QueryFamilyAttr();
			CHECK(pAttr);
			pAttr->DonateMoney(m_pInfo->dwData, true, true);
			return;
			DEBUG_CATCH2("CMsgFamily::action[%d]", m_pInfo->usAction)
		}
		break;
	case actionFamilyJoinMapChallenge:
		{
			DEBUG_TRY
			MapGroup(PID)->GetFamilyFightMgr()->EnterFight(pUser, m_pInfo->idTarget);
			return;
			DEBUG_CATCH2("CMsgFamily::action[%d]", m_pInfo->usAction)
		}
		break;
	case actionFamilyQueryMapChallenge:
		{
			DEBUG_TRY
			IRole* pRole = RoleManager()->QueryRole(m_pInfo->idTarget);
			CNpc* pNpc = NULL;
			if(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
			{
				pNpc->GetInt(NPCDATA_MAPID);
				OBJID idNpc = pNpc->GetRecordID();
				MapGroup(PID)->GetFamilyFightMgr()->QueryMapChallenge(pUser, idNpc);
				return;
			}
			DEBUG_CATCH2("CMsgFamily::action[%d]", m_pInfo->usAction)
		}
		break;
	case actionFamilyMapChallenge:
		{
			DEBUG_TRY
			OBJID idMap = m_pInfo->idTarget;
			if(m_pInfo->dwData == 1)
			{
				MapGroup(PID)->GetFamilyFightMgr()->Challenge(pUser, idMap);
				return;
			}
			MapGroup(PID)->GetFamilyFightMgr()->CancleChallenge(pUser, idMap);
			return;
			DEBUG_CATCH2("CMsgFamily::action[%d]", m_pInfo->usAction)
		}
		break;
	case actionFamilyQueryMapList:
		{
			DEBUG_TRY
			MapGroup(PID)->GetFamilyFightMgr()->QueryMapList(pUser, m_pInfo->idTarget);
			return;
			DEBUG_CATCH2("CMsgFamily::action[%d]", m_pInfo->usAction)
		}
		break;
	case actionFamilyQueryPrizeInfo:
		{
			DEBUG_TRY
			CFamily* pFamily = pUser->QueryFamily();
			if(!pFamily)
				break;
			OBJID idMap = pFamily->GetMapID(0);
			if(idMap == ID_NONE)
				idMap = pFamily->GetMapID(1);
			if(idMap == ID_NONE)
				break;
			MapGroup(PID)->GetFamilyFightMgr()->QueryPrizeInfo(pUser, idMap);
			return;
			DEBUG_CATCH2("CMsgFamily::action[%d]", m_pInfo->usAction)
		}
		break;
	case actionFamilyPart65:
		{
			DEBUG_TRY
			MapGroup(PID)->GetFamilyFightMgr()->FamilyAction29(pUser, m_pInfo->idTarget);
			return;
			DEBUG_CATCH2("CMsgFamily::action[%d]", m_pInfo->usAction)
		}
		break;
	case actionFamilyPart48:
		{
			DEBUG_TRY
			MapGroup(PID)->GetFamilyFightMgr()->FamilyAction30(pUser, m_pInfo->idTarget);
			return;
			DEBUG_CATCH2("CMsgFamily::action[%d]", m_pInfo->usAction)
		}
		break;
	case actionFamilyCancleOccupy:
		{
			DEBUG_TRY
			MapGroup(PID)->GetFamilyFightMgr()->CancleOccupy(pUser, m_pInfo->idTarget);
			return;
			DEBUG_CATCH2("CMsgFamily::action[%d]", m_pInfo->usAction)
		}
		break;
	default:
		break;
	}
}
