#include "allmsg.h"
#include "Team.h"
#include "mapgroup.h"
#include "User.h"
#include "UserManager.h"
#include "TeamShape.h"
#include "MsgTeam.h"
#include "MsgTeamXP.h"
#include "MsgTeamMemberInfo.h"
#include "MsgMagicInfo.h"
#include "MsgTeamPos.h"
#include "MsgTeamMember.h"
#include "MsgDataArray.h"
#include "Magic.h"
#include "MagicFieldMgr.h"
#include "UserEudPackage.h"
#include "Eudemon.h"
#include "FamilyAttr.h"
#include "Family.h"
#include "CombineRole.h"
#include "GameMap.h"

#define GUIDING_TIME  60*60

MYHEAP_IMPLEMENTATION(CTeam,s_heap)
static CTeamShapeSet	s_setTeamShape5;
static CTeamShapeSet	s_setTeamShape2;
static CTeamShapeSet	s_setTeamShape4;
extern const POINT	g_ptTeamShape0[MAX_DIR] = { {0,0}, {0,0}, {0,0}, {0,0}, {0,0}, {0,0}, {0,0}, {0,0} };
extern const POINT	g_ptTeamShape1[MAX_DIR] = { {-1,-2}, {0,-2}, {2,-1}, {2,0}, {1,2}, {0,2}, {-2,1}, {-2,0} };
extern const POINT	g_ptTeamShape2[MAX_DIR] = { {1,-2}, {2,0}, {2,1}, {0,2}, {-1,2}, {-2,0}, {-2,-1}, {0,-2} };
extern const POINT	g_ptTeamShape3[MAX_DIR] = { {-1,-4}, {2,-3}, {4,-1}, {3,2}, {1,4}, {-2,3}, {-4,1}, {-3,-2} };
extern const POINT	g_ptTeamShape4[MAX_DIR] = { {1,-4}, {3,-2}, {4,1}, {2,0}, {-1,4}, {-3,2}, {-4,-1}, {-2,-3} };
extern const POINT	g_ptTeamShape5[MAX_DIR] = { {0,-2}, {2,-2}, {2,0}, {2,2}, {-2,0}, {-2,2}, {0,-2}, {-2,-2} };
extern const POINT	g_ptTeamShape6[MAX_DIR] = { {0,-3}, {2,-2}, {3,0}, {2,2}, {0,3}, {-2,2}, {-3,0}, {-2,-2} };

int		CTeam::m_nTeamXPMagicType	= 0;
char	CTeam::m_szTeamXPMagicName[16];
#include "GameConfig.h"
#include "TutorDataSet.h"
#include <stdlib.h>
bool CTeam::InitTeamXP(PROCESS_ID idProcess)
{
	m_nTeamXPMagicType	= 0;
	memset(m_szTeamXPMagicName, 0, sizeof(m_szTeamXPMagicName));
	CHECKF(CMapGroup::IsValidMapGroupProcessID(idProcess));
	int nDeadLoop = 0;
	for(int i = 0; i < MagicTypeSet()->GetAmount(); i++)
	{
		DEAD_LOOP_BREAK(nDeadLoop, 10000)
		CMagicTypeData* pType = MagicTypeSet()->GetObjByIndex(i);
		if(pType && pType->GetInt(MAGICTYPEDATA_USE_XP) == 3)
		{
			m_nTeamXPMagicType	= pType->GetInt(MAGICTYPEDATA_TYPE);
			SafeCopy(m_szTeamXPMagicName, pType->GetStr(MAGICTYPEDATA_NAME), 16);
			break;
		}
	}

	CTeamShape	shape;
	memset(&shape, 0, sizeof(CTeamShape));
	s_setTeamShape5.m_usMaxAmount	= 5;
	shape.Create(g_ptTeamShape0, MAX_DIR);
	s_setTeamShape5.Add(shape);
	shape.Create(g_ptTeamShape1, MAX_DIR);
	s_setTeamShape5.Add(shape);
	shape.Create(g_ptTeamShape2, MAX_DIR);
	s_setTeamShape5.Add(shape);
	shape.Create(g_ptTeamShape3, MAX_DIR);
	s_setTeamShape5.Add(shape);
	shape.Create(g_ptTeamShape4, MAX_DIR);
	s_setTeamShape5.Add(shape);

	s_setTeamShape2.m_usMaxAmount	= 2;
	shape.Create(g_ptTeamShape0, MAX_DIR);
	s_setTeamShape2.Add(shape);
	shape.Create(g_ptTeamShape5, MAX_DIR);
	s_setTeamShape2.Add(shape);

	s_setTeamShape4.m_usMaxAmount	= 4;
	shape.Create(g_ptTeamShape0, MAX_DIR);
	s_setTeamShape4.Add(shape);
	shape.Create(g_ptTeamShape1, MAX_DIR);
	s_setTeamShape4.Add(shape);
	shape.Create(g_ptTeamShape2, MAX_DIR);
	s_setTeamShape4.Add(shape);
	shape.Create(g_ptTeamShape6, MAX_DIR);
	s_setTeamShape4.Add(shape);
	return true;
}

CTeam::CTeam(PROCESS_ID idProcess)
{
	m_idProcess	= idProcess;
	this->m_tGuidingTime.Startup(GUIDING_TIME);
	m_i64XpShareExpTotal		= 0;
	m_nTeamXPUseCount			= 0;
	m_nTeamXPLevel				= 0;
	m_nTeamXPNewLevel			= 0;
	m_nTeamXPUseLevel			= 1;
	m_nChangMapCounts			= 0;
	m_nTeamXPKillMonsterAmount	= 0;
	m_nMsgTeamXpStampTimes		= 0;
}

CTeam::~CTeam()
{

}

void CTeam::OnMemberLogout(OBJID idMember)
{
	this->DelMemberOnly(idMember);
	if(this->GetMemberAmount() == 0)
	{
		UserManager()->DelTeam(this);
		this->ReleaseByOwner();
	}
}

int CTeam::GetTeamXPMemberIndex(OBJID idUser)
{
	int nDeadLoop = 0;
	for(int i = 0; i < m_TeamShapeSetIdUser.size(); i++)
	{
		DEAD_LOOP_BREAK(nDeadLoop, MAX_TEAM_XP_MEMBER_AMOUNT)
		if(m_TeamShapeSetIdUser[i] == idUser)
			return i;
	}
	return -1;
}
bool CTeam::CheckTeamXPMemberPos(OBJID idUser, int nDir, int nPosX, int nPosY)
{
	CUser* pLeader = UserManager()->GetUser(this->GetLeader());
	CHECKF(pLeader);

	switch(this->GetTeamXPMemberAmount())
	{
	case 2:
		{
			int nIndex = this->GetTeamXPMemberIndex(idUser);
			if(nIndex < 0)
				return false;
			return s_setTeamShape2.CheckPos(pLeader, nDir, nPosX, nPosY, nIndex);
		}
	case 4:
		{
			int nIndex = this->GetTeamXPMemberIndex(idUser);
			if(nIndex < 0)
				return false;
			return s_setTeamShape4.CheckPos(pLeader, nDir, nPosX, nPosY, nIndex);
		}
	default:
		{
			int nIndex = this->GetTeamXPMemberIndex(idUser);
			if(nIndex < 0)
				return false;
			return s_setTeamShape5.CheckPos(pLeader, nDir, nPosX, nPosY, nIndex);
		}
	}
}

CTeam* CTeam::CreateNew(PROCESS_ID idProcess, OBJID m_idTeam, OBJID idLeader)
{
	CTeam* pTeam	= new CTeam(idProcess);
	if (!pTeam)
		return NULL;

	if (!pTeam->Create(idLeader))
	{
		delete pTeam;
		return NULL;
	}

	pTeam->m_id = m_idTeam;
	return pTeam;
}

CTeam* CTeam::CreateNew(PROCESS_ID idProcess, TeamInfoStruct* pInfo)
{
	CTeam* pTeam	= new CTeam(idProcess);
	IF_NOT(pTeam)
		return NULL;

	IF_NOT(pTeam->Create(pInfo->idLeader))
	{
		delete pTeam;
		return NULL;
	}

	pTeam->m_id = pInfo->id;

	for(int i = 0; i < _MAX_TEAMAMOUNT; i++)
	{
		if(pInfo->setMember[i] != ID_NONE && pInfo->setMember[i] != pInfo->idLeader)
			pTeam->AddMemberOnly(pInfo->setMember[i]);
	}

	pTeam->m_bCloseMoney	= pInfo->bCloseMoney;
	pTeam->m_bCloseItem		= pInfo->bCloseItem;
	pTeam->m_bCloseEudemonAccess	= pInfo->bCloseEudemonAccess;
	pTeam->m_bCloseEquipAccess		= pInfo->bCloseEquipAccess;
	pTeam->m_bCloseAutoInvite		= pInfo->bCloseAutoInvite;

	return pTeam;
}

bool CTeam::Create(OBJID idLeader)
{
	this->Init();
	CUser* pLeader	= UserManager()->GetUser(idLeader);
	CHECKF(pLeader);
	m_idLeader	= idLeader;
	this->AddMemberOnly(idLeader);

	MK_DEFENCE_INFO* pXpInfo = pLeader->QueryDefenceInfo();
	pXpInfo->bBurstEnd = false;	pXpInfo->bXpFull = false;	pXpInfo->bXpWait = false;	pXpInfo->bActive = false;
	pXpInfo->dwPhysicalSwitch = 0;	pXpInfo->nMagicDefence = 0;	pXpInfo->nDefence = 0;
	pXpInfo->idBattleSource = 0;	pXpInfo->nOfferBattle = 0;	pXpInfo->nBattle = 0;
	m_tCreate	= time(NULL);
	pLeader->SetJoinTeamTime(m_tCreate);
	pLeader->SetStatus(STATUS_TEAMLEADER, true);
	pLeader->AddTeamStatus(1, false);
	pLeader->SetTeamMemberAmount(this->GetMemberAmount(), true);
	m_nTeamXPLevel				= 0;
	m_nTeamXPNewLevel			= 0;
	m_nTeamXPUseCount			= 0;
	m_nTeamXPUseLevel			= 1;
	m_nChangMapCounts			= 0;
	m_nTeamXPKillMonsterAmount	= 0;
	m_nMsgTeamXpStampTimes		= 0;
	m_tSendTeamPos.Startup(3);
	m_tXpShare.Startup(5);
	return true;
}

bool CTeam::AddMember(OBJID idMember, bool bForce)
{
	if (!bForce && m_fClosed)
		return false;

	if (this->GetMemberAmount() >= _MAX_TEAMAMOUNT)
		return false;

	if (this->IsTeamMember(idMember))
		return false;

	CUser* pMember = UserManager()->GetUser(idMember);
	if (!pMember)
		return false;

	pMember->AddTeamStatus(2, false);
	pMember->SetJoinTeamTime(time(NULL));
	pMember->SetTeamShareExp(0, true);
	pMember->SetTeam(this);
	m_setIdUser.push_back(idMember);
	m_setMember.AddObj(pMember);

	CUser* pLeader = UserManager()->GetUser(this->GetLeader());
	if (pLeader)
		pLeader->SetTeamMemberAmount(this->GetMemberAmount(), true);
	this->JoinShareXp(idMember);
	return true;
}

bool CTeam::DelMember(OBJID idMember, bool bQuiet)
{
	CUser* pMember = UserManager()->GetUser(idMember);
	if (pMember)
	{
		pMember->DelTeamStatus(2, false);
		MK_DEFENCE_INFO* pXpInfo = pMember->QueryDefenceInfo();
		pXpInfo->bBurstEnd = false;	pXpInfo->bXpFull = false;	pXpInfo->bXpWait = false;	pXpInfo->bActive = false;
		pXpInfo->dwPhysicalSwitch = 0;	pXpInfo->nMagicDefence = 0;	pXpInfo->nDefence = 0;
		pXpInfo->idBattleSource = 0;	pXpInfo->nOfferBattle = 0;	pXpInfo->nBattle = 0;
		pMember->ClsXpVal(true);
		pMember->DetachStatus(STATUS_XPFULL);
	}
	this->DelMemberOnly(idMember);
	if (!bQuiet)
	{
		CUser* pLeader = UserManager()->GetUser(this->GetLeader());
		if (pLeader)
			pLeader->SetTeamMemberAmount(this->GetMemberAmount(), true);
	}
	return true;
}

bool CTeam::Dismiss(OBJID idLeader)
{
	this->ResetXpShareExpTotal();
	CUser* pLeader = UserManager()->GetUser(idLeader);
	if (pLeader)
	{
		pLeader->DelTeamStatus(1, false);
		pLeader->SetTeamMemberAmount(0, true);
		MK_DEFENCE_INFO* pXpInfo = pLeader->QueryDefenceInfo();
		pXpInfo->bBurstEnd = false;	pXpInfo->bXpFull = false;	pXpInfo->bXpWait = false;	pXpInfo->bActive = false;
		pXpInfo->dwPhysicalSwitch = 0;	pXpInfo->nMagicDefence = 0;	pXpInfo->nDefence = 0;
		pXpInfo->idBattleSource = 0;	pXpInfo->nOfferBattle = 0;	pXpInfo->nBattle = 0;
		pLeader->ClsXpVal(true);
		pLeader->DetachStatus(STATUS_XPFULL);
	}

	int nSize = this->GetMemberAmount();
	if (nSize > 1)
	{
		if (pLeader)
			pLeader->AddTeamStatus(2, false);
		OBJID idNewLeader = ID_NONE;
		for(int i = 0; i < m_setIdUser.size(); i++)
		{
			if(m_setIdUser[i] != idLeader)
			{
				idNewLeader = m_setIdUser[i];
				break;
			}
		}
		this->ChangeLeader(idNewLeader);
		return false;
	}
	for (int i=nSize-1; i>=0; i--)
	{
		CUser* pPlayer	= UserManager()->GetUser(m_setIdUser[i]);
		if (pPlayer)
		{
			IF_OK(pPlayer->GetTeam())
			{
				if(pPlayer->GetID() != idLeader)
					pPlayer->ClrTeam();
			}
		}
	}
	return true;
}

OBJID CTeam::GetMemberByIndex(int nIndex)
{
	if (nIndex >= m_setIdUser.size() || nIndex < 0)
		return ID_NONE;

	return m_setIdUser[nIndex];
}

void CTeam::Destroy()
{
	this->Init();
}

void CTeam::Init()
{
	m_setIdUser.clear();
	m_fClosed			= false;
	m_bCloseMoney		= true;
	m_bCloseItem		= true;
	m_bCloseGemAccess	= true;
	m_bCloseEudemonAccess	= true;
	m_bCloseEquipAccess		= true;
	m_bCloseAutoInvite		= true;
	m_idLeader			= ID_NONE;
	m_nTeamXPPercent	= 0;
	m_tTeamXPHold.Clear();
	m_tTeamXPStep.Startup(6);
	m_nTeamXPLevel		= 0;
	m_nTeamXPNewLevel	= 0;
	m_nTeamXPPercent	= 1;
	m_nTeamXPUseLevel	= 1;
	m_nChangMapCounts	= 0;
	m_nTeamXPKillMonsterAmount	= 0;
	m_TeamShapeSetIdUser.clear();
	m_nMsgTeamXpStampTimes	= 0;
	m_bNearLeader		= true;
}

void CTeam::ChangeLeader(OBJID idNewLeader)
{
	OBJID idOldLeader = m_idLeader;
	if (UserManager()->GetUser(idOldLeader))
	{
		CMsgTeam msg;
		IF_OK(msg.Create(idOldLeader, _MSGTEAM_LEADERLEAVE))
			this->BroadcastTeamMsg(&msg, NULL);
		this->DelMember(idOldLeader, true);
		m_idLeader	= idNewLeader;
	}

	CUser* pNewLeader = UserManager()->GetUser(idNewLeader);
	IF_OK(pNewLeader)
	{
		pNewLeader->DelTeamStatus(2, false);
		pNewLeader->AddTeamStatus(1, false);
		pNewLeader->SetTeamMemberAmount(this->GetMemberAmount(), true);
		pNewLeader->SetStatus(STATUS_TEAMLEADER, true);
	}
}

void CTeam::SetLeader(OBJID idLeader)
{
	if (m_idLeader == ID_NONE)
		m_idLeader	= idLeader;
}

void CTeam::BroadcastTeamMsg(CNetMsg* pMsg, CUser* pSender )
{
	CHECK(pMsg);

	for (int i=0; i<this->GetMemberAmount(); i++)
	{
		CUser* pUser	= this->GetMember(i);
		if (pUser && pUser != pSender)
			pUser->SendMsg(pMsg);
	}
}

void CTeam::BroadcastTeamMsgInLeaderMap(CNetMsg* pMsg, CUser* pExclude)
{
	if (!pMsg)
		return;

	CUser* pLeader = UserManager()->GetUser(this->GetLeader());
	CHECK(pLeader);
	for (int i=0; i<this->GetMemberAmount(); i++)
	{
		CUser* pUser = UserManager()->GetUser(this->GetMemberByIndex(i));
		if (pUser && pUser != pExclude && pUser->GetMapID() == pLeader->GetMapID())
			pUser->SendMsg(pMsg);
	}
}

void CTeam::BroadcastTeamXPMsg(CNetMsg* pMsg, CUser* pExclude)
{
	if (!pMsg)
		return;

	for (int i=0; i<this->GetTeamXPMemberAmount(); i++)
	{
		CUser* pUser = UserManager()->GetUser(this->GetTeamXPMemberByIndex(i));
		if (pUser && pUser != pExclude)
			pUser->SendMsg(pMsg);
	}
}

void CTeam::BroadcastTeamXPSysMsg(LPCTSTR szMsg, CUser* pExclude)
{
	if (!szMsg)
		return;

	for (int i=0; i<this->GetTeamXPMemberAmount(); i++)
	{
		CUser* pUser = UserManager()->GetUser(this->GetTeamXPMemberByIndex(i));
		if (pUser && pUser != pExclude)
			pUser->SendSysMsg(szMsg);
	}
}

void CTeam::BroadcastTeamSysMsg(CUser* pExclude, LPCTSTR szFormat, ...)
{
	char szMsg[1024];
	va_list	args;
	va_start(args, szFormat);
	vsprintf(szMsg, szFormat, args);
	va_end(args);

	for (int i=0; i<this->GetMemberAmount(); i++)
	{
		CUser* pUser = UserManager()->GetUser(this->GetMemberByIndex(i));
		if (pUser && pUser != pExclude)
		{
			CMsgTalk msg;
			if (msg.Create(SYSTEM_NAME, pUser->GetName(), szMsg, NULL, 0xff0000, _TXTATR_SYSTEM))
				pUser->SendMsg(&msg);
		}
	}
}

void CTeam::Open()
{
	m_fClosed	= false;
	CUser* pLeader = UserManager()->GetUser(this->GetLeader());
	CMsgTeam msg;
	IF_OK(msg.Create(this->GetLeader(), _MSGTEAM_OPENTEAM))
		this->BroadcastTeamMsg(&msg, pLeader);
}

void CTeam::Close()
{
	m_fClosed	= true;
	CUser* pLeader = UserManager()->GetUser(this->GetLeader());
	CMsgTeam msg;
	IF_OK(msg.Create(this->GetLeader(), _MSGTEAM_CLOSETEAM))
		this->BroadcastTeamMsg(&msg, pLeader);
}

void CTeam::OpenMoney()
{
	m_bCloseMoney	= false;
	CUser* pLeader = UserManager()->GetUser(this->GetLeader());
	CMsgTeam msg;
	IF_OK(msg.Create(this->GetLeader(), _MSGTEAM_OPENMONEYACCESS))
		this->BroadcastTeamMsg(&msg, pLeader);
}

void CTeam::CloseMoney()
{
	m_bCloseMoney	= true;
	CUser* pLeader = UserManager()->GetUser(this->GetLeader());
	CMsgTeam msg;
	IF_OK(msg.Create(this->GetLeader(), _MSGTEAM_CLOSEMONEYACCESS))
		this->BroadcastTeamMsg(&msg, pLeader);
}

void CTeam::OpenItem()
{
	m_bCloseItem	= false;
	CUser* pLeader = UserManager()->GetUser(this->GetLeader());
	CMsgTeam msg;
	IF_OK(msg.Create(this->GetLeader(), _MSGTEAM_OPENITEMACCESS))
		this->BroadcastTeamMsg(&msg, pLeader);
}

void CTeam::CloseItem()
{
	m_bCloseItem	= true;
	CUser* pLeader = UserManager()->GetUser(this->GetLeader());
	CMsgTeam msg;
	IF_OK(msg.Create(this->GetLeader(), _MSGTEAM_CLOSEITEMACCESS))
		this->BroadcastTeamMsg(&msg, pLeader);
}

void CTeam::OpenGemAccess()
{
	m_bCloseGemAccess	= false;
	CUser* pLeader = UserManager()->GetUser(this->GetLeader());
	CMsgTeam msg;
	IF_OK(msg.Create(this->GetLeader(), _MSGTEAM_OPENGEMACCESS))
		this->BroadcastTeamMsg(&msg, pLeader);
}

void CTeam::CloseGemAccess()
{
	m_bCloseGemAccess	= true;
	CUser* pLeader = UserManager()->GetUser(this->GetLeader());
	CMsgTeam msg;
	IF_OK(msg.Create(this->GetLeader(), _MSGTEAM_CLOSEGEMACCESS))
		this->BroadcastTeamMsg(&msg, pLeader);
}

bool CTeam::IsTeamWithNewbie(OBJID idKiller, IRole* pTarget)
{
	CHECKF (pTarget);

	bool bNewbieBonus = false;
	int nMonsterLev = pTarget->GetLev();
	for (int i=0; i<this->GetMemberAmount(); i++)
	{
		CUser* pUser = UserManager()->GetUser(this->GetMemberByIndex(i));
		if (pUser)
		{
			if (!pUser->IsAlive())
				continue;

			if (pUser->GetMapID() != pTarget->GetMap()->GetID())
				continue;

			if (abs(pUser->GetPosX()-pTarget->GetPosX()) > _RANGE_EXPSHARE ||
					abs(pUser->GetPosY()-pTarget->GetPosY()) > _RANGE_EXPSHARE)
				continue;

			if (pUser->GetLev()+20 < nMonsterLev)
			{
				bNewbieBonus = true;
				break;
			}
		}
	}

	return bNewbieBonus;
}

bool CTeam::IsTeamWithTutor(OBJID idKiller, IRole* pTarget)
{
	CHECKF (pTarget);

	bool bWithTutor = false;
	for (int i=0; i<this->GetMemberAmount(); i++)
	{
		CUser* pUser = UserManager()->GetUser(this->GetMemberByIndex(i));
		if (pUser)
		{
			if (!pUser->IsAlive())
				continue;

			if (pUser->GetMapID() != pTarget->GetMap()->GetID())
				continue;

			if (abs(pUser->GetPosX()-pTarget->GetPosX()) > _RANGE_EXPSHARE ||
					abs(pUser->GetPosY()-pTarget->GetPosY()) > _RANGE_EXPSHARE)
				continue;

			if (pUser->GetStudent(idKiller))
			{
				bWithTutor = true;
				break;
			}
		}
	}

	return bWithTutor;
}

bool CTeam::IsTeamXPMember(OBJID idUser)
{
	IF_NOT(GetMemberAmount()>=GetTeamXPMemberAmount())
		return false;
	CUser* pTeamLeader = UserManager()->GetUser(m_idLeader);
	CHECKF(pTeamLeader);
	int nDeadLoop = 0;
	for(int i = 0; i < m_TeamShapeSetIdUser.size(); i++)
	{
		DEAD_LOOP_BREAK(nDeadLoop, MAX_TEAM_XP_MEMBER_AMOUNT)
		if(m_TeamShapeSetIdUser[i] == idUser)
			return true;
	}
	return false;
}

void CTeam::BroadcastMemberLife(CUser* pMember, bool bMaxLife)
{
	if (!pMember)
		return;

	for (int i=0; i<this->GetMemberAmount(); i++)
	{
		CUser* pUser	= this->GetMember(i);
		if (pUser && pUser->GetID() != pMember->GetID())
		{
			CMsgUserAttrib msg;
			if (msg.Create(pMember->GetID(), _USERATTRIB_LIFE, pMember->GetLife()))
			{
				if(bMaxLife)
					msg.Append(_USERATTRIB_MAXLIFE, pMember->GetMaxLife(1));

				pUser->SendMsg(&msg);
			}
		}
	}
}

void CTeam::BroadcastMemberMana(CUser* pMember, bool bMaxMana)
{
	if (!pMember)
		return;

	for (int i=0; i<this->GetMemberAmount(); i++)
	{
		CUser* pUser	= UserManager()->GetUser(this->GetMemberByIndex(i));
		if (pUser && pUser->GetID() != pMember->GetID())
		{
			CMsgUserAttrib msg;
			if (msg.Create(pMember->GetID(), _USERATTRIB_MANA, pMember->GetMana()))
			{
				if(bMaxMana)
					msg.Append(_USERATTRIB_MAXMANA, pMember->GetMaxMana());

				pUser->SendMsg(&msg);
			}
		}
	}
}

void CTeam::BroadcastMemberPos(CUser* pMember)
{
	if (!pMember)
		return;

	CUser* pLeader = UserManager()->GetUser(this->GetLeader());
	for (int i=0; i<this->GetMemberAmount(); i++)
	{
		CUser* pUser	= UserManager()->GetUser(this->GetMemberByIndex(i));
		if (pUser && pUser->GetID() != pMember->GetID() && pUser->GetMapID() == pMember->GetMapID())
		{
			CMsgTeamMemberInfo msg;
			if (msg.Create(5, pMember->GetID(), pMember->GetPosX(), pMember->GetPosY()))
				pUser->SendMsg(&msg);
		}
	}
}

void CTeam::BroadcastMemberLev(CUser* pMember)
{
	if (!pMember)
		return;

	CUser* pLeader = UserManager()->GetUser(this->GetLeader());
	for (int i=0; i<this->GetMemberAmount(); i++)
	{
		CUser* pUser	= UserManager()->GetUser(this->GetMemberByIndex(i));
		if (pUser)
		{
			CMsgTeamMemberInfo msg;
			if (msg.Create(6, pMember->GetID(), pMember->GetLev()))
				pUser->SendMsg(&msg);
		}
	}
}

bool CTeam::IsTeamMember(OBJID idMember)
{
	for(int i = 0; i < GetMemberAmount(); i++)
	{
		if(GetMemberByIndex(i) == idMember)
			return true;
	}

	return false;
}

void CTeam::GetInfo(TeamInfoStruct* pInfo)
{
	memset(pInfo, 0, sizeof(TeamInfoStruct));
	pInfo->id		= m_id;
	pInfo->idLeader	= m_idLeader;
	for(int i = 0; i < m_setIdUser.size() && i < _MAX_TEAMAMOUNT; i++)
	{
		pInfo->setMember[i]	= m_setIdUser[i];
	}
	pInfo->bCloseMoney	= m_bCloseMoney;
	pInfo->bCloseItem	= m_bCloseItem;
	pInfo->bCloseEudemonAccess	= m_bCloseEudemonAccess;
	pInfo->bCloseEquipAccess	= m_bCloseEquipAccess;
	pInfo->bCloseAutoInvite		= m_bCloseAutoInvite;
}

void CTeam::AddMemberOnly		(OBJID idMember)
{
	CUser* pUser = UserManager()->GetUser(idMember);
	CHECK(pUser);
	m_setIdUser.push_back(idMember);
	m_setMember.AddObj(pUser);
}

void CTeam::DelMemberOnly		(OBJID idMember)
{
	USERIDSET::iterator iter = find(m_setIdUser.begin(), m_setIdUser.end(), idMember);
	if(iter != m_setIdUser.end())
		m_setIdUser.erase(iter);
	m_setMember.DelObj(idMember);
	CUser* pUser = UserManager()->GetUser(idMember);
	if(pUser)
		MgcFieldMgr()->DelFieldByUser(pUser, 6, NULL);
}

void CTeam::AttachMemberStatus(int nStatus, int nPower, int nSecs, int nTimes, OBJID idExclude)
{
	CUser* pLeader = UserManager()->GetUser(this->GetLeader());
	if (!pLeader || !pLeader->IsAlive())
		return ;

	for (int i=0; i<this->GetMemberAmount(); i++)
	{
		CUser*	pUser = UserManager()->GetUser(this->GetMemberByIndex(i));
		if (pUser)
		{
			for (int i=0; i<pUser->GetEudemonAmount(); i++)
			{
				CEudemon* pEudemon = pUser->QueryEudemonByIndex(i);
				if (pEudemon
					&& pEudemon->GetMap()->GetID() == pLeader->GetMapID()
					&& pEudemon->GetDistance(pLeader->QueryMapThing()) <= _RANGE_TEAM_STATUS)
				{
					if (!pEudemon->QueryStatus(nStatus))
						pEudemon->AttachStatus(nStatus, nPower, nSecs, nTimes, 0, 0, 0);
				}
			}
			if (pUser->GetID() != idExclude)
			{
				if (pUser->IsAlive()
					&& pUser->GetMapID() == pLeader->GetMapID()
					&& pUser->GetDistance(pLeader->QueryMapThing()) <= _RANGE_TEAM_STATUS)
				{
					if (!pUser->QueryStatus(nStatus))
						pUser->AttachStatus(nStatus, nPower, nSecs, nTimes, 0, 0, 0);
				}
			}
		}
	}
}
void CTeam::AdjustMemberStatus(int nOldAmount, int nNewAmount)
{
	USERIDSET::iterator it=m_setIdUser.begin();
	for (; it!=m_setIdUser.end(); it++)
	{
		CUser* pUser = UserManager()->GetUser(*it);
		if (pUser)
		{
			if (pUser->QueryStatus(STATUS_TEAMSPEED))
			{
				CMsgUserAttrib msg;
				IF_OK (msg.Create(pUser->GetID(), _USERATTRIB_SPEED, pUser->AdjustSpeed(pUser->GetSpeed())))
					pUser->BroadcastRoomMsg(&msg, INCLUDE_SELF);
			}
		}
	}

	CUser* pLeader = UserManager()->GetUser(this->GetLeader());
	if (pLeader)
	{
		for (int i=STATUS_TEAM_BEGIN; i<=STATUS_TEAM_END; i++)
		{
			if (pLeader->QueryStatus(i))
			{
				char szMsg[256] = "";
				if (nNewAmount < TEAM_STATUS_REQ_ROLES)
					::SafeCopy(szMsg, STR_TEAM_STATUS_DISAPPEAR, 256);
				else
				{
					if (nOldAmount < nNewAmount)
						sprintf(szMsg, STR_TEAM_STATUS_POWER_INC, 10*(nNewAmount-nOldAmount));
					else
						sprintf(szMsg, STR_TEAM_STATUS_POWER_DEC, 10*(nOldAmount-nNewAmount));
				}
				CMsgTalk msg;
				if (msg.Create(SYSTEM_NAME, ALLUSERS_NAME, szMsg, NULL, 0xff0000, _TXTATR_SYSTEM))
					this->BroadcastTeamMsg(&msg);

				break;
			}
		}
	}
}
int CTeam::ShareDamage(int nDamage, OBJID idExclude)
{
	typedef std::vector<IRole*>		ROLE_SET;
	ROLE_SET	setMember;

	for (int i=0; i<this->GetMemberAmount(); i++)
	{
		OBJID idMember = this->GetMemberByIndex(i);
		CUser* pMember = UserManager()->GetUser(idMember);
		if (pMember)
		{
			for (int i=0; i<pMember->GetEudemonAmount(); i++)
			{
				CEudemon* pEudemon = pMember->QueryEudemonByIndex(i);
				if (pEudemon && pEudemon->GetLife()>1 && pEudemon->QueryStatus(STATUS_TEAMSPIRIT))
					setMember.push_back(pEudemon->QueryRole());
			}

			if (pMember->GetID() != idExclude && pMember->GetLife()>1 && pMember->QueryStatus(STATUS_TEAMSPIRIT))
				setMember.push_back(pMember->QueryRole());
		}
	}

	nDamage	= __max(1, nDamage/(setMember.size()+1));

	for (ROLE_SET::iterator it=setMember.begin(); it!=setMember.end(); it++)
	{
		IRole* pRole = *it;
		ASSERT(pRole);

		int nLifeLost = __min(pRole->GetLife()-1, nDamage);
		pRole->AddAttrib(_USERATTRIB_LIFE, -1*nLifeLost, SYNCHRO_TRUE);
	}
	setMember.clear();

	return nDamage;
}

void CTeam::SetTeamXPPercent(OBJID idLeader, int nPercent)
{
	if(this->GetLeader() != idLeader)
		return;
	m_nTeamXPPercent	= ::CutRange(nPercent, 0, 100);
	int nDeadLoop = 0;
	for(int i = 0; i < this->GetMemberAmount(); i++)
	{
		DEAD_LOOP_BREAK(nDeadLoop, _MAX_TEAMAMOUNT)
		CUser* pUser = UserManager()->GetUser(this->GetMemberByIndex(i));

		IF_NOT(pUser)
			return;
		pUser->SetTeamXP(m_nTeamXPPercent);
	}
}

void CTeam::CopyTeamXPInfo(CTeam* pTeam)
{
	IF_NOT(pTeam)
		return;
	this->SetTeamXPNewLevel(pTeam->GetTeamXPNewLevel());
	this->SetTeamXPLevel(pTeam->GetTeamXPLevel());
	this->SetTeamXPUseCount(pTeam->QueryTeamXPUseCount());
	this->SetTeamXPKillMonsterAmount(pTeam->GetTeamXPKillMonsterAmount());
	this->SetMsgTeamXpStampTimes(pTeam->GetMsgTeamXpStampTimes());
}

void CTeam::SyncTeamXPInfo()
{
	int nDeadLoop = 0;
	for(int i = 0; i < this->GetMemberAmount(); i++)
	{
		DEAD_LOOP_BREAK(nDeadLoop, _MAX_TEAMAMOUNT)
		CUser* pMember = UserManager()->GetUser(this->GetMemberByIndex(i));
		if(pMember)
		{
			IF_NOT(pMember->GetTeam())
				continue;
			this->CopyTeamXPInfo(pMember->GetTeam());
		}
	}
}

void CTeam::StartTeamXP(OBJID idUser)
{
	if(this->GetLeader() != idUser)
		return;
	CUser* pLeader = UserManager()->GetUser(idUser);
	IF_NOT(pLeader)
		return;
	m_TeamShapeSetIdUser.clear();
	if(!pLeader->IsAlive())
		return;
	IF_NOT(pLeader->BurstTeamXp())
		return;
	if(m_nTeamXPNewLevel > m_nTeamXPLevel)
	{
		CMsgMagicInfo msg;
		IF_OK(msg.Create(pLeader->GetID(),CTeam::m_nTeamXPMagicType,m_nTeamXPNewLevel, 0))
			pLeader->SendMsg(&msg);
	}
	m_nTeamXPLevel	= m_nTeamXPNewLevel;
	if(this->GetMemberAmount() < 2)
	{
		this->SyncTeamXPInfo();
		return;
	}
	this->AddTeamXPUseCount();
	this->JoinTeamXP(idUser);
	m_nMsgTeamXpStampTimes	= ::GetTickCount();
	LOGDUMP("m_nMsgTeamXpStampTimes:%u\n", m_nMsgTeamXpStampTimes);
	CMsgTeamXP msg;
	this->SyncTeamXPInfo();
	IF_OK(msg.Create(idUser,TEAMXP_ASK_JOIN_TEAMXP,2,m_nMsgTeamXpStampTimes))
		this->BroadcastTeamMsgInLeaderMap(&msg, NULL);
}

void CTeam::StopTeamXP(OBJID idUser)
{
	if(this->GetLeader() == idUser)
	{
		m_nTeamXPPercent	= 0;
		m_tTeamXPStep.Update();
		m_nTeamXPKillMonsterAmount	= 0;
		this->SyncTeamXPInfo();
		m_TeamShapeSetIdUser.clear();
		this->ClrTeamXPKillMonsterAmount();
		m_tTeamXPHold.Clear();
		m_tTeamXPStep.Update();
		int nDeadLoop = 0;
		for(int i = 0; i < this->GetMemberAmount(); i++)
		{
			DEAD_LOOP_BREAK(nDeadLoop, _MAX_TEAMAMOUNT)
			OBJID idMember = this->GetMemberByIndex(i);
			CUser* pUser = UserManager()->GetUser(idMember);
			IF_NOT(pUser)
				return;
			if(idMember != idUser)
				pUser->SetTeamXP(m_nTeamXPPercent);
		}

		nDeadLoop = 0;
		for(int i = 0; i < this->GetMemberAmount(); i++)
		{
			DEAD_LOOP_BREAK(nDeadLoop, _MAX_TEAMAMOUNT)
			CUser* pMember = UserManager()->GetUser(this->GetMemberByIndex(i));
			if(pMember)
			{
				IF_NOT(pMember->GetTeam())
					continue;
				pMember->GetTeam()->ClrTeamXPMember();
			}
		}
		CMsgTeamXP msg;
		IF_OK(msg.Create(idUser,TEAMXP_DISMISS_TEAMXP,1,m_nMsgTeamXpStampTimes))
			this->BroadcastTeamMsgInLeaderMap(&msg, NULL);
	}
}

void CTeam::OnTimerTeamXP(OBJID idLeader)
{
	if(this->GetLeader() != idLeader)
		return;
	CUser* pLeader = UserManager()->GetUser(idLeader);
	IF_NOT(pLeader)
		return;

	if(m_tTeamXPHold.IsActive())
	{
		if(!pLeader->IsTeamXpState() && !m_tTeamXPHold.IsTimeOut())
			return;
		m_tTeamXPHold.Clear();
	}
	else
	{
		if(!m_tTeamXPStep.ToNextTime())
			return;
	}

	if(pLeader->IsTeamXpState())
		return;

	if(m_nTeamXPPercent == 100)
	{
		m_nTeamXPPercent	= 0;
		m_tTeamXPStep.Update();
		int nDeadLoop = 0;
		for(int i = 0; i < this->GetMemberAmount(); i++)
		{
			DEAD_LOOP_BREAK(nDeadLoop, _MAX_TEAMAMOUNT)
			CUser* pUser = UserManager()->GetUser(this->GetMemberByIndex(i));

			IF_NOT(pUser)
				return;
			pUser->SetTeamXP(m_nTeamXPPercent);
		}
	}
	else
	{
		m_nTeamXPPercent++;
		m_nTeamXPPercent	= ::CutRange(m_nTeamXPPercent, 0, 100);
		int nDeadLoop = 0;
		for(int i = 0; i < this->GetMemberAmount(); i++)
		{
			DEAD_LOOP_BREAK(nDeadLoop, _MAX_TEAMAMOUNT)
			CUser* pUser = UserManager()->GetUser(this->GetMemberByIndex(i));

			IF_NOT(pUser)
				return;
			pUser->SetTeamXP(m_nTeamXPPercent);
		}
		if(m_nTeamXPPercent == 100)
			m_tTeamXPHold.Startup(31);
	}
}

void CTeam::TeamXPLevelUp()
{
	if(m_nTeamXPNewLevel >= MIN_TEAM_XP_LEVEL && m_nTeamXPNewLevel < MAX_TEAM_XP_LEVEL)
	{
		CMsgTalk msg;
		m_nTeamXPNewLevel++;
		this->SyncTeamXPInfo();
		this->ClrTeamXPUseCount();
		char szMsg[1024];
		wsprintf(szMsg, "After much teamwork, your team has mastered level %d %s. In the next battle it can use level %d %s.", m_nTeamXPLevel+2, m_szTeamXPMagicName, m_nTeamXPNewLevel+1, m_szTeamXPMagicName);
		if(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, szMsg, NULL, 0xff0000, _TXTATR_TEAM))
			this->BroadcastTeamMsg(&msg, NULL);
		CMsgTeamMemberInfo MsgTeamMemberInfo;
		IF_OK(MsgTeamMemberInfo.Create(TEAMMEMBERINFO_TEAMMAGIC,this->GetLeader(),CTeam::m_nTeamXPMagicType,m_nTeamXPNewLevel))
			this->BroadcastTeamMsg(&MsgTeamMemberInfo, NULL);
	}
}
void CTeam::AddTeamXPUseCount()
{
	CMagicTypeData* pMagicTypeData = CMagic::FindMagicType(CTeam::m_nTeamXPMagicType, this->GetTeamXPLevel());
	IF_NOT(pMagicTypeData)
		return;
	if(this->GetTeamXPUseLevel() == this->GetTeamXPLevel())
	{
		m_nTeamXPUseCount++;
		if(pMagicTypeData->GetInt((MAGICTYPEDATA)50) <= this->GetTeamXPUseCount())
			this->TeamXPLevelUp();
	}
}

void CTeam::EmptySlot87()
{
}

void CTeam::TeamXPNormalMemberChangeMap(OBJID idLeader)
{
	IF_NOT(this->GetLeader()==idLeader)
		return;
	CUser* pLeader = UserManager()->GetUser(idLeader);
	IF_NOT(pLeader)
		return;
	int nPosX	= pLeader->GetPosX();
	int nPosY	= pLeader->GetPosY();
	OBJID idMap	= pLeader->GetMapID();

	IF_NOT(GetMemberAmount()>=GetTeamXPMemberAmount())
		return;
	IF_NOT(m_nChangMapCounts==0)
		return;
	m_nChangMapCounts++;
	DEBUG_TRY
	int nDeadLoop = 0;
	for(int i = 0; i < this->GetTeamXPMemberAmount(); i++)
	{
		DEAD_LOOP_BREAK(nDeadLoop, MAX_TEAM_XP_MEMBER_AMOUNT)
		CUser* pUser = UserManager()->GetUser(this->GetTeamXPMemberByIndex(i));
		if(pUser && pUser->GetMapID() == idMap)
			pUser->TeamMemberChangeMap(nPosX, nPosY);
	}
	DEBUG_CATCH("TeamXPNormalMemberChangeMap")
	m_nChangMapCounts--;
}

void CTeam::TeamNormalMemberChangeMap(OBJID idLeader)
{
	IF_NOT(this->GetLeader()==idLeader)
		return;
	CUser* pLeader = UserManager()->GetUser(idLeader);
	IF_NOT(pLeader)
		return;
	int nPosX	= pLeader->GetPosX();
	int nPosY	= pLeader->GetPosY();
	OBJID idMap	= pLeader->GetMapID();
	DEBUG_TRY
	int nDeadLoop = 0;
	for(int i = 0; i < this->GetMemberAmount(); i++)
	{
		DEAD_LOOP_BREAK(nDeadLoop, _MAX_TEAMAMOUNT)
		CUser* pUser = UserManager()->GetUser(this->GetMemberByIndex(i));
		if(pUser && pUser->GetMapID() == idMap)
			pUser->TeamMemberChangeMap(nPosX, nPosY);
	}
	DEBUG_CATCH("TeamNormalMemberChangeMap")
}

bool CTeam::ShareTeamXPExp(OBJID idUser, int nExp)
{
	CUser* pLeader = UserManager()->GetUser(idUser);
	CHECKF(pLeader);
	IF_NOT(GetMemberAmount()>=GetTeamXPMemberAmount())
		return false;
	int nDeadLoop = 0;
	for(int i = 0; i < this->GetTeamXPMemberAmount(); i++)
	{
		DEAD_LOOP_BREAK(nDeadLoop, MAX_TEAM_XP_MEMBER_AMOUNT)
		OBJID idMember = this->GetTeamXPMemberByIndex(i);
		CUser* pUser = UserManager()->GetUser(idMember);
		if(pUser && pUser->GetMapID() == pLeader->GetMapID() && nExp > 0)
		{
			pUser->AwardTeamXPExp(nExp, 0);
			char szMsg[1024];
			if(idUser == idMember)
				sprintf(szMsg, "As a Team XP member, you shared %u EXP.", nExp);
			else
				sprintf(szMsg, "As a Team XP member, you shared %u EXP.", nExp);
			pUser->SendSysMsg(szMsg);
			pUser->SetTeamShareExp(pUser->GetTeamShareExp() + nExp, true);
		}
	}
	return true;
}

bool CTeam::ShareTeamXPMoney(OBJID idPicker, int nMoney, bool bSynchro)
{
	if(this->GetLeader() != idPicker)
		return false;
	IF_NOT(GetMemberAmount()>=GetTeamXPMemberAmount())
		return false;
	CUser* pLeader = UserManager()->GetUser(idPicker);
	CHECKF(pLeader);
	if(this->GetTeamXPMemberAmount() > 0)
		nMoney	/= this->GetTeamXPMemberAmount();
	int nDeadLoop = 0;
	for(int i = 0; i < this->GetTeamXPMemberAmount(); i++)
	{
		DEAD_LOOP_BREAK(nDeadLoop, MAX_TEAM_XP_MEMBER_AMOUNT)
		OBJID idMember = this->GetTeamXPMemberByIndex(i);
		CUser* pUser = UserManager()->GetUser(idMember);
		if(pUser && pUser->GetMapID() == pLeader->GetMapID())
		{
			pUser->GainMoney(nMoney, bSynchro);
			if(nMoney >= PICK_MORE_MONEY)
			{
				CMsgAction	msg;
				IF_OK(msg.Create(pUser->GetID(), pUser->GetPosX(), pUser->GetPosY(), pUser->GetDir(), actionGetMoney, nMoney))
					pUser->SendMsg(&msg);
			}
			if(idPicker != idMember)
				pUser->SendSysMsg("As a Team XP member, you shared %u gold.", nMoney);
			else
				pUser->SendSysMsg("You picked up %u gold.", nMoney);
		}
	}
	return true;
}

bool CTeam::JoinTeamXP(OBJID idUser)
{
	CUser* pLeader = UserManager()->GetUser(this->GetLeader());
	if(!pLeader)
		return false;
	if(!pLeader->IsTeamXpState())
		return false;
	IF_NOT(this->IsTeamMember(idUser))
		return false;
	if(this->IsTeamXPMember(idUser))
		return true;
	IF_NOT(m_TeamShapeSetIdUser.size()<=MAX_TEAM_XP_MEMBER_AMOUNT)
		return false;

	CUser* pUser = UserManager()->GetUser(idUser);
	CHECKF(pUser);
	pUser->CallBackAllEudemon(true);
	pUser->SendSysMsg("You are under Team XP Mode. All your summoned eudemons were recalled.");

	char szMsg[1024];
	wsprintf(szMsg, "Team member %s joined the %s formation.", pUser->GetName(), m_szTeamXPMagicName);
	CMsgTalk msg;
	if(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, szMsg, NULL, 0xff0000, _TXTATR_SYSTEM))
		this->BroadcastTeamMsg(&msg, NULL);

	CMsgTeamXP msgTeamXp;
	int nDeadLoop = 0;
	for(int i = 0; i < this->GetMemberAmount(); i++)
	{
		DEAD_LOOP_BREAK(nDeadLoop, _MAX_TEAMAMOUNT)
		CUser* pMember = UserManager()->GetUser(this->GetMemberByIndex(i));
		if(pMember)
		{
			IF_NOT(pMember->GetTeam())
				continue;
			pMember->GetTeam()->AddTeamXPMember(pUser->GetID());
		}
	}
	nDeadLoop = 0;
	for(int i = 0; i < m_TeamShapeSetIdUser.size(); i++)
	{
		DEAD_LOOP_BREAK(nDeadLoop, MAX_TEAM_XP_MEMBER_AMOUNT)
		IF_OK(msgTeamXp.Create(m_TeamShapeSetIdUser[i],TEAMXP_ANSWER_JOIN_TEAMXP,0,m_nMsgTeamXpStampTimes))
			pUser->SendMsg(&msgTeamXp);
	}

	IF_OK(msgTeamXp.Create(idUser,TEAMXP_ANSWER_JOIN_TEAMXP,3,m_nMsgTeamXpStampTimes))
		this->BroadcastTeamXPMsg(&msgTeamXp, pUser);
	return true;
}

void CTeam::AddTeamXPMember(OBJID idUser)
{
	m_TeamShapeSetIdUser.push_back(idUser);
}

bool CTeam::LeaveTeamXP(OBJID idUser)
{
	if(!this->IsTeamXPMember(idUser))
		return false;

	CUser* pUser = UserManager()->GetUser(idUser);
	CMsgTalk msg;
	if(pUser)
	{
		char szMsg[1024];
		sprintf(szMsg, "Team member %s left the %s formation.", pUser->GetName(), m_szTeamXPMagicName);
		if(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, szMsg, NULL, 0xff0000, _TXTATR_SYSTEM))
			this->BroadcastTeamMsg(&msg, NULL);
	}
	CMsgTeamXP msgTeamXp;
	IF_OK(msgTeamXp.Create(idUser,TEAMXP_LEAVE_TEAMXP,4,m_nMsgTeamXpStampTimes))
		this->BroadcastTeamXPMsg(&msgTeamXp, NULL);

	int nDeadLoop = 0;
	for(int i = 0; i < this->GetMemberAmount(); i++)
	{
		DEAD_LOOP_BREAK(nDeadLoop, _MAX_TEAMAMOUNT)
		CUser* pMember = UserManager()->GetUser(this->GetMemberByIndex(i));
		if(pMember)
		{
			IF_NOT(pMember->GetTeam())
				continue;
			pMember->GetTeam()->DelTeamXPMember(idUser);
		}
	}
	if(m_TeamShapeSetIdUser.size() == 1)
	{
		CUser* pLeader = UserManager()->GetUser(this->GetLeader());
		if(pLeader)
			pLeader->SendSysMsg("All other members quit the Team XP skill. It can no longer be used.");
	}
	return true;
}

void CTeam::DelTeamXPMember(OBJID idUser)
{
	if(this->IsTeamXPMember(idUser))
	{
		USERIDSET::iterator iter = find(m_TeamShapeSetIdUser.begin(), m_TeamShapeSetIdUser.end(), idUser);
		if(iter != m_TeamShapeSetIdUser.end())
			m_TeamShapeSetIdUser.erase(iter);
	}
}

void CTeam::ClrTeamXPMember()
{
	m_TeamShapeSetIdUser.clear();
}

OBJID CTeam::GetTeamXPMemberByIndex(int nIndex)
{
	IF_OK(nIndex>=0 && nIndex<m_TeamShapeSetIdUser.size())
		return m_TeamShapeSetIdUser[nIndex];
	return ID_NONE;
}
void CTeam::AddTeamXPKillMonster(OBJID idLeader)
{
	if(idLeader == this->GetLeader())
	{
		m_nTeamXPKillMonsterAmount++;
		this->SyncTeamXPInfo();
		CMsgTeamXP msg;
		IF_OK(msg.Create(idLeader,TEAMXP_KILL_MOMSTER_AMOUNT,m_nTeamXPKillMonsterAmount))
			this->BroadcastTeamMsg(&msg, NULL);
	}
}

void CTeam::OpenEudemonAccess()
{
	m_bCloseEudemonAccess	= false;
	CUser* pLeader = UserManager()->GetUser(this->GetLeader());
	CMsgTeam msg;
	IF_OK(msg.Create(this->GetLeader(), _MSGTEAM_OPENEUDEMONACCESS))
		this->BroadcastTeamMsg(&msg, pLeader);
}

void CTeam::CloseEudemonAccess()
{
	m_bCloseEudemonAccess	= true;
	CUser* pLeader = UserManager()->GetUser(this->GetLeader());
	CMsgTeam msg;
	IF_OK(msg.Create(this->GetLeader(), _MSGTEAM_CLOSEEUDEMONACCESS))
		this->BroadcastTeamMsg(&msg, pLeader);
}

void CTeam::OpenEquipAccess()
{
	m_bCloseEquipAccess	= false;
	CUser* pLeader = UserManager()->GetUser(this->GetLeader());
	CMsgTeam msg;
	IF_OK(msg.Create(this->GetLeader(), _MSGTEAM_OPENEQUIPACCESS))
		this->BroadcastTeamMsg(&msg, pLeader);
}

void CTeam::CloseEquipAccess()
{
	m_bCloseEquipAccess	= true;
	CUser* pLeader = UserManager()->GetUser(this->GetLeader());
	CMsgTeam msg;
	IF_OK(msg.Create(this->GetLeader(), _MSGTEAM_CLOSEEQUIPACCESS))
		this->BroadcastTeamMsg(&msg, pLeader);
}

void CTeam::OpenAutoInvite()
{
	m_bCloseAutoInvite	= false;
	CUser* pLeader = UserManager()->GetUser(this->GetLeader());
	CMsgTeam msg;
	IF_OK(msg.Create(this->GetLeader(), _MSGTEAM_OPENAUTOINVITE))
		this->BroadcastTeamMsg(&msg, pLeader);
}

void CTeam::CloseAutoInvite()
{
	m_bCloseAutoInvite	= true;
	CUser* pLeader = UserManager()->GetUser(this->GetLeader());
	CMsgTeam msg;
	IF_OK(msg.Create(this->GetLeader(), _MSGTEAM_CLOSEAUTOINVITE))
		this->BroadcastTeamMsg(&msg, pLeader);
}

void CTeam::PromoteLeader(OBJID idNewLeader)
{

	CHECK(this->IsTeamMember(idNewLeader));

	int nSize = this->GetMemberAmount();
	CHECK(nSize >= 2);

	CUser* pOldLeader = UserManager()->GetUser(this->GetLeader());
	CHECK(pOldLeader);

	CUser* pNewLeader = UserManager()->GetUser(idNewLeader);
	CHECK(pNewLeader);

	pOldLeader->ClsStatus(STATUS_TEAMLEADER, true);
	pOldLeader->DelTeamStatus(1, false);
	pOldLeader->AddTeamStatus(2, false);
	pOldLeader->SetTeamMemberAmount(0, true);

	pNewLeader->SetStatus(STATUS_TEAMLEADER, true);
	pNewLeader->DelTeamStatus(2, false);
	pNewLeader->AddTeamStatus(1, false);
	pNewLeader->SetTeamMemberAmount(this->GetMemberAmount(), true);

	CMsgTeam msg;
	IF_OK(msg.Create(idNewLeader, _MSGTEAM_PROMOTELEADER_TO_CLIENT))
		this->BroadcastTeamMsg(&msg, NULL);

	m_idLeader	= idNewLeader;
}

int CTeam::GetProfitShareStatues()
{
	int nStatus = 0;
	if(!this->IsCloseMoney())
		nStatus |= 1;
	if(!this->IsCloseEudemonAccess())
		nStatus |= 2;
	if(!this->IsCloseGemAccess())
		nStatus |= 4;
	if(!this->IsCloseEquipAccess())
		nStatus |= 8;
	if(!this->IsCloseItem())
		nStatus |= 0x10;
	return nStatus;
}

void CTeam::SendProfitShareStatus(CUser* pMember)
{
	CHECK(pMember);
	CMsgTeamMemberInfo msg;
	IF_OK(msg.Create(TEAMMEMBERINFO_TEAMPROFITSHARESTATUS, GetLeader(), GetProfitShareStatues()))
		pMember->SendMsg(&msg);
}

void CTeam::JoinShareXp(OBJID idUser)
{
	CUser* pMember = UserManager()->GetUser(idUser);
	CHECK(pMember);

	MK_DEFENCE_INFO* pXpInfo = pMember->QueryDefenceInfo();
	CHECK(pXpInfo);
	pXpInfo->Reset();

	if(pMember->GetXp() >= MAX_USER_XP)
	{
		this->SetXpFullMark(pMember);
		return;
	}

	bool bAverage = false;
	for(int i = 0; i < this->GetMemberAmount(); i++)
	{
		OBJID idMember = this->GetMemberByIndex(i);
		if(idMember == idUser)
			continue;

		CUser* pUser = UserManager()->GetUser(idMember);
		if(!pUser)
			continue;

		MK_DEFENCE_INFO* pInfo = pUser->QueryDefenceInfo();
		if(pInfo && !pInfo->bXpFull && !pInfo->bXpWait && pUser->GetXp() < MAX_USER_XP)
		{
			bAverage = true;
			break;
		}
	}

	if(bAverage)
		this->AverageXpVal();
	else
		pXpInfo->bXpWait	= true;

	this->DebugXpShare("JoinShareXp");
}

void CTeam::EndShareXp(OBJID idUser)
{
	CUser* pUser = UserManager()->GetUser(idUser);
	CHECK(pUser);

	MK_DEFENCE_INFO* pXpInfo = pUser->QueryDefenceInfo();
	if(pXpInfo)
	{
		pXpInfo->Reset();
		pXpInfo->bBurstEnd	= true;
		pXpInfo->bXpWait	= true;
	}
}

void CTeam::AverageXpVal()
{
	vector<CUser*>	setUser;
	int nAmount = 0;
	int nTotalXp = 0;
	for(int i = 0; i < this->GetMemberAmount(); i++)
	{
		CUser* pUser = UserManager()->GetUser(this->GetMemberByIndex(i));
		if(pUser && this->IsShareXpMember(pUser))
		{
			nAmount++;
			nTotalXp	+= pUser->GetXp();
			setUser.push_back(pUser);
		}
	}

	if(nAmount > 0 && nTotalXp > 0)
	{
		int nAverage = nTotalXp / nAmount;
		for(int i = 0; i < setUser.size(); i++)
		{
			CUser* pUser = setUser[i];
			if(pUser)
				pUser->SetXp(nAverage);
		}

		this->DebugXpShare("AverageXpVal");
	}
}

int CTeam::GetMinXpAddValue()
{
	int nMinValue = 0;
	bool bFirst = true;
	for(USERIDSET::iterator iter = m_setIdUser.begin(); iter != m_setIdUser.end(); iter++)
	{
		CUser* pUser = UserManager()->GetUser(*iter);
		if(!pUser && !this->IsShareXpMember(pUser))
			continue;

		int nValue = pUser->GetAddXpValue();
		if(bFirst)
		{
			nMinValue	= nValue;
			bFirst		= false;
		}
		else if(nMinValue > nValue)
			nMinValue	= nValue;
	}
	return nMinValue;
}

bool CTeam::IsAllBurstEnd()
{
	for(int i = 0; i < this->GetMemberAmount(); i++)
	{
		CUser* pUser = UserManager()->GetUser(this->GetMemberByIndex(i));
		if(pUser)
		{
			MK_DEFENCE_INFO* pXpInfo = pUser->QueryDefenceInfo();
			if(pXpInfo && pXpInfo->bActive && !pXpInfo->bBurstEnd)
				return false;
		}
	}
	return true;
}

void CTeam::OnBurstXpEnd(CUser* pUser)
{
	CHECK(pUser);

	MK_DEFENCE_INFO* pXpInfo = pUser->QueryDefenceInfo();
	if(pXpInfo)
	{
		pXpInfo->Reset();
		pXpInfo->bBurstEnd	= true;
		pXpInfo->bXpWait	= true;
	}

	if(this->IsAllBurstEnd())
	{
		this->SendXpExpShareInfo();
		this->ResetXpShareExpTotal();
		this->EmptySlot116();
	}
}

void CTeam::IncPersonXpVal()
{
	int nAddXp = this->GetMinXpAddValue();
	if(nAddXp <= 0)
		return;

	for(int i = 0; i < this->GetMemberAmount(); i++)
	{
		CUser* pUser = this->GetMember(i);
		if(pUser && !pUser->QueryStatus(STATUS_XPFULL))
		{
			MK_DEFENCE_INFO* pXpInfo = pUser->QueryDefenceInfo();
			CHECK(pXpInfo);

			if(pUser->GetXp() >= MAX_USER_XP)
			{
				pUser->SetXp(0);
				pXpInfo->bXpWait	= true;
			}
			else if(!pXpInfo->bXpFull && !pXpInfo->bXpWait)
				pUser->AddXp(nAddXp);
		}
	}

	bool bAllWait = true;
	for(int i = 0; i < this->GetMemberAmount(); i++)
	{
		CUser* pUser = this->GetMember(i);
		if(pUser)
		{
			MK_DEFENCE_INFO* pXpInfo = pUser->QueryDefenceInfo();
			CHECK(pXpInfo);

			if(!pXpInfo->bXpWait)
			{
				bAllWait	= false;
				break;
			}
		}
	}

	if(bAllWait)
	{
		for(int i = 0; i < this->GetMemberAmount(); i++)
		{
			CUser* pUser = this->GetMember(i);
			if(pUser)
			{
				MK_DEFENCE_INFO* pXpInfo = pUser->QueryDefenceInfo();
				if(pXpInfo)
					pXpInfo->Reset();
			}
		}

		this->AverageXpVal();
	}

	this->DebugXpShare("IncPersonXpVal");
}

bool CTeam::IsXpFullMark(CUser* pUser)
{
	CHECKF(pUser);
	return pUser->QueryDefenceInfo()->bXpFull;
}

bool CTeam::IsInBurst(CUser* pUser)
{
	CHECKF(pUser);
	return pUser->QueryDefenceInfo()->bActive;
}

bool CTeam::IsXpWait(CUser* pUser)
{
	CHECKF(pUser);
	return pUser->QueryDefenceInfo()->bXpWait;
}

void CTeam::SetXpFullMark(CUser* pUser)
{
	CHECK(pUser);
	pUser->QueryDefenceInfo()->bXpFull	= true;
}

void CTeam::DebugXpShare(LPCTSTR szFunc)
{
}

void CTeam::SendXpExpShareInfo()
{
	CMsgTeam msg;
	CHECK(msg.CreateExpShare());

	bool bSend = false;
	for(int i = 0; i < this->GetMemberAmount(); i++)
	{
		CUser* pUser = this->GetMember(i);
		if(pUser)
		{
			__int64 i64Exp = pUser->CheckLevExpData(2) ? pUser->GetXpShareAwardExp() : 0;
			if(i64Exp >= 0)
			{
				msg.Append(pUser->GetID(), i64Exp);
				bSend	= true;
			}
		}
	}

	if(bSend)
		this->BroadcastTeamMsg(&msg, NULL);

	for(int i = 0; i < this->GetMemberAmount(); i++)
	{
		CUser* pUser = this->GetMember(i);
		if(pUser)
			pUser->AwardTeamXpSoulValue();
	}
}

bool CTeam::IsShareXpMember(CUser* pUser)
{
	CHECKF(pUser);
	return pUser->IsAlive() && !this->IsXpFullMark(pUser) && !this->IsXpWait(pUser);
}

bool CTeam::IsXpShareInRange(OBJID idUser)
{
	CUser* pUser = UserManager()->GetUser(idUser);
	if(!pUser)
		return false;
	if(!pUser->IsAlive())
		return false;
	if(pUser->GetXp() < MAX_USER_XP)
		return false;
	if(!pUser->QueryStatus(STATUS_XPFULL))
		return false;
	if(!this->IsInBurst(pUser))
		return false;

	CUser* pLeader = UserManager()->GetUser(this->GetLeader());
	if(!pLeader)
		return false;
	if(abs(pUser->GetPosX() - pLeader->GetPosX()) > _RANGE_EXPSHARE || abs(pUser->GetPosY() - pLeader->GetPosY()) > _RANGE_EXPSHARE)
		return false;

	return true;
}

int CTeam::GetXpShareConfigType(int nDistance)
{
	CHECKF(nDistance >= 0);
	for(int nType = 1001; nType <= 1007; nType++)
	{
		CConfigData* pData = ConfigSet()->QueryConfig(nType);
		IF_OK(pData)
		{
			if(nDistance <= pData->GetInt(CONFIGDATA_DATA1))
				return nType;
		}
	}
	return 0;
}

void CTeam::AwardEudemonShareExp(CUser* pUser, IRole* pTarget, int nExp)
{
	CHECK(pUser && pTarget);

	CEudemonPackage* pPackage = pUser->QueryEudemonPackage();
	CHECK(pPackage);

	for(int i = 0; i < pPackage->Size(); i++)
	{
		CEudemon* pEudemon = pPackage->QueryEudemonByIndex(i);
		if(pEudemon && pEudemon->IsAlive() && (pEudemon->IsPart12() || pEudemon->IsPart28()))
		{
			int nShareExp = pEudemon->AwardTeamShareExp(pTarget, nExp);
			if(nShareExp > 0)
				pEudemon->m_nPart26	+= nShareExp;
		}
	}

	for(int i = 0; i < pUser->QueryCombineRole()->GetMemberAmount(); i++)
	{
		CEudemon* pEudemon = NULL;
		IRole* pRole = pUser->QueryCombineRole()->GetMemberByIndex(i);
		if(pRole && pRole->QueryObj(OBJ_EUDEMON, IPP_OF(pEudemon)))
		{
			int nShareExp = pEudemon->AwardTeamShareExp(pTarget, nExp);
			if(nShareExp > 0)
				pEudemon->m_nPart26	+= nShareExp;
		}
	}
}

void CTeam::AwardEudemonShareKill(CUser* pUser, IRole* pAtker, IRole* pTarget, int nExp)
{
	CHECK(pUser && pAtker && pTarget);

	CEudemonPackage* pPackage = pUser->QueryEudemonPackage();
	CHECK(pPackage);

	for(int i = 0; i < pPackage->Size(); i++)
	{
		CEudemon* pEudemon = pPackage->QueryEudemonByIndex(i);
		if(pEudemon && pEudemon->IsAlive() && (pEudemon->IsPart12() || pEudemon->IsPart28()))
		{
			int nShareExp = pEudemon->AwardTeamShareKill(pAtker, pTarget, nExp, 0);
			if(nShareExp > 0)
				pEudemon->m_nPart26	+= nShareExp;
		}
	}

	for(int i = 0; i < pUser->QueryCombineRole()->GetMemberAmount(); i++)
	{
		CEudemon* pEudemon = NULL;
		IRole* pRole = pUser->QueryCombineRole()->GetMemberByIndex(i);
		if(pRole && pRole->QueryObj(OBJ_EUDEMON, IPP_OF(pEudemon)))
		{
			int nShareExp = pEudemon->AwardTeamShareKill(pAtker, pTarget, nExp, 0);
			if(nShareExp > 0)
				pEudemon->m_nPart26	+= nShareExp;
		}
	}
}

void CTeam::AwardXpShareExp(IRole* pAtker, IRole* pTarget, int nExp)
{
	CHECK(pAtker && pTarget);
	CUser* pUser = pAtker->QueryOwnerUser();
	CHECK(pUser);

	__int64 i64TotalExp = 0;
	__int64 i64Exp = pUser->AdjustXpShareExp(pTarget, nExp);
	if(i64Exp > 0)
	{
		EXPOFFER_INFO infoExpOffer;
		infoExpOffer.i64Exp2Role	= i64Exp;
		infoExpOffer.i64ExpPart11	= 0;
		pUser->AddExpOffer(infoExpOffer, false);

		i64TotalExp	= i64Exp;
		__int64* pXpShareExp = pUser->QueryXpShareExp();
		if(pXpShareExp)
			*pXpShareExp	+= i64Exp;
	}
	this->AwardEudemonShareExp(pUser, pTarget, nExp);

	OBJID idMap = pUser->GetMapID();
	for(int i = 0; i < this->GetMemberAmount(); i++)
	{
		CUser* pMember = this->GetMember(i);
		if(!pMember || pMember->GetID() == pUser->GetID())
			continue;
		if(!pMember->IsAlive() || !pMember->QueryStatus(STATUS_XPFULL))
			continue;
		if(pMember->GetMapID() != idMap)
			continue;
		if(pMember->GetMap()->IsInRegionType(1, pMember->GetPosX(), pMember->GetPosY()))
			continue;

		int nType = GetXpShareConfigType(pMember->GetDistance(pUser->GetPosX(), pUser->GetPosY()));
		if(nType < 1001 || nType > 1007)
			continue;

		CConfigData* pData = ConfigSet()->QueryConfig(nType);
		IF_OK(pData)
		{
			int nShareExp = ::MulDiv(nExp, pData->GetInt(CONFIGDATA_DATA2), 1000);
			__int64 i64ShareExp = pMember->AdjustXpShareExp(pTarget, nShareExp);
			if(i64ShareExp > 0)
			{
				EXPOFFER_INFO infoExpOffer;
				infoExpOffer.i64Exp2Role	= i64ShareExp;
				infoExpOffer.i64ExpPart11	= 0;
				pMember->AddExpOffer(infoExpOffer, false);
				pUser->AwardTeamTutorExp(pMember, (int)i64ShareExp);
				i64TotalExp	+= i64ShareExp;
			}
			this->AwardEudemonShareExp(pMember, pTarget, nShareExp);
		}
	}

	if(i64TotalExp > 0)
		this->AddXpShareExpTotal(i64TotalExp);
}

void CTeam::AwardXpShareKill(IRole* pAtker, IRole* pTarget, CUser* pUser)
{
	CHECK(pAtker && pTarget && pUser);

	int nTotalExp = 0;
	int nExp = pTarget->GetMaxLife(true) * 5 / 100;
	EXPOFFER_INFO infoExpOffer;
	infoExpOffer.i64Exp2Role	= 0;
	infoExpOffer.i64ExpPart11	= 0;
	int nAwardExp = pUser->CalcKillShareExp(pUser, pTarget, nExp, &infoExpOffer);
	if(nAwardExp > 0)
	{
		pUser->AddExpOffer(infoExpOffer, true);

		nTotalExp	= nAwardExp;
		__int64* pXpShareExp = pUser->QueryXpShareExp();
		if(pXpShareExp)
			*pXpShareExp	+= nAwardExp;
	}
	this->AwardEudemonShareKill(pUser, pUser, pTarget, nExp);

	if(nTotalExp > 0)
		this->AddXpShareExpTotal(nTotalExp);
}

void CTeam::AwardEudemonXpShareKill(IRole* pAtker, IRole* pTarget, CEudemon* pEudemon)
{
	CHECK(pAtker && pTarget && pEudemon);

	int nExp = pTarget->GetMaxLife(true) * 5 / 100;
	int nShareExp = pEudemon->AwardTeamShareKill(pAtker, pTarget, nExp, 0);
	if(nShareExp > 0)
		pEudemon->m_nPart26	+= nShareExp;
}

void CTeam::AddXpShareExpTotal(__int64 i64Exp)
{
	m_i64XpShareExpTotal	+= i64Exp;

	CMsgTeam msg;
	IF_OK(msg.CreateXpTotalExp(m_i64XpShareExpTotal))
	{
		for(int i = 0; i < this->GetMemberAmount(); i++)
		{
			CUser* pUser = this->GetMember(i);
			if(pUser)
			{
				MK_DEFENCE_INFO* pXpInfo = pUser->QueryDefenceInfo();
				if(pXpInfo && pXpInfo->bActive)
					pUser->SendMsg(&msg);
			}
		}
	}
}

void CTeam::OnBurstXp(CUser* pUser)
{
	CHECK(pUser);

	if(pUser->IsAlive() && !this->IsXpFullMark(pUser))
	{
		MK_DEFENCE_INFO* pSt = pUser->QueryDefenceInfo();
		CHECK(pSt);
		pSt->bActive	= true;
		this->DebugXpShare("OnBurstXp");
	}
}

void CTeam::ResetXpShareExpTotal()
{
	m_i64XpShareExpTotal	= 0;
}

void CTeam::UpdateLeaderDistance(CUser* pMember)
{
	CHECK(pMember);

	OBJID idLeader = this->GetLeader();
	if(pMember->GetID() == idLeader)
	{
		for(int i = 0; i < this->GetMemberAmount(); i++)
		{
			CUser* pUser = this->GetMember(i);
			if(pUser && pUser->GetID() != idLeader && pUser->GetTeam())
				pUser->GetTeam()->UpdateMemberDistance(pUser);
		}
	}
	else
		this->UpdateMemberDistance(pMember);
}

void CTeam::UpdateMemberDistance(CUser* pMember)
{
	CHECK(pMember);

	MK_DEFENCE_INFO* pXpInfo = pMember->QueryDefenceInfo();
	if(!pXpInfo || !pXpInfo->bActive)
		return;

	bool bNearLeader = false;
	CUser* pLeader = UserManager()->GetUser(this->GetLeader());
	CHECK(pLeader);

	if(pLeader->GetMapID() == pMember->GetMapID()
			&& abs(pMember->GetPosX() - pLeader->GetPosX()) <= _RANGE_EXPSHARE && abs(pMember->GetPosY() - pLeader->GetPosY()) <= _RANGE_EXPSHARE)
		bNearLeader	= true;

	if(m_bNearLeader != bNearLeader)
	{
		m_bNearLeader	= bNearLeader;
		int nAction = bNearLeader ? 32 : 33;

		CMsgTeam msg;
		IF_OK(msg.Create(pMember->GetID(), nAction))
			pMember->SendMsg(&msg);
	}
}

void CTeam::EmptySlot115()
{
}

void CTeam::EmptySlot116()
{
}

void CTeam::OnTimer(CUser* pUser)
{
	if(pUser->GetID() == this->GetLeader())
	{
		if(m_tSendTeamPos.ToNextTime())
			this->SendTeamPos();
		if(m_tXpShare.ToNextTime())
		{
			this->CalcFamilyShareBattle();
			this->CalcXpShareDef();
		}
	}
}

void CTeam::SendTeamPos()
{
	vector<CUser*>	setUser;
	for(int i = 0; i < this->GetMemberAmount(); i++)
	{
		CUser* pUser = this->GetMember(i);
		if(pUser)
			setUser.push_back(pUser);
	}

	for(int i = 0; i < setUser.size(); i++)
	{
		CUser* pTarget = setUser[i];
		CMsgTeamPos msg;
		msg.Create();
		for(int j = 0; j < setUser.size(); j++)
		{
			if(i == j)
				continue;
			CUser* pUser = setUser[j];
			if(pUser->GetMapID() == pTarget->GetMapID())
				ASSERT(msg.Append(pUser->GetID(), pUser->GetPosX(), pUser->GetPosY()));
		}
		pTarget->SendMsg(&msg);
	}
}

int CTeam::GetShareDef(CUser* pUser)
{
	IRole* pRole = NULL;
	CCombineRole* pCombineRole = pUser->QueryCombineRole();
	if(pCombineRole)
		pRole = pCombineRole->GetMainRole();
	if(!pRole)
		pRole = pUser;
	return pRole->AdjustDefence(pRole->GetDef());
}

int CTeam::GetShareMagicDef(CUser* pUser)
{
	IRole* pRole = NULL;
	CCombineRole* pCombineRole = pUser->QueryCombineRole();
	if(pCombineRole)
		pRole = pCombineRole->GetMainRole();
	if(!pRole)
		pRole = pUser;
	return pRole->AdjustMagicDef(pRole->GetMagicDef());
}

void CTeam::CalcXpShareDef()
{
	LOGDUMP("--------- CalcXpShareDef --------------.\n");

	vector<CUser*>	setUser;
	for(int i = 0; i < this->GetMemberAmount(); i++)
	{
		CUser* pUser = this->GetMember(i);
		if(pUser)
		{
			MK_DEFENCE_INFO* pXpInfo = pUser->QueryDefenceInfo();
			if(pXpInfo && pXpInfo->bActive)
				setUser.push_back(pUser);
		}
	}

	for(int i = 0; i < setUser.size(); i++)
	{
		CUser* pUser = setUser[i];
		OBJID idDef = ID_NONE, idMagicDef = ID_NONE;
		int nDef		= this->GetShareDef(pUser);
		int nMagicDef	= this->GetShareMagicDef(pUser);
		for(int j = 0; j < setUser.size(); j++)
		{
			if(i == j)
				continue;
			CUser* pTarget = setUser[j];
			if(pTarget->GetMapID() != pUser->GetMapID())
				continue;

			IRole* pRole	= pUser;
			IRole* pTargetRole	= pTarget;
			if(abs(pTargetRole->GetPosX() - pRole->GetPosX()) > 18 || abs(pTargetRole->GetPosY() - pRole->GetPosY()) > 18)
				continue;

			int nTargetDef = this->GetShareDef(pTarget);
			if(nTargetDef > nDef)
			{
				idDef	= pTarget->GetID();
				nDef	= nTargetDef;
			}
			int nTargetMagicDef = this->GetShareMagicDef(pTarget);
			if(nTargetMagicDef > nMagicDef)
			{
				idMagicDef	= pTarget->GetID();
				nMagicDef	= nTargetMagicDef;
			}
		}

		MK_DEFENCE_INFO* pXpInfo = pUser->QueryDefenceInfo();
		bool bChanged = (pXpInfo->dwPhysicalSwitch != idDef || pXpInfo->nDefence != nDef || pXpInfo->dwMagicSwitch != idMagicDef || pXpInfo->nMagicDefence != nMagicDef);
		pXpInfo->dwPhysicalSwitch	= idDef;
		pXpInfo->nDefence			= nDef;
		pXpInfo->dwMagicSwitch		= idMagicDef;
		pXpInfo->nMagicDefence		= nMagicDef;
		if(bChanged)
		{
			long arrData[3];
			arrData[0]	= idDef;
			arrData[1]	= idMagicDef;
			arrData[2]	= (nDef << 16) | nMagicDef;
			CMsgDataArray msg;
			IF_OK(msg.Create(_DATAARRAY_TEAM_XP_SHARE_DEF, 3, arrData))
				pUser->SendMsg(&msg);
		}
	}
}

int CTeam::GetShareBattle(CUser* pUser)
{
	CHECKF(pUser);
	int nBattle = pUser->GetBattleValue(2);
	return nBattle < 0 ? 0 : nBattle;
}

void CTeam::CalcFamilyShareBattle()
{
	int nAmount = this->GetMemberAmount();
	vector<CUser*>	setUser;
	setUser.reserve(nAmount);
	for(int i = 0; i < nAmount; i++)
	{
		CUser* pUser = this->GetMember(i);
		if(!pUser)
			continue;
		MK_DEFENCE_INFO* pXpInfo = pUser->QueryDefenceInfo();
		if(!pXpInfo)
			continue;

		CGameMap* pMap = NULL;
		if(pUser->QueryFamilyAttr() && pUser->QueryFamilyAttr()->QueryFamily() && (pMap = pUser->GetMap()) != NULL
				&& (pMap->GetType() & 0x10000000) == 0)
		{
			setUser.push_back(pUser);
		}
		else
		{
			if(pXpInfo->idBattleSource)
			{
				long arrData[2];
				arrData[0]	= 0;
				arrData[1]	= 0;
				CMsgDataArray msg;
				if(msg.Create(_DATAARRAY_TEAM_FAMILY_SHARE_BATTLE, 2, arrData))
					pUser->SendMsg(&msg);
			}
			pXpInfo->nOfferBattle	= 0;
			pXpInfo->idBattleSource	= ID_NONE;
		}
	}

	for(int i = 0; i < setUser.size(); i++)
	{
		CUser* pUser = setUser[i];
		MK_DEFENCE_INFO* pXpInfo = pUser->QueryDefenceInfo();
		if(!pXpInfo)
			continue;

		CFamily* pFamily = NULL;
		if(pUser->QueryFamilyAttr())
			pFamily = pUser->QueryFamilyAttr()->QueryFamily();
		if(!pFamily)
		{
			ASSERT(!"pFamily");
			continue;
		}

		int nPercent = pFamily->GetInt(FAMILYDATA_STAR_TOWER) * 10 + 30;
		if(nPercent >= 70)
			nPercent	= 70;

		OBJID idBattleSource = ID_NONE;
		int nOfferBattle = 0;
		int nSelfBattle = this->GetShareBattle(pUser);
		int nMaxBattle = nSelfBattle;
		for(int j = 0; j < setUser.size(); j++)
		{
			if(j == i)
				continue;
			CUser* pTarget = setUser[j];
			if(pTarget->GetMapID() != pUser->GetMapID())
				continue;
			if(!pFamily->IsMember(pTarget->GetID()))
				continue;
			if(!pTarget->IsAlive())
				continue;

			int nBattle = this->GetShareBattle(pTarget);
			if(nBattle > nMaxBattle)
			{
				idBattleSource	= pTarget->GetID();
				nMaxBattle		= nBattle;
			}
		}

		if(idBattleSource)
		{
			nOfferBattle = (nMaxBattle - nSelfBattle) * nPercent / 100;
			if(nOfferBattle >= nSelfBattle)
				nOfferBattle	= nSelfBattle;

			CBattleLimitData* pLimitData = BattleLimitSet()->GetBattleLimit(nSelfBattle);
			IF_OK(pLimitData)
			{
				if(nOfferBattle >= pLimitData->GetInt(BATTLELIMITDATA_FAMILY_BATTLE_LIMIT))
					nOfferBattle	= pLimitData->GetInt(BATTLELIMITDATA_FAMILY_BATTLE_LIMIT);
			}
		}

		if(pXpInfo->nBattle >= nOfferBattle)
		{
			nOfferBattle	= 0;
			idBattleSource	= ID_NONE;
		}

		bool bChanged = (pXpInfo->idBattleSource != idBattleSource || pXpInfo->nOfferBattle != nOfferBattle);
		pXpInfo->nOfferBattle	= nOfferBattle;
		pXpInfo->idBattleSource	= idBattleSource;
		LOGDUMP("[%s] self_battle:%u idBattleSource:%u offer_battle:%u\n", pUser->GetName(), nSelfBattle, idBattleSource, nOfferBattle);
		if(bChanged)
		{
			if(idBattleSource)
				pXpInfo->nBattle	= 0;

			long arrData[2];
			arrData[0]	= idBattleSource;
			arrData[1]	= nOfferBattle;
			CMsgDataArray msg;
			IF_OK(msg.Create(_DATAARRAY_TEAM_FAMILY_SHARE_BATTLE, 2, arrData))
				pUser->SendMsg(&msg);
			LOGDUMP("Send battle shared to Client.\n");
		}
	}
}

void CTeam::SendQueryTeamInfo(CUser* pUser)
{
	CHECK(pUser);

	long lData[9];
	lData[0] = GetLeader();
	lData[1] = m_tCreate;
	lData[2] = (BYTE)IsCloseAutoInvite();
	lData[3] = (BYTE)IsClosed();
	lData[4] = (BYTE)IsCloseMoney();
	lData[5] = (BYTE)IsCloseItem();
	lData[6] = (BYTE)IsCloseEudemonAccess();
	lData[7] = (BYTE)IsCloseEquipAccess();
	lData[8] = (BYTE)IsCloseGemAccess();
	CMsgDataArray	msg;
	IF_OK(msg.Create(_DATAARRAY_QUERY_OTHER_TEAM_INFO, 9, lData))
		pUser->SendMsg(&msg);
}

void CTeam::SendQueryMemberList(CUser* pUser)
{
	CHECK(pUser);

	CMsgTeamMember	msg;
	IF_NOT(msg.Create(_MSG_TEAMMEMBER_BY_QUERY))
		return;
	for(int i = 0; i < GetMemberAmount(); i++)
	{
		CUser* pMember = UserManager()->GetUser(GetMemberByIndex(i));
		if(!pMember)
			continue;
		msg.Append(pMember);
	}
	pUser->SendMsg(&msg);
}
