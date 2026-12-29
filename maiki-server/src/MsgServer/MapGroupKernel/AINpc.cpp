#include "AllMsg.h"
#include "GameMap.h"
#include "AINpc.h"
#include "MapGroup.h"
#include "MapItem.h"
#include "basefunc.h"
#include "MapTrap.h"
#include "UserTable.h"
#include "Item.h"
#include "DeadLoop.h"
#include "MsgEffect.h"
#include "DropRuleMap.h"
#include "User.h"
#include "UserManager.h"
#include "RoleManager.h"
#include "MapManager.h"
#include "Npc.h"
#include "Team.h"
#include "Syndicate.h"
#include "Eudemon.h"
#include "UserPackage.h"
#include "Bout.h"
#include "PKGameMgr.h"
#include "SynWarMgr.h"
#include "Statistic.h"
#include "CounterMgr.h"
#include "GameConfig.h"
#include "GameAction.h"
#include "BeautyBeastManager.h"
#include "DropRuleGroup.h"
#include "DropRule_1.h"
#include "StatusMore.h"
#include "Analyst.h"
#include "MsgAiNpcInfo.h"
#include "MsgTrapKill.h"
#include "MsgCallPetInfo.h"
#include "MsgMagicEffect.h"
#include "MsgInteract.h"
#include "MsgItem.h"
extern IIntraMsg*	g_pMapGroupMsg;
int		GetEffectByStatus(int nStatus);
#include "G_Common.h"
const int	RECRUITMAGIC_SECS					= 10;
const int	DEFAULT_MONSTER_MAGIC_LEVEL			= 0;
const int	UNIDENT_PERCENT						= 20;

const int	AUTO_INC_LIFE_SECS					= 10;
const int	AUTO_INC_LIFE_PERCENT				= 10;

const int	SORB_REFLECT_SECS					= 6;

#define EXPLODEMONEY_RATE	100
#define EXPLODEMONEY_DOUBLE	15
MYHEAP_IMPLEMENTATION(CMonster,s_heap)
char	szPetTable[] = _TBL_PET;

CMonster::CMonster()
{
	SetObjType(OBJ_MONSTER);
	m_pType			= NULL;
	m_idNpc			= ID_NONE;
	m_pBattleSystem	= NULL;
	m_pData			= NULL;
	m_dwStatus		= STATUS_NORMAL;

	m_tFootPrint	= 0;
	m_posFootPrint.x	= 0;
	m_posFootPrint.y	= 0;

	m_link.Init(this);
	m_pMagicType	= NULL;
	m_pMagic		= NULL;

	for(int i = 0; i < 6; i++)
		m_pEquip[i]	= NULL;
	m_fPO			= DEFAULT_EUDEMON_POTENTIAL;
	m_dwMaskData	= 0;

	m_bDecRole		= false;

	m_nKillNum		= 0;
	m_nKillNum4Potential	= 0;
	m_idCurrentTrapKill		= ID_NONE;
	m_pDropRule1	= NULL;
	m_dwBeautyInterval	= 0;
	m_tBeautyStart		= 0;

}

CMonster::~CMonster()
{
	if(m_pData)
	{
		if(IsSynPet())
			MapManager()->RecyclePetID(GetID());
		else if(IsCallPet())
			MapManager()->RecycleCallPetID(GetID());

		if(m_pData->GetInt(PETDATA_LIFE) > 0)
			SaveInfo();
		else
			m_pData->DeleteRecord();
		m_pData->Release();
	}
	if(m_idNpc != ID_NONE)
	{
		LeaveMapGroup();
		m_idNpc = ID_NONE;
	}
	if (m_pBattleSystem)
	{
		delete m_pBattleSystem;
		m_pBattleSystem	= NULL;
	}

	if (m_pMagic)
	{
		m_pMagic->SaveInfo();
		m_pMagic->ReleaseByOwner();
	}
	if (m_pDropRule1)
		m_pDropRule1->Release();

	SAFE_RELEASE (m_setStatus);
}

bool CMonster::Create(PROCESS_ID idProcess, IRecordset* pRes)
{
	m_idProcess		= idProcess;

	ASSERT(!m_pData);

	m_pData = CPetData::CreateNew();
	CHECKF(m_pData);
	IF_NOT(m_pData->Create(pRes))
		return false;

	OBJID idType = m_pData->GetInt(PETDATA_TYPE);
	m_pType			= MonsterType()->GetObj(idType);
	CHECKF(m_pType);

	m_nDir			= ::RandGet(8);
	m_pMap			= MapManager()->GetGameMap(m_pData->GetInt(PETDATA_MAPID), false);
	if(!m_pMap)
	{
		m_pData->Release();
		m_pData = NULL;
		return false;
	}

	m_idNpc			= MapManager()->SpawnNewPetID();
	m_nPosX			= m_pData->GetInt(PETDATA_RECORD_X);
	m_nPosY			= m_pData->GetInt(PETDATA_RECORD_Y);
	ClearEffect();
	m_nPose			= POSE_STAND;
	m_idGen			= m_pData->GetInt(PETDATA_GENID);

	m_nCurrLife		= m_pData->GetInt(PETDATA_LIFE);
	m_nCurrMana		= m_pData->GetInt(PETDATA_MANA);
	m_tFight.SetInterval(m_pType->GetInt(NPCTYPEDATA_ATKSPEED));
	m_tFight.Update();

	m_tSorbReflect.Clear();
	m_nTotalDamage	= 0;

	m_pBattleSystem	= new CBattleSystem(this->m_idProcess, this);
	CHECKF(m_pBattleSystem);
	m_setStatus = CStatusSet::CreateNew(true);
	CHECKF(m_setStatus);

	ST_CREATENEWNPC	info;
	memset(&info, 0, sizeof(ST_CREATENEWNPC));
	info.id				= GetID();
	info.usAction		= MSGAINPCINFO_CREATENEW;
	info.usType			= GetType();
	info.ucOwnerType	= m_pData->GetInt(PETDATA_OWNERTYPE);
	info.idOwner		= m_pData->GetInt(PETDATA_OWNERID);
	info.idMap			= GetMap()->GetID();
	info.usPosX			= GetPosX();
	info.usPosY			= GetPosY();
	info.idData			= m_pData->GetInt(PETDATA_GENID);
	info.nData			= GetData();
	info.ucUnknown1D	= false;
	CMsgMonsterInfo	msg;
	IF_OK(msg.Create(&info))
		this->SendMsg(&msg);

	return true;
}

bool CMonster::Create(PROCESS_ID idProcess, CNpcType* pType, const ST_CREATENEWNPC* pInfo, CUser* pUser, OBJID idItem)
{
	CHECKF(pType && pInfo && pUser);

	IF_OK(Create(idProcess, pType, pInfo, pUser->GetName()))
	{
		CHECKF(IsCallPet() || IsEudemon());

		if(IsMagicAtk())
		{
			m_pMagicType	= CMagic::FindMagicType(GetMagicType(), DEFAULT_MONSTER_MAGIC_LEVEL);
			IF_NOT(m_pMagicType)
			{
				LOGERROR("Can't find magic type [%d] in monster type [%d]", GetMagicType(), pType->GetID());
				return false;
			}
		}

		if(IsCallPet())
		{
			CMsgCallPetInfo	msg;
			IF_OK(msg.Create(GetID(), GetLookFace(), pType->GetInt(NPCTYPEDATA_AITYPE), GetPosX(), GetPosY(), idItem))
				pUser->SendMsg(&msg);
		}
		m_pOwner		= pUser->QueryLink(CAutoLink<CUser>());

		if (IsEudemon())
		{
			CMsgUserAttrib msg;
			if (msg.Create(this->GetID(), _USERATTRIB_POTENTIAL, (I64)this->GetPotential()))
				this->SendMsg(&msg);
		}
		return true;
	}
	return false;
}

bool CMonster::Create(PROCESS_ID idProcess, CNpcType* pType, const ST_CREATENEWNPC* pInfo, LPCTSTR pszName )
{
	m_idProcess		= idProcess;

	CHECKF(pType);
	CHECKF(pInfo->id != ID_NONE);

	ST_CREATENEWNPC	info;
	memcpy(&info, pInfo, sizeof(ST_CREATENEWNPC));
	m_idNpc			= pInfo->id;
	m_nDir			= ::RandGet(8);
	m_pMap			= MapManager()->GetGameMap(pInfo->idMap);
	m_nPosX			= pInfo->usPosX;
	m_nPosY			= pInfo->usPosY;
	ClearEffect();
	m_nPose			= POSE_STAND;
	m_idGen			= pInfo->idData;

	m_pType			= pType;

	m_nCurrLife		= m_pType->GetInt(NPCTYPEDATA_LIFE);
	m_nCurrMana		= m_pType->GetInt(NPCTYPEDATA_MANA);
	m_tFight.SetInterval(m_pType->GetInt(NPCTYPEDATA_ATKSPEED));
	m_tFight.Update();

	if(!m_pMap)
		return false;

	if(pInfo->ucUnknown1E == 1 || pInfo->ucUnknown1E == 2)
	{
		m_idBeauty	= pInfo->nData;
		CBeautyBeast* pBeauty = BeautyBeastMgr()->QueryBeauty(m_idBeauty);
		CHECKF(pBeauty);
		if(pInfo->ucUnknown1E == 1)
		{
			pBeauty->SetLeaderID(pInfo->id);
			BEAUTY_INFO* pBeautyInfo = pBeauty->QueryInfo();
			IF_OK(pBeautyInfo)
			{
				m_dwBeautyInterval	= pBeautyInfo->dwInterval;
				m_tBeautyStart		= ::TimeGet(TIME_SECOND);
			}
		}
		else
		{
			pBeauty->AddMonster(pInfo->id);
			info.nData	= pBeauty->GetLeaderID();
		}
	}

	m_pBattleSystem	= new CBattleSystem(this->m_idProcess, this);
	CHECKF(m_pBattleSystem);
	m_setStatus = CStatusSet::CreateNew(true);
	CHECKF(m_setStatus);

	if(!IsEudemon())
	{
		m_pDropRule1 = new CDropRule_1;
		if(m_pDropRule1)
			m_pDropRule1->Create(idProcess, this);
	}

	if(!IsCallPet() && !IsEudemon() && pInfo->usAction != MSGAINPCINFO_CREATEMORE)
	{
		CMsgMonsterInfo	msg;
		IF_OK(msg.Create(&info))
			this->SendMsg(&msg);
	}

	if(!IsSynPet() || pInfo->idOwner == ID_NONE)
		return true;

	m_pData = CPetData::CreateNew();
	IF_OK(m_pData)
	{
		IF_OK(m_pData->Create(GameDataDefault()->GetPetData(), ID_NONE))
		{
			m_pData->SetInt(PETDATA_OWNERID, pInfo->idOwner);
			m_pData->SetInt(PETDATA_OWNERTYPE, pInfo->ucOwnerType);
			m_pData->SetInt(PETDATA_GENID, pInfo->idData);
			m_pData->SetInt(PETDATA_TYPE, pInfo->usType);
			if(pszName)
				m_pData->SetStr(PETDATA_NAME, pszName, _MAX_NAMESIZE);
			else
				m_pData->SetStr(PETDATA_NAME, pType->GetStr(NPCTYPEDATA_NAME), _MAX_NAMESIZE);
			m_pData->SetInt(PETDATA_LIFE, m_nCurrLife);
			m_pData->SetInt(PETDATA_MANA, m_nCurrMana);
			m_pData->SetInt(PETDATA_MAPID, pInfo->idMap);
			m_pData->SetInt(PETDATA_RECORD_X, pInfo->usPosX);
			m_pData->SetInt(PETDATA_RECORD_Y, pInfo->usPosY);
			m_pData->SetInt(PETDATA_DATA, pInfo->nData);
			OBJID idPet = m_pData->InsertRecord();

			if(idPet == ID_NONE)
				return false;
			if(pInfo->ucUnknown1D)
			{
				m_tIncLife.Startup(30);
				m_tIncLife.Update();
			}
			return true;
		}
		else
		{
			SAFE_RELEASE(m_pData);
		}
	}
	return false;
}

void CMonster::OnTimer(time_t tCurr, int* pTimerState)
{
	CAnalystTimer	timer(ANALYST_MONSTER_ONTIMER);

	if(!this->IsAlive() && !m_bLeaveMap)
	{
		if ((m_tDie.IsActive() && m_tDie.GetRemain() < NPCDIEDELAY_SECS/2)
			&& !TestEffect(4)
			&& !this->QueryStatus(STATUS_LOCK))
		{
			this->SetStatus(STATUS_DISAPPEARING);
		}
	}
	if(IsDeleted())
		return ;

	if(m_tIncLife.IsActive() && m_tIncLife.IsTimeOut())
	{
		DelMonster(DEL_NOW);
		return;
	}

	DEBUG_TRY
	if (IsAlive() && m_pType->GetInt(NPCTYPEDATA_MAGIC_TYPE) == SIMPLEMAGIC_RECRUIT && m_tAddLife.IsActive() && m_tAddLife.ToNextTime(RECRUITMAGIC_SECS))
	{
		if(GetLife() < GetMaxLife(1))
		{
			int nAddLife = GetMaxLife(1) * GetRecruitMagicPercent() / 100;
			int nLoseLife = ::CutRange((int)GetMaxLife(1) - (int)GetLife(), (int)0, (int)GetMaxLife(1));
			nAddLife = ::CutOverflow(nAddLife, nLoseLife);
			AddAttrib(_USERATTRIB_LIFE, nAddLife, SYNCHRO_TRUE);

			CMsgMagicEffect	msg;
			IF_OK(msg.Create(GetID(), SIMPLEMAGIC_RECRUIT, 0, GetID(), nAddLife, GetDir()))
				BroadcastRoomMsg(&msg, EXCLUDE_SELF);

			m_nFightPause	+= 1000;
		}
		else
		{
			m_tAddLife.Clear();
		}
	}
	DEBUG_CATCH("CMonster add life");

	DEBUG_TRY
	if (m_tSorbReflect.IsActive() && m_tSorbReflect.ToNextTime())
	{
		if (m_pBattleSystem && m_pBattleSystem->IsActived() && m_nTotalDamage>0)
		{
			IRole* pTarget = this->FindAroundRole(m_pBattleSystem->GetTargetID());
			if (pTarget)
			{
				int nLifeLost = __min(m_nTotalDamage, pTarget->GetLife());
				pTarget->AddAttrib(_USERATTRIB_LIFE, -1*nLifeLost, SYNCHRO_TRUE);
				pTarget->BeAttack(BY_WEAPON, this, nLifeLost);
				if (!pTarget->IsAlive())
					this->Kill(pTarget, DIE_NORMAL);
			}
		}

		m_nTotalDamage = 0;
	}
	DEBUG_CATCH("CMonster sorb reflect timer crash.")

	DEBUG_TRY
	if (m_pBattleSystem && m_pBattleSystem->IsActived()
		&& m_tFight.ToNextTick(GetInterAtkRate() + m_nFightPause)
		&& (!QueryMagic() || !QueryMagic()->IsActive()))
	{
		m_pBattleSystem->ProcAttack_Hand2Hand();
		m_nFightPause	= 0;
	}
	DEBUG_CATCH("CMonster ProcAttack_Hand2Hand");

	if (m_pMagic)
	{
		DEBUG_TRY
		DEADLOOP_CHECK(PID, "QueryMagic()->OnTimer")
		m_pMagic->OnTimer(tCurr);
		DEBUG_CATCH("CMonster magic timer crash.")
	}

	DEBUG_TRY
	IStatusSet* pStatusSet = QueryStatusSet();
	for(int i = pStatusSet->GetAmount()-1; i >= 0; i--)
	{
		IStatus* pStatus = pStatusSet->GetObjByIndex(i);
		if(pStatus)
		{
			pStatus->OnTimer(tCurr);
			OBJID idStatus = pStatus->GetID();
			if(!pStatus->IsValid())
			{
				pStatusSet->DelObj(idStatus);
			}
		}
	}
	DEBUG_CATCH("monster magic poison")

	DEBUG_TRY
	if((IsCallPet() || IsEudemon()) && m_pOwner == NULL)
	{
		if(!IsDeleted())
		{
			LOGERROR("Call pet don't find owner! del self.");
			DelMonster(DEL_NOW);
		}
	}
	DEBUG_CATCH("RoleManager()->QuerySet()->DelObj")

	if(m_dwBeautyInterval && ::TimeGet(TIME_SECOND) - m_tBeautyStart > m_dwBeautyInterval)
	{
		BeautyBeastMgr()->DelBeauty(m_idBeauty);
		m_idBeauty			= ID_NONE;
		m_tBeautyStart		= 0;
		m_dwBeautyInterval	= 0;
		CMsgEffect msg; if(msg.Create(7, GetID())) BroadcastRoomMsg(&msg, false);
	}
}

void CMonster::ClearAllStatus()
{
	for(int i = QueryStatusSet()->GetAmount() - 1; i >= 0; i--)
	{
		IStatus* pStatus = QueryStatusSet()->GetObjByIndex(i);
		if(pStatus)
			QueryStatusSet()->DelObj(pStatus->GetID());
	}
}

bool CMonster::SendMsg(CNetMsg* pMsg)
{
	if ((this->IsEudemon() || this->IsCallPet()) && m_pOwner)
		return m_pOwner->SendMsg(pMsg);
	else
		return MapGroup(PID)->QueryIntraMsg()->SendNpcMsg(m_idNpc, pMsg);
}

void CMonster::BroadcastRoomMsg(CNetMsg* pMsg, bool bSendSelf )
{
	CRole::BroadcastRoomMsg(pMsg, bSendSelf);
}

void CMonster::BroadcastRoomMsg(LPCTSTR szMsg, bool bSendSelf )
{
	CMsgTalk	msg;
	if(msg.Create(GetName(), ALLUSERS_NAME, szMsg, NULL, 0xff0000, _TXTATR_SYSTEM))
		this->BroadcastRoomMsg(&msg, bSendSelf);
}

void CMonster::BroadcastMapMsg(CNetMsg* pMsg, bool bSendSelf )
{
	CMapPtr pMap = this->GetMap();
	if(pMap)
		UserManager()->BroadcastMapMsg(pMap->GetID(), pMsg);
	if(bSendSelf)
	{
		if ((IsCallPet() || IsEudemon()) && m_pOwner)
			m_pOwner->SendMsg(pMsg);
		else
			MapGroup(PID)->QueryIntraMsg()->SendNpcMsg(ID_NONE, pMsg);
	}
}

void CMonster::BroadcastMapMsg(LPCTSTR szMsg, bool bSendSelf )
{
	CMsgTalk	msg;
	if(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, szMsg, NULL, 0xff0000, _TXTATR_SYSTEM))
		this->BroadcastMapMsg(&msg, bSendSelf);
}

bool CMonster::SendSelfToBlock()
{
	CMsgPlayer msg;
	if (msg.Create((IRole*)this))
		this->BroadcastRoomMsg(&msg);

	return true;
}

bool CMonster::SendLeaveFromBlock()
{
	if(!m_bLeaveMap)
	{
		m_bLeaveMap = true;

		CMsgAction	msg;
		if(msg.Create(GetID(), 0, 0, 0, actionLeaveMap))
			this->BroadcastRoomMsg(&msg, INCLUDE_SELF);

		if (this->IsEudemon() && m_pOwner)
			m_pOwner->SendMsg(&msg);
	}

	return true;
}

void CMonster::SendShow(IRole* pRole)
{
	CHECK(pRole);

	CMsgPlayer	msg;
	if(msg.Create((IRole*)this))
		pRole->SendMsg(&msg);
}

bool CMonster::SendSysMsg(const char* fmt, ...)
{
	MSGBUF	szMsg;
    vsprintf( szMsg, fmt, (char*) ((&fmt)+1) );

	CMsgTalk msg;
	if (msg.Create(SYSTEM_NAME, GetName(), szMsg, NULL, 0xff0000, _TXTATR_SYSTEM))
		return this->SendMsg(&msg);

	return false;
}

void CMonster::AddCurrLife(int nAddLife, DWORD dwData)
{
	if(this->GetLife() + nAddLife <= 0)
		m_nCurrLife	= 0;
	else
		m_nCurrLife	= this->GetLife() + nAddLife;
}

bool CMonster::AddAttrib(int idxAttr, __int64 i64Data, int nSynchro)
{
	CMsgUserAttrib	msg;
	if(!msg.Create(GetID(), _USERATTRIB_NONE, _USERATTRIB_NONE))
		return false;

	if(i64Data)
	{
		switch(idxAttr)
		{
		case	_USERATTRIB_LIFE:
			{
				AddCurrLife((int)i64Data, nSynchro);
				if (GetLife()*100/GetMaxLife(1) > MAX_FRENZY_LIFE_PERCENT)
				{
					this->QueryRole()->DetachStatus(STATUS_FRENZY);
				}

				IF_NOT (msg.Append(_USERATTRIB_LIFE, GetLife()))
					return false;
			}
			break;
		case	_USERATTRIB_POTENTIAL:
			{
				if (this->IsEudemon())
				{
					double dPO = __max(0.0, __min((double)m_fPO + (int)i64Data, 100.0));	this->m_fPO = (float)dPO;	const double& m_fPO = dPO;
					IF_NOT (msg.Append(_USERATTRIB_POTENTIAL, (int)m_fPO))
						return false;
				}
			}
			break;
		case	_USERATTRIB_MANA:
			{
					return false;
			}
			break;
		case	_USERATTRIB_EXP:
			{
					return false;
			}
			break;
		case	_USERATTRIB_MONEY:
			{
					return false;
			}
			break;
		default:
			return false;
		}
	}

	if(nSynchro != SYNCHRO_FALSE)
	{
		switch(nSynchro)
		{
		case SYNCHRO_TRUE:
			this->SendMsg(&msg);
			break;

		case SYNCHRO_BROADCAST:
			this->BroadcastRoomMsg(&msg, INCLUDE_SELF);
			break;

		default:
			break;
		}
	}

	return true;
}

void CMonster::ProcessAfterMove()
{
}

void CMonster::ProcessOnMove(int nMoveMode)
{
	SetPose(_ACTION_STANDBY);
	if(nMoveMode != MOVEMODE_JUMPMAGICATTCK && nMoveMode != MOVEMODE_COLLIDE && nMoveMode != MOVEMODE_SYNCHRO)
		ClrAttackTarget();

	m_tFootPrint = ::TimeGet();
	m_posFootPrint.x = this->GetPosX();
	m_posFootPrint.y = this->GetPosY();
}

void CMonster::GetFootPrint	(int& nPosX, int& nPosY)
{
	if (::TimeGet()-m_tFootPrint >= TIME_FOOTPRINT)
	{
		nPosX = this->GetPosX();
		nPosY = this->GetPosY();
	}
	else
	{
		nPosX = m_posFootPrint.x;
		nPosY = m_posFootPrint.y;
	}
}

bool CMonster::Freeze(int nPower)
{
	if(IsAlive())
	{
		if(nPower > 0)
		{
			return false;
		}
		else
		{
			return true;
		}
	}

	return false;
}

bool CMonster::SetAttackTarget(IRole* pTarget )
{
	if(pTarget == NULL)
	{
		m_pBattleSystem->ResetBattle();
		return true;
	}

	if(pTarget->QueryOwnerUser() && GetMap()->IsInRegionType(0x08, GetPosX(), GetPosY()))
		return false;

	if(this->GetDistance(pTarget->QueryMapThing()) > GetAttackRange(pTarget->GetSizeAdd()))
	{
		if(IsVirtuous() && pTarget->QueryMapThing())
			pTarget->QueryMapThing()->SendShow(this);
		return false;
	}

	m_pBattleSystem->CreateBattle(pTarget->GetID());
	return true;
}

bool CMonster::AutoSkillAttack(IRole* pTarget, bool bFlag)
{
	CHECKF(pTarget);

	if (m_pMagic && m_pMagic->AutoAttackTarget(pTarget, false))
		return true;

	if(!IsMagicAtk())
		return false;

	if(!m_pMagicType)
		return false;
	switch(m_pMagicType->GetInt(MAGICTYPEDATA_SORT))
	{
	case	MAGICSORT_RECRUIT:
		{
			if(m_pOwner && m_tMagic.ToNextTime(m_pMagicType->GetInt(MAGICTYPEDATA_STEP)))
			{
				if(m_pOwner->GetLife() < m_pOwner->GetMaxLife(1))
				{
					int nAdd = m_pMagicType->GetInt(MAGICTYPEDATA_POWER);
					m_pOwner->AddAttrib(_USERATTRIB_LIFE, nAdd, SYNCHRO_TRUE);

					CMsgMagicEffect	msg;
					IF_OK(msg.Create(GetID(), GetMagicType(), DEFAULT_MONSTER_MAGIC_LEVEL, m_pOwner->GetID(), nAdd, GetDir()))
						BroadcastRoomMsg(&msg, INCLUDE_SELF);
				}
			}
		}
		break;
	case	MAGICSORT_ADDMANA:
		{
			if(m_pOwner && m_tMagic.ToNextTime(m_pMagicType->GetInt(MAGICTYPEDATA_STEP)))
			{
				if(m_pOwner->GetMana() < m_pOwner->GetMaxMana())
				{
					int nAdd = m_pMagicType->GetInt(MAGICTYPEDATA_POWER);
					m_pOwner->AddAttrib(_USERATTRIB_MANA, nAdd, SYNCHRO_TRUE);

					CMsgMagicEffect	msg;
					IF_OK(msg.Create(GetID(), GetMagicType(), DEFAULT_MONSTER_MAGIC_LEVEL, m_pOwner->GetID(), nAdd, GetDir()))
						BroadcastRoomMsg(&msg, INCLUDE_SELF);
				}
			}
		}
		break;
	case	MAGICSORT_BOMB:
		{
			DEBUG_TRY
			{
				if(!IsCallPet() && !IsEudemon())
					ProcessBomb();
				else
					return false;
			}
			DEBUG_CATCH("CMonster::ProcessBomb()")
		}
		break;
	case	MAGICSORT_VAMPIRE:
	case	MAGICSORT_INSTEAD:
		{
			return false;
		}
		break;
	default:
		ASSERT(!"Nonsupport monster magic sort!!!");
		return false;
	}

	return true;
}

bool CMonster::AdditionMagic(int nLifeLost, int nDamage)
{
	if(!IsMagicAtk())
		return false;

	CHECKF(m_pMagicType);
	switch(m_pMagicType->GetInt(MAGICTYPEDATA_SORT))
	{
	case	MAGICSORT_RECRUIT:
	case	MAGICSORT_ADDMANA:
	case	MAGICSORT_BOMB:
	case	MAGICSORT_INSTEAD:
		{
			return false;
		}
		break;
	case	MAGICSORT_VAMPIRE:
		{
			if(m_pOwner && nLifeLost)
			{
				if(m_pOwner->GetLife() < m_pOwner->GetMaxLife(1))
				{
					int nAdd = ::CutTrail(0, CRole::AdjustDataEx(nLifeLost, m_pMagicType->GetInt(MAGICTYPEDATA_POWER)));
					if(nAdd)
						m_pOwner->AddAttrib(_USERATTRIB_LIFE, nAdd, SYNCHRO_TRUE);
				}
			}
		}
		break;
	default:
		ASSERT(!"Nonsupport monster magic sort !!!");
		return false;
	}

	return true;
}

int CMonster::GetDieMode()
{
	CHECKF(m_pMagicType);

	if (m_pMagicType->GetInt(MAGICTYPEDATA_WEAPON_HIT) == CMagic::HIT_BY_MAGIC)
		return DIE_MAGIC;
	else if (IsBowman())
		return DIE_ARROWSHOOT;
	else
		return DIE_NORMAL;
}

void CMonster::ProcessBomb()
{
	CHECK(IsMagicAtk());
	CHECK(m_pMagicType);
	CHECK(m_pOwner);

	int	nPower = m_pMagicType->GetInt(MAGICTYPEDATA_POWER);
	int	nRange = m_pMagicType->GetInt(MAGICTYPEDATA_RANGE);

	POINT	pos;
	pos.x			= GetPosX();
	pos.y			= GetPosY();
	int	nSize		= nRange*2 + 1;
	int	nBufSize	= nSize * nSize;
	MAPTHING_SET	setTarget;
	GetMap()->CollectMapThing(setTarget, pos, nRange, OBJ_USER|OBJ_MONSTER|OBJ_NPC);
	vector<IRole*>	setRole;
	vector<int>		setPower;

	for(int i = ::CutTrail<int>(pos.x-nRange, 0); i <= pos.x+nRange && i < GetMap()->GetWidth(); i++)
	{
		for(int j = ::CutTrail<int>(pos.y-nRange, 0); j <= pos.y+nRange && j < GetMap()->GetHeight(); j++)
		{
			POINT posThis;
			posThis.x	= i;
			posThis.y	= j;
			if(!::IsInCircle(posThis, pos, nRange))
				continue;

			int idx = POS2INDEX(posThis.x - pos.x + nRange, posThis.y - pos.y + nRange, nSize, nSize);
			ASSERT(idx>=0 && idx<setTarget.size());
			if(setTarget[idx])
			{
				IRole* pRole = NULL;
				if(setTarget[idx]->QueryRole(IPP_OF(pRole)) && pRole->IsAlive() && !IsImmunity(pRole))
				{
					bool bByMagic = m_pMagicType->GetInt(MAGICTYPEDATA_WEAPON_HIT) == CMagic::HIT_BY_MAGIC;
					int	nPower	= CBattleSystem::CalcPower(bByMagic, QueryRole(), pRole, m_pMagicType->GetInt(MAGICTYPEDATA_POWER), 0);

					{
						setRole.push_back(pRole);
						setPower.push_back(nPower);
					}
				}
			}
		}
	}

	CMsgMagicEffect	msg;
	IF_OK(msg.CreateByPos(GetID(), GetMagicType(), DEFAULT_MONSTER_MAGIC_LEVEL, pos.x, pos.y, GetDir()))
	{
		for(int i = 0; i < setRole.size(); i++)
			msg.AppendRole(setRole[i]->GetID(), setPower[i]);
		BroadcastRoomMsg(&msg, INCLUDE_SELF);
	}

	for(int i = 0; i < setRole.size(); i++)
	{
		if(m_pOwner->CheckCrime(setRole.at(i)))
			break;
	}

	int	nExp = 0;
	for (int i = 0; i < setRole.size(); i++)
	{
		int nLifeLost = __min(setRole[i]->GetLife(), setPower[i]);
		setRole[i]->AddAttrib(_USERATTRIB_LIFE, -1*nLifeLost, SYNCHRO_TRUE);
		CNpc* pNpc;
		if(setRole[i]->QueryObj(OBJ_NPC, IPP_OF(pNpc)) && pNpc->IsAwardScore())
			m_pOwner->AwardSynWarScore(pNpc, nLifeLost);

		if (setRole[i]->IsMonster())
		{
			nExp += m_pOwner->AdjustExp(setRole[i], nLifeLost);
		}

		setRole[i]->BeAttack(BY_MAGIC, QueryRole(), setPower[i]);
		if(!setRole[i]->IsAlive())
			Kill(setRole[i], GetDieMode());
	}

	AwardBattleExp(nExp);
}

int CMonster::Attack(IRole* pTarget, DAMAGE_INFO* pInfo)
{
	CHECKF(pTarget && pInfo);

	CUser* pOwnerUser = this->QueryOwnerUser();
	if(pOwnerUser && this->IsObjType(OBJ_EUDEMON) && pOwnerUser->QueryStatus(159) && !pOwnerUser->IsPkAllowed(pTarget))
		return 0;

	int nTempAdjust = 0;
	int nDamage = CBattleSystem::CalcPower(IsSimpleMagicAtk(), QueryRole(), pTarget, nTempAdjust, 0, true);
	pInfo->nDamage	= nDamage;

	if (pTarget->TransferShield(BY_WEAPON, QueryRole(), nDamage))
	{
	}
	else
	{
		if (nDamage > 0)
		{
			CUser* pTargetUser = NULL;
			if (pTarget->QueryObj(OBJ_USER, IPP_OF(pTargetUser)))
				nDamage = pTargetUser->ShareDamage(QueryRole(), nDamage, pInfo);
			int nLoseLife = ::CutOverflow(nDamage, (int)pTarget->GetLife());
			if (nLoseLife > 0)
			{
				pTarget->AddAttrib(_USERATTRIB_LIFE, -1*nLoseLife, SYNCHRO_TRUE);
				pInfo->nLifeLost	+= nLoseLife;
			}
		}

		pTarget->BeAttack(BY_WEAPON, QueryRole(), nDamage);
	}

	CGameMap* pMap = this->GetMap();
	if (pMap && m_pOwner)
	{
		if (!pTarget->IsEvil()
			&& !pMap->IsDeadIsland()
			&& !pMap->IsInRegionType(0x4000, m_pOwner->GetPosX(), m_pOwner->GetPosY()) && !m_pOwner->QueryStatus(159)
			&& !pMap->IsPkGameMap() && !pMap->IsSynMap())
		{
			if (!m_pOwner->QueryStatus(STATUS_CRIME))
				m_pOwner->SetCrimeStatus(STATUS_CRIME, 30);
		}
	}

	IStatus* pStatus = QueryStatus(STATUS_DMG2LIFE);
	if (pStatus)
	{
		int nLifeGot = ::CutTrail(0, MulDiv(nDamage, pStatus->GetPower(), 100));
		if (nLifeGot > 0)
			this->AddAttrib(_USERATTRIB_LIFE, nLifeGot, SYNCHRO_TRUE);
	}

	return nDamage;
}

bool CMonster::BeAttack(bool bMagic, IRole* pTarget, int nPower, bool bReflectEnable )
{
	CUser* pOwnerUser = this->QueryOwnerUser();
	if (pTarget && pOwnerUser && this->IsObjType(OBJ_EUDEMON) && pOwnerUser->QueryStatus(159) && !pOwnerUser->IsPkAllowed(pTarget)
			&& pTarget->IsObjType(OBJ_USER|OBJ_EUDEMON))
	{
		CUser* pBoutTarget = UserManager()->GetUser(pOwnerUser->GetBoutTargetID());
		if (pBoutTarget)
		{
			if (pTarget->IsObjType(OBJ_USER))
			{
				this->SendSysMsg("Due to interference by %s, the duel between %s and %s was stopped.", pTarget->GetName(), pOwnerUser->GetName(), pBoutTarget->GetName());
				pBoutTarget->SendSysMsg("Due to interference by %s, the duel between %s and %s was stopped.", pTarget->GetName(), pOwnerUser->GetName(), pBoutTarget->GetName());
			}
			else if (pTarget->QueryOwnerUser())
			{
				this->SendSysMsg("Due to interference by %s, the duel between %s and %s was stopped.", pTarget->QueryOwnerUser()->GetName(), pOwnerUser->GetName(), pBoutTarget->GetName());
				pBoutTarget->SendSysMsg("Due to interference by %s, the duel between %s and %s was stopped.", pTarget->QueryOwnerUser()->GetName(), pOwnerUser->GetName(), pBoutTarget->GetName());
			}
		}
		MapGroup(PID)->GetBout()->Finish(pOwnerUser->GetID(), pOwnerUser->GetBoutTargetID(), pOwnerUser->GetBoutType(), 1, 2);
	}

	if (m_pType->GetInt(NPCTYPEDATA_MAGIC_TYPE) == SIMPLEMAGIC_RECRUIT && !m_tAddLife.IsActive())
		m_tAddLife.Startup(RECRUITMAGIC_SECS);

	this->QueryRole()->DetachStatus(STATUS_FREEZE);

	if (QueryStatus(STATUS_SORB_REFLECT))
		m_nTotalDamage += nPower;

	SetCurrentTrapKill(ID_NONE);
	return true;
}

void CMonster::Kill(IRole* pTarget, DWORD dwDieWay)
{
	CHECK(pTarget);

	if (QueryStatus(STATUS_FRENZY2))
		++m_nKillNum;

	if (this->IsEudemon() && m_pOwner)
	{
		if (m_fPO < 100.0f)
		{
			double dPO = (double)m_fPO + (double)0.01f;
			m_fPO = (float)dPO;
			if (dPO - floor(dPO) < 0.001)
			{
				CMsgUserAttrib msg;
				if (msg.Create(this->GetID(), _USERATTRIB_POTENTIAL, (I64)this->GetPotential()))
					m_pOwner->SendMsg(&msg);
			}
		}
	}

	CMonster* pMonster = NULL;
	if (this->IsEudemon() && m_pOwner && !pTarget->IsVirtuous() && pTarget->QueryObj(OBJ_MONSTER, IPP_OF(pMonster)))
	{
		m_pOwner->QueryStatistic()->AddEvent(pMonster->GetMonsterType() + 1000000000, 1);
		m_pOwner->QueryStatistic()->AddEvent(1000000000, 1);
	}

	if (this->IsEudemon() && m_pOwner && pTarget->IsObjType(OBJ_USER))
	{
		if (MapGroup(PID)->GetSynWarMgr()->IsWarTime() && GetMap()->IsSynMap())
		{
			m_pOwner->AddSynWarKill(1);
			MapGroup(PID)->GetSynWarMgr()->UpdateKillSort(m_pOwner);
		}
		int nPkGameKill = m_pOwner->AddPkGameKill();
		MapGroup(PID)->GetPKGameMgr()->UpdateScore(m_pOwner->GetID(), m_pOwner->GetPkGameGroup(), m_pOwner->GetName(), nPkGameKill);
	}

	pTarget->BeKill((IRole*)this);
}

void CMonster::DropExplodeItem(IRole* pKiller, FILE* fpLog)
{
	OBJID	idRuleGroup = m_pType->GetInt(NPCTYPEDATA_DROP_ITEM_RULE);
	if (idRuleGroup == ID_NONE)
		return;
	CDropRuleGroup*	pDropRuleGroup = DropRuleMap()->GetObjByIndex(idRuleGroup);
	if (!pDropRuleGroup)
		return;

	const int	MAX_CHANCE	= 10000;
	int nMaxChance = MAX_CHANCE;
	int nAtkLev = this->GetLev();
	if (pKiller)
		nAtkLev = pKiller->GetLev();

	int nChance = 0;
	vector<int>	setSegment;
	nChance += (std::min)(CBattleSystem::AdjustDrop(m_pType->GetInt(NPCTYPEDATA_EXPLODE_ITEM_CHANCE3), nAtkLev, this->GetLev()), nMaxChance);
	setSegment.push_back(nChance);
	nChance += (std::min)(CBattleSystem::AdjustDrop(m_pType->GetInt(NPCTYPEDATA_EXPLODE_ITEM_CHANCE2), nAtkLev, this->GetLev()), nMaxChance);
	setSegment.push_back(nChance);
	nChance += (std::min)(CBattleSystem::AdjustDrop(m_pType->GetInt(NPCTYPEDATA_EXPLODE_ITEM_CHANCE1), nAtkLev, this->GetLev()), nMaxChance);
	setSegment.push_back(nChance);
	nChance += (std::min)(CBattleSystem::AdjustDrop(m_pType->GetInt(NPCTYPEDATA_DROP_ITEM_CHANCE), nAtkLev, this->GetLev()), nMaxChance);
	setSegment.push_back(nChance);
	CHECK(setSegment.size() == 4);

	int nRate = ::RandGet(10000);
	int nLast = 0;
	int idx = 0;
	for (; idx < setSegment.size(); idx++)
	{
		if (nLast <= nRate && nRate < setSegment[idx])
			break;
		nLast = setSegment[idx];
	}

	int nDropNum = 0;
	if (idx != setSegment.size())
	{
		if (idx == 0)
		{
			nDropNum = 10 + ::RandGet(6);
			if (fpLog)
				fprintf(fpLog, "big drop");
		}
		else if (idx == 1)
		{
			nDropNum = 6 + ::RandGet(4);
			if (fpLog)
				fprintf(fpLog, "medium drop");
		}
		else if (idx == 2)
		{
			nDropNum = 2 + ::RandGet(4);
			if (fpLog)
				fprintf(fpLog, "small drop");
		}
		else if (idx == 3)
		{
			nDropNum = 1;
			if (fpLog)
				fprintf(fpLog, "normal drop");
		}
		if (fpLog)
			fprintf(fpLog, "Drop:%d", nDropNum);
	}

	int nItemChance = 100;
	IStatus* pStatus = pKiller->QueryStatus(53);
	if (pStatus)
		nItemChance = ::CutTrail(0, AdjustData(nItemChance, pStatus->GetPower()));

	if (pKiller)
	{
		CUser* pUser = pKiller->QueryOwnerUser();
		if (pUser && ConfigSet()->IsOpen(6005))
		{
			int nFatigue = pUser->GetFatigueState();
			if (nFatigue == 2)
				return;
			if (nFatigue == 1)
				nItemChance /= 2;
		}
	}

	for (int i=0; i<nDropNum; i++)
	{
		OBJID	idItemType = pDropRuleGroup->GetDropItem(nItemChance);
		if (idItemType != ID_NONE)
		{
			if (fpLog)
			{
				fprintf(fpLog, " [%d]", idItemType);
				continue;
			}

			CUser* pOwner = pKiller ? pKiller->QueryOwnerUser() : NULL;
			OBJID idMapItemOwner = pOwner ? pOwner->GetID() : ID_NONE;
			int	nUserLuck = pKiller ? pKiller->GetLuck() : 0;
			if (!this->DropItem(idItemType, idMapItemOwner, 0, 0, nUserLuck, true))
				break;
		}
	}
}

void CMonster::DropMoneyByKill(IRole* pAtker)
{
	CHECK(pAtker);

	int nChanceAdjust = 100;
	if (pAtker->IsObjType(OBJ_USER) && (NAME_GREEN == CMonster::GetNameType(pAtker->GetLev(), this->GetLev())))
		nChanceAdjust = 30;

	bool bHalf = false;
	OBJID idMapItemOwner = ID_NONE;
	CUser* pUser = pAtker->QueryOwnerUser();
	if (pUser)
	{
		if (ConfigSet()->IsOpen(6005))
		{
			int nFatigue = pUser->GetFatigueState();
			if (nFatigue == 2)
				return;
			if (nFatigue == 1)
				bHalf = true;
		}
		idMapItemOwner = pUser->GetID();
	}

	IStatus * pStatus = pAtker->QueryStatus(STATUS_ADJUST_DROPMONEY);

	if (::RandGet(10000) < (m_pType->GetInt(NPCTYPEDATA_DROP_MONEY_CHANCE)*nChanceAdjust/100))
	{
		DWORD dwMoneyMin = m_pType->GetInt(NPCTYPEDATA_DROPMONEY_MIN);
		DWORD dwMoneyMax = m_pType->GetInt(NPCTYPEDATA_DROPMONEY_MAX);
		DWORD dwMoney = dwMoneyMin + ::RandGet(dwMoneyMax - dwMoneyMin + 1);
		if (pStatus)
			dwMoney = ::CutTrail(0, AdjustData(dwMoney, pStatus->GetPower()));
		if (bHalf)
			dwMoney /= 2;

		this->DropMoney(dwMoney, idMapItemOwner);
	}
	if (::RandGet(10000) < (EXPLODEMONEY_RATE*nChanceAdjust/100))
	{
		DWORD dwMoneyMin = m_pType->GetInt(NPCTYPEDATA_DROPMONEY_MIN);
		DWORD dwMoneyMax = m_pType->GetInt(NPCTYPEDATA_DROPMONEY_MAX);
		DWORD dwMoney = (dwMoneyMin + ::RandGet(dwMoneyMax - dwMoneyMin + 1)) * EXPLODEMONEY_DOUBLE;

		if (pStatus)
			dwMoney = ::CutTrail(0, AdjustData(dwMoney, pStatus->GetPower()));

		int nHeapNum = 3 + ::RandGet(4);
		DWORD dwMoneyAve = dwMoney / nHeapNum;
		for(int i=0; i<nHeapNum; i++)
		{
			DWORD dwMoneyTmp = MulDiv(dwMoneyAve, 90 + RandGet(21), 100);
			if (bHalf)
				dwMoney /= 2;
			this->DropMoney(dwMoneyTmp, idMapItemOwner);
		}
	}
}

void CMonster::BeKill(IRole* pRole )
{
	CRole::BeKill(pRole);

	CMsgInteract msg;
	IF_OK(msg.Create(INTERACT_KILL, (pRole ? pRole->GetID():ID_NONE), this->GetID(), this->GetPosX(), this->GetPosY(), 0))
		this->BroadcastRoomMsg(&msg, INCLUDE_SELF);

	if (pRole)
	{
		CUser* pUser = pRole->QueryOwnerUser();
		if (pUser)
		{
			if (pUser->CanAddSoulValue())
			{
				pUser->IncPart5();
				CMsgInteract msg;
				IF_OK(msg.Create(INTERACT_FETCH_SOUL_VALUE, pUser->GetID(), this->GetID(), this->GetPosX(), this->GetPosY(), 0))
					pUser->BroadcastRoomMsg(&msg, INCLUDE_SELF);
			}

			CTeam* pTeam = pUser->GetTeam();
			if (pTeam && pTeam->GetMemberAmount() > 1)
			{
				for (int i = 0; i < pTeam->GetMemberAmount(); i++)
				{
					CUser* pMember = pTeam->GetMember(i);
					if (pMember && pMember->CanAddSoulValue() && pUser->GetID() != pMember->GetID())
					{
						pMember->IncPart5();
						CMsgInteract msg;
						IF_OK(msg.Create(INTERACT_FETCH_SOUL_VALUE, pMember->GetID(), this->GetID(), this->GetPosX(), this->GetPosY(), 0))
							pMember->BroadcastRoomMsg(&msg, INCLUDE_SELF);
					}
				}
			}
		}
	}

	if(IsDeleted())
		return ;

	CUser* pActionUser = NULL;
	if(pRole)
		pActionUser = pRole->QueryOwnerUser();

	if (pActionUser && this->IsObjType(OBJ_MONSTER))
		CounterMgr()->AddKillCount(m_pType->GetID());

	if((IsCallPet() ) && IsMagicAtk() && m_pMagicType && m_pMagicType->GetInt(MAGICTYPEDATA_SORT) == MAGICSORT_BOMB)
	{
		DEBUG_TRY
		ProcessBomb();
		DEBUG_CATCH("CMonster::ProcessBomb()")
	}

	DropMoneyByKill(pRole);

	if (m_pType->GetInt(NPCTYPEDATA_ACTION) && pActionUser)
	{
		GameAction()->ProcessAction(m_pType->GetInt(NPCTYPEDATA_ACTION), pActionUser, this, NULL, NULL, 0);
	}

	DropExplodeItem(pRole, NULL);

	int nChance = 100;
	if (pActionUser && ConfigSet()->IsOpen(6005))
	{
		int nFatigue = pActionUser->GetFatigueState();
		if (nFatigue == 2)
			nChance = 0;
		else if (nFatigue == 1)
			nChance = 50;
	}
	if (::RandGet(100) < nChance)
		QueryDropRule1()->Drop(pRole);

	if (!this->IsEudemon())
	{
		this->SetStatus(STATUS_DIE);
		DelMonster();
	}

	DEBUG_TRY
	if(IsInsteadMagic() && m_pOwner)
	{
		m_pOwner->BeKill();
	}
	DEBUG_CATCH("instead kill!")

	this->ClsStatus(129);

	DEBUG_TRY
	if (this->IsObjType(OBJ_MONSTER))
	{
		IRole* pGhost = QueryGhostRole(pRole);
		if (pGhost)
			pGhost->SelfRoleAction((DWORD)QueryRole(), 2 + ::RandGet(4), 30100);
	}
	DEBUG_CATCH("CMonster::AbsorbGhost")

	if (pRole)
	{
		CUser* pUser = pRole->QueryOwnerUser();
		if (pUser)
		{
			CTeam* pTeam = pUser->GetTeam();
			if (pTeam && this->IsObjType(OBJ_MONSTER))
			{
				int nAmount = pTeam->GetMemberAmount();
				for (int i = 0; i < nAmount; i++)
				{
					CUser* pMember = pTeam->GetMember(i);
					if (pMember && pMember->GetID() != pUser->GetID() && pMember->GetMapID() == pUser->GetMapID()
							&& !pMember->GetMap()->IsInRegionType(1, pMember->GetPosX(), pMember->GetPosY()))
					{
						pMember->QueryStatistic()->AddTemp(GetMonsterType() + 1000000000, 1, 1);
						pMember->QueryStatistic()->AddTemp(1000000000, 1, 1);
					}
				}
			}
		}
	}

	if (m_idBeauty)
	{
		CBeautyBeast* pBeauty = BeautyBeastMgr()->QueryBeauty(m_idBeauty);
		if (pBeauty)
			pBeauty->OnMonsterDie(pRole, this->GetID());
	}
}

void CMonster::DelMonster(bool bNow )
{
	if (IsDeleted())
		return;

	if (!m_bDecRole)
	{
		m_bDecRole	= true;
		GetMap()->DecRole(this->GetPosX(), this->GetPosY());
	}

	if(m_pData)
	{
		m_pData->SetInt(PETDATA_LIFE, 0);
	}

	if(bNow)
	{
		m_tDie.Startup(0);
		SendLeaveFromBlock();

	}
	else
		m_tDie.Startup(NPCDIEDELAY_SECS);
}

void CMonster::SendDamageMsg(OBJID idTarget, int nDamage, DAMAGE_INFO* pInfo)
{
	if(IsSimpleMagicAtk())
	{
		CMsgMagicEffect	msg;
		IF_OK(msg.Create(GetID(), m_pType->GetInt(NPCTYPEDATA_MAGIC_TYPE), 0, idTarget, nDamage, GetDir()))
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

DWORD CMonster::GetDropMoneyAvg()
{
	DWORD dwMoneyMin = m_pType->GetInt(NPCTYPEDATA_DROPMONEY_MIN);
	DWORD dwMoneyMax = m_pType->GetInt(NPCTYPEDATA_DROPMONEY_MAX);
	return (dwMoneyMin+dwMoneyMax)/2;
}

bool CMonster::DropMoney(DWORD dwMoney, OBJID idOwner)
{
	if (dwMoney <= 0)
		return true;

	if (this->GetLev() >= 80 && dwMoney <= 10)
		return true;

	POINT	pos;
	pos.x	= GetPosX();
	pos.y	= GetPosY();
	if(GetMap()->FindDropItemCell(MONSTERDROPITEM_RANGE, &pos))
	{
		CMapItem* pMapItem = CMapItem::CreateNew();
		if(pMapItem)
		{
			if(pMapItem->CreateMoney(MapManager()->SpawnMapItemID(), GetMap(), pos, dwMoney, idOwner))
			{
				MapManager()->QueryMapItemSet()->AddObj(pMapItem);
				return true;
			}
			else
				pMapItem->ReleaseByOwner();
		}
	}

	return false;
}

bool CMonster::DropItem(OBJID idItemType, OBJID idOwner, int nMagic2, int nMagic3, int nUserLuck,bool bIsAllowDropUnident)
{
	if (idItemType == ID_NONE)
		return true;

	POINT	pos;
	pos.x	= GetPosX();
	pos.y	= GetPosY();
	if(GetMap()->FindDropItemCell(MONSTERDROPITEM_RANGE, &pos))
	{
		CMapItem* pMapItem = CMapItem::CreateNew();
		if(pMapItem)
		{
			bool bUnIdent = false,bSetIdentFlag=false;
			if(bIsAllowDropUnident)
			{
				int nSort = CItem::GetItemSort(idItemType);
				int nType = CItem::GetItemType(idItemType);
				if(nSort==IETMSORT_FINERY)
				{
					if(nType==ITEMTYPE_HELMET || nType ==ITEMTYPE_NECKLACE || nType ==ITEMTYPE_ARMOR
						||nType ==ITEMTYPE_BANGLE || nType == ITEMTYPE_SHOES)
					{
						bSetIdentFlag=true;
					}
				}
				else if(nSort == ITEMSORT_WEAPON1 )
				{
					bSetIdentFlag=true;
				}

				if (bSetIdentFlag)
				{
					int  nQuality = CItem::GetQuality(idItemType);
					int  nRate=0;

					if(nQuality==QUALITY_ZERO)
						nRate = 1;
					else if(nQuality==QUALITY_ONE)
						nRate = 300;
					else if(nQuality==QUALITY_TWO)
						nRate = 500;
					else if(nQuality==QUALITY_THREE)
						nRate = 700;
					else if(nQuality==QUALITY_FOUR)
						nRate = 800;

					if(::RandGet(1000) < nRate)
					{
						bUnIdent = true;
					}
				}

			}

			if(pMapItem->Create(MapManager()->SpawnMapItemID(), GetMap(), pos, idItemType, idOwner, nMagic2, nMagic3, bUnIdent, nUserLuck))
			{
				MapManager()->QueryMapItemSet()->AddObj(pMapItem);
				if(pMapItem->IsNonsuchItem())
				{
					ItemInfoStruct* pInfo = pMapItem->GetInfo();
					if(pInfo)
						::MyLogSave("gmlog/monster_item", "%s(%u) drop item:[id=%u, type=%u], dur=%d, max_dur=%d", GetName(), GetType(), pInfo->id, pInfo->idType, pInfo->nAmount, pInfo->nAmountLimit);
				}
				return true;
			}
			else
				pMapItem->ReleaseByOwner();
		}
	}

	return false;
}

bool CMonster::IsAtkable(IRole* pTarget, bool bSendHint, DWORD dwData)
{
	if (!pTarget)
		return false;

	if (!this->IsAlive())
	{
		if (bSendHint)
			this->SendSysMsg("He that dies pays all debts. Can't you forgive him?");
		return false;
	}

	if (!pTarget->IsAlive())
	{
		return false;
	}

	if(GetID() == pTarget->GetID())
		return false;

	if(!this->IsVirtuous() && !pTarget->IsBeAtkable(0))
		return false;

	if(!(m_pType->GetInt(NPCTYPEDATA_ATKUSER) & 0x20000) && pTarget->QueryStatus(STATUS_HIDDEN))
		return false;

	CUser* pOwnerUser = this->QueryOwnerUser();
	if (pOwnerUser)
	{
		if (pOwnerUser->GetID() == pTarget->GetID())
			return false;
		if (pOwnerUser->QueryStatus(160) && pOwnerUser->GetMap() && pOwnerUser->GetMap()->IsPkGameMap() && pTarget->IsObjType(OBJ_USER|OBJ_EUDEMON))
			return false;
	}

	CUser* pTargetOwner = pTarget->QueryOwnerUser();
	if (pOwnerUser && pTargetOwner)
	{
		CGameMap* pMap = pOwnerUser->GetMap();
		CHECKF(pMap);
		if ((pOwnerUser->IsMate(pTargetOwner) || ((pOwnerUser->GetStatusMask() & 6) && !pMap->IsPrisonMap()))
				&& !(pMap->GetType() & (MAPTYPE_PKFIELD|MAPTYPE_PKGAME))
				&& !pMap->IsInRegionType(0x30, pOwnerUser->GetPosX(), pOwnerUser->GetPosY())
				&& !pOwnerUser->IsPkAllowed(pTarget))
			return false;
	}

	if (!(this->GetMap() && pTarget->GetMap() && this->GetMap() == pTarget->GetMap()))
		return false;

	if (pOwnerUser && pOwnerUser->QueryStatus(159))
		return pOwnerUser->IsPkAllowed(pTarget);

	if (!this->IsEudemon())
		return true;

	pOwnerUser = this->QueryOwnerUser();
	CHECKF(pOwnerUser);

	CNpc* pNpc = NULL;
	if (pTarget->QueryObj(OBJ_NPC, IPP_OF(pNpc)) && (pNpc->GetType() == 10 || pNpc->GetType() == 124 || pNpc->GetType() == 26))
	{
		if (pOwnerUser->QueryStatus(164))
			return false;
		if (pOwnerUser->GetSynID() && pNpc->GetSynID())
		{
			CSyndicate* pSyn = pOwnerUser->GetSyndicate();
			if (pSyn)
			{
				OBJID idSyn = ID_NONE;
				if (pNpc->GetType() == 10)
					idSyn = pNpc->GetSynID();
				else if (pNpc->GetMap())
					idSyn = pNpc->GetMap()->GetSynID();
				if (idSyn && idSyn == pSyn->GetID())
					return false;
			}
		}
	}

	CGameMap* pTargetMap = pTarget->GetMap();
	if (pTargetMap && pTarget->IsObjType(OBJ_USER|OBJ_EUDEMON))
	{
		pTargetOwner = pTarget->QueryOwnerUser();
		if (pTargetOwner && !pOwnerUser->CheckRelation(pTargetOwner->QueryRole()))
			return false;

		if (pTargetMap->IsPkDisable())
			return false;

		if (pTargetMap->IsInRegionType(0x08, pTarget->GetPosX(), pTarget->GetPosY()))
			return false;

		if ((pTargetMap->GetID() == 1000 || pTargetMap->GetID() == 2000 || pTargetMap->GetID() == 3000 || pTargetMap->GetID() == 2010) && pTarget->QueryOwnerUser())
		{
			CUser* pNewbie = pTarget->QueryOwnerUser();
			if (pNewbie->GetLev() <= 35)
			{
				if (pOwnerUser->GetPk() >= 101 && pNewbie->GetPk() < 21)
				{
					pOwnerUser->SendSysMsg("Attacking newbies angers gods and men!");
					if (!pNewbie->IsEvil() && !pTargetMap->IsDeadIsland()
						&& !pTargetMap->IsInRegionType(0x4000, pOwnerUser->GetPosX(), pOwnerUser->GetPosY())
						&& !pTargetMap->IsPkGameMap() && !pTargetMap->IsSynMap() && !pOwnerUser->QueryStatus(STATUS_CRIME))
						pOwnerUser->SetCrimeStatus(STATUS_CRIME, 30);
					pOwnerUser->GotoJail();
					return false;
				}
				if (pOwnerUser->GetLev() >= 36)
				{
					pOwnerUser->SendSysMsg("You may not attack newbies of level 35 or below.");
					return false;
				}
			}
			if (pOwnerUser->GetLev() <= 35)
			{
				pOwnerUser->SendSysMsg("No PK at level 35 or below.");
				return false;
			}
		}

		if (pOwnerUser->GetPk() >= 1000 && pTargetOwner->GetPk() < 101 && !pTargetOwner->QueryStatus(STATUS_CRIME))
			return false;
	}

	return true;
}

bool CMonster::IsBeAtkable(DWORD dwData)
{
	return !(QueryStatus(STATUS_LOCK));
}

bool CMonster::EnterMapGroup()
{
	CMapPtr pMap = this->GetMap();
	CHECKF(pMap);

	pMap->EnterRoom(this->QueryMapThing(), WITH_BLOCK);
	if(IsSendBlockInfo())
		pMap->SendBlockInfo((IRole*)this);
	SendSelfToBlock();

	{
		CMsgAction	msg;
		IF_OK(msg.Create(GetID(), GetPosX(), GetPosY(), GetDir(), actionSoundEffect, GetType()))
			this->BroadcastRoomMsg(&msg, EXCLUDE_SELF);
	}

	m_bLeaveMap	= false;
	return true;
}

bool CMonster::LeaveMapGroup()
{
	CMapPtr pMap = this->GetMap();
	CHECKF(pMap);

	bool bWithBlock = !m_bDecRole;

	SendLeaveFromBlock();

	pMap->LeaveRoom(this->QueryMapThing(), bWithBlock);
	m_bDecRole	= true;
	return true;
}

LPCTSTR	CMonster::GetName()
{

	return m_pType->GetStr(NPCTYPEDATA_NAME);
}

DWORD CMonster::GetLife()
{
	int nMaxLife = this->GetMaxLife(1);
	if (m_nCurrLife > nMaxLife)
		m_nCurrLife = nMaxLife;
	return m_nCurrLife;
}

DWORD CMonster::GetMaxLife(DWORD dwFlag)
{
	int nLife = m_pType->GetInt(NPCTYPEDATA_LIFE);
	IStatus* pStatus = QueryStatus(STATUS_MAXLIFE);
	if (pStatus)
	{
		nLife	= ::CutTrail(0, AdjustData(nLife, pStatus->GetPower(), 100));
	}
	return nLife;
}

DWORD CMonster::GetMinAtk()
{
	DWORD dwAtk	= m_pType->GetInt(NPCTYPEDATA_ATTACKMIN);
	return dwAtk;
}

DWORD CMonster::GetMaxAtk()
{
	DWORD dwAtk	= m_pType->GetInt(NPCTYPEDATA_ATTACKMAX);
	dwAtk	= dwAtk;
	return dwAtk;
}

DWORD CMonster::GetMgcMinAtk()
{
	DWORD dwAtk	= m_pType->GetInt(NPCTYPEDATA_ATTACKMIN);
	dwAtk	= dwAtk;
	return dwAtk;
}

DWORD CMonster::GetMgcMaxAtk()
{
	DWORD dwAtk	= m_pType->GetInt(NPCTYPEDATA_ATTACKMAX);
	dwAtk	= dwAtk;
	return dwAtk;
}

DWORD CMonster::GetDdg()
{
	DWORD dwDodge	= this->GetDodge();
	return __max(0, dwDodge);
}

DWORD CMonster::GetDef()
{
	DWORD dwDef	= 0;
	dwDef	= dwDef + this->GetDefence();
	return dwDef;
}

DWORD CMonster::GetDex()
{
	double fDex = 0.0;
	fDex = fDex + this->GetDexterity();
	return (DWORD)__max(0.0, fDex*100.0f);
}

DWORD CMonster::GetMagicDef()
{
	int nDef	= m_pType->GetInt(NPCTYPEDATA_MAGIC_DEF);
	nDef = __min(90, nDef);
	nDef = __max(0, nDef);
	return nDef;
}

DWORD CMonster::GetInterAtkRate()
{
	int nRate = GetIntervalAtkRate();
	IStatus* pStatus = QueryStatus(STATUS_ATKSPEED);
	if (pStatus)
		nRate	= ::CutTrail(0, AdjustData(nRate, pStatus->GetPower()));
	return nRate;
}

void CMonster::SetStatus(int nStatus, bool bSynchro)
{
	DWORD dwOldEffect[4];
	GetEffect(dwOldEffect);
	switch (nStatus)
	{
	case	STATUS_NORMAL:
		{
			m_dwStatus	= nStatus;
			ClearEffect();
		}
		break;
	case	STATUS_DIE:
		{
			m_dwStatus	= nStatus;
			ClearEffect();
			SetEffect(2);
			ClearAllStatus();
		}
		break;
	default:
		{
			int nEffect = ::GetEffectByStatus(nStatus);
			if (nEffect)
				SetEffect(nEffect);
			if (nStatus == STATUS_FREEZE || nStatus == STATUS_FAINT)
				ClrAttackTarget();
			else if (nStatus == STATUS_FRENZY2)
				m_nKillNum	= 0;
			else if (nStatus == STATUS_SORB_REFLECT)
			{
				m_tSorbReflect.Startup(SORB_REFLECT_SECS);
				m_nTotalDamage	= 0;
			}
		}
		break;
	}

	if (bSynchro && !IsEffectEqual(dwOldEffect))
	{
		CMsgUserAttrib msg;
		if (msg.Create(GetID(), GetEffect(NULL)))
		{
			if (nStatus == STATUS_MAXLIFE)
			{
				msg.Append(_USERATTRIB_MAXLIFE, GetMaxLife(1));
				msg.Append(_USERATTRIB_LIFE, GetLife());
			}
			IF_OK(m_pMap)
				m_pMap->BroadcastBlockUserMsg(QueryMapThing(), &msg, INCLUDE_SELF);
			if (IsEudemon())
			{
				g_pMapGroupMsg->SendNpcMsg(ID_NONE, &msg);
				Statis()->m_dwPart1++;
			}
		}
	}
}

void CMonster::ClsStatus(int nStatus, bool bSynchro)
{
	DWORD dwOldEffect[4];
	GetEffect(dwOldEffect);
	switch (nStatus)
	{
	case	STATUS_NORMAL:
		{
			ASSERT(!"STATUS_NORMAL");
		}
		break;
	case	STATUS_DIE:
		{
			m_dwStatus	= nStatus;
			ClrEffect(2);
		}
		break;
	default:
		{
			int nEffect = ::GetEffectByStatus(nStatus);
			if (nEffect)
				ClrEffect(nEffect);
		}
		break;
	}

	if (bSynchro && !IsEffectEqual(dwOldEffect))
	{
		CMsgUserAttrib msg;
		if (msg.Create(GetID(), GetEffect(NULL)))
		{
			if (nStatus == STATUS_MAXLIFE)
			{
				msg.Append(_USERATTRIB_MAXLIFE, GetMaxLife(1));
				msg.Append(_USERATTRIB_LIFE, GetLife());
			}
			IF_OK(m_pMap)
				m_pMap->BroadcastBlockUserMsg(QueryMapThing(), &msg, INCLUDE_SELF);
			if (IsEudemon())
			{
				g_pMapGroupMsg->SendNpcMsg(ID_NONE, &msg);
				Statis()->m_dwPart1++;
			}
		}
	}
}

void CMonster::SaveInfo()
{
	if(m_pData)
	{
		m_pData->SetInt(PETDATA_LIFE, GetLife());
		m_pData->SetInt(PETDATA_RECORD_X, GetPosX());
		m_pData->SetInt(PETDATA_RECORD_Y, GetPosY());
		m_pData->Update();
	}
}

bool CMonster::IsAlive()
{
	if (TestEffect(2) || this->GetLife() <= 0 || m_bLeaveMap)
		return false;

	return true;
}

int CMonster::AdjustExp(IRole* pTarget, int nRawExp, bool bNewbieBonusMsg )
{
	CHECKF (pTarget);

	int nExp = nRawExp;
	nExp = CBattleSystem::AdjustExp(QueryRole(), pTarget, nExp);

	IStatus* pStatus = this->QueryStatus(STATUS_TEAMEXP);
	if (pStatus)
		nExp = ::CutTrail(0, MulDiv(nExp, 100+pStatus->GetPower(), 100));

	pStatus = this->QueryStatus(STATUS_ADD_EXP);
	if (pStatus)
		nExp = ::CutTrail(0, MulDiv(nExp, 100+pStatus->GetPower(), 100));

	pStatus = this->QueryStatus(STATUS_ADJUST_EXP);
	if (pStatus)
		nExp = ::CutTrail(0, AdjustData(nExp, pStatus->GetPower()));

	return nExp;
}

void CMonster::AwardBattleExp		(__int64 i64Exp, bool bGemEffect , DWORD dwData )
{
	if(IsCallPet() && m_pOwner)
	{
		m_pOwner->AwardBattleExp(i64Exp, true, 0);
	}
}

bool CMonster::IsInsteadMagic()
{
	return m_pMagicType && m_pMagicType->GetInt(MAGICTYPEDATA_SORT) == MAGICSORT_INSTEAD;
}

OBJID CMonster::GetMasterID()
{
	if((IsCallPet() || IsEudemon()) && m_pOwner)
		return m_pOwner->GetID();

	return ID_NONE;
}

bool CMonster::IsImmunity(IRole* pRole)
{
	CHECKF(pRole);

	if((IsCallPet() || IsEudemon()) && m_pOwner)
		return m_pOwner->IsImmunity(pRole);

	const bool	ATK_IT = false;
	const bool	IMMUNITY = true;
	OBJID idRole = pRole->GetID();
	if(IsSceneID(idRole))
	{
		if(pRole->IsBeAtkable(0))
			return ATK_IT;
		else
			return IMMUNITY;
	}
	else if(IsNpcID(idRole))
	{
		if(IsEvil() && pRole->IsVirtuous() || IsVirtuous() && pRole->IsEvil())
			return ATK_IT;
		else
			return IMMUNITY;
	}
	else
	{
		if(IsEvil())
			return ATK_IT;
		else
			return IMMUNITY;
	}
}

int  CMonster::AdjustAttack		(int nAtk)
{
	int	nAddAtk = 0;
	IStatus* pStatus = QueryStatus(STATUS_DEF2ATK);
	if (pStatus)
		nAddAtk += ::CutTrail(0, MulDiv(this->GetDef(), pStatus->GetPower(), 100));

	pStatus = QueryStatus(STATUS_ATTACK);
	if(pStatus)
		nAddAtk = ::CutTrail(0, AdjustData(nAtk, pStatus->GetPower())) - nAtk;

	 pStatus = QueryStatus(STATUS_SUPER_ATK);
	if(pStatus)
		nAddAtk = ::CutTrail(0, AdjustData(nAtk, pStatus->GetPower())) - nAtk;

	nAtk += nAddAtk;
	if (IsEudemon() && m_pOwner)
		return ::CutTrail(0, MulDiv(nAtk, m_pOwner->GetEquipAddition(1) + 100, 100));
	return nAtk;
}

int  CMonster::AdjustMagicAtk		(int nAtk)
{
	IStatus* pStatus = QueryStatus(72);
	if (pStatus)
		nAtk = ::CutTrail(0, AdjustData(nAtk, pStatus->GetPower()));

	pStatus = QueryStatus(STATUS_SUPER_MATK);
	if (pStatus)
		nAtk = ::CutTrail(0, AdjustData(nAtk, pStatus->GetPower()));

	if (IsEudemon() && m_pOwner)
		return ::CutTrail(0, MulDiv(nAtk, m_pOwner->GetEquipAddition(1) + 100, 100));
	return nAtk;
}

int  CMonster::AdjustDefence		(int nDef)
{
	int	nAddDef = 0;
	IStatus* pStatus = QueryStatus(STATUS_DEF2ATK);
	if (pStatus)
		nAddDef += ::CutTrail(0, MulDiv(nDef, 100-__max(100, pStatus->GetPower()), 100)) - nDef;

	pStatus = QueryStatus(STATUS_DEFENCE3);
	if (!pStatus)
		pStatus = QueryStatus(STATUS_DEFENCE2);
	if (!pStatus)
		pStatus = QueryStatus(STATUS_DEFENCE1);
	if(pStatus)
		nAddDef = ::CutTrail(0, AdjustData(nDef, pStatus->GetPower())) - nDef;

	pStatus = QueryStatus(STATUS_SUPER_DEF);
	if(pStatus)
		nAddDef = ::CutTrail(0, AdjustData(nDef, pStatus->GetPower())) - nDef;

	return nDef + nAddDef;
}

int CMonster::AdjustMagicDef(int nDef)
{
	int nAddDef = 0;
	IStatus* pStatus = QueryStatus(STATUS_SUPER_MDEF);
	if(pStatus)
		nAddDef += ::CutTrail(0, AdjustData(nDef, pStatus->GetPower()));

	pStatus = QueryStatus(STATUS_MAGICDEFENCE);
	if(pStatus)
		nAddDef += ::CutTrail(0, AdjustData(nDef, pStatus->GetPower()));

	return nDef;
}

bool CMonster::DropTrap(TRAP_INFO &trapInfo, UINT ulLifePeriod, DWORD dwData)
{
	POINT	pos;
	pos.x	= GetPosX();
	pos.y	= GetPosY();
	if(GetMap()->FindDropItemCell(MONSTERDROPITEM_RANGE, &pos))
	{
		trapInfo.idOwner = 0;
		trapInfo.usPosX = pos.x;
		trapInfo.usPosY = pos.y;
		trapInfo.idMap = this->GetMap()->GetID();
		CMapTrap*	pTarp = CMapTrap::CreateNew(m_idProcess, &trapInfo, QueryRole());
		if(pTarp)
		{
			pTarp->StartPart6(dwData);
			pTarp->SetLifePeriod(ulLifePeriod);
			RoleManager()->QuerySet()->AddObj(pTarp->QueryRole());
			return true;
		}
	}
	return false;
}

int CMonster::GetNameType(int nAtkerLev, int nMonsterLev)
{
	int nDeltaLev = nAtkerLev - nMonsterLev;
	if (nDeltaLev >= 3)
		return NAME_GREEN;
	else if (nDeltaLev >= 0)
		return NAME_WHITE;
	else if (nDeltaLev >= -5)
		return NAME_RED;
	else
		return NAME_BLACK;
}

bool CMonster::KickBack()
{

	CMsgAction	msg;
	IF_OK (msg.Create(GetID(), GetPosX(), GetPosY(), GetDir(), actionKickBack, GetPosX(), GetPosY()))
		SendMsg(&msg);

	return true;
}

int CMonster::AdjustWeaponDamage(int nDamage)
{
	CEudemon* pEudemon = NULL;
	if (this->QueryObj(OBJ_EUDEMON, IPP_OF(pEudemon)) && pEudemon->QueryOwnerUser())
	{
		int nAdd = pEudemon->QueryOwnerUser()->GetEquipAddition(2);
		if (nAdd < -100)
			nAdd = -100;
		nDamage = ::CutTrail(0, MulDiv(nDamage, nAdd + 100, 100));
	}
	return MulDiv(nDamage, GetDefence2(), DEFAULT_DEFENCE2);
}

void CMonster::AdjustFrenzy2Dmg(int* pPercent)
{
	IStatus* pStatus = QueryStatus(STATUS_FRENZY2);
	if (pStatus)
	{
		const int	KILLNUM_PER_DMGPERCENT	= 10;
		int nAddPercent = m_nKillNum / KILLNUM_PER_DMGPERCENT;
		*pPercent += __min(100, nAddPercent);
	}
}

bool CMonster::CanEquipItem(CItem* pItem, int nPos)
{
	CHECKF(pItem);

	if (CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_taskItem))
		return false;
	if (pItem->GetInt(ITEMDATA_IDENT) & 1)
		return false;
	if (pItem->GetInt(ITEMDATA_MONOPOLY) & 1)
		return false;

	switch (nPos)
	{
	case ITEMPOSITION_HELMET:
	case ITEMPOSITION_NECKLACE:
	case ITEMPOSITION_ARMOR:
	case ITEMPOSITION_WEAPONR:
	case ITEMPOSITION_RINGL:
	case ITEMPOSITION_SHOES:
		return true;
	}
	return false;
}

bool CMonster::EquipItem(CItem* pItem, int nPos, bool bSynchro)
{
	if (QueryMagic())
		QueryMagic()->AbortMagic(false);

	CHECKF(pItem);
	if (!CanEquipItem(pItem, nPos))
		return false;

	CHECKF(m_pOwner && m_pOwner->DelItemPt(pItem->GetID()));

	bool bEquiped = false;
	switch (nPos)
	{
	case ITEMPOSITION_HELMET:
		if (CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_helmet))
		{
			UnEquip(nPos);
			m_pEquip[0]	= pItem;
			pItem->SetInt(ITEMDATA_OWNERID, GetID());
			pItem->SetInt(ITEMDATA_POSITION, ITEMPOSITION_HELMET, true);
			bEquiped = true;
		}
		break;
	case ITEMPOSITION_NECKLACE:
		if (CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_necklace))
		{
			UnEquip(nPos);
			m_pEquip[1]	= pItem;
			pItem->SetInt(ITEMDATA_OWNERID, GetID());
			pItem->SetInt(ITEMDATA_POSITION, ITEMPOSITION_NECKLACE, true);
			bEquiped = true;
		}
		break;
	case ITEMPOSITION_ARMOR:
		if (CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_armor))
		{
			UnEquip(nPos);
			m_pEquip[2]	= pItem;
			pItem->SetInt(ITEMDATA_OWNERID, GetID());
			pItem->SetInt(ITEMDATA_POSITION, ITEMPOSITION_ARMOR, true);
			bEquiped = true;
		}
		break;
	case ITEMPOSITION_WEAPONR:
		if (CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_weapon))
		{
			UnEquip(nPos);
			m_pEquip[3]	= pItem;
			pItem->SetInt(ITEMDATA_OWNERID, GetID());
			pItem->SetInt(ITEMDATA_POSITION, ITEMPOSITION_WEAPONR, true);
			bEquiped = true;
		}
		break;
	case ITEMPOSITION_RINGL:
		if (CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_bangle))
		{
			UnEquip(nPos);
			m_pEquip[4]	= pItem;
			pItem->SetInt(ITEMDATA_OWNERID, GetID());
			pItem->SetInt(ITEMDATA_POSITION, ITEMPOSITION_RINGL, true);
			bEquiped = true;
		}
		break;
	case ITEMPOSITION_SHOES:
		if (CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_shoes))
		{
			UnEquip(nPos);
			m_pEquip[5]	= pItem;
			pItem->SetInt(ITEMDATA_OWNERID, GetID());
			pItem->SetInt(ITEMDATA_POSITION, ITEMPOSITION_SHOES, true);
			bEquiped = true;
		}
		break;
	default:
		ASSERT(!"switch");
		break;
	}

	if (!bEquiped)
	{
		CHECKF(m_pOwner);
		m_pOwner->AddItem(pItem, false, true, false);
		return false;
	}

	if (bSynchro)
	{
		CMsgItem msg;
		if (msg.Create(pItem->GetID(), ITEMACT_EQUIP, nPos, GetID()))
			SendMsg(&msg);
		if (nPos == ITEMPOSITION_HELMET || nPos == ITEMPOSITION_ARMOR || nPos == ITEMPOSITION_WEAPONR || nPos == ITEMPOSITION_WEAPONL
				|| nPos == ITEMPOSITION_MANTLE || nPos == ITEMPOSITION_MOUNT)
		{
			CMsgPlayer msg;
			if (msg.Create(QueryRole()))
				BroadcastRoomMsg(&msg, EXCLUDE_SELF);
		}
	}
	return true;
}

CItem* CMonster::UnEquip(int nPos)
{
	CHECKF(m_pOwner);

	CItem** ppEquip = QueryEquipPtr(nPos);
	if (!*ppEquip)
		return NULL;

	if (m_pOwner->QueryPackage()->IsPackFull(*ppEquip))
		return NULL;

	CItem* pItem = *ppEquip;
	if (pItem)
	{
		pItem->SetInt(ITEMDATA_OWNERID, m_pOwner->GetID(), true);
		m_pOwner->QueryPackage()->AddItem(pItem, false);
		*ppEquip = NULL;
	}
	return pItem;
}

CItem** CMonster::GetEquipPtr(int nPos)
{
	switch (nPos)
	{
	case ITEMPOSITION_HELMET:		return &m_pEquip[0];
	case ITEMPOSITION_NECKLACE:		return &m_pEquip[1];
	case ITEMPOSITION_ARMOR:		return &m_pEquip[2];
	case ITEMPOSITION_WEAPONR:		return &m_pEquip[3];
	case ITEMPOSITION_RINGL:		return &m_pEquip[4];
	case ITEMPOSITION_SHOES:		return &m_pEquip[5];
	}
	return NULL;
}

CItem* CMonster::GetEquipItemByPos(int nPosition)
{
	CItem** ppEquip = GetEquipPtr(nPosition);
	if (!ppEquip)
		return NULL;
	return *ppEquip;
}

CItem** CMonster::QueryEquipPtr(int nPos)
{
	CItem** ppEquip = GetEquipPtr(nPos);
	ASSERT(ppEquip);
	return ppEquip;
}

bool CMonster::DropItem(OBJID idItem, int x, int y)
{
	CHECKF(GetMap()->IsLayItemEnable(x, y));

	for (int i = ITEMPOSITION_EQUIPBEGIN; i < ITEMPOSITION_EQUIPEND; i++)
	{
		CItem** ppEquip = QueryEquipPtr(i);
		if (*ppEquip && (*ppEquip)->GetID() == idItem)
		{
			CMsgItem msg;
			if (msg.Create((*ppEquip)->GetID(), ITEMACT_DROPEQUIPMENT, i, GetID()))
				SendMsg(&msg);

			char szMsg[256];
			sprintf(szMsg, "You dropped %s!", (*ppEquip)->GetStr(ITEMDATA_NAME));
			SendSysMsg(szMsg);

			CItem* pItem = *ppEquip;
			*ppEquip = NULL;

			ItemInfoStruct	info;
			pItem->GetInfo(&info);
			bool bDrop = !(pItem->GetInt(ITEMDATA_MONOPOLY) & 1);
			if (pItem->IsNonsuchItem())
				::MyLogSave("gmlog/drop_item", "%s(%u) drop equip:[id=%u, type=%u], dur=%d, max_dur=%d", GetName(), GetID(), pItem->GetID(), pItem->GetInt(ITEMDATA_TYPE), pItem->GetInt(ITEMDATA_AMOUNT), pItem->GetInt(ITEMDATA_AMOUNTLIMIT));
			pItem->DeleteRecord();
			pItem->ReleaseByOwner();

			if (bDrop)
			{
				CMapItem* pMapItem = CMapItem::CreateNew();
				if (pMapItem)
				{
					POINT pos;
					pos.x	= x;
					pos.y	= y;
					IF_OK(pMapItem->Create(MapManager()->SpawnMapItemID(), GetMap(), pos, &info))
						MapManager()->QueryMapItemSet()->AddObj(pMapItem);
					else
					{
						SendSysMsg("Failed to create map item [%u].", pMapItem->GetInfo()->idType);
						pMapItem->ReleaseByOwner();
					}
				}
			}
			return true;
		}
	}
	return true;
}

IRole* CMonster::QueryGhostRole(IRole* pAtker)
{
	CHECKF(pAtker);

	CUser* pUser = pAtker->QueryOwnerUser();
	if (!pUser)
		return NULL;

	CEudemon* pEudemon = pUser->QueryDeadCallOutEudemon();
	if (pEudemon)
		return pEudemon->QueryRole();

	CTeam* pTeam = pUser->GetTeam();
	if (pTeam)
	{
		for (int i = 0; i < pTeam->GetMemberAmount(); i++)
		{
			CUser* pMember = pTeam->GetMember(i);
			if (pMember && pMember->GetMapID() == this->GetMap()->GetID())
			{
				CEudemon* pEudemon = pMember->QueryDeadCallOutEudemon();
				if (pEudemon && abs(pEudemon->GetPosX() - this->GetPosX()) <= 32 && abs(pEudemon->GetPosY() - this->GetPosY()) <= 32)
					return pEudemon->QueryRole();
			}
		}
	}

	if ((pUser->GetProfessionByte() % 1000) / 10 == 3 && this->GetLev() <= pUser->GetLev() + 10)
		return pUser->QueryRole();

	if (pTeam)
	{
		for (int i = 0; i < pTeam->GetMemberAmount(); i++)
		{
			CUser* pMember = pTeam->GetMember(i);
			if (pMember && pMember->GetMapID() == this->GetMap()->GetID() && this->GetLev() <= pMember->GetLev() + 10
					&& (pMember->GetProfessionByte() % 1000) / 10 == 3
					&& abs(pMember->GetPosX() - this->GetPosX()) <= 32 && abs(pMember->GetPosY() - this->GetPosY()) <= 32)
				return pMember->QueryRole();
		}
	}
	return NULL;
}

bool CMonster::SetLure(OBJID idTrap)
{
	CMapTrap* pTrapCurr = NULL;
	IRole* pRole = RoleManager()->QuerySet()->GetObj(m_idCurrentTrapKill);
	if (pRole)
		pRole->QueryObj(OBJ_TRAP, IPP_OF(pTrapCurr));
	if (!pTrapCurr)
	{
		SET_LURETRAP::iterator it = m_setLureTrap.find(m_idCurrentTrapKill);
		if (it != m_setLureTrap.end())
			m_setLureTrap.erase(it);
		SetCurrentTrapKill(ID_NONE);
	}

	CMapTrap* pTrapNew = NULL;
	pRole = RoleManager()->QuerySet()->GetObj(idTrap);
	if (pRole)
		pRole->QueryObj(OBJ_TRAP, IPP_OF(pTrapNew));
	IF_NOT(pTrapNew)
		return false;

	if (m_setLureTrap.find(idTrap) != m_setLureTrap.end())
		return false;
	m_setLureTrap.insert(idTrap);

	if (m_idCurrentTrapKill == ID_NONE)
	{
		SetCurrentTrapKill(idTrap);
		return true;
	}
	if (pTrapNew->GetOwnerLev() > pTrapCurr->GetOwnerLev())
		SetCurrentTrapKill(idTrap);
	return true;
}

bool CMonster::ReleaseLure(OBJID idTrap)
{
	CMapTrap* pTrapCurr = NULL;
	IRole* pRole = RoleManager()->QuerySet()->GetObj(m_idCurrentTrapKill);
	if (pRole)
		pRole->QueryObj(OBJ_TRAP, IPP_OF(pTrapCurr));
	if (!pTrapCurr)
	{
		if (m_setLureTrap.find(m_idCurrentTrapKill) != m_setLureTrap.end())
			m_setLureTrap.erase(m_idCurrentTrapKill);
		SetCurrentTrapKill(ID_NONE);
	}

	if (m_setLureTrap.find(idTrap) != m_setLureTrap.end())
	{
		m_setLureTrap.erase(idTrap);
		if (m_idCurrentTrapKill == idTrap)
			ChooseNextLure();
	}
	return true;
}

bool CMonster::ChooseNextLure()
{
	if (m_setLureTrap.size() < 1)
	{
		SetCurrentTrapKill(ID_NONE);
		return false;
	}

	SET_LURETRAP	setDel;
	CMapTrap*	pTrapChoose = NULL;
	DWORD		dwMaxLev = 0;
	for (SET_LURETRAP::iterator it = m_setLureTrap.begin(); it != m_setLureTrap.end(); it++)
	{
		CMapTrap* pTrap = NULL;
		IRole* pRole = RoleManager()->QuerySet()->GetObj(*it);
		if (pRole)
			pRole->QueryObj(OBJ_TRAP, IPP_OF(pTrap));
		if (!pTrap)
			setDel.insert(*it);
		else if (pTrap->GetOwnerLev() > dwMaxLev)
		{
			pTrapChoose	= pTrap;
			dwMaxLev	= pTrap->GetOwnerLev();
		}
	}
	for (SET_LURETRAP::iterator itDel = setDel.begin(); itDel != setDel.end(); itDel++)
		m_setLureTrap.erase(*itDel);

	if (!pTrapChoose)
	{
		SetCurrentTrapKill(ID_NONE);
		return false;
	}
	SetCurrentTrapKill(pTrapChoose->GetID());
	return true;
}

void CMonster::SetCurrentTrapKill(OBJID idTrap)
{
	if (m_idCurrentTrapKill == ID_NONE && idTrap == ID_NONE)
		return;

	GetID();

	CMapTrap* pTrap = NULL;
	IRole* pRole = RoleManager()->QuerySet()->GetObj(idTrap);
	if (pRole)
		pRole->QueryObj(OBJ_TRAP, IPP_OF(pTrap));
	if (pTrap)
		m_idCurrentTrapKill	= idTrap;
	else
		m_idCurrentTrapKill	= ID_NONE;

	CMsgTrapKill	MsgTrapKill;
	IF_NOT(MsgTrapKill.Create( GetID(), EVENT_CHANGE_CURRENT_TRAP_KILL, m_idCurrentTrapKill, pTrap?pTrap->GetPosX():0, pTrap?pTrap->GetPosY():0 ))
		return;
	this->SendMsg(&MsgTrapKill);
}
