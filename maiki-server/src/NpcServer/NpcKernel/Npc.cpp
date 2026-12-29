#include "AllMsg.h"
#include "Npc.h"
#include "NpcWorld.h"
#include "DynaNpcGen.h"
#include "AiScript.h"
#include "MagicType.h"
#include "Global.h"
#include "GameLogicFunc.h"

extern ISingleObjSet2<CNpcType>*		g_pNpcTypeSet;
extern ISingleObjSet2<CNpcGenerator>*	g_pNpcGenSet;

MYHEAP_IMPLEMENTATION(CNpc,s_heap)
CNpc::CNpc()
	: m_bLocked(false)
{
	SetObjType(OBJ_NPC);
	m_id				= ID_NONE;
	m_pType				= NULL;

	m_nActMode			= MODE_IDLE;

	m_tAction.SetInterval(0);

	memset(&m_setEffect, 0, sizeof(m_setEffect));
	m_nDir				= 0;
	m_nPose				= 0;

	m_idAtkMe			= ID_NONE;
	m_bAtkFirst			= ID_NONE;
	m_idActTarget		= ID_NONE;
	m_idMoveTarget		= ID_NONE;

	m_bAheadPath		= true;
	m_nPathLen			= 0;

	m_tMove.SetInterval(0);

	m_bDie				= false;
	m_lnkThis.Init(Cast<IRole>(this));

	m_pAiScript			= NULL;
	m_idSearchTarget	= ID_NONE;
	m_idTrapKill		= ID_NONE;
	m_dwTrapKillTime	= 0;
	m_nMaxLife			= 0;
}
CNpc::~CNpc()
{
	SAFE_RELEASE(m_pAiScript);
	m_pMove->LeaveMap();

	if(m_pGenerator != NULL)
	{
		if(this->GetID() != MONSTERID_FIRST)
			NpcManager()->QueryRecycle()->push(this->GetID());

		if(!m_bDie)
			m_pGenerator->DeleteNpc(this->GetID());
	}
}

bool CNpc::Create(OBJID idNpc, int nType, OBJID idMap, int nPosX, int nPosY, OBJID idGenerator,
					OBJID idOwner, int nOwnerType, int nData, int nAiType)
{
	CHECKF(idNpc != ID_NONE);

	m_pType		= g_pNpcTypeSet->GetObj(nType);
	CHECKF(m_pType);

	if(nAiType == 1 || nAiType == 2)
	{
		m_pAiScript	= CAiScript::CreateNew();
		CHECKF(m_pAiScript);
		if(nAiType == 1)
			m_pAiScript->Create(this, 1, NULL);
		else if(nAiType == 2)
			m_pAiScript->Create(this, 2, &nData);
	}
	else
	{
	IGenerator* pGenerator	= g_pNpcGenSet->GetObj(idGenerator)->QueryInterface();
	CHECKF(pGenerator);
	if(!IsMonsterID(idNpc) && pGenerator->GetPosX() == 0 && pGenerator->GetPosY())
	{
		m_pGenerator	= CDynaNpcGen::CreateNew(pGenerator, idMap, nPosX, nPosY);
		CHECKF(m_pGenerator);
	}
	else
	{
		m_pGenerator	= pGenerator;
	}
	}

	m_id			= idNpc;
	memset(&m_setEffect, 0, sizeof(m_setEffect));

	m_nMaxLife		= m_pType->GetInt(NPCTYPEDATA_LIFE);
	m_nCurrLife		= m_pType->GetInt(NPCTYPEDATA_LIFE);
	m_nCurrPower	= m_pType->GetInt(NPCTYPEDATA_MANA);

	m_tAction.SetInterval(::CutTrail((m_pType->GetInt(NPCTYPEDATA_ATKSPEED)*3)/1000, THINK_SECS));
	m_tAction.Update();
	m_tMove.SetInterval(m_pType->GetInt(NPCTYPEDATA_MOVESPEED));
	m_tMove.Update();
	m_tDormancy.SetInterval(DORMANCY_SECS);
	m_tDormancy.Update();
	m_tUnknown40.SetInterval(::RandGet(1) + 2);
	m_tUnknown40.Update();

	m_idOwner		= idOwner;
	m_nOwnerType	= nOwnerType;
	if(m_idOwner == ID_NONE)
		m_nOwnerType	= OWNER_NONE;
	if(IsLockUser())
	{
		m_idActTarget	= (OBJID)nData;
		m_idMoveTarget	= m_idActTarget;
		m_nActMode		= MODE_ATTACK;
	}

	CMapPtr pMap	= MapManager()->QueryMap(idMap);
	CHECKF(pMap);
	CHECKF(nPosX >= 0 && nPosX < pMap->GetWidth());
	if(!(nPosY >= 0 && nPosY < pMap->GetHeight()))
	{
		LOGERROR("Error posY:[%d] at mapid[%u] gen_id[%u].", nPosY, idMap, idGenerator);
		return false;
	}

	m_pMove->Create(Cast<INpc>(this));
	QueryMove()->EnterMap(idMap, nPosX, nPosY);
	if(!GetMap())
	{
		LogSave("Error: CNpc::Create can't find mapid(%u)!", idMap);
		return false;
	}
	if(IsDormancyEnable())
	{
		if(GetMap()->SetDormancy(GetPosX(), GetPosY()))
			this->ChangeMode(MODE_DORMANCY);
	}

	if(m_pGenerator)
		m_pGenerator->GeneratorOK(this->GetID());
	LoadMagic();

	return true;
}

bool CNpc::ProcessEscape()
{
	if(!IsEscapeEnable())
	{
		ASSERT(!"CNpc::ProcessEscape()");
		ChangeMode(MODE_IDLE);
		return true;
	}

	{
		IRole* pRole = UserManager()->QueryRole(m_idActTarget);
		if((IsGuard()||IsPkKiller()) && pRole)
		{
			JumpPos(pRole->GetPosX(), pRole->GetPosY(), GetDir());
			this->ChangeMode(MODE_FORWARD);
			return true;
		}
	}

	if(m_nPathLen == 0)
		FindPath(GetInt(NPCTYPEDATA_VIEWRANGE)*2);

	if(m_idActTarget == ID_NONE)
	{
		ChangeMode(MODE_IDLE);
		return true;
	}
	else if(m_idActTarget != ID_NONE && m_nPathLen == 0)
	{
		ChangeMode(MODE_FORWARD);
		return true;
	}
	else
	{
		PathMove(WALKMODE_RUN);
		return true;
	}
}

bool CNpc::IsAttackEnable(IRole* pTarget)
{
	CHECKF(pTarget);

	if(pTarget->GetID() == GetID())
		return false;
	if(!pTarget->IsAlive())
		return false;
	if(pTarget->IsWing() && !IsWing() && IsCloseAttack())
		return false;
	if(!IsGuard() && !IsPkKiller() && !IsEvilKiller())
	{
		if(!(GetInt(NPCTYPEDATA_ATKUSER) & ATKUSER_SEE_LURKER) && pTarget->IsLurker())
			return false;
		if(pTarget->IsEffectState())
			return false;
	}

	return true;
}

bool CNpc::IsTargetInRange(IRole* pRole)
{
	return pRole && pRole->IsAlive() && IsAttackEnable(pRole)
			&& this->Distance(pRole->GetPosX(), pRole->GetPosY()) <= GetAttackRange(pRole->GetSizeAdd());
}

bool CNpc::IsAttackTarget(IRole* pTarget)
{
	CHECKF(pTarget);

	if(!IsAttackEnable(pTarget))
		return false;

	CNpc* pNpc = pTarget->QueryInterface((CNpc**)NULL);
	if(pNpc)
	{
		return IsEvil() && pNpc->IsRighteous()
				|| IsRighteous() && pNpc->IsEvil()
				|| TestEffect(KEEPEFFECT_CONFUSION);
	}

	CUser* pUser = pTarget->QueryInterface((CUser**)NULL);
	if(!pUser)
		return false;

	return IsGuard() && pUser->IsCrime()
			|| IsPkKiller() && pUser->IsPker()
			|| IsEvilKiller() && pUser->IsVirtuous()
			|| IsEvil() && !(IsPkKiller()||IsEvilKiller())
			|| IsSynPet() && (IsOpposedSyn(pUser->GetSynID())||pUser->TestEffect(KEEPEFFECT_SYNCRIME))
			|| !IsGuard() && !IsPkKiller() && !IsEvilKiller() && pUser->TestEffect(KEEPEFFECT_ATTRACT_MONSTER)
			|| TestEffect(KEEPEFFECT_CONFUSION);
}

bool CNpc::ProcessAttack()
{
	IRole* pRole = UserManager()->QueryRole(m_idActTarget);
	if(IsTargetInRange(pRole))
	{
		if(m_tAction.ToNextTime())
		{
			if(GetMap()->IsSuperposition(QueryRole()))
			{
				m_bAheadPath = false;
				DetectPath(-1);
				m_bAheadPath = true;
				if(m_nPathLen)
				{
					PathMove(WALKMODE_SHIFT);
				}
			}

			if(m_bAttackFlag)
			{
				m_bAttackFlag = false;
			}
			else
			{
				ChangeMode(MODE_FORWARD);
				return true;
			}
		}
		return true;
	}

	if(FindNewTarget())
	{
		IRole* pRole = UserManager()->QueryRole(m_idMoveTarget);
		if(pRole && pRole->IsAlive()
				&& this->Distance(pRole->GetPosX(), pRole->GetPosY()) > GetAttackRange(pRole->GetSizeAdd()))
		{
			if(m_nPathLen != 0 && IsMoveEnable())
			{
				ChangeMode(MODE_FORWARD);
				return true;
			}
			else
			{
				ChangeMode(MODE_IDLE);
				return true;
			}
		}
		return true;
	}

	ChangeMode(MODE_IDLE);
	return true;
}

bool CNpc::ProcessForward()
{
	if(IsTrapKill())
	{
		if(m_nPathLen > 0)
			PathMove(WALKMODE_MOVE);
		return true;
	}

	IRole* pRole = UserManager()->QueryRole(m_idMoveTarget);
	if(IsTargetInRange(pRole))
	{
		if(!IsGuard() && !IsMoveEnable() && IsFarWeapen()&& !m_bAheadPath && m_nPathLen > 0)
		{
			if(PathMove(WALKMODE_RUN))
				return true;
		}

		ChangeMode(MODE_ATTACK);
		return true;
	}

	POINT pos = m_pGenerator->GetCenter();
	if((IsGuard()||IsPkKiller()||IsFastBack()) && m_pGenerator->IsTooFar(GetPosX(), GetPosY(), GUARD_LEAVEDISTANCE))
	{
		m_idActTarget	= ID_NONE;
		m_idMoveTarget	= m_idActTarget;
		FarJump(pos.x, pos.y, GetDir());
		ClearPath();
		ChangeMode(MODE_IDLE);
		return true;
	}

	if((IsGuard()||IsPkKiller()||IsEvilKiller()) && pRole && Distance(pRole->GetPosX(), pRole->GetPosY()) >= PKKILLER_JUMPDISTANCE)
	{
		JumpPos(pRole->GetPosX(), pRole->GetPosY(), GetDir());
		return true;
	}

	if(m_nPathLen == 0)
	{
		if(FindNewTarget())
		{
			if(m_nPathLen == 0)
			{
				if(IsJumpEnable())
				{
					IRole* pRole = UserManager()->QueryRole(m_idMoveTarget);
					IF_OK(pRole)
						JumpBlock(pRole->GetPosX(), pRole->GetPosY(), GetDir());
					return true;
				}
				else
				{
					ChangeMode(MODE_IDLE);
					return true;
				}
			}
			else
			{
				return false;
			}
		}
		else
		{
			ChangeMode(MODE_IDLE);
			return true;
		}
	}
	else
	{
		if(GetInt(NPCTYPEDATA_LEVEL) > 30 && m_nPathLen > 3)
		{
			if(m_nPathLen <= 9)
			{
				IRole* pTarget = UserManager()->QueryRole(m_idMoveTarget);
				if(pTarget)
					FindPath(pTarget, 0);
			}
			else if(m_tUnknown40.ToNextTime())
				FindNewTarget();
		}

		if(m_idMoveTarget != ID_NONE)
			PathMove(WALKMODE_RUN);
		else
			PathMove(WALKMODE_MOVE);
		return true;
	}
}

bool CNpc::ProcessIdle()
{
	if(IsLockUser())
	{
		CMsgAction	msg;
		IF_OK(msg.Create(GetID(), GetPosX(), GetPosY(), GetDir(), actionDie))
			SendMsg(&msg);
	}

	if(IsTrapKill() && m_nPathLen > 0)
		return true;
	if(!IsGuard() && !IsPkKiller() && !IsEvilKiller() && ProcessMagic())
		return true;

	if(!( IsGuard()||IsPkKiller()||IsEvilKiller() ))
	{
		if(m_nPathLen > 0)
		{
			PathMove(WALKMODE_MOVE);
			return true;
		}

		if(!( IsFastBack() && !m_pGenerator->IsInRegion(GetPosX(), GetPosY()) ))
		{
			if(!m_tAction.ToNextTime())
				return true;
		}
	}

	m_idAtkMe	= ID_NONE;
	m_bAtkFirst	= false;
	if(IsActiveEnable() && FindNewTarget())
	{
		IRole* pRole = UserManager()->QueryRole(m_idMoveTarget);
		ASSERT(pRole);
		if(pRole)
		{
			int nDistance = this->Distance(pRole->GetPosX(), pRole->GetPosY());
			if(nDistance <= GetAttackRange(pRole->GetSizeAdd()))
			{
				ChangeMode(MODE_ATTACK);
				return false;
			}
			else if(IsMoveEnable())
			{
				if(m_nPathLen == 0)
				{
					if(!IsEscapeEnable() || ::RandGet(100) < 80)
						return true;

					ChangeMode(MODE_ESCAPE);
					return false;
				}
				else
				{
					ChangeMode(MODE_FORWARD);
					return false;
				}
			}
		}
		else
		{
			LOGWARNING("npc: [%d][%d], target id: [%d]", GetID(), m_pType->GetID(), m_idMoveTarget);
		}
	}

	if(( IsGuard()||IsPkKiller()||IsEvilKiller() ))
	{
		if(m_nPathLen > 0)
		{
			PathMove(WALKMODE_MOVE);
			return true;
		}

		if(!m_tAction.ToNextTime())
			return true;
	}

	if(!IsMoveEnable())
		return true;

	if(m_pGenerator->IsInRegion(GetPosX(), GetPosY()))
	{
		if(IsGuard()||IsPkKiller()||IsEvilKiller())
		{
			if(::RandGet(GUARD_RANDOMMOVE_RATE) == 0
				&& m_pGenerator->GetWidth()>1 || m_pGenerator->GetHeight()>1)
			{
				int x = ::RandGet(m_pGenerator->GetWidth()) + m_pGenerator->GetPosX();
				int y = ::RandGet(m_pGenerator->GetHeight()) + m_pGenerator->GetPosY();
				if(FindPath(x, y))
					PathMove(WALKMODE_MOVE);
			}
		}
		else
		{
			if(::RandGet(RANDOMMOVE_RATE) == 0)
			{
				int nDir = ::RandGet(MAX_DIRSIZE);
				if(TestPath(nDir))
					PathMove(WALKMODE_MOVE);
			}
		}
	}
	else
	{
		if((IsGuard()||IsPkKiller()||IsFastBack()) || ::RandGet(RANDOMMOVE_RATE) == 0)
		{
			POINT pos;
			pos = m_pGenerator->GetCenter();
			if(FindPath(pos.x, pos.y))
			{
				PathMove(WALKMODE_MOVE);
			}
			else if(IsGuard()||IsPkKiller()||IsJumpEnable())
			{
				JumpBlock(pos.x, pos.y, GetDir());
			}
		}
	}

	return true;
}

bool CNpc::CheckDormancy()
{
	if(!m_tDormancy.ToNextTime())
		return false;

	if(GetMap() && GetMap()->SetDormancy(GetPosX(), GetPosY()))
	{
		ChangeMode(MODE_DORMANCY);
		return true;
	}
	return false;
}

void CNpc::BeAttack(IRole* pRole)
{
	if(m_pAiScript)
	{
		m_pAiScript->BeAttack(pRole);
		return;
	}

	GetID(); pRole->GetID();
	m_idTrapKill	= ID_NONE;
	m_idAtkMe	= pRole->GetID();

	if(!IsAlive())
		return ;
	if(!IsMoveEnable())
		return ;

	if(IsDormancy())
		WakeUp();

	if(IsEscapeEnable())
	{
		if((GetInt(NPCTYPEDATA_ATKUSER) & ATKUSER_PASSIVE) == 0)
		{
			m_idActTarget	= pRole->GetID();
			m_idMoveTarget	= m_idActTarget;
			ChangeMode(MODE_ESCAPE);
			return ;
		}

		if(GetLife() < GetInt(NPCTYPEDATA_ESCAPELIFE))
		{
			ChangeMode(MODE_ESCAPE);
			return ;
		}
	}

	int nDistance = this->Distance(pRole->GetPosX(), pRole->GetPosY());
	if(IsFarWeapen() && !pRole->IsFarWeapen() && nDistance <= SHORTWEAPON_RANGE_LIMIT)
	{
		m_idActTarget	= pRole->GetID();
		m_idMoveTarget	= m_idActTarget;

		int	nSteps = GetAttackRange(pRole->GetSizeAdd()) - nDistance;
		FindPath(nSteps);
		if(m_nPathLen > nSteps)
			m_nPathLen	= nSteps;
		ChangeMode(MODE_FORWARD);
		return;
	}

	if(!IsAttackEnable(pRole))
		return ;
	if(m_nActMode < MODE_FORWARD)
	{
		if(m_nActMode == MODE_ESCAPE && ::RandGet(100) < 80)
			return ;

		m_idActTarget	= pRole->GetID();
		m_idMoveTarget	= m_idActTarget;

		if(::RandGet(100) < 80)
		{
			ChangeMode(MODE_FORWARD);
			FindPath(pRole->GetPosX(), pRole->GetPosY());
			if(m_nPathLen > 0)
				return ;
		}

		if(IsEscapeEnable())
		{
			ChangeMode(MODE_ESCAPE);
			FindPath(pRole->GetPosX(), pRole->GetPosY(), GetInt(NPCTYPEDATA_VIEWRANGE));
		}
		return ;
	}
}

void CNpc::OnTimer()
{
	if(m_pAiScript)
	{
		m_pAiScript->OnTimer();
		if(m_pMove)
			m_pMove->OnTimer();
		return;
	}

	if(CheckDormancy())
		return ;

	if(!IsAlive() || IsLocked() || !IsActive())
		return;

	for(int i = 0; i < 4; i++)
	{
		switch(m_nActMode)
		{
		case	MODE_ESCAPE:
			DEBUG_TRY
			if(ProcessEscape())
				return;
			DEBUG_CATCH("Npc::ProcessEscape()")
			break;
		case	MODE_ATTACK:
			DEBUG_TRY
			if(ProcessAttack())
				return;
			DEBUG_CATCH("Npc::ProcessAttack()")
			break;
		case	MODE_FORWARD:
			DEBUG_TRY
			if(ProcessForward())
				return;
			DEBUG_CATCH("Npc::ProcessForward()")
			break;
		case	MODE_IDLE:
			DEBUG_TRY
			if(ProcessIdle())
				return;
			DEBUG_CATCH("Npc::ProcessForward()")
			break;
		}
	}
}

bool CNpc::ChangeMode(int nNewMode)
{
	switch(nNewMode)
	{
	case	MODE_DORMANCY:
		{
			m_nMaxLife		= m_pType->GetInt(NPCTYPEDATA_LIFE);
			m_nCurrLife		= m_pType->GetInt(NPCTYPEDATA_LIFE);
			m_nCurrPower	= m_pType->GetInt(NPCTYPEDATA_MANA);
		}
		break;
	case	MODE_ATTACK:
		{
			Attack();
		}
		break;
	case	MODE_IDLE:
		{
		}
		break;
	}

	if(nNewMode != MODE_FORWARD)
		ClearPath();

	m_nActMode	= nNewMode;
	return true;
}

bool CNpc::FindPath(IRole* pTarget, int nEscapeSteps)
{
	CHECKF(GetMap());

	m_bAheadPath	= (nEscapeSteps == 0);
	ClearPath();

	if(!pTarget)
	{
		m_idActTarget = ID_NONE;
		m_idMoveTarget	= m_idActTarget;
		ClearPath();
		return false;
	}
	CHECKF(pTarget->GetID() == m_idMoveTarget);
	int x = pTarget->GetPosX();
	int y = pTarget->GetPosY();
	if(!pTarget->IsAlive() || this->Distance(x, y) > 54)
	{
		m_idActTarget = ID_NONE;
		m_idMoveTarget	= m_idActTarget;
		ClearPath();
		return false;
	}

	if(!FindPath(x, y, nEscapeSteps))
		return false;

	if(m_nPathLen > 0)
	{
		int nDir	= m_bufPath[0] % MAX_DIRSIZE;
		if(!GetMap()->IsMoveEnable(GetPosX(), GetPosY(), nDir, GetSizeAdd()))
		{
			DetectPath(nDir);
			return m_nPathLen != 0;
		}

		if(m_bAheadPath && pTarget->Distance(m_posTarget.x, m_posTarget.y)
						>= pTarget->Distance(GetPosX(), GetPosY())
				|| !m_bAheadPath && pTarget->Distance(m_posTarget.x, m_posTarget.y)
						<= pTarget->Distance(GetPosX(), GetPosY()) )
		{
			ClearPath();
			return false;
		}
	}

	return m_nPathLen != 0;
}

bool CNpc::FindPath(int nEscapeSteps )
{
	return FindPath(UserManager()->QueryRole(m_idMoveTarget), nEscapeSteps);
}

bool CNpc::FindPath(int x, int y, int nEscapeSteps )
{
	ClearPath();

	if(x == GetPosX() && y == GetPosY())
		return false;

	char	buf[_MAX_PATHSTEP + sizeof(PASSPATH0)];
	PASSPATH0* pPath = (PASSPATH0*)buf;
	POINT	posSource, posTarget;
	posSource.x	= GetPosX();
	posSource.y	= GetPosY();
	posTarget.x	= x;
	posTarget.y	= y;
	GetMap()->QueryMapData()->FindPath(pPath, sizeof(buf), posSource, posTarget, QueryRoleAttr(), nEscapeSteps);
	m_posTarget		= pPath->posStop;
	memcpy(m_bufPath, pPath->pPath, pPath->nSize);
	m_nPathLen		= pPath->nSize;

	return m_nPathLen > 0;
}

bool CNpc::DetectPath(int nNoDir)
{
	ClearPath();

	POINT posTarget;
	if(m_idMoveTarget != ID_NONE)
	{
		IRole* pRole = UserManager()->QueryRole(m_idMoveTarget);
		if(pRole)
		{
			posTarget.x = pRole->GetPosX();
			posTarget.y = pRole->GetPosY();
		}
	}
	else
	{
		posTarget = m_pGenerator->GetCenter();
	}
	int nDistOld = Distance(posTarget.x, posTarget.y);
	int nBestDist = nDistOld;
	int	nBestDir	= -1;
	int	nFirstDir	= ::RandGet(MAX_DIRSIZE);
	CMapPtr pMap	= GetMap();
	CHECKF(pMap);
	int nPosX		= GetPosX();
	int nPosY		= GetPosY();
	for(int i = nFirstDir; i < nFirstDir + MAX_DIRSIZE; i++)
	{
		int nDir = i % MAX_DIRSIZE;
		if(nDir != nNoDir)
		{
			if(pMap->IsMoveEnable(nPosX, nPosY, nDir, GetSizeAdd(), NPC_CLIMBCAP))
			{
				int nNewX = nPosX + _DELTA_X[nDir];
				int nNewY = nPosY + _DELTA_Y[nDir];
				int nDist = ::Distance(nNewX, nNewY, posTarget.x, posTarget.y);
				if((nBestDist-nDist) * (m_bAheadPath?1:-1) > 0)
				{
					nBestDist	= nDist;
					nBestDir	= nDir;
				}
			}
		}
	}

	if(nBestDir != -1)
	{
		m_bufPath[0]	= nBestDir;
		m_nPathLen		= 1;
		return true;
	}

	return false;
}

bool CNpc::TestPath(int nDir)
{
	CHECKF(nDir >= 0 && nDir < MAX_DIRSIZE);

	if(GetMap() && GetMap()->IsMoveEnable(GetPosX(), GetPosY(), nDir, GetSizeAdd(), NPC_CLIMBCAP))
	{
		m_bufPath[0]	= nDir;
		m_nPathLen		= 1;
		return true;
	}
	return false;
}

bool CNpc::PathMove(int nMode)
{
	if(nMode == WALKMODE_MOVE)
	{
		if(!m_tMove.ToNextTick(GetInt(NPCTYPEDATA_MOVESPEED)))
			return true;
	}
	else
	{
		if(!m_tMove.ToNextTick(GetInt(NPCTYPEDATA_RUNSPEED)))
			return true;
	}

	if(m_nPathLen <= 0)
		return false;

	int nDir	= m_bufPath[0] % MAX_DIRSIZE;
	m_nPathLen--;
	if(m_nPathLen)
		memmove(m_bufPath, m_bufPath+1, m_nPathLen);

	if(MoveForward(nDir, nMode))
	{
		return true;
	}

	if(DetectPath(nDir) && m_nPathLen)
	{
		m_nPathLen =0;
		return MoveForward(m_bufPath[0], nMode);
	}

	if(IsJumpEnable())
	{
		POINT pos = m_pGenerator->GetCenter();
		return JumpBlock(pos.x, pos.y, GetDir());
	}

	return false;
}

void CNpc::JumpPos(int nPosX, int nPosY, int nDir)
{
	IF_NOT(GetMap()->IsValidPoint(nPosX, nPosY))
		return ;

	ClearPath();
	m_pMove->SetPos(nPosX, nPosY);
	SetDir(nDir);

	{
		CMsgAction	msg;
		if(msg.Create(GetID(), GetPosX(), GetPosY(), nDir, actionJump, nPosX, nPosY))
			SendMsg(&msg);
	}
}

bool CNpc::JumpBlock(int x, int y, int dir)
{
	int nSteps = Distance(x, y);
	if(nSteps <= 0)
		return true;

	CMapPtr pMap	= GetMap();
	CHECKF(pMap);
	int nPosX		= GetPosX();
	int nPosY		= GetPosY();
	for(int i = 1; i < nSteps + 1; i++)
	{
		POINT pos;
		pos.x = nPosX + (x - nPosX) * i / nSteps;
		pos.y = nPosY + (y - nPosY) * i / nSteps;

		if(pMap->IsStandEnable(pos.x, pos.y))
		{
			JumpPos(pos.x, pos.y, dir);
			return true;
		}
	}

	if(pMap->IsStandEnable(x, y))
	{
		JumpPos(x, y, dir);
		return true;
	}
	return false;
}

bool CNpc::FarJump(int x, int y, int dir)
{
	int nSteps = Distance(x, y);
	if(nSteps <= 0)
		return true;

	if(GetMap()->IsStandEnable(x, y))
	{
		JumpPos(x, y, dir);
		return true;
	}

	for(int i = 1; i < nSteps + 1; i++)
	{
		POINT pos;
		pos.x = x + (GetPosX() - x) * i / nSteps;
		pos.y = y + (GetPosY() - y) * i / nSteps;

		if(GetMap()->IsStandEnable(pos.x, pos.y))
		{
			JumpPos(pos.x, pos.y, dir);
			return true;
		}
	}
	return false;
}

OBJID CNpc::GetMapID()
{
	if(GetMap())
		return GetMap()->GetID();
	return ID_NONE;
}

bool CNpc::MoveForward(int nDir, int nMode )
{
	m_nDir	= nDir % MAX_DIRSIZE;
	int	nDirX	= _DELTA_X[m_nDir];
	int	nDirY	= _DELTA_Y[m_nDir];

	int nPosX	= GetPosX();
	int nPosY	= GetPosY();
	int nNewPosX = nPosX + nDirX;
	int nNewPosY = nPosY + nDirY;
	IF_NOT(GetMap()->IsValidPoint(nNewPosX, nNewPosY))
		return false;

	if(GetMap() && GetMap()->IsMoveEnable(nPosX, nPosY, GetDir(), GetSizeAdd()))
	{
		CMsgWalkEx	msg;
		CHECKF(msg.Create(GetID(), nPosX, nPosY, nDir, nMode));
		SendMsg(&msg);

		m_pMove->SetPos(nNewPosX, nNewPosY);
#ifdef	PALED_DEBUG_X
		MSGBUF	szMsg;
		sprintf(szMsg, "(%d,%d)-%u", m_nPosX, m_nPosY, GetID());
		SendMsg(szMsg);
#endif
		return true;
	}
	else
		return false;
}

bool CNpc::KickBack(int nTargX, int nTargY)
{
	IF_NOT(GetMap()->IsValidPoint(nTargX, nTargY))
		return false;

	{
		CMsgAction	msg;
		IF_OK(msg.Create(GetID(), nTargX, nTargY, GetDir(), actionSynchro, nTargX, nTargY))
			SendMsg(&msg);
	}

	ClearPath();
	m_pMove->SetPos(nTargX, nTargY);
	return true;
}

bool CNpc::SynchroPos(int nSourX, int nSourY, int nTargX, int nTargY)
{
	if(GetPosX() != nSourX || GetPosY() != nSourY)
	{
		CMsgAction	msg;
		IF_OK(msg.Create(GetID(), GetPosX(), GetPosY(), GetDir(), actionSynchro, GetPosX(), GetPosY()))
			SendMsg(&msg);
	}
	else if(GetPosX() != nTargX || GetPosY() != nTargY)
	{
		IF_NOT(GetMap()->IsValidPoint(nTargX, nTargY))
			return false;

		ClearPath();
		m_pMove->SetPos(nTargX, nTargY);
	}
	return true;
}

void CNpc::Attack()
{
	if (m_idActTarget == ID_NONE)
		return;

	CMsgInteract	msg;
	if(msg.Create(INTERACT_ATTACK, GetID(), m_idActTarget, GetPosX(), GetPosY()))
		SendMsg(&msg);

	if(m_idAtkMe != m_idActTarget)
		m_bAtkFirst = true;
}

bool CNpc::CheckTarget()
{
	if(m_idActTarget == ID_NONE)
	{
		m_idActTarget	= ID_NONE;
		m_idMoveTarget	= m_idActTarget;
		return false;
	}
	IRole* pRole = UserManager()->QueryRole(m_idActTarget);
	if(!pRole || !pRole->IsAlive())
	{
		m_idActTarget	= ID_NONE;
		m_idMoveTarget	= m_idActTarget;
		return false;
	}
	if(pRole->IsWing() && !IsWing() && IsCloseAttack())
		return false;
	int	nDistance	= GetInt(NPCTYPEDATA_VIEWRANGE);
	int	nAtkDistance = ::CutOverflow(nDistance, GetAttackRange(pRole->GetSizeAdd()));
	int nDist =  this->Distance(pRole->GetPosX(), pRole->GetPosY());
	bool bLurker	= !(GetInt(NPCTYPEDATA_ATKUSER) & ATKUSER_SEE_LURKER) && pRole->IsLurker();
	if(!( nDist <= nDistance && !bLurker || nDist <= nAtkDistance && GetAttackRange(0) > 1 ))
	{
		m_idActTarget	= ID_NONE;
		m_idMoveTarget	= m_idActTarget;
		return false;
	}

	return true;
}

bool CNpc::SearchTarget()
{
	if(!GetMap())
		return false;

	if(IsLockUser() || IsLockOne())
	{
		if(CheckTarget())
		{
			if(IsLockOne())
				return true;
		}
		else
		{
			if(IsLockUser())
				return false;
		}
	}

	m_idSearchTarget	= ID_NONE;
	CUserPtr	pTargetUser = NULL;
	CNpcPtr		pTargetNpc	= NULL;

	int x,y;
	int	nDistance	= GetInt(NPCTYPEDATA_VIEWRANGE);
	FOR_9_BLOCKS(GetMap(), GetPosX(), GetPosY())
	{
		IUserSet* pUserSet	= GetMap()->BlockByIndex(x,y).QueryUserSet();
		for(int i = 0; i < pUserSet->GetAmount(); i++)
		{
			CUserPtr pUser = pUserSet->GetObjByIndex(i);
			if(pUser && IsAttackTarget(pUser->QueryRole()))
			{
				int	nAtkDistance = ::CutOverflow(nDistance, GetAttackRange(pUser->GetSizeAdd()));
				int nDist =  this->Distance(pUser->GetPosX(), pUser->GetPosY());
				if(nDist <= nDistance
					|| nDist <= nAtkDistance && GetAttackRange(0) > 1
					|| (pUser->TestEffect(KEEPEFFECT_ATTRACT_MONSTER) && (!pTargetUser || !pTargetUser->TestEffect(KEEPEFFECT_ATTRACT_MONSTER))))
				{
					nDistance	= nDist;
					m_idSearchTarget	= pUser->GetID();
					pTargetUser		= pUser;
				}
			}
		}
		INpcSet* pNpcSet	= GetMap()->BlockByIndex(x,y).QueryNpcSet();
		for(int i = 0; i < pNpcSet->GetAmount(); i++)
		{
			CNpcPtr pNpc = pNpcSet->GetObjByIndex(i);
			if(pNpc && IsAttackTarget(pNpc->QueryRole()))
			{
				int nDist =  this->Distance(pNpc->GetPosX(), pNpc->GetPosY());
				if(nDist <= nDistance)
				{
					nDistance	= nDist;
					m_idSearchTarget	= pTargetNpc->GetID();
					pTargetNpc	= pNpc;
				}
			}
		}
	}

	if(m_idSearchTarget != ID_NONE
		&& (GetInt(NPCTYPEDATA_ATKUSER) & ATKUSER_ACTIVE) == 0 && !TestEffect(KEEPEFFECT_CONFUSION))
		m_idSearchTarget	= ID_NONE;
	return m_idSearchTarget != ID_NONE;
}

bool CNpc::FindNewTarget()
{
	CMapPtr pMap	= GetMap();
	CHECKF(pMap);

	if(IsLockUser() || IsLockOne())
	{
		if(CheckTarget())
		{
			if(IsLockOne())
				return true;
		}
		else
		{
			if(IsLockUser())
				return false;
		}
	}

	OBJID idOldTarget =  m_idActTarget;
	m_idActTarget = ID_NONE;
	m_idMoveTarget	= m_idActTarget;
	CUserPtr	pTargetUser = NULL;
	IRole*		pTargetRole	= NULL;

	{
		int x,y;
		int	nDistance	= GetInt(NPCTYPEDATA_VIEWRANGE);
		FOR_9_BLOCKS(pMap, GetPosX(), GetPosY())
		{
			IUserSet* pUserSet	= pMap->BlockByIndex(x,y).QueryUserSet();
			for(int i = 0; i < pUserSet->GetAmount(); i++)
			{
				CUserPtr pUser = pUserSet->GetObjByIndex(i);
				if(pUser && IsAttackTarget(pUser->QueryRole()))
				{
					int	nAtkDistance = ::CutOverflow(nDistance, GetAttackRange(pUser->GetSizeAdd()));
					int nDist =  this->Distance(pUser->GetPosX(), pUser->GetPosY());
					if(nDist <= nDistance
						|| nDist <= nAtkDistance && GetAttackRange(0) > 1
						|| (pUser->TestEffect(KEEPEFFECT_ATTRACT_MONSTER) && (!pTargetUser || !pTargetUser->TestEffect(KEEPEFFECT_ATTRACT_MONSTER))))
					{
						nDistance	= nDist;

						m_idActTarget	= pUser->GetID();
						m_idMoveTarget	= m_idActTarget;
						pTargetRole		= pUser->QueryRole();
						pTargetUser		= pUser;
					}
				}
			}
			INpcSet* pNpcSet	= pMap->BlockByIndex(x,y).QueryNpcSet();
			for(int i = 0; i < pNpcSet->GetAmount(); i++)
			{
				CNpcPtr pNpc = pNpcSet->GetObjByIndex(i);
				if(pNpc && IsAttackTarget(pNpc->QueryRole()))
				{
					int nDist =  this->Distance(pNpc->GetPosX(), pNpc->GetPosY());
					if(nDist <= nDistance)
					{
						nDistance	= nDist;
						m_idActTarget	= pNpc->GetID();
						m_idMoveTarget	= m_idActTarget;
						pTargetRole		= pNpc->QueryRole();
					}
				}
			}
		}
	}

	if(m_idActTarget != ID_NONE)
	{
		if(pTargetUser && idOldTarget != pTargetUser->GetID())
		{
			if(IsGuard() && pTargetUser->IsCrime())
			{
				MSGBUF	szMsg;
				sprintf(szMsg, STR_GUARD_CALL_s, pTargetUser->GetName());
				SendMsg(szMsg);
			}
			else if(IsPkKiller() && pTargetUser->IsPker() && m_nActMode == MODE_IDLE)
			{
				MSGBUF	szMsg;
				sprintf(szMsg, STR_PPKER_CALL_s, pTargetUser->GetName());
				SendMsg(szMsg);
			}
		}

		FindPath(pTargetRole, 0);

		if ((GetInt(NPCTYPEDATA_ATKUSER) & ATKUSER_ACTIVE) == 0
			&& !TestEffect(KEEPEFFECT_CONFUSION))
		{
			m_idActTarget = ID_NONE;
		}
		return m_idMoveTarget != ID_NONE;
	}

	return false;
}

bool CNpc::SendMsg(CNetMsg* pMsg)
{
	return NpcWorld()->SendMsg(GetID(), pMsg);
}

bool CNpc::SendMsg(LPCTSTR szMsg)
{
	CHECKF(szMsg);

	CMsgTalk	msg;
	if(msg.Create(GetStr(NPCTYPEDATA_NAME), ALLUSERS_NAME, szMsg))
		return NpcWorld()->SendMsg(GetID(), &msg);

	return false;
}

bool CNpc::IsOpposedSyn(OBJID idSyn)
{
	CHECKF(IsSynPet());

	CSyndicate* pSyn = SynManager()->QuerySyndicate(GetOwnerID());
	CHECKF(pSyn);
	if(GetMap()->IsWarTime())
		return !pSyn->IsFriendly(idSyn);
	else
		return pSyn->IsHostile(idSyn);
}

void CNpc::LockMove(int nMilliSecs)
{
	m_tMove.IncInterval(nMilliSecs, nMilliSecs);
}

bool CNpc::IsActive()
{
	return !TestEffect(KEEPEFFECT_FREEZE) && !TestEffect(KEEPEFFECT_FAINT);
}

bool CNpc::MagicAttack(IRole* pRole, CMagicTypeData* pMagic)
{
	CHECKF(pMagic);
	int		nTarget	= pMagic->GetInt(MAGICTYPEDATA_TARGET);
	IRole*	pThis	= QueryRole();
	if(nTarget == 0 && pThis->GetID() == pRole->GetID())
		return false;
	if(nTarget != 1)
	{
		if((nTarget & 2) && pThis->GetID() != pRole->GetID())
			return false;
		if((nTarget & 0x10) ? pRole->IsAlive() : !pRole->IsAlive())
			return false;
	}
	GetID(); pRole->GetID(); GetPosX(); GetPosY(); pRole->GetPosX(); pRole->GetPosY();
	pMagic->GetInt(MAGICTYPEDATA_TYPE); pMagic->GetStr(MAGICTYPEDATA_NAME); pMagic->GetInt(MAGICTYPEDATA_LEVEL); pMagic->GetInt(MAGICTYPEDATA_GROUND);
	if(GetID() != pRole->GetID())
	{
		int x = GetPosX(), y = GetPosY(), tx = pRole->GetPosX(), ty = pRole->GetPosY();
		int nDir	= -1;
		if(x < tx)			nDir	= (y < ty) ? 7 : ((y == ty) ? 6 : 5);
		else if(x > tx)		nDir	= (y < ty) ? 1 : ((y == ty) ? 2 : 3);
		else if(y >= ty)	nDir	= (y > ty) ? 4 : 8;
		if(nDir != -1 && nDir != GetDir())
		{
			CMsgAction	msg;
			if(msg.Create(GetID(), GetPosX(), GetPosY(), nDir, actionChgDir))
				SendMsg(&msg);
		}
	}

	CMsgInteract	msg;
	IF_OK(msg.Create(INTERACT_MAGICATTACK, GetID(), pRole->GetID(), pRole->GetPosX(), pRole->GetPosY(), pMagic->GetInt(MAGICTYPEDATA_TYPE), pMagic->GetInt(MAGICTYPEDATA_LEVEL)))
		SendMsg(&msg);
	return true;
}

void CNpc::ResetSearch()
{
	ChangeMode(MODE_IDLE);
	m_idSearchTarget	= ID_NONE;
}

bool CNpc::ProcessMagic()
{
	if(!m_tMagic.ToNextTime())
		return false;
	if(m_setMagic.empty())
		return false;

	vector<CMagicTypeData*>	setType;
	for(int i = 0; i < m_setMagic.size(); i++)
	{
		CMagicTypeData* pMagicType = ::QueryMagicType(m_setMagic[i]);
		IF_OK(pMagicType)
			setType.push_back(pMagicType);
	}
	if(setType.empty())
		return false;

	vector<CMagicTypeData*>	setRecruit;
	vector<CMagicTypeData*>	setAttack;
	vector<CMagicTypeData*>	setOther;
	for(int i = 0; i < setType.size(); i++)
	{
		CMagicTypeData* pType = setType[i];
		IF_OK(pType)
		{
			int nSort	= pType->GetInt(MAGICTYPEDATA_SORT);
			if(nSort == 2 || nSort == 0x25)
				setRecruit.push_back(pType);
			else if(pType->GetInt(MAGICTYPEDATA_CRIME))
				setAttack.push_back(pType);
			else
				setOther.push_back(pType);
		}
	}

	if(!setRecruit.empty() && ProcessRecruitMagic(&setRecruit))
		return true;
	if(!setAttack.empty() && ProcessAttackMagic(&setAttack))
		return true;
	if(!setOther.empty())
	{
		CMagicTypeData* pMagic = setOther[::RandGet(setOther.size())];
		IF_OK(pMagic)
		{
			int nSort	= pMagic->GetInt(MAGICTYPEDATA_SORT);
			if(nSort == 6 || nSort == 7 || nSort == 0x23 || nSort == 0x24)
			{
				if(ProcessStatusMagic(pMagic))
					return true;
			}
			else
			{
				if(ProcessAuxiliaryMagic(pMagic))
					return true;
			}
		}
	}
	return false;
}

bool CNpc::ProcessRecruitMagic(vector<CMagicTypeData*>* pSet)
{
	if(pSet->empty())
		return false;
	CMagicTypeData* pMagic = (*pSet)[::RandGet(pSet->size())];
	INpc* pTarget = FindMagicTarget(pMagic, true);
	if(!pTarget)
		return false;
	return MagicAttack(pTarget->QueryRole(), pMagic);
}

bool CNpc::ProcessAttackMagic(vector<CMagicTypeData*>* pSet)
{
	if(pSet->empty())
		return false;
	if(!SearchTarget())
		return false;
	IRole* pRole = UserManager()->QueryRole(m_idSearchTarget);
	if(!pRole)
		return false;
	if(!IsAttackEnable(pRole))
		return false;

	int nDist	= Distance(pRole->GetPosX(), pRole->GetPosY());
	vector<CMagicTypeData*>	setMagic;
	ResetSearch();
	return false;
}

bool CNpc::ProcessStatusMagic(CMagicTypeData* pMagic)
{
	CHECKF(pMagic);

	int		nTarget	= pMagic->GetInt(MAGICTYPEDATA_TARGET);
	if(nTarget & 0x20)
	{
		INpc* pNpc = FindMagicTarget(pMagic, false);
		if(!pNpc)
		{
			ResetSearch();
			return false;
		}
		m_idSearchTarget	= pNpc->GetID();
	}
	else if(!SearchTarget())
	{
		ResetSearch();
		return false;
	}

	IRole* pRole = UserManager()->QueryRole(m_idSearchTarget);
	if(!pRole)
	{
		ResetSearch();
		return false;
	}

	IRole*	pThis	= QueryRole();
	if(nTarget == 0 && pThis->GetID() == pRole->GetID()
		|| nTarget != 1 && ((nTarget & 2) && pThis->GetID() != pRole->GetID() || ((nTarget & 0x10) ? pRole->IsAlive() : !pRole->IsAlive())))
	{
		ResetSearch();
		return false;
	}

	if(Distance(pRole->GetPosX(), pRole->GetPosY()) > pMagic->GetInt(MAGICTYPEDATA_DISTANCE))
	{
		ResetSearch();
		return false;
	}

	int nEffect	= ::GetEffectByStatus(pMagic->GetInt(MAGICTYPEDATA_STATUS));
	if(!nEffect)
	{
		ASSERT(false);
		ResetSearch();
		return false;
	}
	if(pRole->TestEffect(nEffect))
	{
		ResetSearch();
		return false;
	}
	if(!MagicAttack(pRole, pMagic))
	{
		ResetSearch();
		return false;
	}
	return true;
}

bool CNpc::ProcessAuxiliaryMagic(CMagicTypeData* pMagic)
{
	CHECKF(pMagic);

	INpc* pNpc = FindMagicTarget(pMagic, false);
	if(!pNpc)
		return false;

	int		nTarget	= pMagic->GetInt(MAGICTYPEDATA_TARGET);
	IRole*	pRole	= pNpc->QueryRole();
	IRole*	pThis	= QueryRole();
	if(nTarget == 0 && pThis->GetID() == pRole->GetID()
		|| nTarget != 1 && ((nTarget & 2) && pThis->GetID() != pRole->GetID() || ((nTarget & 0x10) ? pRole->IsAlive() : !pRole->IsAlive())))
		return false;

	int nEffect	= ::GetEffectByStatus(pMagic->GetInt(MAGICTYPEDATA_STATUS));
	if(!nEffect)
	{
		ASSERT(!"ProcessAuxiliaryMagic::STATUS");
		return false;
	}
	if(pNpc->TestEffect(nEffect))
		return false;
	return MagicAttack(pNpc->QueryRole(), pMagic);
}

INpc* CNpc::FindMagicTarget(CMagicTypeData* pMagic, bool bFriend)
{
	CHECKF(pMagic);

	int		nTarget	= pMagic->GetInt(MAGICTYPEDATA_TARGET);
	vector<INpc*>	setNpc;
	CMapPtr pMap	= GetMap();
	int nPosX		= GetPosX();
	int nPosY		= GetPosY();
	IRole*	pThis	= QueryRole();

	int x,y;
	FOR_9_BLOCKS(pMap, nPosX, nPosY)
	{
		INpcSet* pNpcSet	= pMap->BlockByIndex(x,y).QueryNpcSet();
		for(int i = 0; i < pNpcSet->GetAmount(); i++)
		{
			INpc* p = pNpcSet->GetObjByIndex(i);
			if(!p)
				continue;
			CNpc* pNpc = NULL;
			p->QueryInterface(GUID_OF(CNpc), (void**)&pNpc);
			IF_NOT(pNpc)
				continue;
			if(!pNpc->IsAlive())
				continue;
			if(pNpc->TestEffect(KEEPEFFECT_LURKER))
				continue;
			if(bFriend)
			{
				if(!(IsEvil() && pNpc->IsEvil() || IsRighteous() && pNpc->IsRighteous()))
					continue;
				if(GetID() == pNpc->GetID())
					continue;
				if(pNpc->GetLife() * 100 / GetLife() >= 30)
					continue;
			}

			IRole* pRole = pNpc->QueryRole();
			if(nTarget == 0)
			{
				if(pThis->GetID() == pRole->GetID())
					continue;
			}
			if(nTarget != 1)
			{
				if((nTarget & 2) && pThis->GetID() != pRole->GetID())
					continue;
				if(nTarget & 0x10)
				{
					if(pRole->IsAlive())
						continue;
				}
				else if(!pRole->IsAlive())
					continue;
			}

			if(Distance(pNpc->GetPosX(), pNpc->GetPosY()) > pMagic->GetInt(MAGICTYPEDATA_DISTANCE))
				continue;
			setNpc.push_back(Cast<INpc>(pNpc));
		}
	}

	if(setNpc.size() > 0)
		return setNpc[::RandGet(setNpc.size())];
	return NULL;
}

void CNpc::ChangeTrapKillUser(OBJID idUser, int nPosX, int nPosY)
{
	DebugMsg("ChangeTrapKillUser: npcid:%d idTrapKillOld:%d  idTrapKillNew:%d m_nActMode:%d m_idAtkMe:%d",
				GetID(), m_idTrapKill, idUser, m_nActMode, m_idAtkMe);
	if(m_idAtkMe != ID_NONE)
	{
		m_idTrapKill	= ID_NONE;
		return;
	}
	if(!IsAlive())
	{
		m_idTrapKill	= ID_NONE;
		return;
	}
	if(m_idTrapKill == idUser)
		return;
	m_idTrapKill	= idUser;
	if(idUser == ID_NONE)
	{
		m_dwTrapKillTime	= idUser;
		return;
	}
	m_dwTrapKillTime	= ::GetTickCount();

	if(nPosX == GetPosX())
		return;
	if(nPosY == GetPosY())
		return;

	int nOldMode	= m_nActMode;
	if(!ChangeMode(MODE_FORWARD))
	{
		m_nActMode	= nOldMode;
		return;
	}
	if(!FindPath(nPosX, nPosY))
	{
		m_nActMode	= nOldMode;
		return;
	}
	DebugMsg("npcid:%d ChangeTrapKillUser(%d,%d)", GetID(), nPosX, nPosY);
	m_idActTarget	= ID_NONE;
	m_idMoveTarget	= m_idActTarget;
}

bool CNpc::IsTrapKill()
{
	return m_idTrapKill != ID_NONE && m_idAtkMe == ID_NONE;
}

void CNpc::LoadMagic()
{
	if(!m_pType)
		return;
	if(!IsMonsterID(GetID()))
		return;

	int nSecs	= m_pType->GetInt(NPCTYPEDATA_MAGIC_FREQUENCY);
	if(nSecs <= 0)
		return;
	m_tMagic.SetInterval(nSecs);
	m_tMagic.Update();

	USHORT	setIdx[3] = { NPCTYPEDATA_MAGIC1, NPCTYPEDATA_MAGIC2, NPCTYPEDATA_MAGIC3 };
	for(int i = 2; i >= 0; i--)
	{
		OBJID	idMagic	= m_pType->GetInt((NPCTYPEDATA)setIdx[i]);
		if(idMagic == ID_NONE)
			continue;
		if(find(m_setMagic.begin(), m_setMagic.end(), idMagic) == m_setMagic.end())
		{
			CMagicTypeData* pMagic = ::QueryMagicType(idMagic);
			IF_OK(pMagic)
				m_setMagic.push_back(idMagic);
		}
	}
}
