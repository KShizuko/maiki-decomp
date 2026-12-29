#include "Allmsg.h"
#include "I_Role.h"
#include "BattleSystem.h"
#include "mapgroup.h"
#include "Analyst.h"
#include "MsgDataArray.h"
#include "CombineRole.h"
#include "EudemonOfficial.h"
#include "Eudemon.h"
#include "AINpc.h"
#include "Npc.h"
#include "User.h"
#include "RoleManager.h"
#include "Magic.h"
#include "DisdainDataSet.h"
#include "EudDmgDataSet.h"
const int	BOW_SHIELD_HITRATE_PERCENT			= 12;
MYHEAP_IMPLEMENTATION(CBattleSystem,s_heap)
static bool	IsExpTarget		(IRole* pAtker, IRole* pTarget);
static void	AwardExp		(IRole* pAtker, IRole* pTarget, int nExp);
char	szZcxKey[]			= "level";
char	szLevupexpTable[]	= _TBL_LEVEXP;

char	szTutorKey[]		= "tutor_id";
char	szTutorexpTable[]	= _TBL_TUTOREXP;

CBattleSystem::CBattleSystem(PROCESS_ID idProcess, IRole* pOwner)
{
	m_idProcess	= idProcess;
	m_pOwner	= pOwner;
	m_idTarget	= ID_NONE;
}

CBattleSystem::~CBattleSystem()
{
}

BOOL CBattleSystem::ProcAttack_Hand2Hand()
{
	CAnalystTimer	timer(ANALYST_BATTLEHAND2HAND);
	DEBUG_TRY
	if (!m_pOwner || m_idTarget == ID_NONE)
		return false;

	if (!IsBattleMaintain())
		return false;

	DEBUG_CATCH("[early debug info]CBattleSystem::ProcAttack_Hand2Hand IsBattleMain()");

	CCombineRole* pCombine = NULL;	IRole* pFighter = m_pOwner;
	if (m_pOwner->QueryObj(0x1000000, IPP_OF(pCombine)) && (pFighter = pCombine->GetLeaderRole()) == NULL)
		return false;

	IRole* pTarget	= pFighter->GetMap()->QueryRole(pFighter->GetPosX(), pFighter->GetPosY(), m_idTarget);
	if (!pTarget)
	{
		this->ResetBattle();
		return true;
	}

	if(m_pOwner->IsBowman())
	{
		if(!((m_pOwner->GetMap()->GetType() & 0x8000) != 0)
				&& !m_pOwner->GetMap()->IsInRegionType(0x2000, m_pOwner->GetPosX(), m_pOwner->GetPosY())
				&& !((m_pOwner->GetMap()->GetType() & 0x0200) != 0)
				&& !m_pOwner->SpendArrow())
		{
			this->ResetBattle();
			return true;
		}
	}

	CMonster* pMonster = NULL;
	if (m_pOwner->QueryObj(OBJ_MONSTER, IPP_OF(pMonster)) && !pMonster->IsMonsterTypeFlag() && pTarget->QueryStatus(150))
	{
		this->ResetBattle();
		return true;
	}
	if (pFighter->QueryStatus(150) || pFighter->QueryStatus(184))
	{
		this->ResetBattle();
		return true;
	}

	IRole* pSelf	= pTarget->QuerySelfRole();
	if (!m_pOwner->IsAtkable(pSelf, false, 0))
	{
		this->ResetBattle();
		return true;
	}

	if(m_pOwner->AutoSkillAttack(pSelf, false))
		return true;

	CNpc* pNpc;
	pSelf->QueryObj(OBJ_NPC, IPP_OF(pNpc));
	CUser* pOwnerUser = m_pOwner->QueryOwnerUser();

	if(pOwnerUser)
	{
		if(pOwnerUser->UseSkillAtk(pSelf->GetID()))
		{
			return true ;
		}
	}

	DAMAGE_INFO info = { 0 };
	int nDamage			= m_pOwner->Attack(pSelf, &info);
	int nTargetLifeLost = info.nLifeLost;

	DEBUG_TRY
	m_pOwner->SendDamageMsg(m_idTarget, nDamage, &info);

	CUser* pTargetUser = NULL;
	if (pOwnerUser && pSelf->QueryObj(OBJ_USER, IPP_OF(pTargetUser)) && (info.dwDmgStyle & 1))
	{
		MK_DEFENCE_INFO* pDefInfo = pTargetUser->QueryDefenceInfo();
		if (pDefInfo && pDefInfo->dwPhysicalSwitch != 0)
		{
			DWORD setData[3] = { pTargetUser->GetID(), pDefInfo->dwPhysicalSwitch, info.dwDmgStyle };
			CMsgDataArray msg;
			if (msg.Create(201, 3, (long*)setData))
				pOwnerUser->SendMsg(&msg);
		}
	}

	if(nDamage == 0)
		return true;

	if(pOwnerUser && pNpc && pNpc->IsAwardScore())
	{
		pOwnerUser->AwardSynWarScore(pNpc, info.nLifeLost);
	}
	DEBUG_CATCH("[early debug info]CBattleSystem:: attack & syn score!");

	DEBUG_TRY
	AwardExp(m_pOwner, pSelf, nTargetLifeLost);
	DEBUG_CATCH("[early debug info]CBattleSystem:: Add Exp!");

	DEBUG_TRY
	if (!pSelf->IsAlive())
	{
		DWORD dwDieWay = m_pOwner->IsSimpleMagicAtk() ? DIE_MAGIC : DIE_NORMAL;
		if (nDamage > pSelf->GetMaxLife(1)/3)
			dwDieWay = DIE_CRITICALHIT;

		m_pOwner->Kill(pSelf, m_pOwner->IsBowman()?DIE_ARROWSHOOT:dwDieWay);
	}
	DEBUG_CATCH("[early debug info]CBattleSystem::ProcAttack_Hand2Hand Kill!");

	return true;
}

static bool IsExpTarget(IRole* pAtker, IRole* pTarget)
{
	if (pTarget->IsObjType(OBJ_MONSTER))
		return true;

	CNpc* pNpc = NULL;
	if (pTarget->IsObjType(OBJ_NPC) && pTarget->QueryObj(OBJ_NPC, IPP_OF(pNpc)) && pNpc->IsNpcKindA() && pAtker->GetLev() >= pNpc->GetLev())
		return true;

	return false;
}

static void AwardExp(IRole* pAtker, IRole* pTarget, int nExp)
{
	CHECK(pAtker && pTarget);

	if (!IsExpTarget(pAtker, pTarget))
		return;

	CUser* pOwnerUser = pAtker->QueryOwnerUser();
	if (pOwnerUser && !pTarget->IsAlive())
	{
		pAtker->EudemonActionB(pAtker, (DWORD)pTarget, 0, 0, 1);
		pOwnerUser->KillTargetHookA(pAtker, pTarget);
		pOwnerUser->KillTargetHookB(pAtker, pTarget);
	}

	pAtker->EudemonActionA((DWORD)pTarget, nExp, 0, 1, 1);
}

BOOL CBattleSystem::IsBattleMaintain()
{
	if(m_idTarget == ID_NONE)
		return false;

	IRole* pTarget	= RoleManager()->QueryRole(m_idTarget);
	if(!pTarget)
	{
		this->ResetBattle();
		return false;
	}

	if(!m_pOwner->IsAtkable(pTarget, false, 0))
	{
		this->ResetBattle();
		return false;
	}

	if(pTarget->IsWing() && !m_pOwner->IsWing() && !(m_pOwner->IsBowman() || m_pOwner->IsSimpleMagicAtk()))
	{
		this->ResetBattle();
		return false;
	}

	CCombineRole* pCombine = NULL;
	if (m_pOwner->QueryObj(0x1000000, IPP_OF(pCombine)))
	{
		IRole* pRole = pCombine->GetLeaderRole();
		int nDistance = pRole->GetDistance(pTarget->QueryMapThing());
		if (nDistance > pRole->GetAttackRange(pTarget->GetSizeAdd()))
		{
			this->ResetBattle();
			return false;
		}
	}
	else
	{
		int nDistance = m_pOwner->GetDistance(pTarget->QueryMapThing());
		if (nDistance > m_pOwner->GetAttackRange(pTarget->GetSizeAdd()))
		{
			this->ResetBattle();
			return false;
		}
	}
	return true;
}

BOOL CBattleSystem::CreateBattle(OBJID idTarget)
{
	if (idTarget == ID_NONE)
		return false;

	m_idTarget	= idTarget;
	return true;
}

void CBattleSystem::ResetBattle()
{
	m_idTarget	= ID_NONE;
}

BOOL CBattleSystem::IsTargetDodged(IRole* pAtker, IRole* pTarget)
{
	if (!pAtker || !pTarget)
		return true;

	if (pTarget->QueryMagic() && pTarget->QueryMagic()->IsInLaunch())
		return true;

	int nDodge	= 0;
	CUser* pTargetUser = NULL;
	if (pTarget->QueryObj(OBJ_USER, IPP_OF(pTargetUser)))
	{
		nDodge = 40;
	}
	int nHitRate = __min(100, __max(0, pAtker->AdjustHitRate(pAtker->GetAtkHitRate()) - nDodge - (int)pTarget->GetDdg() + 100));

	return  (::RandGet(100) >= nHitRate);
}

int CBattleSystem::CalcPower(int nMagic, IRole* pAtker, IRole* pTarget, const int& nAdjustAtk, const int& nAdjustDef, bool bCanDodge )
{
	DAMAGE_INFO info = { 0 };
	if (nMagic != MAGICTYPE_NONE)
		info.usType = DAMAGETYPE_MAGIC;

	int nAtk = nAdjustAtk;
	int nDef = nAdjustDef;
	return CalcPower(&info, pAtker, pTarget, &nAtk, &nDef, bCanDodge);
}

int CBattleSystem::CalcPower(DAMAGE_INFO* pDmgInfo, IRole* pAtker, IRole* pTarget, int* pAdjustAtk, int* pAdjustDef, bool bCanDodge)
{
	CHECKF(pAtker && pTarget && pDmgInfo);

	CNpc* pNpc = NULL;
	if (pTarget->QueryObj(OBJ_NPC, IPP_OF(pNpc)) && pNpc->IsNpcKindA() && pAtker->GetLev() < pTarget->GetLev())
		return 0;

	if (pTarget->QueryStatus(123))
	{
		pTarget->DetachStatus(123);
		return 0;
	}
	if (pTarget->QueryStatus(63))
	{
		pTarget->DetachStatus(63);
		return 0;
	}

	CEudemon* pEudemon = NULL;
	if (pTarget->QueryObj(OBJ_EUDEMON, IPP_OF(pEudemon)) && pEudemon->QueryStatus(135))
	{
		CMonster* pMonster = NULL;
		if (pAtker->QueryObj(OBJ_MONSTER, IPP_OF(pMonster)) && !pMonster->IsMonsterTypeFlag() && pMonster->GetType() % 10 == 0)
		{
			int nNameType = CMonster::GetNameType(pEudemon->GetLev(), pMonster->GetLev());
			if (nNameType == NAME_GREEN || nNameType == NAME_WHITE)
				return 0;
		}
	}

	if (bCanDodge && CBattleSystem::IsTargetDodged(pAtker, pTarget))
		return 0;

	int nPower = CBattleSystem::CalcDamage(pDmgInfo, pAtker, pTarget, pAdjustAtk, pAdjustDef);
	if (nPower <= 0)
		return 0;

	if (pAtker->QueryTransformation() && (DWORD)nPower < pTarget->GetLife())
		return 0;

	IStatus* pStatus = NULL;
	if (pStatus = pTarget->QueryStatus(75))
		pAtker->BeAttack(false, pTarget, ::CutTrail(0, CRole::AdjustDataEx(nPower, pStatus->GetPower())), true);

	return nPower;
}

int CBattleSystem::CalcAttack(DAMAGE_INFO* pDmgInfo, IRole* pAtker, int* pAdjustAtk)
{
	CHECKF(pAtker);

	CUser* pUser = NULL;
	pAtker->QueryObj(OBJ_USER, IPP_OF(pUser));

	int nMaxRand = 50 + pAtker->GetLuck();
	int nAtk = 0;
	if(::RandGet(100) < nMaxRand)
		nAtk = pAtker->GetMaxAtk() - ::RandGet((pAtker->GetMaxAtk()-pAtker->GetMinAtk()) / 2);
	else
		nAtk = pAtker->GetMinAtk() + ::RandGet((pAtker->GetMaxAtk()-pAtker->GetMinAtk()) / 2);

	nAtk	= ::CutTrail(0, nAtk);
	nAtk	= pAtker->AdjustAttack(nAtk);
	if(pAdjustAtk && *pAdjustAtk)
		nAtk = ::CutTrail(0, CRole::AdjustDataEx(nAtk, *pAdjustAtk));

	return ::CutTrail(0, nAtk);
}

int CBattleSystem::CalcDefence(DAMAGE_INFO* pDmgInfo, IRole* pTarget, int* pAdjustDef)
{
	CHECKF(pTarget);

	int nDef = 0;
	CUser* pUser = NULL;
	if (pTarget->QueryObj(OBJ_USER, IPP_OF(pUser)))
	{
		MK_DEFENCE_INFO* pDefInfo = pUser->QueryDefenceInfo();
		if (pDefInfo && pDefInfo->bActive && pDefInfo->dwPhysicalSwitch != 0)
		{
			nDef = pDefInfo->nDefence;
			pDmgInfo->dwDmgStyle |= 1;
		}
	}
	if (pTarget->IsObjType(OBJ_EUDEMON))
	{
		CUser* pOwnerUser = pTarget->QueryOwnerUser();
		IRole* pSelf = pOwnerUser->QuerySelfRole();
		if (pTarget->GetID() == pSelf->GetID())
		{
			MK_DEFENCE_INFO* pDefInfo = pOwnerUser->QueryDefenceInfo();
			if (pDefInfo && pDefInfo->bActive && pDefInfo->dwPhysicalSwitch != 0)
			{
				nDef = pDefInfo->nDefence;
				pDmgInfo->dwDmgStyle |= 1;
			}
		}
	}

	if (nDef == 0)
		nDef = pTarget->AdjustDefence(pTarget->GetDef());

	if(pAdjustDef && *pAdjustDef)
		nDef = ::CutTrail(0, CRole::AdjustDataEx(nDef, *pAdjustDef));

	return ::CutTrail(0, nDef);
}

int CBattleSystem::CalcMagicAttack(DAMAGE_INFO* pDmgInfo, IRole* pAtker, int* pAdjustAtk)
{
	int nMaxRand = 50 + pAtker->GetLuck();
	int nAtk = 0;
	if(::RandGet(100) < nMaxRand)
		nAtk = pAtker->GetMgcMaxAtk() - ::RandGet((pAtker->GetMgcMaxAtk()-pAtker->GetMgcMinAtk()) / 2);
	else
		nAtk = pAtker->GetMgcMinAtk() + ::RandGet((pAtker->GetMgcMaxAtk()-pAtker->GetMgcMinAtk()) / 2);

	nAtk	= pAtker->AdjustMagicAtk(nAtk);
	if(pAdjustAtk && *pAdjustAtk)
		nAtk = ::CutTrail(0, CRole::AdjustDataEx(nAtk, *pAdjustAtk));

	return ::CutTrail(0, nAtk);
}

int CBattleSystem::CalcMagicDefence(DAMAGE_INFO* pDmgInfo, IRole* pTarget, int* pAdjustDef)
{
	CHECKF(pTarget);

	int nDef = 0;
	CUser* pUser = NULL;
	if (pTarget->QueryObj(OBJ_USER, IPP_OF(pUser)))
	{
		MK_DEFENCE_INFO* pDefInfo = pUser->QueryDefenceInfo();
		if (pDefInfo && pDefInfo->bActive && pDefInfo->dwMagicSwitch != 0)
		{
			nDef = pDefInfo->nMagicDefence;
			pDmgInfo->dwDmgStyle |= 2;
		}
	}
	if (pTarget->IsObjType(OBJ_EUDEMON))
	{
		CUser* pOwnerUser = pTarget->QueryOwnerUser();
		IRole* pSelf = pOwnerUser->QuerySelfRole();
		if (pTarget->GetID() == pSelf->GetID())
		{
			MK_DEFENCE_INFO* pDefInfo = pOwnerUser->QueryDefenceInfo();
			if (pDefInfo && pDefInfo->bActive && pDefInfo->dwMagicSwitch != 0)
			{
				nDef = pDefInfo->nMagicDefence;
				pDmgInfo->dwDmgStyle |= 2;
			}
		}
	}

	if (nDef == 0)
		nDef = pTarget->AdjustMagicDef(pTarget->GetMagicDef());

	if(pAdjustDef && *pAdjustDef)
		nDef = ::CutTrail(0, CRole::AdjustDataEx(nDef, *pAdjustDef));

	return ::CutTrail(0, nDef);
}

int CBattleSystem::CalcDamage(DAMAGE_INFO* pInfo, IRole* pAtker, IRole* pTarget, int* pAdjustAtk, int* pAdjustDef)
{
	CHECKF(pAtker && pTarget);

	CBattleCalcSystem calc;
	int nDamage = 0;

	IF_OK(calc.Create(pInfo, pAtker, pTarget, pAdjustAtk, pAdjustDef))
		nDamage = calc.Calc();

	CCombineRole* pCombine = NULL;
	if (pAtker->QueryObj(0x1000000, IPP_OF(pCombine)))
	{
		IRole* pOwner = pCombine->GetLeaderRole();
		if (pOwner->GetID() != pAtker->GetID())
		{
			IF_OK(calc.Create(pInfo, pOwner, pTarget, pAdjustAtk, pAdjustDef))
				nDamage += calc.Calc();
		}

		for (int i = 0; i < pCombine->GetMemberAmount(); i++)
		{
			IRole* pMember = pCombine->GetMemberByIndex(i);
			if (pMember && pMember->GetID() != pAtker->GetID())
			{
				IF_OK(calc.Create(pInfo, pMember, pTarget, pAdjustAtk, pAdjustDef))
					nDamage += calc.Calc();
			}
		}
	}

	return ::CutTrail(0, nDamage);
}

int CBattleSystem::AdjustElement(int nDamage, IRole* pAtker, IRole* pTarget)
{
	int nEarth = pAtker->GetAdjustData(1);
	if (nEarth > 0)
		nEarth -= pTarget->GetTypeDataByIndex(1);
	int nWater = pAtker->GetAdjustData(2);
	if (nWater > 0)
		nWater -= pTarget->GetTypeDataByIndex(2);
	int nFire = pAtker->GetAdjustData(3);
	if (nFire > 0)
		nFire -= pTarget->GetTypeDataByIndex(3);
	int nWind = pAtker->GetAdjustData(4);
	if (nWind > 0)
		nWind -= pTarget->GetTypeDataByIndex(4);

	int nMax = __max(__max(__max(nEarth, nWater), nFire), nWind);
	if (nMax > 0)
		return ::MulDiv(nDamage, nMax + 100, 100);
	return nDamage;
}

int CBattleSystem::AdjustExp(IRole* pAtker, IRole* pTarget, int nExp)
{
	CHECKF(pAtker && pTarget);

	CMonster* pMonster = NULL;
	if (!pTarget->QueryObj(OBJ_MONSTER, IPP_OF(pMonster)) && !pTarget->IsNpcKindA())
		return nExp;

	DWORD dwType = 0;
	if (pMonster)
		dwType = pMonster->GetType();
	int nDeltaLev = pAtker->GetLev() - pTarget->GetLev();

	CDisdainData* pDisdain = DisdainDataSet()->QueryDisdain(dwType, nDeltaLev);
	if (!pDisdain)
		pDisdain = DisdainDataSet()->QueryDisdain(0, nDeltaLev);
	if (!pDisdain)
	{
		DataLogSave("idType:%u nDeltaLev:%d.", dwType, nDeltaLev);
		return nExp;
	}

	int nFactor = 0;
	if (pAtker->QueryStatus(STATUS_XPFULL))
		nFactor = pDisdain->GetInt(DISDAINDATA_XP_EXP_FACTOR);
	else
		nFactor = pDisdain->GetInt(DISDAINDATA_EXP_FACTOR);
	return (nFactor + 100) * nExp / 100;
}

int CBattleSystem::AdjustDrop(int nDrop, int nAtkLev, int nDefLev)
{
	if(nAtkLev > 120)
		nAtkLev = 120;

	if(nAtkLev - nDefLev > 0)
	{
		int nDeltaLev = nAtkLev - nDefLev;
		if(1<nAtkLev && nAtkLev<=19)
		{
			if(nDeltaLev<3)
				;
			else if(3 <= nDeltaLev && nDeltaLev < 6)
				nDrop=nDrop/5;
			else
				nDrop=nDrop/10;
		}
		else if(19<nAtkLev && nAtkLev<=49)
		{
			if(nDeltaLev<5)
				;
			else if(5 <= nDeltaLev && nDeltaLev < 10)
				nDrop=nDrop/5;
			else
				nDrop=nDrop/10;
		}
		else if(49<nAtkLev && nAtkLev<=85)
		{
			if(nDeltaLev<4)
				;
			else if(4 <= nDeltaLev && nDeltaLev < 8)
				nDrop=nDrop/5;
			else
				nDrop=nDrop/10;
		}
		else if(85<nAtkLev && nAtkLev<=112)
		{
			if(nDeltaLev<3)
				;
			else if(3 <= nDeltaLev && nDeltaLev < 6)
				nDrop=nDrop/5;
			else
				nDrop=nDrop/10;
		}
		else if(112<nAtkLev && nAtkLev<=120)
		{
			if(nDeltaLev<2)
				;
			else if(2 <= nDeltaLev && nDeltaLev < 4)
				nDrop=nDrop/5;
			else
				nDrop=nDrop/10;
		}
	}

	return ::CutTrail(0, nDrop);
}

bool CBattleCalcSystem::Create(DAMAGE_INFO* pDmgInfo, IRole* pAtker, IRole* pTarget, int* pAdjustAtk, int* pAdjustDef)
{
	CHECKF(pAtker && pTarget && pDmgInfo);

	DEBUG_TRY
	_nDamage	= 0;
	_nDef		= 0;
	_nAtk		= 0;
	_bMinDamage	= false;
	_pAtker		= pAtker;
	_pTarget	= pTarget;
	_pInfo		= pDmgInfo;

	switch(pDmgInfo->usType)
	{
	case DAMAGETYPE_PHYSICAL:
		_nAtk	= CBattleSystem::CalcAttack(pDmgInfo, pAtker, pAdjustAtk);
		_nDef	= CBattleSystem::CalcDefence(_pInfo, _pTarget, pAdjustDef);
		return true;
	case DAMAGETYPE_MAGIC:
		_nAtk	= CBattleSystem::CalcMagicAttack(pDmgInfo, _pAtker, pAdjustAtk);
		_nDef	= CBattleSystem::CalcMagicDefence(_pInfo, _pTarget, pAdjustDef);
		return true;
	default:
		ASSERT(!"Battle calc not support");
		break;
	}
	DEBUG_CATCH("CBattleCalcSystem::Create")
	return false;
}

void CBattleSystem::GetBiteData(int* pInfo, int nLev, bool bFlag)
{
	CHECK(pInfo);

	if (nLev <= 100)
	{
		pInfo[1]	= 25;
		pInfo[2]	= 70;
		pInfo[0]	= bFlag ? 250 : 350;
	}
	else if (nLev <= 200)
	{
		pInfo[1]	= 25;
		pInfo[2]	= 70;
		pInfo[0]	= bFlag ? 225 : 325;
	}
	else if (nLev <= 300)
	{
		pInfo[1]	= 35;
		pInfo[2]	= 70;
		pInfo[0]	= bFlag ? 175 : 300;
	}
	else if (nLev <= 400)
	{
		pInfo[1]	= 35;
		pInfo[2]	= 70;
		pInfo[0]	= bFlag ? 150 : 250;
	}
	else if (nLev <= 450)
	{
		pInfo[1]	= 45;
		pInfo[2]	= 70;
		pInfo[0]	= bFlag ? 125 : 225;
	}
	else if (nLev <= 500)
	{
		pInfo[1]	= 45;
		pInfo[2]	= 70;
		pInfo[0]	= bFlag ? 100 : 200;
	}
	else
	{
		pInfo[1]	= 45;
		pInfo[2]	= 70;
		pInfo[0]	= bFlag ? 100 : 175;
	}
}

void CBattleCalcSystem::DamageAdjust_EudemonPk()
{
	CMonster* pMonster = NULL;
	CEudemon* pEudemon = NULL;

	if (_pAtker->IsObjType(OBJ_EUDEMON) && _pTarget->IsObjType(OBJ_MONSTER))
	{
		CHECK(_pAtker->QueryObj(OBJ_EUDEMON, IPP_OF(pEudemon)));
		CHECK(_pTarget->QueryObj(OBJ_MONSTER, IPP_OF(pMonster)));

		CEudDmgData* pDefault = EudDmgDataSet()->QueryData(pMonster->GetType());
		if (pDefault)
		{
			CEudDmgData* pData = EudDmgDataSet()->QueryData(pMonster->GetType(), pEudemon->GetType());
			if (!pData)
			{
				_nDamage = GetOtherAtkDamage(pDefault, pMonster->GetMaxLife(1));
			}
			else
			{
				int nReqType = pData->GetInt(EUDDMGDATA_REQ_DMG_TYPE);
				if (nReqType != 0 && nReqType <= 5)
				{
					int nKind = pEudemon->GetInt(0x78);
					if (nKind != nReqType && nKind != 5)
						_nDamage = GetOtherAtkDamage(pData, pMonster->GetMaxLife(1));
					else if (pData->GetInt(EUDDMGDATA_EUD_ATK_DMG) > 0)
						_nDamage = pData->GetInt(EUDDMGDATA_EUD_ATK_DMG);
					else
						_nDamage = pMonster->GetMaxLife(1) * pData->GetInt(EUDDMGDATA_EUD_ATK_HP_PERCENT) / 100;
				}
				else
				{
					int nReqStar = pData->GetInt(EUDDMGDATA_REQ_STAR_LEV);
					int nStar = pEudemon->GetInt(0x70);
					if (nStar < nReqStar)
					{
						_nDamage = GetOtherAtkDamage(pData, pMonster->GetMaxLife(1));
					}
					else
					{
						int nDmg = pData->GetInt(EUDDMGDATA_EUD_ATK_DMG);
						int nFactor = GetEudemonStarFactor(nStar - nReqStar);
						if (nDmg > 0)
							_nDamage = nFactor * nDmg / 100;
						else
							_nDamage = pMonster->GetMaxLife(1) * pData->GetInt(EUDDMGDATA_EUD_ATK_HP_PERCENT) * nFactor / 10000;
					}
				}
			}
		}
	}

	if (_pAtker->IsObjType(OBJ_MONSTER) && _pTarget->IsObjType(OBJ_EUDEMON))
	{
		CHECK(_pAtker->QueryObj(OBJ_MONSTER, IPP_OF(pMonster)));
		CHECK(_pTarget->QueryObj(OBJ_EUDEMON, IPP_OF(pEudemon)));

		CEudDmgData* pDefault = EudDmgDataSet()->QueryData(pMonster->GetType());
		if (!pDefault)
			return;

		CEudDmgData* pData = EudDmgDataSet()->QueryData(pMonster->GetType(), pEudemon->GetType());
		if (!pData)
		{
			_nDamage = GetMstAtkOtherDamage(pDefault, pEudemon->GetMaxLife(1));
			return;
		}

		int nReqType = pData->GetInt(EUDDMGDATA_REQ_DMG_TYPE);
		if (nReqType != 0 && nReqType <= 5)
		{
			int nKind = pEudemon->GetInt(0x78);
			if (nKind != nReqType && nKind != 5)
				_nDamage = GetMstAtkOtherDamage(pData, pEudemon->GetMaxLife(1));
			else if (pData->GetInt(EUDDMGDATA_MST_ATK_DMG) > 0)
				_nDamage = pData->GetInt(EUDDMGDATA_MST_ATK_DMG);
			else
				_nDamage = pEudemon->GetMaxLife(1) * pData->GetInt(EUDDMGDATA_MON_ATK_HP_PERCENT) / 100;
		}
		else
		{
			int nReqStar = pData->GetInt(EUDDMGDATA_REQ_STAR_LEV);
			int nStar = pEudemon->GetInt(0x70);
			if (nStar < nReqStar)
			{
				if (pDefault->GetInt(EUDDMGDATA_MST_ATK_OTHER_DMG) > 0)
					_nDamage = pDefault->GetInt(EUDDMGDATA_MST_ATK_OTHER_DMG);
				else
					_nDamage = pEudemon->GetMaxLife(1) * pDefault->GetInt(EUDDMGDATA_MST_ATK_OTHER_HP_PERCENT) / 100;
			}
			else
			{
				int nDmg = pData->GetInt(EUDDMGDATA_MST_ATK_DMG);
				int nFactor = GetMonsterStarFactor(nStar - nReqStar);
				if (nDmg > 0)
					_nDamage = nFactor * nDmg / 100;
				else
					_nDamage = pEudemon->GetMaxLife(1) * pData->GetInt(EUDDMGDATA_MON_ATK_HP_PERCENT) * nFactor / 10000;
			}
		}
	}
}

int CBattleCalcSystem::GetEudemonStarFactor(int nStar)
{
	if (nStar < 100) return 100;	if (nStar < 200) return 150;	if (nStar < 300) return 180;
	if (nStar < 500) return 200;	if (nStar < 700) return 220;	return nStar < 1000 ? 240 : 250;
}
int CBattleCalcSystem::GetMonsterStarFactor(int nStar)
{
	if (nStar < 100) return 100;	if (nStar < 200) return 80;		if (nStar < 300) return 70;
	if (nStar < 500) return 60;		if (nStar < 700) return 50;		return nStar < 1000 ? 40 : 30;
}
int CBattleCalcSystem::GetOtherAtkDamage(CEudDmgData* pData, int nMaxLife)
{
	if (pData->GetInt(EUDDMGDATA_OTHER_ATK_DMG) > 0) return pData->GetInt(EUDDMGDATA_OTHER_ATK_DMG);
	return pData->GetInt(EUDDMGDATA_OTHER_ATK_HP_PERCENT) * nMaxLife / 100;
}
int CBattleCalcSystem::GetMstAtkOtherDamage(CEudDmgData* pData, int nMaxLife)
{
	if (pData->GetInt(EUDDMGDATA_MST_ATK_OTHER_DMG) > 0) return pData->GetInt(EUDDMGDATA_MST_ATK_OTHER_DMG);
	return pData->GetInt(EUDDMGDATA_MST_ATK_OTHER_HP_PERCENT) * nMaxLife / 100;
}

int CBattleCalcSystem::Calc()
{
	CHECKF(_pAtker && _pTarget);

	CUser* pTargetUser = _pTarget->QueryOwnerUser();
	if (pTargetUser && pTargetUser->QueryStatus(164))
	{
		int setBite[3];
		CBattleSystem::GetBiteData(setBite, pTargetUser->GetLevTotal(0), _pInfo->ucBiteFlag != 0);
		int nDamage = ::MulDiv(_pTarget->GetMaxLife(0), setBite[0], 10000);
		return nDamage > 1 ? nDamage : 1;
	}

	CMonster* pMonster = NULL;
	if (_pAtker->QueryObj(OBJ_MONSTER, IPP_OF(pMonster)) && _pAtker->GetLevAddition(0) > 0
			&& (DWORD)pMonster->QueryNpcType()->GetInt(NPCTYPEDATA_EXTRA_DAMAGE) > 0 && _pTarget->IsObjType(0x100021))
	{
		int nDeltaLev = _pTarget->GetLevAddition(0) - _pAtker->GetLevAddition(0);
		int nPercent = 0;
		if (nDeltaLev < 5)
			nPercent = 100;
		else if (nDeltaLev < 10)
			nPercent = 80;
		else if (nDeltaLev < 15)
			nPercent = 60;
		else
			nPercent = nDeltaLev < 20 ? 40 : 30;
		_nDamage = ::MulDiv(_pTarget->GetMaxLife(1), pMonster->QueryNpcType()->GetInt(NPCTYPEDATA_EXTRA_DAMAGE) * nPercent, 1000000);
		return _nDamage;
	}

	AttackAdjust_Disdain();
	CalcBaseDamage();
	DamageAdjust_Disdain();
	DamageAdjust_Official();
	DamageAdjust_MinDamage();
	DamageAdjust_Element();
	DamageAdjust_Status();
	DamageAdjust_Weapon();
	DamageAdjust_XpSkill();

	CNpc* pNpc = NULL;
	if (_pTarget->QueryObj(OBJ_NPC, IPP_OF(pNpc)) && pNpc->IsSynFlag() && pNpc->IsSynMoneyEmpty())
		_nDamage *= 10;

	CDisdainData* pDisdain = CBattleSystem::GetDisdainData(_pAtker, _pTarget);
	if (pDisdain && (_pTarget->IsMonster() || _pTarget->IsNpcKindA()))
	{
		int nMaxDamage = 0;
		if (CBattleSystem::IsXpState(_pAtker))
			nMaxDamage = _pTarget->GetMaxLife(0) * pDisdain->GetInt(DISDAINDATA_MAX_XP_ATK) / 100;
		else
			nMaxDamage = _pTarget->GetMaxLife(0) * pDisdain->GetInt(DISDAINDATA_MAX_ATK) / 100;
		if (nMaxDamage < _nDamage)
			_nDamage = nMaxDamage;
	}

	if (_pAtker->IsObjType(0x100021) && _pTarget->IsObjType(OBJ_MONSTER) && _pTarget->GetLevAddition(0) > 0)
	{
		int nDeltaLev = _pTarget->GetLevAddition(0) - _pAtker->GetLevAddition(0);
		if (nDeltaLev >= 10)
			nDeltaLev = 10;
		if (nDeltaLev > 0)
		{
			int nPercent = 11 - nDeltaLev;
			CHECKF(nPercent > 0 && nPercent <= 10);
			_nDamage = ::MulDiv(_nDamage, nPercent, 100);
		}
	}

	DamageAdjust_EudemonPk();

	return _nDamage < 1 ? 1 : _nDamage;
}

CDisdainData* CBattleSystem::GetDisdainData(IRole* pAtker, IRole* pTarget)
{
	IF_NOT(pAtker && pTarget)
		return NULL;

	DWORD dwType = 0;
	CMonster* pMonster = NULL;
	if (pAtker->IsObjType(OBJ_MONSTER))
	{
		if (pAtker->QueryObj(OBJ_MONSTER, IPP_OF(pMonster)))
			dwType = pMonster->GetType();
	}
	else if (pTarget->IsObjType(OBJ_MONSTER) && pTarget->QueryObj(OBJ_MONSTER, IPP_OF(pMonster)))
	{
		dwType = pMonster->GetType();
	}

	int nDeltaLev = pAtker->GetLevTotal(0) - pTarget->GetLevTotal(0);
	CDisdainData* pDisdain = DisdainDataSet()->QueryDisdain(dwType, nDeltaLev);
	if (pDisdain)
		return pDisdain;
	return DisdainDataSet()->QueryDisdain(0, nDeltaLev);
}

bool CBattleSystem::IsXpState(IRole* pRole)
{
	IF_NOT(pRole)
		return false;

	CEudemon* pEudemon = NULL;
	if (pRole->QueryObj(OBJ_EUDEMON, IPP_OF(pEudemon)))
	{
		CUser* pOwnerUser = pEudemon->QueryOwnerUser();
		if (!pOwnerUser)
			return false;
		return pOwnerUser->QueryStatus(STATUS_XPFULL) || pOwnerUser->QueryStatus(120);
	}

	return pRole->QueryStatus(STATUS_XPFULL) || pRole->QueryStatus(120);
}

void CBattleCalcSystem::AttackAdjust_Disdain()
{
	CHECK(_pAtker && _pTarget);

	CDisdainData* pDisdain = CBattleSystem::GetDisdainData(_pAtker, _pTarget);
	if (!pDisdain)
		return;

	int nFactor = 0;
	if (_pAtker->IsMonster())
		nFactor = pDisdain->GetInt(DISDAINDATA_MST_ATK);
	else if (_pTarget->IsMonster() || _pTarget->IsNpcKindA())
		nFactor = pDisdain->GetInt(DISDAINDATA_USR_ATK_MST);

	_nAtk = _nAtk * __max(0, nFactor + 100) / 100;
}

void CBattleCalcSystem::CalcBaseDamage()
{
	_nDamage = _nAtk - _nDef;
}

void CBattleCalcSystem::DamageAdjust_Disdain()
{
	CHECK(_pAtker && _pTarget);

	CDisdainData* pDisdain = CBattleSystem::GetDisdainData(_pAtker, _pTarget);
	if (!pDisdain)
		return;

	if (!_pAtker->IsObjType(0x100021) || !_pTarget->IsObjType(0x100021))
		return;

	int nMin = 0, nMax = 0, nOverAdj = 0;
	if (_pAtker->GetLev() < 100 && _pTarget->GetLev() < 100)
	{
		nMin		= pDisdain->GetInt(DISDAINDATA_USR_ATK_USR_MIN);
		nMax		= pDisdain->GetInt(DISDAINDATA_USR_ATK_USR_MAX);
		nOverAdj	= pDisdain->GetInt(DISDAINDATA_USR_ATK_USR_OVERADJ);
	}
	else if (_pAtker->GetLev() < 100 && _pTarget->GetLev() >= 100)
	{
		nMin		= pDisdain->GetInt(DISDAINDATA_USR_ATK_USRX_MIN);
		nMax		= pDisdain->GetInt(DISDAINDATA_USR_ATK_USRX_MAX);
		nOverAdj	= pDisdain->GetInt(DISDAINDATA_USR_ATK_USRX_OVERADJ);
	}
	else if (_pAtker->GetLev() >= 100 && _pTarget->GetLev() < 100)
	{
		nMin		= pDisdain->GetInt(DISDAINDATA_USRX_ATK_USR_MIN);
		nMax		= pDisdain->GetInt(DISDAINDATA_USRX_ATK_USR_MAX);
		nOverAdj	= pDisdain->GetInt(DISDAINDATA_USRX_ATK_USR_OVERADJ);
	}
	else if (_pAtker->GetLev() >= 100 && _pTarget->GetLev() >= 100)
	{
		nMin		= pDisdain->GetInt(DISDAINDATA_USRX_ATK_USRX_MIN);
		nMax		= pDisdain->GetInt(DISDAINDATA_USRX_ATK_USRX_MAX);
		nOverAdj	= pDisdain->GetInt(DISDAINDATA_USRX_ATK_USRX_OVERADJ);
	}
	else
	{
		ASSERT(!"DamageAdjust_Disdain");
	}

	int nMaxLife = _pTarget->GetMaxLife(0);
	int nMinDamage = ::MulDiv(nMaxLife, nMin, 10000);
	if (_nDamage < nMinDamage)
	{
		_nDamage	= nMinDamage;
		_bMinDamage	= true;
		return;
	}

	int nMaxDamage = ::MulDiv(nMaxLife, nMax, 10000);
	if (_nDamage > nMaxDamage)
		_nDamage = ::MulDiv(_nDamage - nMaxDamage, nOverAdj, 100) + nMaxDamage;
}

void CBattleCalcSystem::DamageAdjust_Official()
{
	CHECK(_pAtker && _pTarget);

	CUser* pUser = NULL;
	if (_pAtker->QueryObj(OBJ_USER, IPP_OF(pUser)))
	{
		CEudemonOfficial* pOfficial = pUser->QueryEudemonOfficial();
		if (pOfficial && pOfficial->GetDamageAddition() > 0)
			_nDamage += ::MulDiv(_nDamage, pOfficial->GetDamageAddition(), 1000);
	}

	CUser* pTargetUser = NULL;
	if (_pTarget->QueryObj(OBJ_USER, IPP_OF(pTargetUser)))
	{
		CEudemonOfficial* pOfficial = pTargetUser->QueryEudemonOfficial();
		if (pOfficial && pOfficial->GetDamageReduction() > 0)
		{
			_nDamage -= ::MulDiv(_nDamage, pOfficial->GetDamageReduction(), 1000);
			_nDamage = ::CutTrail(0, _nDamage);
		}
	}
}

void CBattleCalcSystem::DamageAdjust_MinDamage()
{
	CHECK(_pAtker && _pTarget);

	int nMinDamage = 0;
	if (_pAtker->QueryOwnerUser() && _pTarget->IsObjType(OBJ_MONSTER))
		nMinDamage = (2*_nAtk - _nDef) * 5 / 100;
	else if (_pAtker->IsObjType(OBJ_MONSTER) && _pTarget->QueryOwnerUser())
		nMinDamage = (2*_nAtk - _nDef) * 3 / 100;

	nMinDamage = ::CutTrail(0, nMinDamage);
	_nDamage = __max(_nDamage, nMinDamage);
}

void CBattleCalcSystem::DamageAdjust_Element()
{
	CHECK(_pAtker && _pTarget);

	_nDamage = CBattleSystem::AdjustElement(_nDamage, _pAtker, _pTarget);
}

void CBattleCalcSystem::DamageAdjust_Status()
{
	CHECK(_pAtker && _pTarget);

	int nDamage = _nDamage;
	if (nDamage <= 0)
		return;

	int nPercent	= 0;
	int nAdd		= 0;

	IStatusSet* pStatusSet = _pAtker->QueryStatusSet();
	if (pStatusSet && pStatusSet->GetAmount() > 0)
	{
		for (int i = pStatusSet->GetAmount() - 1; i >= 0; i--)
		{
			IStatus* pStatus = pStatusSet->GetObjByIndex(i);
			if (!pStatus)
				continue;

			switch(pStatus->GetID())
			{
			case STATUS_TEAMATTACK:
			case 62:
				nPercent += pStatus->GetPower();
				break;
			case 61:
				nPercent += pStatus->GetPower();
				pStatusSet->DelObj(61);
				break;
			case 76:
				if (_pInfo->usType == DAMAGETYPE_MAGIC)
				{
					int nPower = pStatus->GetPower();
					if (nPower >= 30000)
					{
						nPercent += nPower - 30000 - 100;
						pStatusSet->DelObj(76);
					}
					else
					{
						nAdd += nPower;
						pStatusSet->DelObj(76);
					}
				}
				break;
			case STATUS_TRUCULENCE:
				nPercent += 150 - (_pAtker->GetMaxLife(1)*100 - _pAtker->GetLife()*100) / _pAtker->GetMaxLife(1) - 100;
				break;
			case STATUS_ATKER_DAMAGE:
				{
					int nPower = pStatus->GetPower();
					if (nPower >= 30000)
						nPercent += nPower - 30000 - 100;
					else
						nAdd += nPower;
				}
				break;
			case STATUS_FRENZY:
				nPercent += pStatus->GetPower();
				break;
			case STATUS_EXTRA_POWER:
				{
					int nMultiple	= 2;
					if (_pTarget->IsMonster())
						nMultiple	= 10;
					nPercent += nMultiple * 100 - 100;
				}
				break;
			case STATUS_FRENZY2:
				{
					CMonster* pMonster = NULL;
					if (_pAtker->QueryObj(OBJ_MONSTER, IPP_OF(pMonster)))
						pMonster->AdjustFrenzy2Dmg(&nPercent);
				}
				break;
			case 182:
				nPercent -= pStatus->GetPower();
				break;
			}
		}
	}

	if (_pAtker->IsObjType(OBJ_EUDEMON))
	{
		int nOffset = _pAtker->GetPotential() - DEFAULT_EUDEMON_POTENTIAL;
		if (nOffset != 0)
			nPercent += nOffset;
	}
	if (_pTarget->IsObjType(OBJ_EUDEMON))
	{
		int nOffset = _pTarget->GetPotential() - DEFAULT_EUDEMON_POTENTIAL;
		if (nOffset != 0)
		{
			nOffset = -nOffset;
			if (nOffset >= 30000)
				nPercent += nOffset - 30000 - 100;
			else
				nAdd += nOffset;
		}
	}

	pStatusSet = _pTarget->QueryStatusSet();
	if (pStatusSet && pStatusSet->GetAmount() > 0)
	{
		for (int i = pStatusSet->GetAmount() - 1; i >= 0; i--)
		{
			IStatus* pStatus = pStatusSet->GetObjByIndex(i);
			if (!pStatus)
				continue;

			switch(pStatus->GetID())
			{
			case STATUS_MAGICDAMAGE:
				if (_pInfo->usType == DAMAGETYPE_MAGIC)
				{
					int nPower = pStatus->GetPower();
					if (nPower >= 30000)
						nPercent += nPower - 30000 - 100;
					else
						nAdd += nPower;
				}
				break;
			case STATUS_TEAMDEFENCE:
				nPercent -= pStatus->GetPower();
				break;
			case 62:
				nPercent -= pStatus->GetPower();
				break;
			case STATUS_DAMAGE:
				{
					int nPower = pStatus->GetPower();
					if (nPower >= 30000)
						nPercent += nPower - 30000 - 100;
					else
						nAdd += nPower;
				}
				break;
			case STATUS_FRENZY:
				if (_pTarget->GetLife()*100 / _pTarget->GetMaxLife(1) < 50)
					nPercent -= pStatus->GetPower();
				break;
			case 128:
				if (_pInfo->usType == DAMAGETYPE_MAGIC && nDamage > 0 && (DWORD)nDamage < _pTarget->GetLife())
					nPercent += 50;
				break;
			}
		}
	}

	_nDamage = ::CutTrail(0, nDamage + nDamage * nPercent / 100 + nAdd);
}

void CBattleCalcSystem::DamageAdjust_Weapon()
{
	CHECK(_pTarget);

	_nDamage = _pTarget->AdjustWeaponDamage(_nDamage);
}

void CBattleCalcSystem::DamageAdjust_XpSkill()
{
	CHECK(_pTarget);

	if (_pInfo->ucXpSkill)
	{
		if (_pTarget->IsObjType(OBJ_USER) || _pTarget->IsObjType(OBJ_EUDEMON))
			_nDamage /= 50;
		else if (_pTarget->IsObjType(OBJ_NPC) && _pTarget->IsNpcKindB())
			_nDamage /= 20;
	}
}

struct CALCPOWER_CACHE
{
	USHORT		usType;
	UCHAR		ucXpSkill;
	OBJID		idAtker;
	int			nAdjustAtk;
	bool		bValid;
	CALCPOWER_CACHE()	{ bValid = false; }
};
static std::map<OBJID, int>	s_mapPowerCache;
static CALCPOWER_CACHE		s_infoPowerCache;

int CBattleSystem::CalcPowerCached(DAMAGE_INFO* pDmgInfo, IRole* pAtker, IRole* pTarget, int nAdjustAtk, int nAdjustDef, bool bCanDodge)
{
	CMonster* pMonster = NULL;
	if (pTarget->QueryObj(OBJ_MONSTER, IPP_OF(pMonster)) && pMonster->IsMonster())
	{
		if (s_infoPowerCache.bValid && s_infoPowerCache.usType == pDmgInfo->usType && s_infoPowerCache.ucXpSkill == pDmgInfo->ucXpSkill
				&& s_infoPowerCache.idAtker == pAtker->GetID() && s_infoPowerCache.nAdjustAtk == nAdjustAtk)
		{
			OBJID idType = pMonster->GetType();
			std::map<OBJID, int>::iterator iter = s_mapPowerCache.find(idType);
			if (iter != s_mapPowerCache.end())
				return ::MulDiv(iter->second, ::RandGet(20) + 90, 100);

			int nPower = CBattleSystem::CalcPower(pDmgInfo, pAtker, pTarget, &nAdjustAtk, &nAdjustDef, bCanDodge);
			s_mapPowerCache[idType] = nPower;
			return nPower;
		}

		s_infoPowerCache.bValid		= true;
		s_infoPowerCache.usType		= pDmgInfo->usType;
		s_infoPowerCache.ucXpSkill	= pDmgInfo->ucXpSkill;
		s_infoPowerCache.idAtker	= pAtker->GetID();
		s_infoPowerCache.nAdjustAtk	= nAdjustAtk;
		if (s_mapPowerCache.size())
			s_mapPowerCache.clear();

		OBJID idType = pMonster->GetType();
		int nPower = CBattleSystem::CalcPower(pDmgInfo, pAtker, pTarget, &nAdjustAtk, &nAdjustDef, bCanDodge);
		s_mapPowerCache[idType] = nPower;
		return nPower;
	}

	return CBattleSystem::CalcPower(pDmgInfo, pAtker, pTarget, &nAdjustAtk, &nAdjustDef, bCanDodge);
}

void CBattleSystem::ResetPowerCache()
{
	s_infoPowerCache.bValid = false;
}
