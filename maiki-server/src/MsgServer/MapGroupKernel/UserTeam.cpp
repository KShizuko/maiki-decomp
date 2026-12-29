#include "TeamSearch.h"
#include "AllMsg.h"
#include "User.h"
#include "MapGroup.h"
#include "netmsg.h"
#include "Team.h"
#include "MsgTeamMember.h"
#include "MsgTeam.h"
#include "SynManager.h"
#include "Syndicate.h"
#include "Statistic.h"
#include "UserManager.h"
BOOL CUser::CreateTeam()
{
	if (this->GetTeam())
	{
		this->SendSysMsg(STR_TEAMMATE_CANNOT_CREATE);
		return false;
	}

	CTeam* pTeam	= CTeam::CreateNew(m_idProcess, UserManager()->SpawnNewTeamID(), this->GetID());
	if (!pTeam)
	{
		this->SendSysMsg(STR_CREATE_TEAM_FAILED);
		return false;
	}

	this->SetTeam(pTeam);
	UserManager()->AddTeam(pTeam);

	return true;
}

BOOL CUser::AcceptTeamMember(CUser* pMember)
{
	if (!pMember)
		return false;

	if(m_pTeam->AddMember(pMember->GetID(), false))
	{
		this->SendShow(pMember);
		m_pTeam->SendProfitShareStatus(pMember);
		if(pMember->QueryStatus(STATUS_XPFULL))
		{
			CMsgAction msg;
			IF_OK(msg.Create(pMember->GetID(),0,0,0,actionTeamXpLight,1))
				m_pTeam->BroadcastTeamMsg(&msg, pMember);
		}
		return true;
	}
	return false;
}

BOOL CUser::AcceptTeamInvit(CUser* pLeader)
{
	if (!pLeader)
		return false;

	CTeam* pTeam	= pLeader->GetTeam();
	if(pTeam->AddMember(this->GetID(), true))
	{
		pLeader->SendShow(this);
		pTeam->SendProfitShareStatus(this);
		if(this->QueryStatus(STATUS_XPFULL))
		{
			CMsgAction msg;
			IF_OK(msg.Create(this->GetID(),0,0,0,actionTeamXpLight,1))
				m_pTeam->BroadcastTeamMsg(&msg, this);
		}
		return true;
	}
	return false;
}

BOOL CUser::QuitTeam()
{
	if (!m_pTeam)
		return false;

	QueryStatistic()->FlushTemp(1);

	if (this->GetID() == m_pTeam->GetLeader())
	{
		return this->DismissTeam();
	}

	CMsgTeam msg;
	if (msg.Create(this->GetID(), _MSGTEAM_LEAVE))
		m_pTeam->BroadcastTeamMsg(&msg);

	m_pTeam->DelMember(this->GetID(), false);
	ClrTeam();
	return true;
}

BOOL CUser::KickOut(OBJID idMember)
{
	if (!m_pTeam || idMember == ID_NONE)
		return false;

	CMsgTeam msg;
	if (msg.Create(idMember, _MSGTEAM_KICKOUT))
		m_pTeam->BroadcastTeamMsg(&msg);

	m_pTeam->DelMember(idMember, false);
	CUser* pMember = UserManager()->GetUser(idMember);
	if(pMember)
		pMember->ClrTeam();
	return true;
}

bool CUser::DismissTeam()
{
	CHECKF(m_pTeam && m_pTeam->GetLeader() == this->GetID());

	this->ClsStatus(STATUS_TEAMLEADER, true);

	if(m_pTeam->Dismiss(this->GetID()))
	{
		CMsgTeam msg;
		if (msg.Create(this->GetID(), _MSGTEAM_DISMISS))
			m_pTeam->BroadcastTeamMsg(&msg, NULL);
	}
	this->ClrTeam();
	return true;
}

void CUser::SetTeam(CTeam* pTeam)
{
	ASSERT(m_pTeam == 0 && pTeam);
	m_pTeam	= pTeam;
}

void CUser::ClrTeam()
{
	DelTeamStatus(0xEF, false);
	if(m_pTeam)
		m_pTeam->OnMemberLogout(GetID());
	SetTeamMemberAmount(0, true);
	m_pTeam = NULL;
}

void CUser::ProcessTeamTimer()
{
	CTeam* pTeam = this->GetTeam();
	if (!pTeam)
		return;

	int nPosX = this->GetPosX();
	int nPosY = this->GetPosY();

	CMsgAction msg;
	CMsgAction msgFar;
	msgFar.Create(this->GetID(), -1, -1, 0, actionTeamMemeberPos, this->GetMapID());
	IF_OK (msg.Create(this->GetID(), nPosX, nPosY, 0, actionTeamMemeberPos, this->GetMapID()))
	{
		int nTeamMembers = pTeam->GetMemberAmount();
		for (int i=0; i<nTeamMembers; i++)
		{
			CUser* pUser = pTeam->GetMember(i);
			if (pUser && pUser->GetID() != this->GetID())
				pUser->SendMsg(pUser->GetMapID() == this->GetMapID() ? &msg : &msgFar);
		}
	}
}

void CUser::SendShow(CUser* pTarget)
{
	CHECK(GetTeam());

	TeamMemberInfo	info;	memset(&info, 0, sizeof(info));
	for(int i = 0; i < GetTeam()->GetMemberAmount(); i++)
	{
		OBJID idMember = GetTeam()->GetMemberByIndex(i);
		CUser* pMember = UserManager()->GetUser(idMember);
		if(pMember)
		{
			info.id			= pMember->GetID();
			info.dwLookFace	= pMember->GetLookFace();
			info.usHp		= pMember->GetLife();
			info.usMaxHp	= pMember->GetMaxLife(1);
			strcpy(info.szName, pMember->GetName());
			info.usLevel		= pMember->GetLev();
			info.usProfession	= pMember->GetProfession();
			info.dwJoinTeamTime	= pMember->GetJoinTeamTime();
			info.usMana			= pMember->GetMana();
			info.usMaxMana		= pMember->GetMaxMana();
			info.ucNobilityRank	= pMember->GetNobilityRank();
			memset(info.szSynName, 0, sizeof(info.szSynName));
			OBJID idSyn = this->GetMasterSynID();
			if(idSyn)
			{
				CSyndicate* pSyn = SynManager()->QuerySyndicate(idSyn);
				IF_OK(pSyn)
					SafeCopy(info.szSynName, pSyn->GetStr(SYNDATA_NAME), _MAX_NAMESIZE);
			}

			CMsgTeamMember msg;
			IF_OK(msg.Create(_MSG_TEAMMEMBER_GETMEMBER, info))
				pTarget->SendMsg(&msg);
		}
		else
		{
			MapGroup(PID)->QueryIntraMsg()->ChangeTeam(CHANGETEAM_INFO, GetTeam()->GetID(), pTarget->GetID(), pTarget->GetSocketID());
		}
	}

	info.id			= pTarget->GetID();
	info.dwLookFace	= pTarget->GetLookFace();
	info.usHp		= pTarget->GetLife();
	info.usMaxHp	= pTarget->GetMaxLife(1);
	strcpy(info.szName, pTarget->GetName());
	info.usLevel		= pTarget->GetLev();
	info.usProfession	= pTarget->GetProfession();
	info.dwJoinTeamTime	= pTarget->GetJoinTeamTime();
	info.usMana			= pTarget->GetMana();
	info.usMaxMana		= pTarget->GetMaxMana();
	info.ucNobilityRank	= pTarget->GetNobilityRank();
	memset(info.szSynName, 0, sizeof(info.szSynName));
	OBJID idSyn = this->GetMasterSynID();
	if(idSyn)
	{
		CSyndicate* pSyn = SynManager()->QuerySyndicate(idSyn);
		IF_OK(pSyn)
			SafeCopy(info.szSynName, pSyn->GetStr(SYNDATA_NAME), _MAX_NAMESIZE);
	}

	CMsgTeamMember msg;
	if (msg.Create(_MSG_TEAMMEMBER_ADDMEMBER, info))
		GetTeam()->BroadcastTeamMsg(&msg, pTarget);
}

bool CUser::AddTeamMember(OBJID idUser)
{
	CHECKF(GetTeam());
	AddTeamStatus(2, false);
	GetTeam()->AddMemberOnly(idUser);
	return true;
}

bool CUser::DelTeamMember(OBJID idUser)
{
	CHECKF(GetTeam());

	if(idUser == GetID())
		this->ClrTeam();
	else
		GetTeam()->DelMemberOnly(idUser);
	return true;
}

bool CUser::DelTeam()
{
	this->ClrTeam();
	return true;
}

bool CUser::AddTeamMemberEx(DWORD dwData)
{
	return true;
}

bool CUser::DelTeamMemberEx(DWORD dwData)
{
	return true;
}

bool CUser::SendInfo(SOCKET_ID idSocket, OBJID idAgent)
{
	CHECKF(GetTeam());

	TeamMemberInfo	info;	memset(&info, 0, sizeof(info));
	info.id			= this->GetID();
	info.dwLookFace	= this->GetLookFace();
	info.usHp		= this->GetLife();
	info.usMaxHp	= this->GetMaxLife(1);
	strcpy(info.szName, this->GetName());
	info.usLevel		= this->GetLev();
	info.usProfession	= this->GetProfession();
	info.dwJoinTeamTime	= this->GetJoinTeamTime();
	info.usMana			= this->GetMana();
	info.usMaxMana		= this->GetMaxMana();
	info.ucNobilityRank	= this->GetNobilityRank();
	memset(info.szSynName, 0, sizeof(info.szSynName));
	OBJID idSyn = this->GetMasterSynID();
	if(idSyn)
	{
		CSyndicate* pSyn = SynManager()->QuerySyndicate(idSyn);
		IF_OK(pSyn)
			SafeCopy(info.szSynName, pSyn->GetStr(SYNDATA_NAME), _MAX_NAMESIZE);
	}

	CMsgTeamMember msg;
	if (msg.Create(_MSG_TEAMMEMBER_ADDMEMBER, info))
	{
		if(idSocket == SOCKET_NONE)
			MapGroup(PID)->QueryIntraMsg()->SendNpcMsg(idAgent, &msg);
		else
			MapGroup(PID)->QueryIntraMsg()->SendClientMsg(idSocket, &msg);
	}
	return true;
}

void CUser::AppendTeam(TeamInfoStruct* pInfo)
{
	m_pTeam = CTeam::CreateNew(m_idProcess, pInfo);
	CHECK(m_pTeam);
}

void CUser::SelectSearchTeam(OBJID idTeamLeader)
{
	CUser* pLeader = UserManager()->GetUser(idTeamLeader);
	if(!pLeader)
	{
		this->SendSysMsg("The team you chose has been disbanded.");
		return;
	}
	CTeam* pTeam = pLeader->GetTeam();
	if(!pTeam)
	{
		this->SendSysMsg("The team you chose has been disbanded.");
		return;
	}

	CUser* pTarget = pLeader;
	if(pTeam->GetLeader() != pLeader->GetID())
	{
		const int NAMEACT_SEARCH_TEAM_REMOVE = 204;
		CMsgName msg;
		IF_OK(msg.CreateHead(NAMEACT_SEARCH_TEAM_REMOVE, idTeamLeader))
			this->SendMsg(&msg);

		pTarget = UserManager()->GetUser(pTeam->GetLeader());
		if(pTarget->GetMapID() == this->GetMapID())
		{
			CTeamSearch search;
			IF_OK(search.Create(this))	{ TEAMSEARCH_INFO info; search.FillTeamInfo(pTeam, &info); search.AddTeam(info); search.SendTeamList(true); }
		}
	}
	if(pTarget->GetMapID() != this->GetMapID())
	{
		this->SendSysMsg("The target team's leader has left this map.");
		return;
	}
	pTeam->SendQueryTeamInfo(this);
	pTeam->SendQueryMemberList(this);
}
