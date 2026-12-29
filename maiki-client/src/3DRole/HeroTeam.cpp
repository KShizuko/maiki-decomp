#include "Hero.h"
#include "GamePlayerSet.h"
#include "Player.h"
#include "GameMsg.h"
#include "AllMsg.h"
#include "GameDataSet.h"
#include "MateInTeam.h"
#include "DefShare.h"

void CHero::TeamCreate()
{
	int nAmount = m_objTeam.GetMemberInfoAmount();
	if(nAmount != 0)
	{
		OBJID idHaveATeam = 100093;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idHaveATeam));
		return;
	}
	else
	{
		CMsgTeam msg;
		if(msg.Create(this->GetID(), _MSGTEAM_CREATE))
			msg.Send();
	}
}
void CHero::TeamApplyJion(OBJID idTarget)
{
	int nAmount = m_objTeam.GetMemberInfoAmount();
	if(nAmount != 0)
	{
		OBJID idLeaveTeamFirst = 100094;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idLeaveTeamFirst));
		return;
	}
	else
	{
		CPlayer* pPlayer = g_objPlayerSet.GetPlayer(idTarget, false);
		if(pPlayer && (pPlayer->GetF7C() & 4))
		{
			pPlayer->m_objEffect.Add("TeamForbid", false, 0, 0, false);
			pPlayer->Set11A0(::TimeGet() + 3000);
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(61183));
			return;
		}
		CMsgTeam msg;
		if(msg.Create(idTarget, _MSGTEAM_APPLYJOIN))
			msg.Send();
	}
}
void CHero::TeamLeave()
{
	int nAmount = m_objTeam.GetMemberInfoAmount();
	if(nAmount == 0)
	{
		const OBJID idTeamError = 100095;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idTeamError));
		return;
	}
	CMsgTeam msg;
	if(msg.Create(this->GetID(), _MSGTEAM_LEAVE))
		msg.Send();
}
void CHero::TeamAcceptInvite()
{
	int nAmount = m_objTeam.GetMemberInfoAmount();
	if(nAmount != 0)
	{
		OBJID idHaveATeam = 100093;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idHaveATeam));
		return;
	}
	else
	{
		CMsgTeam msg;
		if(msg.Create(m_objTeam.GetLastApplyID(), _MSGTEAM_ACCEPTINVITE))
			msg.Send();
	}
}
BOOL CHero::SetTeamInvite(OBJID idPlayer, UCHAR ucProfession, UCHAR ucData, DWORD dwData17F4, DWORD dwData17EC, UCHAR ucData17F0, const char* pszName)
{
	CPlayer* pPlayer = g_objPlayerSet.GetPlayer(idPlayer, false);
	if(pPlayer)
		pszName = pPlayer->GetName();
	else if(!pszName)
		pszName = "";
	strcpy(m_szTeamInviter, pszName);
	strcpy(m_szTeamInviterProfession, this->GetProfessionalName(ucProfession));
	m_dwData17EC = dwData17EC;
	m_dwData17E8 = ucData;
	m_ucData17F0 = ucData17F0;
	m_dwData17F4 = dwData17F4;
	return true;
}
void CHero::TeamInvite(OBJID idTarget)
{
	int nAmount = m_objTeam.GetMemberInfoAmount();
	if(nAmount == 0)
	{
		const OBJID idTeamError = 100097;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idTeamError));
		return;
	}
	TeamMemberInfo* pInfo = m_objTeam.GetMemberInfoByIndex(0);
	if(pInfo && pInfo->id != this->GetID())
	{
		const OBJID idTeamError = 100098;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idTeamError));
		return;
	}
	CMsgTeam msg;
	if(msg.Create(idTarget, _MSGTEAM_INVITE))
		msg.Send();
}
BOOL CHero::TeamSwapLeader(OBJID idMember)
{
	return m_objTeam.SwapLeader(idMember);
}
void CHero::TeamAction21(OBJID idMember)
{
	int nAmount = m_objTeam.GetMemberInfoAmount();
	if(nAmount == 0)
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(100097));
		return;
	}
	TeamMemberInfo* pInfo = m_objTeam.GetMemberInfoByIndex(0);
	if(pInfo && pInfo->id != this->GetID())
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(100098));
		return;
	}
	CMsgTeam msg;
	if(msg.Create(idMember, _MSGTEAM_ACTION21))
		msg.Send();
}
void CHero::TeamKickOut(OBJID idTarget)
{
	int nAmount = m_objTeam.GetMemberInfoAmount();
	if(nAmount == 0)
	{
		const OBJID idTeamError = 100097;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idTeamError));
		return;
	}
	TeamMemberInfo* pInfo = m_objTeam.GetMemberInfoByIndex(0);
	if(pInfo && pInfo->id != this->GetID())
	{
		const OBJID idTeamError = 100098;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idTeamError));
		return;
	}
	CMsgTeam msg;
	if(msg.Create(idTarget, _MSGTEAM_KICKOUT))
		msg.Send();
}
void CHero::TeamDismiss()
{
	int nAmount = m_objTeam.GetMemberInfoAmount();
	if(nAmount == 0)
	{
		const OBJID idTeamError = 100097;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idTeamError));
		return;
	}
	TeamMemberInfo* pInfo = m_objTeam.GetMemberInfoByIndex(0);
	if(pInfo && pInfo->id != this->GetID())
	{
		const OBJID idTeamError = 100098;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idTeamError));
		return;
	}
	CMsgTeam msg;
	if(msg.Create(this->GetID(), _MSGTEAM_DISMISS))
		msg.Send();
}
void CHero::TeamClose()
{
	int nAmount = m_objTeam.GetMemberInfoAmount();
	if(nAmount == 0)
	{
		const OBJID idTeamError = 100097;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idTeamError));
		return;
	}
	TeamMemberInfo* pInfo = m_objTeam.GetMemberInfoByIndex(0);
	if(pInfo && pInfo->id != this->GetID())
	{
		const OBJID idTeamError = 100098;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idTeamError));
		return;
	}
	CMsgTeam msg;
	if(msg.Create(this->GetID(), _MSGTEAM_CLOSETEAM))
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(100147));
		msg.Send();
	}
}
void CHero::TeamOpen()
{
	int nAmount = m_objTeam.GetMemberInfoAmount();
	if(nAmount == 0)
	{
		const OBJID idTeamError = 100097;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idTeamError));
		return;
	}
	TeamMemberInfo* pInfo = m_objTeam.GetMemberInfoByIndex(0);
	if(pInfo && pInfo->id != this->GetID())
	{
		const OBJID idTeamError = 100098;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idTeamError));
		return;
	}
	CMsgTeam msg;
	if(msg.Create(this->GetID(), _MSGTEAM_OPENTEAM))
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(100148));
		msg.Send();
	}
}
void CHero::TeamAgreeApply()
{
	int nAmount = m_objTeam.GetMemberInfoAmount();
	if(nAmount == 0)
	{
		const OBJID idTeamError = 100097;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idTeamError));
		return;
	}
	TeamMemberInfo* pInfo = m_objTeam.GetMemberInfoByIndex(0);
	if(pInfo && pInfo->id != this->GetID())
	{
		const OBJID idTeamError = 100098;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idTeamError));
		return;
	}
	CMsgTeam msg;
	if(msg.Create(m_objTeam.GetLastApplyID(), _MSGTEAM_AGREEJOIN))
		msg.Send();
}
void CHero::SetTeamData17C0(DWORD dwData)
{
	this->Ping(true);
	m_dwData17C0 = dwData;
}
void CHero::ClearTeamMember()
{
	g_objHero.QueryMateInTeam()->Reset();
	this->ClearTeamData();
	::PostCmd(CMD_NORMAL + 20, 4);
	m_bAutoInvite = 0;
	m_bAutoJoin = 0;
	m_objTeam.Destroy();
}
void CHero::SetTeamMemberHp(OBJID idMember, int nHp)
{
	TeamMemberInfo* pInfo = m_objTeam.GetMemberInfo(idMember);
	if(pInfo)
	{
		pInfo->dwHp = nHp;
	}
}
void CHero::SetTeamMemberMaxHp(OBJID idMember, int nMaxHp)
{
	TeamMemberInfo* pInfo = m_objTeam.GetMemberInfo(idMember);
	if(pInfo)
	{
		pInfo->dwMaxHp = nMaxHp;
	}
}
int CHero::GetTeamMemberAmount()
{
	return m_objTeam.GetMemberInfoAmount();
}
TeamMemberInfo* CHero::GetTeamMemberInfo(int nIndex)
{
	return m_objTeam.GetMemberInfoByIndex(nIndex);
}
BOOL CHero::SetTeamLastApply(OBJID idPlayer, const char* pszName)
{
	return m_objTeam.SetLastApplyID(idPlayer);
}
int CHero::FindTeamApply(OBJID id)
{
	return m_objTeam.FindApply(id);
}
void CHero::AddTeamMember(TeamMemberInfo* pInfo)
{
	if(pInfo)
	{
		m_objTeam.AddMember(pInfo);
		g_objHero.QueryMateInTeam()->AddMember(pInfo->id);
	}
}
void CHero::ClearTeamData()
{
	m_dwKoCount = 0;
	m_bData502C = 0;
	m_dwXp2Start = 0;
	m_dwXp2Time = 0;
	m_infoPlayer.dwUnknownStat = 0;
	m_byB94[0] = 0;
	m_objTeam.ClearApply();
	this->ReCallPetItem2();
}
void CHero::CloseTeam()
{
	g_objHero.QueryDefShare()->Reset();
	g_objHero.QueryMateInTeam()->Reset();
	m_objTeam.CloseTeam();
	TeamMemberInfo* pInfo = this->GetTeamMemberInfo(0);
	if(pInfo)
		g_objGameMsg.AddMsg(_TXTATR_SYSTEM, GameDataSetQuery()->GetStr(61186), pInfo->szName);
}
void CHero::OpenTeam()
{
	m_objTeam.OpenTeam();
	g_objHero.QueryMateInTeam()->CheckMate();
	TeamMemberInfo* pInfo = this->GetTeamMemberInfo(0);
	if(pInfo)
		g_objGameMsg.AddMsg(_TXTATR_SYSTEM, GameDataSetQuery()->GetStr(61187), pInfo->szName);
}
void CHero::DelTeamMember(OBJID id)
{
	g_objHero.QueryMateInTeam()->DelMember(id);
	m_objTeam.DelMember(id);
}
char* CHero::GetTeamApplyerName()
{
	return m_objTeam.GetLastApplyName();
}
void CHero::SetAutoJoin(BOOL bOn)
{
	m_bAutoJoin = (BYTE)bOn;
	int nAction;
	OBJID idStr;
	if((BYTE)bOn == 0)
	{
		nAction = _MSGTEAM_AUTOJOINOFF;
		idStr = 61189;
	}
	else
	{
		m_tmAutoJoin = 0;
		nAction = _MSGTEAM_AUTOJOINON;
		idStr = 61188;
	}
	g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idStr));
	CMsgTeam msg;
	if(msg.Create(this->GetID(), nAction))
		msg.Send();
}
void CHero::SetAutoAccept(BOOL bOn)
{
	m_bAutoInvite = (BYTE)bOn;
	int nAction;
	OBJID idStr;
	if((BYTE)bOn == 0)
	{
		nAction = _MSGTEAM_AUTOACCEPTOFF;
		idStr = 61191;
	}
	else
	{
		nAction = _MSGTEAM_AUTOACCEPTON;
		idStr = 61190;
	}
	g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idStr));
	CMsgTeam msg;
	if(msg.Create(this->GetID(), nAction))
		msg.Send();
}
BOOL CHero::IsTeamMember(char* pszPlayer)
{
	if(!pszPlayer)
		return false;

	int nAmount = m_objTeam.GetMemberInfoAmount();
	for(int i = 0; i < nAmount; i ++)
	{
		TeamMemberInfo* pInfo = m_objTeam.GetMemberInfoByIndex(i);
		if(pInfo && strcmp(pInfo->szName, pszPlayer) == 0)
			return true;
	}
	return false;
}
BOOL CHero::IsTeamMember(OBJID idPlayer)
{
	if(m_objTeam.GetMemberInfo(idPlayer))
		return true;
	return false;
}
TeamMemberInfo* CHero::GetTeamMemberInfoByID(OBJID idMember)
{
	return m_objTeam.GetMemberInfo(idMember);
}
void CHero::SetTeamDataE4(DWORD dwData, UCHAR ucData)
{
	m_objTeam.m_dwDataE4 = dwData;
	m_ucData17C4 = ucData;
	::PostCmd(CMD_NORMAL + 175, ucData * 100 + 70);
}
BOOL CHero::IsTeamLeader()
{
	int nAmount = m_objTeam.GetMemberInfoAmount();
	if(nAmount <= 0)
		return false;
	TeamMemberInfo* pInfo = m_objTeam.GetMemberInfoByIndex(0);
	if(pInfo && (pInfo->id == this->GetID()))
	{
		return true;
	}
	return false;
}
void CHero::SetTeamMemberFace(OBJID idMember, int nFace)
{
	TeamMemberInfo* pInfo = m_objTeam.GetMemberInfo(idMember);
	if(pInfo)
	{
		pInfo->dwFace = nFace;
		::PostCmd(CMD_FLASH_TEAM_FACE);
	}
}
void CHero::SetTeamMoneyAccess(BOOL bAccess)
{
	if(!this->IsTeamLeader())
		return;

	int nAction;
	if(bAccess)
	{
		nAction = _MSGTEAM_OPENMONEYACCESS;
		const OBJID idMsg = 100149;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idMsg));
	}
	else
	{
		nAction = _MSGTEAM_CLOSEMONEYACCESS;
		const OBJID idMsg = 100150;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idMsg));
	}
	CMsgTeam msg;
	if(msg.Create(this->GetID(), nAction))
		msg.Send();
}
void CHero::SetTeamAccess17(BOOL bOn)
{
	if(!this->IsTeamLeader())
		return;

	int nAction;
	if(bOn)
	{
		nAction = _MSGTEAM_OPENACCESS18;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(61192));
	}
	else
	{
		nAction = _MSGTEAM_CLOSEACCESS17;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(61193));
	}
	CMsgTeam msg;
	if(msg.Create(this->GetID(), nAction))
		msg.Send();
}
void CHero::SetTeamItemAccess(BOOL bAccess)
{
	if(!this->IsTeamLeader())
		return;

	int nAction;
	if(bAccess)
	{
		nAction = _MSGTEAM_OPENITEMACCESS;
		const OBJID idMsg = 61194;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idMsg));
	}
	else
	{
		nAction = _MSGTEAM_CLOSEITEMACCESS;
		const OBJID idMsg = 61195;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idMsg));
	}
	CMsgTeam msg;
	if(msg.Create(this->GetID(), nAction))
		msg.Send();
}
void CHero::SetTeamAccess19(BOOL bOn)
{
	if(!this->IsTeamLeader())
		return;

	int nAction;
	if(bOn)
	{
		nAction = _MSGTEAM_OPENACCESS20;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(100151));
	}
	else
	{
		nAction = _MSGTEAM_CLOSEACCESS19;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(100152));
	}
	CMsgTeam msg;
	if(msg.Create(this->GetID(), nAction))
		msg.Send();
}
void CHero::SetTeamGemAccess(BOOL bAccess)
{
	if(!this->IsTeamLeader())
		return;

	int nAction;
	if(bAccess)
	{
		nAction = _MSGTEAM_OPENGEMACCESS;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(100158));
	}
	else
	{
		nAction = _MSGTEAM_CLOSEGEMACCESS;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(100159));
	}
	CMsgTeam msg;
	if(msg.Create(this->GetID(), nAction))
		msg.Send();
}
void CHero::SendAction2561(DWORD dwData)
{
	CMsgAction msg;
	if(msg.Create(this->GetID(), 0, 0, 0, actionQueryTeamMember, dwData))
	{
		msg.Send();
		m_dwData17F8 = dwData;
	}
}
