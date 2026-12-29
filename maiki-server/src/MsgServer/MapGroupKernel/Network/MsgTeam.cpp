#include "TeamSearch.h"
#include "allmsg.h"
#include "mapgroup.h"
#include "User.h"
#include "UserManager.h"
#include "Team.h"
#include "GameMap.h"
#include "MsgTeam.h"
#include "MsgTeamEx.h"
#include "MsgTeamPos.h"

CMsgTeam::CMsgTeam()
{
	this->Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgTeam::~CMsgTeam()
{

}

BOOL CMsgTeam::CreateExpShare()
{
	this->Init();
	m_unMsgSize	=sizeof(USHORT)*2;
	m_unMsgType	=_MSG_TEAM;

	m_pInfo->unAction	= _MSGTEAM_XP_EXP_SHARE_INFO;
	m_pInfo->usAmount	= 0;
	return true;
}

BOOL CMsgTeam::Append(OBJID idMember, __int64 i64Share)
{
	MSG_Info* pInfo	= (MSG_Info*)this->m_bufMsg;
	CHECKF(pInfo->unAction == _MSGTEAM_XP_EXP_SHARE_INFO);
	CHECKF(pInfo->usAmount <= MAX_TEAM_XP_MEMBER_AMOUNT);

	MSG_XPSHARE* pShare	= (MSG_XPSHARE*)&pInfo->idPlayer + pInfo->usAmount;
	pShare->idMember	= idMember;
	pShare->dwShareLow	= (DWORD)i64Share;
	pShare->dwShareHigh	= (DWORD)(i64Share >> 32);
	pInfo->usAmount++;
	m_unMsgSize	+= sizeof(MSG_XPSHARE);
	return true;
}

bool CMsgTeam::CreateXpTotalExp(__int64 i64Exp)
{
	this->Init();
	m_unMsgSize	=sizeof(MSG_Info);
	m_unMsgType	=_MSG_TEAM;

	m_pInfo->unAction	= _MSGTEAM_XP_TOTAL_EXP;
	m_pInfo->idPlayer	= (DWORD)i64Exp;
	m_pInfo->dwExpHigh	= (DWORD)(i64Exp >> 32);
	return true;
}

BOOL CMsgTeam::Create(OBJID idPlayer, int nAction)
{
	this->Init();
	m_unMsgSize	=sizeof(MSG_Info);
	m_unMsgType	=_MSG_TEAM;

	m_pInfo->idPlayer	= idPlayer;
	m_pInfo->unAction	= nAction;
	return true;
}

BOOL CMsgTeam::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if(!pbufMsg)
		return false;

	memcpy(this->m_bufMsg, pbufMsg, dwMsgSize);
	return true;
}

#include "G_Common.h"

void CMsgTeam::Process(void* pInfo)
{
	CUserPtr pUser	= UserManager()->GetUser(this);
	if (!pUser)
		return;

	if (pUser->IsGM() && !pUser->IsPM())
	{
		pUser->SendSysMsg("[GM] cannot do team operations.");
		return;
	}

	CGameMap* pMap = pUser->GetMap();
	if (pMap && pMap->IsTeamDisable())
		return;

	switch(m_pInfo->unAction)
	{
	case _MSGTEAM_CREATE:
		{
			DEBUG_TRY
			if (pUser->CreateTeam())
			{
				CMsgTeamEx	MsgTeamEx;
				IF_NOT(MsgTeamEx.Create(pUser->GetID(), _MSGTEAMEX_CREATE, pUser->GetJoinTeamTime()))
					break;

				pUser->SendMsg(&MsgTeamEx);
				pUser->SetTeamShareExp(0, true);
			}
			DEBUG_CATCH("MsgTeam proc create team crash.")
		}
		break;
	case _MSGTEAM_APPLYJOIN:
		{
			if (m_pInfo->idPlayer == ID_NONE)
				return;

			if (pUser->GetTeam())
			{
				pUser->SendSysMsg(STR_INTEAM_NOJOIN);
				return;
			}

			OBJID	idTarget = m_pInfo->idPlayer;
			CUser* pTarget = NULL;

			DEBUG_TRY
			if(!pUser->GetMap()->QueryObj(pUser->GetPosX(), pUser->GetPosY(), OBJ_USER, idTarget, IPP_OF(pTarget)))
			{
				pUser->SendSysMsg(STR_NO_APPLICANT);
				return;
			}
			DEBUG_CATCH("MsgTeam apply join Queryobj by ID crash.")

			CTeam* pTeam	= pTarget->GetTeam();
			if (!pTeam)
			{
				pUser->SendSysMsg(STR_NO_TEAM);
				return;
			}

			if (pTeam->IsClosed())
			{
				pUser->SendSysMsg(STR_FORBIDDEN_JOIN);
				return;
			}

			if (pTeam->GetMemberAmount() >= _MAX_TEAMAMOUNT)
			{
				pUser->SendSysMsg(STR_TEAM_FULL);
				return;
			}
			if (!pTarget->IsAlive())
			{
				pUser->SendSysMsg(STR_APPLIED_LEADER_DEAD);
				return;
			}

			DEBUG_TRY
			if (pTeam->GetLeader() != pTarget->GetID())
			{
				pUser->SendSysMsg(STR_NO_CAPTAIN_CLOSE);
				return;
			}
			DEBUG_CATCH("CMsgTeam apply join Queryobj by leader id crash.")

			pUser->SetApply(CUser::APPLY_TEAMAPPLY, idTarget);
			IF_NOT(this->Create(pUser->GetID(), _MSGTEAM_APPLYJOIN))
				return;

			pTarget->SendMsg(this);
			pUser->SendSysMsg(STR_JOIN_REQUEST_SENT);
		}
		break;
	case _MSGTEAM_AGREEJOIN:
		{
			if (m_pInfo->idPlayer == ID_NONE)
				return;

			CTeam* pTeam	= pUser->GetTeam();
			if (!pTeam)
			{
				pUser->SendSysMsg(STR_NO_TEAM_TO_INVITE);
				return;
			}
			if (pTeam->GetLeader() != pUser->GetID())
			{
				pUser->SendSysMsg(STR_NOT_CAPTAIN_INVITE);
				return;
			}
			if (pTeam->GetMemberAmount() >= _MAX_TEAMAMOUNT)
			{
				pUser->SendSysMsg(STR_YOUR_TEAM_FULL);
				return;
			}

			OBJID	idTarget = m_pInfo->idPlayer;
			CUser* pTarget = NULL;

			DEBUG_TRY
			if(!pUser->GetMap()->QueryObj(pUser->GetPosX(), pUser->GetPosY(), OBJ_USER, idTarget, IPP_OF(pTarget)))
			{
				pUser->SendSysMsg(STR_APPLICANT_NOT_FOUND);
				return;
			}
			DEBUG_CATCH("CMsgTeam proc accept join Queryobj by idtarget crash.")

			if (pTarget->GetTeam())
			{
				pTarget->SendSysMsg(STR_HAVE_JOIN_TEAM);
				return;
			}

			DEBUG_TRY
			if (pTarget->FetchApply(CUser::APPLY_TEAMAPPLY, pUser->GetID()))
			{
				pTarget->SetApply(CUser::APPLY_NONE, ID_NONE);
				if (pUser->AcceptTeamMember(pTarget))
				{
				}
			}
			else
			{
				pUser->SendSysMsg(STR_NOT_TO_JOIN);
			}
			DEBUG_CATCH("AcceptTeamMember")
		}
		break;
	case _MSGTEAM_INVITE:
		{
			if (m_pInfo->idPlayer == ID_NONE)
				return;

			CTeam* pTeam	= pUser->GetTeam();
			if (!pTeam)
			{
				pUser->SendSysMsg(STR_NOTEAM_TO_INVITE);
				return;
			}

			if (pTeam->GetLeader() != pUser->GetID())
			{
				pUser->SendSysMsg(STR_NOT_CAPTAIN_ACCEPT);
				return;
			}

			if (pTeam->GetMemberAmount() >= _MAX_TEAMAMOUNT)
			{
				pUser->SendSysMsg(STR_YOUR_TEAM_FULL);
				return;
			}

			OBJID	idTarget = m_pInfo->idPlayer;
			CUser* pTarget = NULL;

			DEBUG_TRY
			if(!pUser->GetMap()->QueryObj(pUser->GetPosX(), pUser->GetPosY(), OBJ_USER, idTarget, IPP_OF(pTarget)))
			{
				pUser->SendSysMsg(STR_INVITED_NOT_FOUND);
				return;
			}
			DEBUG_CATCH("CMsgTeam proc invite queryobj by id crash.")

			if (pTarget->GetTeam())
			{
				pUser->SendSysMsg(STR_HAS_IN_TEAM);
				return;
			}
			if (!pTarget->IsAlive())
			{
				pUser->SendSysMsg(STR_INVITED_IS_DEAD);
				return;
			}

			pUser->SetApply(CUser::APPLY_TEAMINVIT, pTarget->GetID());

			USHORT	usExpAdjust	= 0;
			IStatus* pStatus	= pUser->QueryStatus(STATUS_ADD_EXP);
			if (pStatus)
				usExpAdjust	= pStatus->GetPower();

			CMsgTeamEx	msg;
			IF_OK(msg.Create(pUser->GetID(), _MSGTEAMEX_INVITE, GetServerTime() - pTeam->GetTeamCreateTime(), CTeam::m_nTeamXPMagicType, pTeam->GetTeamXPLevel(), pUser->GetProfession(), pUser->GetLev(), usExpAdjust, pUser->GetName()))
			{
				pTarget->SendMsg(&msg);
				pUser->SendSysMsg(STR_INVITE_SENT);
			}
		}
		break;
	case _MSGTEAM_ACCEPTINVITE:
		{
			if (m_pInfo->idPlayer == ID_NONE)
				return;

			if (pUser->GetTeam())
			{
				return;
			}

			OBJID	idTarget = m_pInfo->idPlayer;
			CUser* pTarget = NULL;

			DEBUG_TRY
			if(!pUser->GetMap()->QueryObj(pUser->GetPosX(), pUser->GetPosY(), OBJ_USER, idTarget, IPP_OF(pTarget)))
			{
				return;
			}
			DEBUG_CATCH("CMsgTeam proc accept invite queryobj by id crash.")

			CTeam* pTeam	= pTarget->GetTeam();
			if (!pTeam)
			{
				pUser->SendSysMsg(STR_NOT_CREATE_TEAM);
				return;
			}
			if (pTeam->GetMemberAmount() >= _MAX_TEAMAMOUNT)
			{
				pUser->SendSysMsg(STR_HIS_TEAM_FULL);
				return;
			}

			if (pTeam->GetLeader() != pTarget->GetID())
			{
				pUser->SendSysMsg(STR_NO_CAPTAIN_CLOSE);
				return;
			}

			if (pTarget->FetchApply(CUser::APPLY_TEAMINVIT, pUser->GetID()))
			{
				pTarget->SetApply(CUser::APPLY_NONE, ID_NONE);
				if (pUser->AcceptTeamInvit(pTarget))
				{
				}
			}
			else
			{
				pUser->SendSysMsg(STR_NOT_BE_INVIITED);
			}
		}
		break;
	case _MSGTEAM_APPLYJOIN_REMOTE:
		{
			if (m_pInfo->idPlayer == ID_NONE)
				return;
			const int NAMEACT_SEARCH_TEAM_REMOVE = 204;
			if (pUser->GetTeam())
			{
				pUser->SendSysMsg(STR_INTEAM_NOJOIN);
				return;
			}

			OBJID	idTarget = m_pInfo->idPlayer;
			CUser* pTarget = UserManager()->GetUser(idTarget);
			if (!pTarget || !pTarget->GetTeam())
			{
				CMsgName msg;
				IF_OK(msg.CreateHead(NAMEACT_SEARCH_TEAM_REMOVE, idTarget))
					pUser->SendMsg(&msg);
				pUser->SendSysMsg("The target team has been disbanded.");
				return;
			}
			CTeam* pTeam = pTarget->GetTeam();
			if (pTeam->IsClosed())
			{
				pUser->SendSysMsg(STR_FORBIDDEN_JOIN);
				return;
			}
			if (pTeam->GetMemberAmount() >= _MAX_TEAMAMOUNT)
			{
				pUser->SendSysMsg(STR_TEAM_FULL);
				return;
			}

			CUser* pLeader = pTarget;
			if (pTeam->GetLeader() != pTarget->GetID())
				pLeader = UserManager()->GetUser(pTeam->GetLeader());
			if (!pLeader || pUser->GetMapID() != pLeader->GetMapID())
			{
				pUser->SendSysMsg("The target team's leader has left this map.");
				return;
			}
			if (pTeam->GetLeader() != pTarget->GetID())
			{
				CMsgName msg;
				IF_OK(msg.CreateHead(NAMEACT_SEARCH_TEAM_REMOVE, idTarget))
					pUser->SendMsg(&msg);
				CTeamSearch search;
				IF_OK(search.Create(pUser))
				{
					TEAMSEARCH_INFO info;
					search.FillTeamInfo(pTeam, &info);
					search.AddTeam(info);
					search.SendTeamList(true);
				}
			}
			if (!pLeader->IsAlive())
			{
				pUser->SendSysMsg(STR_APPLIED_LEADER_DEAD);
				return;
			}
			pUser->SetApply(CUser::APPLY_TEAMAPPLY, pLeader->GetID());
			CMsgTeamEx msg;
			IF_OK(msg.Create(pUser->GetID(), _MSGTEAMEX_APPLYJOIN_REMOTE, 0, 0, 0, 0, 0, 0, pUser->GetName()))
				pLeader->SendMsg(&msg);
			pUser->SendSysMsg(STR_JOIN_REQUEST_SENT);
		}
		break;
	case _MSGTEAM_AGREEJOIN_REMOTE:
		{
			if (m_pInfo->idPlayer == ID_NONE)
				return;

			CTeam* pTeam	= pUser->GetTeam();
			if (!pTeam)
			{
				pUser->SendSysMsg(STR_NO_TEAM_TO_INVITE);
				return;
			}
			if (pTeam->GetLeader() != pUser->GetID())
			{
				pUser->SendSysMsg(STR_NOT_CAPTAIN_INVITE);
				return;
			}
			if (pTeam->GetMemberAmount() >= _MAX_TEAMAMOUNT)
			{
				pUser->SendSysMsg(STR_YOUR_TEAM_FULL);
				return;
			}

			OBJID	idTarget = m_pInfo->idPlayer;
			CUser* pTarget = UserManager()->GetUser(idTarget);
			if (!pTarget && pUser->GetMapID() != pTarget->GetMapID())
			{
				pUser->SendSysMsg(STR_APPLICANT_NOT_FOUND);
				return;
			}

			if (pTarget->GetTeam())
			{
				pTarget->SendSysMsg(STR_HAVE_JOIN_TEAM);
				return;
			}

			DEBUG_TRY
			if (pTarget->FetchApply(CUser::APPLY_TEAMAPPLY, pUser->GetID()))
			{
				pTarget->SetApply(CUser::APPLY_NONE, ID_NONE);
				pUser->AcceptTeamMember(pTarget);
			}
			else
			{
				pUser->SendSysMsg(STR_NOT_TO_JOIN);
			}
			DEBUG_CATCH("AcceptTeamMember")
		}
		break;
	case _MSGTEAM_INVITE_REMOTE:
		{
			if (m_pInfo->idPlayer == ID_NONE)
				return;

			CTeam* pTeam	= pUser->GetTeam();
			if (!pTeam)
			{
				pUser->SendSysMsg(STR_NOTEAM_TO_INVITE);
				return;
			}
			if (pTeam->GetLeader() != pUser->GetID())
			{
				pUser->SendSysMsg(STR_NOT_CAPTAIN_ACCEPT);
				return;
			}
			if (pTeam->GetMemberAmount() >= _MAX_TEAMAMOUNT)
			{
				pUser->SendSysMsg(STR_YOUR_TEAM_FULL);
				return;
			}

			const int NAMEACT_SEARCH_TEAM_MEMBER_LEAVE_MAP = 205;
			OBJID	idTarget = m_pInfo->idPlayer;
			CUser* pTarget = UserManager()->GetUser(idTarget);
			if (!pTarget || pUser->GetMapID() != pTarget->GetMapID())
			{
				CMsgName msg;
				IF_OK(msg.CreateHead(NAMEACT_SEARCH_TEAM_MEMBER_LEAVE_MAP, m_pInfo->idPlayer))
					pUser->SendMsg(&msg);
				return;
			}

			if (pTarget->GetTeam())
			{
				pUser->SendSysMsg(STR_HAS_IN_TEAM);
				return;
			}
			if (!pTarget->IsAlive())
			{
				pUser->SendSysMsg(STR_INVITED_IS_DEAD);
				return;
			}

			pUser->SetApply(CUser::APPLY_TEAMINVIT, pTarget->GetID());

			USHORT	usExpAdjust	= 0;
			IStatus* pStatus	= pUser->QueryStatus(STATUS_ADD_EXP);
			if (pStatus)
				usExpAdjust	= pStatus->GetPower();

			CMsgTeamEx	msg;
			IF_OK(msg.Create(pUser->GetID(), _MSGTEAMEX_INVITE_REMOTE, GetServerTime() - pTeam->GetTeamCreateTime(), CTeam::m_nTeamXPMagicType, pTeam->GetTeamXPLevel(), pUser->GetProfession(), pUser->GetLev(), usExpAdjust, pUser->GetName()))	{ pTarget->SendMsg(&msg); pUser->SendSysMsg(STR_INVITE_SENT); }	}	break;
	case _MSGTEAM_ACCEPTINVITE_REMOTE:
		{
			if (m_pInfo->idPlayer == ID_NONE)
				return;

			if (pUser->GetTeam())
				return;

			OBJID	idTarget = m_pInfo->idPlayer;
			CUser* pTarget = UserManager()->GetUser(idTarget);
			if (!pTarget)
				return;
			if (pTarget->GetMapID() != pUser->GetMapID())
				return;

			CTeam* pTeam	= pTarget->GetTeam();
			if (!pTeam)
			{
				pUser->SendSysMsg(STR_NOT_CREATE_TEAM);
				return;
			}
			if (pTeam->GetMemberAmount() >= _MAX_TEAMAMOUNT)
			{
				pUser->SendSysMsg(STR_HIS_TEAM_FULL);
				return;
			}

			if (pTeam->GetLeader() != pTarget->GetID())
			{
				pUser->SendSysMsg(STR_NO_CAPTAIN_CLOSE);
				return;
			}

			if (pTarget->FetchApply(CUser::APPLY_TEAMINVIT, pUser->GetID()))
			{
				pTarget->SetApply(CUser::APPLY_NONE, ID_NONE);
				pUser->AcceptTeamInvit(pTarget);
			}
			else
			{
				pUser->SendSysMsg(STR_NOT_BE_INVIITED);
			}
		}
		break;
	case _MSGTEAM_LEAVE:
		{
			DEBUG_TRY
			CTeam* pTeam	= pUser->GetTeam();
			if (!pTeam)
			{
				return;
			}

			m_pInfo->idPlayer	= pUser->GetID();
			pUser->QuitTeam();
			DEBUG_CATCH("CMsgTeam proc quitteam crash.")
		}
		break;
	case _MSGTEAM_DISMISS:
		{
			DEBUG_TRY
			CTeam* pTeam	= pUser->GetTeam();
			if (!pTeam)
			{
				return;
			}
			if (pTeam->GetLeader() != pUser->GetID())
			{
				return;
			}

			pUser->QuitTeam();
			DEBUG_CATCH("CMsgTeam proc dismiss crash.")
		}
		break;
	case _MSGTEAM_OPENTEAM:
		{
			CTeam* pTeam	= pUser->GetTeam();
			if (!pTeam)
			{
				return;
			}

			pTeam->Open();
			pUser->DelTeamStatus(4, false);
		}
		break;
	case _MSGTEAM_CLOSETEAM:
		{
			CTeam* pTeam	= pUser->GetTeam();
			if (!pTeam)
			{
				return;
			}

			pUser->AddTeamStatus(4, false);
			pTeam->Close();
		}
		break;
	case _MSGTEAM_KICKOUT:
		{
			CTeam* pTeam	= pUser->GetTeam();
			if (!pTeam)
			{
				return;
			}

			if (pTeam->GetLeader() != pUser->GetID())
				return;

			if(pUser->GetID() != m_pInfo->idPlayer)
				pUser->KickOut(m_pInfo->idPlayer);
		}
		break;
	case _MSGTEAM_CLOSEMONEYACCESS:
		{
			CTeam* pTeam	= pUser->GetTeam();
			if (!pTeam)
				return;

			pTeam->CloseMoney();
		}
		break;
	case _MSGTEAM_OPENMONEYACCESS:
		{
			CTeam* pTeam	= pUser->GetTeam();
			if (!pTeam)
				return;

			pTeam->OpenMoney();
		}
		break;
	case _MSGTEAM_CLOSEITEMACCESS:
		{
			CTeam* pTeam	= pUser->GetTeam();
			if (!pTeam)
				return;

			pTeam->CloseItem();
		}
		break;
	case _MSGTEAM_OPENITEMACCESS:
		{
			CTeam* pTeam	= pUser->GetTeam();
			if (!pTeam)
				return;

			pTeam->OpenItem();
		}
		break;
	case _MSGTEAM_CLOSEGEMACCESS:
		{
			CTeam* pTeam	= pUser->GetTeam();
			if (!pTeam)
				return;

			pTeam->CloseGemAccess();
		}
		break;
	case _MSGTEAM_OPENGEMACCESS:
		{
			CTeam* pTeam	= pUser->GetTeam();
			if (!pTeam)
				return;

			pTeam->OpenGemAccess();
		}
		break;
	case _MSGTEAM_OPENEUDEMONACCESS:
		{
			CTeam* pTeam	= pUser->GetTeam();
			if (!pTeam)
				return;

			pTeam->OpenEudemonAccess();
		}
		break;
	case _MSGTEAM_CLOSEEUDEMONACCESS:
		{
			CTeam* pTeam	= pUser->GetTeam();
			if (!pTeam)
				return;

			pTeam->CloseEudemonAccess();
		}
		break;
	case _MSGTEAM_OPENEQUIPACCESS:
		{
			CTeam* pTeam	= pUser->GetTeam();
			if (!pTeam)
				return;

			pTeam->OpenEquipAccess();
		}
		break;
	case _MSGTEAM_CLOSEEQUIPACCESS:
		{
			CTeam* pTeam	= pUser->GetTeam();
			if (!pTeam)
				return;

			pTeam->CloseEquipAccess();
		}
		break;
	case _MSGTEAM_PROMOTELEADER:
		{
			CTeam* pTeam	= pUser->GetTeam();
			if (!pTeam)
				return;

			if (pUser->GetID() != pTeam->GetLeader())
				return;

			if (pTeam->IsTeamMember(m_pInfo->idPlayer))
				pTeam->PromoteLeader(m_pInfo->idPlayer);
		}
		break;
	case _MSGTEAM_OPENAUTOINVITE:
		{
			CTeam* pTeam	= pUser->GetTeam();
			if (!pTeam)
				return;

			pTeam->OpenAutoInvite();
			pUser->AddTeamStatus(8, false);
		}
		break;
	case _MSGTEAM_CLOSEAUTOINVITE:
		{
			CTeam* pTeam	= pUser->GetTeam();
			if (!pTeam)
				return;

			pTeam->CloseAutoInvite();
			pUser->DelTeamStatus(8, false);
		}
		break;
	case _MSGTEAM_OPENAUTOJOIN:
		pUser->AddTeamStatus(16, false);
		break;
	case _MSGTEAM_CLOSEAUTOJOIN:
		pUser->DelTeamStatus(16, false);
		break;
	}
}
