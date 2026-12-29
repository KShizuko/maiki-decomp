#include "AllMsg.h"
#include "MapGroup.h"
#include "BattleSystem.h"
#include "MapTrap.h"
#include "MsgMapItem.h"
#include "MsgInteract.h"
#include "MsgMagicEffect.h"
#include "MsgTalk.h"
#include "MapManager.h"
#include "Magic.h"
#include "AiNpc.h"
#include "User.h"
#include "Team.h"
#include "GameAction.h"
#include "RoleManager.h"
#include <math.h>
#include "G_Common.h"

MYHEAP_IMPLEMENTATION(CMapTrap,s_heap)
CMapTrap::CMapTrap()
{
	SetObjType(OBJ_TRAP);

	memset(&m_info, 0, sizeof(m_info));
	m_bDie			= false;
	m_nTimes		= 0;

	m_pType			= NULL;
	m_pMagicType	= NULL;
	m_pBattleSystem	= NULL;
	m_tLifePeriod.Clear();
	m_idUser		= ID_NONE;
	m_pMagic		= NULL;
	m_dwPower		= 0;	m_dwLifePeriod	= 0;	m_dwBlastRange		= 0;	m_dwOwnerLev	= 0;
}

CMapTrap::~CMapTrap()
{
	SAFE_DELETE(m_pBattleSystem);

	SAFE_RELEASE (m_setStatus);

	if(m_pMap)
	{
		m_pMap->DelDataEx(m_info.usPosX, m_info.usPosY, 1);
		m_pMap->LeaveRoom(QueryMapThing(), false);
	}
	if(IsDynaTrapID(GetID()))
		MapManager()->RecycleTrapID(GetID());
	if(m_pMagic)
		m_pMagic->ReleaseByOwner();
}

bool CMapTrap::Init(PROCESS_ID idProcess)
{
	m_nTimes	= m_pType->GetInt(TRAPTYPEDATA_TIMES);

	if(m_pType->GetInt(TRAPTYPEDATA_SORT) == TRAPSORT_DOMAIN || m_pType->GetInt(TRAPTYPEDATA_SORT) == 12)
	{
		m_pMagicType	= MagicTypeSet()->GetObj(m_pType->GetInt(TRAPTYPEDATA_MAGICTYPE));
		CHECKF(m_pMagicType);
	}

	m_setStatus	= CStatusSet::CreateNew(true);
	CHECKF(m_setStatus);

	m_pBattleSystem	= new CBattleSystem(this->m_idProcess, QueryRole());
	CHECKF(m_pBattleSystem);

	m_pMap	= MapManager()->QueryMap(m_info.idMap);
	CHECKF(m_pMap);
	m_pMap->EnterRoom(QueryMapThing(), false);
	SendSelfToBlock();
	m_pMap->AddDataEx(GetPosX(), GetPosY(), 1);

	return true;
}

CMapTrap* CMapTrap::CreateNew(PROCESS_ID idProcess, TRAP_INFO* pInfo, IRole* pUser )
{
	CMapTrap*	pTrap	= new CMapTrap;
	CHECKF(pTrap);
	pTrap->m_idProcess	= idProcess;

	pTrap->m_pType	= TrapTypeSet()->GetObj(pInfo->usType);
	CHECKF(pTrap->m_pType);

	memcpy(&pTrap->m_info, pInfo, sizeof(pTrap->m_info));
	pTrap->m_info.id	= MapManager()->SpawnNewTrapID();
	pTrap->m_info.usLook	= ::MakeLookFace(::MaskLook(pTrap->m_pType->GetInt(TRAPTYPEDATA_LOOK)), ::MaskDir(pTrap->m_info.usLook));

	if(pUser)
		pTrap->m_idUser	= pUser->GetID();
	if(pTrap->m_pType->GetInt(TRAPTYPEDATA_SORT) == TRAPSORT_DOMAIN && pUser)
	{
		pUser->ClrOwnTrap(0);
		pUser->AddOwnTrap(0, pTrap->m_info.id);
	}
	CHECKF(pTrap->Init(idProcess));
	if(pInfo->dwPart4)
		pTrap->SetLifePeriod(pInfo->dwPart4);

	CMsgMapItem	msg;
	IF_OK(msg.Create(MSGMAPITEM_CAST_TRAP, pTrap))
		pTrap->BroadcastRoomMsg(&msg, false);
	if(pTrap->IsTeamSort())
	{
		CMsgMapItem	msgSync;
		IF_OK(msgSync.Create(MSGMAPITEM_SYNCHRO_TRAP, pTrap))
			pTrap->BroadcastRoomMsg(&msgSync, false);
	}
	if(pUser)
		pTrap->m_dwOwnerLev	= pUser->GetLev();

	return pTrap;
}

CMapTrap* CMapTrap::CreateNew(PROCESS_ID idProcess, IRecord* pRes)
{
	CMapTrap*	pTrap	= new CMapTrap;
	CHECKF(pTrap);
	pTrap->m_idProcess	= idProcess;

	OBJID idMap = pRes->GetInt(TRAPDATA_MAPID);
	CGameMap* pMap = MapManager()->GetGameMap(idMap, true);
	if(!pMap)
	{
		::DataLogSave("Invalid maptrap id:%u mapid:%d", pRes->GetInt(TRAPDATA_ID_), idMap);
		pTrap->ReleaseByOwner();
		return NULL;
	}
	int nPosX = pRes->GetInt(TRAPDATA_POS_X);
	int nPosY = pRes->GetInt(TRAPDATA_POS_Y);
	if(nPosX >= pMap->GetWidth() || nPosY >= pMap->GetHeight())
	{
		::DataLogSave("Invalid maptrap position id:%u mapid:%d posx:[%u] posy:[%u]", pRes->GetInt(TRAPDATA_ID_), idMap, nPosX, nPosY);
		pTrap->ReleaseByOwner();
		return NULL;
	}

	pTrap->m_pType	= TrapTypeSet()->GetObj(pRes->GetInt(TRAPDATA_TYPE));
	if(!pTrap->m_pType)
	{
		::DataLogSave("Invalid trap type %d in %d", pRes->GetInt(TRAPDATA_TYPE), pRes->GetInt(TRAPDATA_ID_));
		pTrap->ReleaseByOwner();
		return NULL;
	}

	pTrap->m_info.id			= pRes->GetInt(TRAPDATA_ID_);
	pTrap->m_info.usType		= pRes->GetInt(TRAPDATA_TYPE);
	pTrap->m_info.usLook		= pRes->GetInt(TRAPDATA_LOOK);
	pTrap->m_info.idOwner		= pRes->GetInt(TRAPDATA_OWNERID);
	pTrap->m_info.idMap			= pRes->GetInt(TRAPDATA_MAPID);
	pTrap->m_info.usPosX		= pRes->GetInt(TRAPDATA_POS_X);
	pTrap->m_info.usPosY		= pRes->GetInt(TRAPDATA_POS_Y);

	CHECKF(pTrap->Init(idProcess));
	return pTrap;
}

void CMapTrap::SendShow(IRole* pRole)
{
	CMsgMapItem	msg;
	IF_OK(msg.Create(MSGMAPITEM_SYNCHRO_TRAP, this))
		pRole->SendMsg(&msg);
}

void CMapTrap::BroadcastRoomMsg(CNetMsg* pMsg, bool bSendSelf )
{
	CRole::BroadcastRoomMsg(pMsg, bSendSelf);
}

void CMapTrap::BroadcastRoomMsg(LPCTSTR szMsg, bool bSendSelf )
{
	CMsgTalk	msg;
	if(msg.Create(GetName(), ALLUSERS_NAME, szMsg, NULL, 0xff0000, _TXTATR_SYSTEM, 0, 0))
		this->BroadcastRoomMsg(&msg, bSendSelf);
}

void CMapTrap::OnTimer(time_t tCurr, int* pTimerState)
{
	DEBUG_TRY
	if(!IsAlive())
		return ;

	if(m_tLifePeriod.IsActive() && m_tLifePeriod.IsTimeOut())
	{
		m_tLifePeriod.Clear();
		DelTrap();
		return ;
	}
	if(m_tPart6.IsActive() && !m_tPart6.IsTimeOut())
		return ;

	if (!m_tFight.ToNextTick(GetInterAtkRate()))
		return ;

	int nAttack = 0;
	switch(m_pType->GetInt(TRAPTYPEDATA_SORT))
	{
	case	TRAPSORT_FIREWALL:
		nAttack = ProcessFireWall();
		break;
	case	TRAPSORT_DOMAIN:
		nAttack = ProcessDomain();
		break;
	case	12:
		nAttack = ProcessLure();
		break;
	}

	if(m_pType->GetInt(TRAPTYPEDATA_TIMES) && nAttack)
	{
		if(--m_nTimes <= 0)
			DelTrap();
	}
	DEBUG_CATCH("MapTrp::Timer exception")
}

void CMapTrap::SaveInfo	()
{
}

bool CMapTrap::DelTrap()
{
	if(IsDeleted())
		return true;

	IRole* pOwner = RoleManager()->QueryRole(m_idUser);
	DEBUG_TRY
	if(m_pType->GetInt(TRAPTYPEDATA_SORT) == 12)
	{
		if(pOwner && pOwner->QueryMagic())
			pOwner->QueryMagic()->DelOwnTrap(GetID());
		for(vector<OBJID>::iterator it = m_setRole.begin(); it != m_setRole.end(); it++)
		{
			IRole* pRole = RoleManager()->QueryRole(*it);
			CMonster* pMonster = NULL;
			if(pRole && pRole->QueryObj(OBJ_MONSTER, IPP_OF(pMonster)))
				pMonster->ReleaseLure(GetID());
		}
	}
	if(m_pType->GetInt(TRAPTYPEDATA_SORT) == TRAPSORT_DOMAIN || m_pType->GetInt(TRAPTYPEDATA_SORT) == 12)
	{
		CHECKF(m_pMagicType);
		for(vector<OBJID>::iterator it = m_setRole.begin(); it != m_setRole.end(); it++)
		{
			IRole* pRole = RoleManager()->QueryRole(*it);
			if(pRole)
				pRole->DetachStatus(m_pMagicType->GetInt(MAGICTYPEDATA_STATUS));
		}
	}
	DEBUG_CATCH("OnDelTrapKill exception")

	CMsgMapItem	msg;
	IF_OK(msg.Create(MSGMAPITEM_DROP_TRAP, this))
		BroadcastRoomMsg(&msg, false);
	if(IsTeamSort() && pOwner && pOwner->GetTeam())
	{
		CMsgMapItem	msgTeam;
		if(msgTeam.Create(14, this))
			pOwner->GetTeam()->BroadcastTeamMsg(&msgTeam, NULL);
	}

	m_bDie	= true;
	return true;
}

void CMapTrap::TrapAttack(IRole* pTarget)
{
	CHECK(IsTrapSort());

	if(!m_tFight.ToNextTick(GetInterAtkRate()))
		return ;
	if(!m_tPart6.IsTimeOut())
		return ;

	if(m_pType->GetInt(TRAPTYPEDATA_TIMES))
		--m_nTimes;

	if(!pTarget->IsBeAtkable(0))
		return ;
	if(pTarget->QueryStatus(STATUS_HIDDEN))
		return ;
	IRole* pOwner = RoleManager()->QueryRole(m_idUser);
	if(pOwner && pOwner->IsImmunity(pTarget))
		return ;

	int nAtkMode = m_pType->GetInt(TRAPTYPEDATA_ATKMODE);
	void* pTemp;
	if(!( (nAtkMode & ATKMODE_USER) && pTarget->QueryObj(OBJ_USER, &pTemp)
			|| (nAtkMode & ATKMODE_MONSTER) && pTarget->QueryObj(OBJ_MONSTER, &pTemp) ))
		return ;

	if(pOwner)
		pOwner->CheckCrime(pTarget);

	if((nAtkMode & ATKMODE_NOATTACK) == 0)
	{
		m_pBattleSystem->CreateBattle(pTarget->GetID());
		m_pBattleSystem->ProcAttack_Hand2Hand();
	}

	OBJID idAction = m_pType->GetInt(TRAPTYPEDATA_ACTION);
	if(idAction != ID_NONE)
	{
		if((nAtkMode & ATKMODE_USER))
		{
			CUser* pUser=NULL;
			pTarget->QueryObj(OBJ_USER, IPP_OF(pUser));
			GameAction()->ProcessAction(idAction, pUser, QueryRole());
		}
		else if(nAtkMode & ATKMODE_MONSTER)
		{
			CMonster * pMonster=NULL;
			pTarget->QueryObj(OBJ_MONSTER, IPP_OF(pMonster));

			GameAction()->ProcessAction(idAction, NULL, pMonster->QueryRole());
		}
	}
	if(m_pType->GetInt(TRAPTYPEDATA_TIMES))
	{
		if(m_nTimes <= 0)
			DelTrap();
	}
}

bool CMapTrap::IsAtkable(IRole* pTarget, bool bSendHint, DWORD dwData)
{
	if (!pTarget)
		return false;

	if (!this->IsAlive())
	{
		if (bSendHint)
			this->SendSysMsg(STR_DIE_FORGIVE);
		return false;
	}

	if (!pTarget->IsAlive())
	{
		return false;
	}

	if(GetID() == pTarget->GetID())
		return false;

	if(!pTarget->IsBeAtkable(0))
		return false;
	if(pTarget->QueryStatus(STATUS_HIDDEN))
		return false;

	if (!(this->GetMap() && pTarget->GetMap() && this->GetMap() == pTarget->GetMap()))
		return false;

	return true;
}

int	 CMapTrap::Attack(IRole* pTarget, DAMAGE_INFO* pInfo)
{
	CHECKF(pTarget && pInfo);

	int nTempAdjust = 0;
	int nDamage = CBattleSystem::CalcPower(IsSimpleMagicAtk(), QueryRole(), pTarget, nTempAdjust, true);
	pInfo->nDamage	= nDamage;

	if (nDamage>0 && pTarget->TransferShield(IsSimpleMagicAtk(), QueryRole(), nDamage))
	{
	}
	else
	{
		if(nDamage > 0)
		{
			CUser* pUser = NULL;
			if(pTarget->QueryObj(OBJ_USER, IPP_OF(pUser)))
				nDamage = pUser->ShareDamage(QueryRole(), nDamage, pInfo);
			int nLoseLife = ::CutOverflow(nDamage, (int)pTarget->GetLife());
			if (nLoseLife > 0)
			{
				pTarget->AddAttrib(_USERATTRIB_LIFE, -1*nLoseLife, SYNCHRO_TRUE);
				pInfo->nLifeLost	+= nLoseLife;
			}
		}

		pTarget->BeAttack(IsSimpleMagicAtk(), QueryRole(), nDamage, true);
	}

	return nDamage;
}

void CMapTrap::SendDamageMsg(OBJID idTarget, int nDamage, DAMAGE_INFO* pInfo)
{
	if(IsSimpleMagicAtk())
	{
		CMsgMagicEffect	msg;
		IF_OK(msg.Create(GetID(), m_pType->GetInt(TRAPTYPEDATA_MAGICTYPE), 0, idTarget, nDamage, GetDir()))
			BroadcastRoomMsg(&msg, INCLUDE_SELF);
	}
	else if(IsBowman())
	{
		CMsgInteract msg;
		IF_OK(msg.Create(INTERACT_SHOOT, GetID(), idTarget, GetPosX(), GetPosY(), nDamage))
			BroadcastRoomMsg(&msg, INCLUDE_SELF);
	}
	else
	{
		DWORD dwDmgStyle = pInfo ? pInfo->dwDmgStyle : 0;
		CMsgInteract msg;
		IF_OK(msg.CreateByDmg(INTERACT_ATTACK, GetID(), idTarget, GetPosX(), GetPosY(), nDamage, dwDmgStyle))
			BroadcastRoomMsg(&msg, INCLUDE_SELF);
	}
}

void CMapTrap::Kill(IRole* pTarget, DWORD dwDieWay)
{
	CHECK(pTarget);

	IRole* pOwner = RoleManager()->QueryRole(m_idUser);
	if(pOwner)
	{
		pOwner->Kill(pTarget, dwDieWay);
		return ;
	}

	CMsgInteract msg;
	IF_OK(msg.Create(INTERACT_KILL, this->GetID(), pTarget->GetID(), pTarget->GetPosX(), pTarget->GetPosY(), dwDieWay))
		pTarget->BroadcastRoomMsg(&msg, INCLUDE_SELF);

#ifdef	LOCAL_DEBUG
	CMonster* pMonster;
	if(pTarget->QueryObj(OBJ_MONSTER, IPP_OF(pMonster)))
		LOGERROR("Trap[%u] killed [%s][%d]", GetID(), pMonster->GetName(), pMonster->GetType());
#endif

	pTarget->BeKill(this->QueryRole());
}

int CMapTrap::ProcessFireWall()
{
	int	 nRange		= m_pType->GetInt(TRAPTYPEDATA_SIZE) / 2;
	bool bVertical	= ((m_info.usLook%4) / 2) == 0;

	int nAttack = 0;
	int x,y,z;
	CGameMap* pMap = GetMap();
	FOR_9_BLOCKTHINGS(pMap, GetPosX(), GetPosY())
	{
		IMapThing* pTarget = pMap->QueryThingByIndex(x,y,z);
		void* pTemp;
		IRole* pRole = NULL;
		if(pTarget && GetDistance(pTarget) < nRange && pTarget->QueryRole(IPP_OF(pRole))
				&& !pTarget->QueryObj(OBJ_TRAP, &pTemp) && !pTarget->QueryObj(OBJ_NPC, &pTemp))
		{
			if(!pRole->IsBeAtkable(0))
				continue;
			if(pRole->QueryStatus(STATUS_HIDDEN))
				continue;
			IRole* pOwner = RoleManager()->QueryRole(m_idUser);
			if(pOwner && pOwner->IsImmunity(pRole))
				continue;

			if(!bVertical && pTarget->GetPosX() == GetPosX()
					|| bVertical && pTarget->GetPosY() == GetPosY() )
			{
				if(pOwner)
					pOwner->CheckCrime(pRole);

				m_pBattleSystem->CreateBattle(pTarget->GetID());
				m_pBattleSystem->ProcAttack_Hand2Hand();
				nAttack++;
			}
		}
	}
	return nAttack;
}

bool CMapTrap::IsFriendRole(IRole* pRole)
{
	IRole* pOwner = RoleManager()->QueryRole(m_idUser);
	if(pOwner->GetID() == pRole->GetID())
		return true;
	if(pOwner && pOwner->QueryOwnerUser() && pOwner->QueryOwnerUser()->GetTeam() && pOwner->QueryOwnerUser()->GetTeam()->IsTeamMember(pRole->GetID()))
		return true;
	return false;
}

bool CMapTrap::IsEnemyRole(IRole* pRole)
{
	IRole* pOwner = RoleManager()->QueryRole(m_idUser);
	if(!pOwner)
		return false;
	if(pOwner->GetID() == pRole->GetID())
		return false;
	return !pOwner->IsImmunity(pRole);
}

bool CMapTrap::IsMagicTarget(IRole* pRole)
{
	CMagicTypeData* pType = MagicTypeSet()->GetObj(m_pType->GetInt(TRAPTYPEDATA_MAGICTYPE));
	if(!pType)
		return false;
	if(pType->GetInt(MAGICTYPEDATA_CRIME) == 1)
		return IsFriendRole(pRole);
	return IsEnemyRole(pRole);
}

int CMapTrap::ProcessDomain()
{
	CHECKF(m_pMagicType);

	vector<IRole*>	setRole;
	int x,y,z;
	CGameMap* pMap = GetMap();
	FOR_9_BLOCKTHINGS(pMap, GetPosX(), GetPosY())
	{
		IMapThing* pThing = pMap->QueryThingByIndex(x,y,z);
		IRole* pRole = NULL;
		if(pThing && (pThing->GetObjType() == OBJ_USER || pThing->GetObjType() == OBJ_MONSTER || pThing->GetObjType() == OBJ_EUDEMON)
				&& pThing->QueryRole(IPP_OF(pRole)))
		{
			int nDistance = (int)(sqrt(pow((double)(pRole->GetPosY() - GetPosY()), 2.0) + pow((double)(pRole->GetPosX() - GetPosX()), 2.0)) + 0.5);
			if(nDistance <= m_pType->GetInt(TRAPTYPEDATA_SIZE) && IsMagicTarget(pRole))
				setRole.push_back(pRole);
		}
	}

	for(vector<OBJID>::iterator it = m_setRole.begin(); it != m_setRole.end(); it++)
	{
		IRole* pRole = RoleManager()->QueryRole(*it);
		if(pRole)
		{
			vector<IRole*>::iterator iter = setRole.begin();
			for(; iter != setRole.end(); iter++)
			{
				if(*iter == pRole)
					break;
			}
			if(iter == setRole.end())
				pRole->DetachStatus(m_pMagicType->GetInt(MAGICTYPEDATA_STATUS));
		}
	}

	int nCount = 0;
	for(vector<IRole*>::iterator iter = setRole.begin(); iter != setRole.end(); iter++)
	{
		IRole* pRole = *iter;	if(!pRole) continue;
		OBJID idRole = pRole->GetID();
		vector<OBJID>::iterator it = m_setRole.begin();
		for(; it != m_setRole.end(); it++)
		{
			if(*it == idRole)
				break;
		}
		if(it == m_setRole.end() && IsMagicTarget(pRole))
		{
			pRole->AttachStatus(m_pMagicType->GetInt(MAGICTYPEDATA_STATUS), m_pMagicType->GetInt(MAGICTYPEDATA_POWER), m_pMagicType->GetInt(MAGICTYPEDATA_STEP), m_pMagicType->GetInt(MAGICTYPEDATA_TIMES), 0, 0, 0);
			IRole* pOwner = RoleManager()->QueryRole(m_idUser);
			if(pOwner)
			{
				CMsgMagicEffect	msg;
				IF_OK(msg.Create(this->GetID(), m_pMagicType->GetInt(MAGICTYPEDATA_TYPE), m_pMagicType->GetInt(MAGICTYPEDATA_LEVEL), pRole->GetID(), 0, pOwner->GetDir()))
					pOwner->BroadcastRoomMsg(&msg, true);
			}
			nCount++;
		}
	}

	m_setRole.clear();
	for(vector<IRole*>::iterator iterNew = setRole.begin(); iterNew != setRole.end(); iterNew++)
	{
		if(*iterNew)
			m_setRole.push_back((*iterNew)->GetID());
	}
	return nCount;
}

int CMapTrap::ProcessLure()
{
	CHECKF(m_pMagicType);

	vector<IRole*>	setRole;
	int x,y,z;
	CGameMap* pMap = GetMap();
	FOR_9_BLOCKTHINGS(pMap, GetPosX(), GetPosY())
	{
		IMapThing* pThing = pMap->QueryThingByIndex(x,y,z);
		IRole* pRole = NULL;
		CMonster* pMonster = NULL;
		if(pThing && pThing->GetObjType() == OBJ_MONSTER && pThing->QueryRole(IPP_OF(pRole)) && pRole->IsAlive()
				&& pThing->QueryObj(OBJ_MONSTER, IPP_OF(pMonster)) && pMonster
				&& !pMonster->IsEudemon() && !pRole->IsMonsterTypeFlag() && pMonster->GetType() % 10 == 0)
		{
			int nNameType = CMonster::GetNameType(m_dwOwnerLev, pRole->GetLev());
			if((nNameType == NAME_GREEN || nNameType == NAME_WHITE)
					&& IsInCircleRange(GetPosX(), GetPosY(), pRole->GetPosX(), pRole->GetPosY(), m_pType->GetInt(TRAPTYPEDATA_SIZE)))
				setRole.push_back(pRole);
		}
	}

	for(vector<OBJID>::iterator it = m_setRole.begin(); it != m_setRole.end(); it++)
	{
		IRole* pRole = RoleManager()->QueryRole(*it);
		if(pRole)
		{
			vector<IRole*>::iterator iter = setRole.begin();
			for(; iter != setRole.end(); iter++)
			{
				if(*iter == pRole)
					break;
			}
			if(iter == setRole.end())
			{
				CMonster* pMonster = NULL;
				pRole->QueryObj(OBJ_MONSTER, IPP_OF(pMonster));
				if(pMonster)
					pMonster->ReleaseLure(GetID());
			}
		}
	}

	m_setRole.clear();
	int nCount = 0;
	for(vector<IRole*>::iterator iter = setRole.begin(); iter != setRole.end(); iter++)
	{
		IRole* pRole = *iter;
		CMonster* pMonster = NULL;
		if(pRole && pRole->IsAlive() && pRole->QueryObj(OBJ_MONSTER, IPP_OF(pMonster)))
		{
			m_setRole.push_back(pRole->GetID());
			pMonster->SetLure(GetID());
			nCount++;
		}
	}
	return nCount;
}

void CMapTrap::SetLifePeriod(UINT uiLifePeriod)
{
	m_tLifePeriod.Startup(uiLifePeriod);
	m_dwLifePeriod	= uiLifePeriod;
}

bool CMapTrap::BeAttack(bool bMagic, IRole* pAtker, int nPower, bool bReflectEnable)
{
	IRole* pOwner = RoleManager()->QueryRole(m_idUser);
	if(!pOwner)
		return false;
	if(m_pType->GetInt(TRAPTYPEDATA_SORT) != 13)
		return false;
	if(pOwner != pAtker && pOwner->GetTeam() != pAtker->GetTeam())
		return false;

	m_dwPower	= nPower;
	int x,y,z;
	CGameMap* pMap = GetMap();	DEBUG_TRY
	FOR_9_BLOCKTHINGS(pMap, GetPosX(), GetPosY())
	{
		IMapThing* pThing = pMap->QueryThingByIndex(x,y,z);
		IRole* pRole = NULL;
		CMonster* pMonster = NULL;
		if(!pThing && pThing->GetObjType() == OBJ_MONSTER && pThing->QueryRole(IPP_OF(pRole)) && pRole->IsAlive()
				&& pThing->QueryObj(OBJ_MONSTER, IPP_OF(pMonster)) && pMonster
				&& IsInCircleRange(GetPosX(), GetPosY(), pThing->GetPosX(), pThing->GetPosY(), m_dwBlastRange))
		{
			m_pBattleSystem->CreateBattle(pThing->GetID());
			m_pBattleSystem->ProcAttack_Hand2Hand();
		}
	}
	DelTrap();
	return true;
	DEBUG_CATCH("CMapTrap::BeAttack exception")
	return true;
}

bool CMapTrap::MagicAttack(int nType, OBJID idTarget, int x, int y)
{
	ASSERT(false);
	return false;
}

DWORD CMapTrap::GetMinAtk()
{
	if(m_pType->GetInt(TRAPTYPEDATA_SORT) == 13)
		return m_dwPower;
	return m_pType->GetInt(TRAPTYPEDATA_ATK_MIN);
}

DWORD CMapTrap::GetMaxAtk()
{
	if(m_pType->GetInt(TRAPTYPEDATA_SORT) == 13)
		return m_dwPower;
	return m_pType->GetInt(TRAPTYPEDATA_ATK_MAX);
}

bool CMapTrap::IsTeamSort()
{
	return m_pType->GetInt(TRAPTYPEDATA_SORT) == 12 || m_pType->GetInt(TRAPTYPEDATA_SORT) == 13;
}
