#include "AllMsg.h"
#include "GameObj.h"
#include "Magic.h"
#include "MapGroup.h"
#include "StatusOnce.h"
#include "StatusMore.h"
#include "MapTrap.h"
#include "BattleSystem.h"
#include "User.h"
#include "Npc.h"
#include "AINpc.h"
#include "Team.h"
#include "RoleManager.h"
#include "UserManager.h"
#include "MsgMagicEffect.h"
#include "MsgInteract.h"
#include "MsgMapItem.h"
#include "MsgDataArray.h"
#include "MsgItemInfo.h"
#include "MsgName.h"
#include "MsgTalk.h"
#include "Eudemon.h"
#include "EudemonOfficial.h"
#include "UserEudPackage.h"
#include "VariableSet.h"
#include "GameMap.h"
#include "UserPackage.h"
#include "CombineRole.h"
#include "G_Common.h"
const int	SUPER_MAGIC_RECRUIT			= 3500;
const int	SUPER_MAGIC_DEFENCE			= 3501;
const int	SUPER_MAGIC_MGC_DEFENCE		= 3502;
const int	SUPER_MAGIC_ATTACK			= 3503;
const int	SUPER_MAGIC_MGC_ATTACK		= 3504;
const int	BITE_COST_EP				= 30;

const int	THROW_WEAPON_DROP_RANGE		= 1;

void	MovePos(POINT* pPos, int nDir)
{
	nDir %= 8;
	pPos->x	+= _DELTA_X[nDir];
	pPos->y	+= _DELTA_X[nDir];
}

void	DDALine(int x0, int y0, int x1, int y1, int nRange, vector<POINT>& vctPoint)
{
	if (x0 == x1 && y0 == y1)
		return;

	double scale = 1.0*nRange/sqrt((double)((y1-y0)*(y1-y0)+(x1-x0)*(x1-x0)));
	y1 = int(scale*(y1-y0)+y0+0.5f);
	x1 = int(scale*(x1-x0)+x0+0.5f);

	::DDALineEx(x0, y0, x1, y1, vctPoint);
}

int CMagic::Launch()
{
	CHECKF(m_pOwner);
	if(!m_pMagic)
		return 0;

	if(!m_pOwner->IsAlive())
	{
		ShowMiss();
		return 0;
	}

	int ret = 0;
	switch(m_pMagic->GetInt(MAGICDATA_SORT))
	{
	case	MAGICSORT_ATTACK:
		ret = ProcessAttack(false);
		break;
	case	MAGICSORT_RECRUIT:
		ret = ProcessRecruit();
		break;
	case	MAGICSORT_CROSS:
		ret = ProcessCross();
		break;
	case	MAGICSORT_LINE:
	case	MAGICSORT_LINE_PENETRABLE:
		ret = ProcessLine();
		break;
	case	MAGICSORT_FAN:
		ret = ProcessFan();
		break;
	case	MAGICSORT_BOMB:
		ret = ProcessBomb();
		break;
	case	MAGICSORT_BOMB_LOCKALL:
		ret = ProcessBombLockAll();
		break;
	case	MAGICSORT_ATTACHSTATUS:
	case	MAGICSORT_TEAM_MAGIC:
		ret = ProcessAttach();
		break;
	case	MAGICSORT_DETACHSTATUS:
		ret = ProcessDetach();
		break;
	case	MAGICSORT_SQUARE:
		ret = ProcessSquare();
		break;
	case	MAGICSORT_JUMPATTACK:
		ret = ProcessJumpAtk();
		break;
	case	MAGICSORT_RANDOMTRANS:
		ret = ProcessRandomTrans();
		break;
	case	MAGICSORT_DISPATCHXP:
		ret = ProcessDispatchXP();
		break;
	case	MAGICSORT_COLLIDE:
		ret = ProcessCollide();
		break;
	case	MAGICSORT_ATKSTATUS:
		ret = ProcessAtkStatus();
		break;
	case	MAGICSORT_CALLTEAMMEMBER:
		ret = ProcessCallTeamMember();
		break;
	case	MAGICSORT_RECORDTRANSSPELL:
		ret = ProcessRecordTransSpell();
		break;
	case	MAGICSORT_TRANSFORM:
		ret = ProcessTransform();
		break;
	case	MAGICSORT_ADDMANA:
		ret = ProcessAddMana();
		break;
	case	MAGICSORT_LAYTRAP:
		ret = ProcessLayTrap();
		break;
	case	MAGICSORT_CALLPET:
		ret = ProcessCallPet();
		break;
	case	MAGICSORT_DECLIFE:
		ret = ProcessDecLife();
		break;
	case	MAGICSORT_GROUNDSTING:
		ret = ProcessGroundSting();
		break;
	case	MAGICSORT_REBORN:
		ret = ProcessReborn();
		break;
	case	MAGICSORT_SORB_SOUL:
		ret = ProcessSorbSoul();
		break;
	case	MAGICSORT_STEAL:
		ret = ProcessSteal();
		break;
	case	MAGICSORT_BLAST_THUNDER:
		ret = ProcessBlastThunder();
		break;
	case	MAGICSORT_MULTI_ATTACHSTATUS:
		ret = ProcessMultiAttach();
		break;
	case	MAGICSORT_MULTI_DETACHSTATUS:
		ret = ProcessMultiDetach();
		break;
	case	MAGICSORT_MULTI_CURE:
		ret = ProcessMultiCure();
		break;
	case	MAGICSORT_STEAL_MONEY:
		ret = ProcessStealMoney();
		break;
	case	MAGICSORT_KO:
		ret = ProcessKO();
		break;
	case	MAGICSORT_ESCAPE:
		ret = ProcessEscape();
		break;
	case	MAGICSORT_SELF_STATUS:
		ret = ProcessSelfStatus();
		break;
	case	MAGICSORT_DASH_ATTACK:
		ret = ProcessDashAttack();
		break;
	case	MAGICSORT_ATTACK_DEF:
		ret = ProcessAttack(true);
		break;
	case	MAGICSORT_LIFE_LINE:
		ret = ProcessLifeLine();
		break;
	case	MAGICSORT_TRANS_NEAR:
		ret = ProcessTransNear();
		break;
	case	MAGICSORT_SOUL_GHOST:
		ret = ProcessSoulGhost();
		break;
	case	MAGICSORT_MULTI_HIT:
		ret = ProcessMultiHit();
		break;
	case	MAGICSORT_COMBINE_ATTACK:
		ret = ProcessCombineAttack();
		break;
	case	MAGICSORT_BITE:
		ret = ProcessBite();
		break;
	case	MAGICSORT_PROF_ATTACH:
		ret = ProcessProfAttach();
		break;
	case	MAGICSORT_REBORN_ALL:
		ret = ProcessRebornAll();
		break;
	case	MAGICSORT_OFFICIAL_SEAL:
		ret = ProcessOfficialSeal();
		break;
	case	MAGICSORT_OFFICIAL_ATTACH:
		ret = ProcessOfficialAttach();
		break;
	case	MAGICSORT_OFFICIAL_UNMOUNT:
		ret = ProcessOfficialUnmount();
		break;
	case	MAGICSORT_RECT:
		ret = ProcessRect();
		break;
	case	MAGICSORT_OFFICIAL_LIMIT:
		ret = ProcessOfficialLimit();
		break;
	case	MAGICSORT_OFFICIAL_DELAY:
		ret = ProcessOfficialDelay();
		break;
	case	MAGICSORT_EVOCATOR:
		ret = ProcessEvocator();
		break;
	default:
		ASSERT(!"switch magic sort");
	}

	m_pOwner->EudemonActionC(1);
	if(ret)
		this->AwardExp(1, false);
	return ret;
}

bool CMagic::ProcessAttack(bool bAdjustDef)
{
	CHECKF(m_pMagic);
	CHECKF(m_pOwner);

	m_setTargetLocked.clear();
	IRole* pOriTarget = m_pOwner->FindAroundRole(m_idTarget);
	if(!pOriTarget || !pOriTarget->IsAlive())
		return false;
	m_setTargetLocked.push_back(pOriTarget->GetID());

	IRole* pTarget = pOriTarget->QuerySelfRole();
	if(!pTarget || !pTarget->IsAlive())
		return false;

	if (this->IsImmunity(pTarget, 0))
		return false;

	if (m_pMagic->GetInt(MAGICDATA_FLOOR_ATTR))
	{
		int nAttr = m_pOwner->GetMap()->GetFloorAttr(pTarget->GetPosX(), pTarget->GetPosY());
		if(m_pMagic->GetInt(MAGICDATA_FLOOR_ATTR) != nAttr)
			return false;
	}

	m_idTarget = pTarget->GetID();

	if (m_pMagic->GetSTrackAmount() > 0)
	{
		LockTarget(true);
		SetTraceTarget(pOriTarget);
	}

	int nTotalExp = 0;
	for (int k=0; k<m_nApplyTimes; k++)
	{
		CUser* pXpUser = GetXpFullUser(m_pOwner);
		int nKillCount = 0, nFullKillCount = 0;
		DAMAGE_INFO dmgInfo = { 0 };
		int nAdjustAtk = 0, nAdjustDef = 0;
		if (!bAdjustDef)
			nAdjustAtk = GetPower(k);
		else
			nAdjustDef = GetPower(k);
		int	nPower = CBattleSystem::CalcPower(GetDmgInfo(&dmgInfo), m_pOwner, pTarget, &nAdjustAtk, &nAdjustDef, false);
		dmgInfo.nDamage = nPower;

		CheckCrime(pTarget);

		if (nPower)
		{
			if (pTarget->TransferShield(HitByMagic() != 0, m_pOwner, nPower))
			{
			}
			else
			{
				if (pXpUser)
					CountMonsterKill(pTarget, nPower, &nKillCount, &nFullKillCount);

				CUser* pTargetUser = NULL;
				if (pTarget->QueryObj(OBJ_USER, IPP_OF(pTargetUser)))
					nPower = pTargetUser->ShareDamage(m_pOwner, nPower, &dmgInfo);

				CMsgMagicEffect	msg;
				IF_OK(msg.CreateByDmg(m_pOwner, m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), pOriTarget->GetID(), m_idTarget, nPower, dmgInfo.dwDmgStyle))
					m_pOwner->BroadcastRoomMsg(&msg, INCLUDE_SELF);

				CUser* pOwnerUser = m_pOwner->QueryOwnerUser();
				CUser* pTargetUser2 = NULL;
				if (pOwnerUser && pTarget->QueryObj(OBJ_USER, IPP_OF(pTargetUser2)))
				{
					if (dmgInfo.dwDmgStyle & 1)
					{
						MK_DEFENCE_INFO* pDefInfo = pTargetUser2->QueryDefenceInfo();
						if (pDefInfo && pDefInfo->dwPhysicalSwitch)
						{
							DWORD setData[3] = { pTargetUser2->GetID(), pDefInfo->dwPhysicalSwitch, dmgInfo.dwDmgStyle };
							CMsgDataArray msgData;
							if (msgData.Create(201, 3, (long*)setData))
								pOwnerUser->SendMsg(&msgData);
						}
					}
					else if (dmgInfo.dwDmgStyle & 2)
					{
						MK_DEFENCE_INFO* pDefInfo = pTargetUser2->QueryDefenceInfo();
						if (pDefInfo && pDefInfo->dwMagicSwitch)
						{
							DWORD setData[3] = { pTargetUser2->GetID(), pDefInfo->dwMagicSwitch, dmgInfo.dwDmgStyle };
							CMsgDataArray msgData;
							if (msgData.Create(201, 3, (long*)setData))
								pOwnerUser->SendMsg(&msgData);
						}
					}
				}

				int nLifeLost = __min(pTarget->GetLife(), nPower);
				pTarget->AddAttrib(_USERATTRIB_LIFE, -1*nLifeLost, SYNCHRO_TRUE);

				pTarget->BeAttack(HitByMagic() != 0, m_pOwner, nPower, true);
				dmgInfo.nLifeLost += nLifeLost;
			}
			nTotalExp += dmgInfo.nLifeLost;

			IStatus* pStatus = m_pOwner->QueryStatus(STATUS_DMG2LIFE);
			if (pStatus)
			{
				int nLifeGot = MulDiv(nPower, pStatus->GetPower(), 100);
				if (nLifeGot > 0)
					m_pOwner->AddAttrib(_USERATTRIB_LIFE, nLifeGot, SYNCHRO_TRUE);
			}
		}

		if (m_pMagic->GetSTrackAmount() > 0)
			AdjustPosByTrack(k, false, false);

		SendXpKillCount(pXpUser, nKillCount, nFullKillCount);
	}
	if (nTotalExp > 0)
		AwardExpOfLife(pTarget, nTotalExp, false);

	m_pos.x	= pTarget->GetPosX();
	m_pos.y = pTarget->GetPosY();

	if(m_pMagic->GetInt(MAGICDATA_USE_XP) == TYPE_KONGFU && m_pMagic->GetInt(MAGICDATA_DROPWEAPON) == THROW_WERPONR_TARGET)
	{
		CItem* pWeapon = m_pOwner->GetWeaponR();
		IF_OK(pWeapon)
		{
			POINT	pos;
			pos.x	= pTarget->GetPosX();
			pos.y	= pTarget->GetPosY();
			m_pOwner->GetMap()->FindDropItemCell(THROW_WEAPON_DROP_RANGE, &pos);
			m_pOwner->DropItem(pWeapon->GetID(), pos.x, pos.y);
		}
	}

	return true;
}

bool CMagic::AttackMonster(IRole* pTarget)
{
	CHECKF(pTarget->IsObjType(OBJ_MONSTER|OBJ_EUDEMON));

	CheckCrime(pTarget);

	DAMAGE_INFO dmgInfo = { 0 };
	int nAdjustDef = 0;
	int nAdjustAtk = GetPower();
	int nPower = CBattleSystem::CalcPower(GetDmgInfo(&dmgInfo), m_pOwner, pTarget, &nAdjustAtk, &nAdjustDef, false);
	if (nPower)
	{
		CMsgMagicEffect	msg;
		IF_OK(msg.Create(m_pOwner, m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), pTarget->GetID(), m_idTarget, nPower))
			m_pOwner->BroadcastRoomMsg(&msg, INCLUDE_SELF);

		int nLifeLost = __min(pTarget->GetLife(), nPower);
		pTarget->AddAttrib(_USERATTRIB_LIFE, -1*nLifeLost, SYNCHRO_TRUE);
		pTarget->BeAttack(HitByMagic() != 0, m_pOwner, nPower, true);
		if (!pTarget->IsAlive())
			m_pOwner->Kill(pTarget, GetDieMode());
	}
	return true;
}

bool CMagic::AttackCombineUser(CUser* pAtkUser, CUser* pTarUser, IRole* pOriTarget)
{
	CHECKF(pAtkUser && pTarUser && pOriTarget);

	CheckCrime(pTarUser->QueryRole());

	ROLE_SET	setAtker;
	ROLE_SET	setTarget;
	CCombineRole* pCombine = pAtkUser->QueryCombineRole();
	if (pCombine)
	{
		for (int i = 0; i < pCombine->GetMemberAmount(); i++)
		{
			IRole* pRole = pCombine->GetMemberByIndex(i);
			if (pRole)
				setAtker.push_back(pRole);
		}
		IRole* pLeader = pCombine->GetLeaderRole();
		if (pLeader)
			setAtker.push_back(pLeader);
	}
	else
		setAtker.push_back(pAtkUser->QueryRole());

	pCombine = pTarUser->QueryCombineRole();
	if (pCombine)
	{
		for (int i = 0; i < pCombine->GetMemberAmount(); i++)
		{
			IRole* pRole = pCombine->GetMemberByIndex(i);
			if (pRole)
				setTarget.push_back(pRole);
		}
		IRole* pLeader = pCombine->GetLeaderRole();
		if (pLeader)
			setTarget.push_back(pLeader);
	}
	else
		setTarget.push_back(pAtkUser->QueryRole());

	CHECKF(!setAtker.empty() && !setTarget.empty());

	int nTotalDmg = 0;
	int nTotalLifeLost = 0;
	int nAdjustAtk = GetPower();
	int j = 0;
	for (int i = 0; i < setAtker.size(); i++)
	{
		IRole* pAtker = setAtker[i];
		IRole* pTarget = setTarget[j];
		IF_NOT(pAtker && pTarget)
			break;

		int nDamage = 0;
		DAMAGE_INFO dmgInfo = { 0 };
		CBattleCalcSystem calc;
		IF_OK(calc.Create(GetDmgInfo(&dmgInfo), pAtker, pTarget, &nAdjustAtk, 0))
		{
			nDamage = calc.Calc();
			nTotalDmg += nDamage;
		}

		int nLifeLost = __min(pTarget->GetLife(), nDamage);
		pTarget->AddAttrib(_USERATTRIB_LIFE, -1*nLifeLost, SYNCHRO_TRUE);
		pTarget->BeAttack(HitByMagic() != 0, m_pOwner, nDamage, true);
		nTotalLifeLost += nLifeLost;
		if (!pTarget->IsAlive())
		{
			j++;
			if (j >= setTarget.size())
				break;
		}
	}

	CMsgMagicEffect	msg;
	IF_OK(msg.Create(m_pOwner, m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), pOriTarget->GetID(), m_idTarget, nTotalDmg))
		m_pOwner->BroadcastRoomMsg(&msg, INCLUDE_SELF);

	if (nTotalLifeLost > 0)
		AwardExpOfLife(pTarUser->QueryRole(), nTotalLifeLost, false);

	for (int k = 0; k < setTarget.size(); k++)
	{
		IRole* pRole = setTarget[k];
		if (!pRole->IsAlive())
			pAtkUser->Kill(pRole, GetDieMode());
	}
	return true;
}

bool CMagic::ProcessCombineAttack()
{
	CHECKF(m_pMagic);
	CHECKF(m_pOwner);

	CUser* pOwnerUser = NULL;
	if (!m_pOwner->QueryObj(OBJ_USER, IPP_OF(pOwnerUser)))
		return false;

	IRole* pTarget = m_pOwner->FindAroundRole(m_idTarget);
	if (!pTarget || !pTarget->IsAlive())
		return false;
	if (this->IsImmunity(pTarget, 0))
		return false;

	CUser* pTargetUser = NULL;
	if (pTarget->QueryObj(OBJ_USER, IPP_OF(pTargetUser)))
		AttackCombineUser(pOwnerUser, pTargetUser, pTarget);
	else
		AttackMonster(pTarget);
	return true;
}

bool CMagic::ProcessAtkStatus()
{
	CHECKF(m_pMagic);

	m_setTargetLocked.clear();
	IRole* pRole = m_pOwner->FindAroundRole(m_idTarget);
	if(!pRole)
		return false;
	IRole* pTarget = pRole->QuerySelfRole();
	if(!pTarget || !pTarget->IsAlive())
		return false;

	if (this->IsImmunity(pTarget, 0))
		return false;

	int	nPower	= 0;
	bool bAttachStatus = false;
	int nStatusPower = 0;
	int nSecs = 0;
	int nTimes = 0;
	DWORD nStatus = 0;
	if(HitByWeapon())
	{
		DAMAGE_INFO dmgInfo = { 0 };
		GetDmgInfo(&dmgInfo);
		switch(m_pMagic->GetInt(MAGICDATA_STATUS))
		{
		case	STATUS_ATTACK:
			{
				int	nAdjustAtk	= GetPower();
				nPower = CBattleSystem::CalcPower(&dmgInfo, m_pOwner, pTarget, &nAdjustAtk, 0, false);
			}
			break;
		case	STATUS_DEFENCE1:
		case	STATUS_DEFENCE2:
		case	STATUS_DEFENCE3:
			{
				int	nAdjustDef	= GetPower();
				nPower = CBattleSystem::CalcPower(&dmgInfo, m_pOwner, pTarget, 0, &nAdjustDef, false);
			}
			break;
		case	STATUS_ATKSPEED:
			{
				int	nPause	= GetPower();
				nPower = CBattleSystem::CalcPower(&dmgInfo, m_pOwner, pTarget, 0, 0, false);
				pTarget->SetFightPause(nPause);
			}
			break;
		case	STATUS_VAMPIRE:
			{
				int	nAdjustAtk		= GetPower();
				int	nAwardPercent	= m_pMagic->GetInt(MAGICDATA_WIDTH);
				CHECKF(nAwardPercent >= 0 && nAwardPercent <= 100);
				nPower = CBattleSystem::CalcPower(&dmgInfo, m_pOwner, pTarget, 0, 0, false);
				int	nAddLife	= MulDiv(::CutTrail((int)pTarget->GetLife(), nPower), nAwardPercent, 100);
				if(nAddLife > 0 && m_pOwner->GetLife() < m_pOwner->GetMaxLife(1) && m_pOwner->IsAlive())
					m_pOwner->AddAttrib(_USERATTRIB_LIFE, nAddLife, SYNCHRO_TRUE);
			}
			break;
		case	STATUS_NORMAL:
			break;
		default:
			{
				if (::RandGet(100) < m_pMagic->GetInt(MAGICDATA_STATUS_CHANCE))
				{
					bAttachStatus = true;
					nStatusPower	= GetPower();
					nSecs	= m_pMagic->GetInt(MAGICDATA_STEP);
					nTimes	= m_pMagic->GetInt(MAGICDATA_TIMES);
					nStatus	= m_pMagic->GetInt(MAGICDATA_STATUS);
					ASSERT(nStatusPower > 0);
				}

				nPower = CBattleSystem::CalcPower(&dmgInfo, m_pOwner, pTarget, 0, 0, false);
			}
			break;
		}
	}

	CMsgMagicEffect	msg;
	IF_OK(msg.Create(m_pOwner->GetID(), m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), m_idTarget, nPower, m_pOwner->GetDir()))
		m_pOwner->BroadcastRoomMsg(&msg, INCLUDE_SELF);

	CheckCrime(pTarget);

	if (nPower)
	{
		int nKillCount = 0, nFullKillCount = 0;
		CUser* pXpUser = GetXpFullUser(m_pOwner);
		int nLifeLost = nPower;
		if (pTarget->TransferShield(HitByMagic() != 0, m_pOwner, nPower))
		{
		}
		else
		{
			if (pXpUser)
				CountMonsterKill(pTarget, nPower, &nKillCount, &nFullKillCount);
			nLifeLost = __min(pTarget->GetLife(), nPower);
			pTarget->AddAttrib(_USERATTRIB_LIFE, -1*nLifeLost, SYNCHRO_TRUE);

			pTarget->BeAttack(HitByMagic() != 0, m_pOwner, nPower, true);
		}
		AwardExpOfLife(pTarget, nLifeLost, false);
		if (!pTarget->IsAlive())
			m_pOwner->Kill(pTarget, GetDieMode());

		IStatus* pStatus = m_pOwner->QueryStatus(STATUS_DMG2LIFE);
		if (pStatus)
		{
			int nLifeGot = MulDiv(nPower, pStatus->GetPower(), 100);
			if (nLifeGot > 0)
				m_pOwner->AddAttrib(_USERATTRIB_LIFE, nLifeGot, SYNCHRO_TRUE);
		}

		SendXpKillCount(pXpUser, nKillCount, nFullKillCount);
	}

	if (bAttachStatus)
	{
		if(pTarget->IsAlive())
			pTarget->AttachStatus(nStatus, nStatusPower, nSecs, nTimes, 0, 0, 0);
	}

	return true;
}

bool CMagic::ProcessRecruit()
{
	CHECKF(m_pMagic);

	m_setTargetLocked.clear();
	vector<IRole*>	setRole;
	vector<int>		setPower;
	CTeam* pTeam = m_pOwner->GetTeam();
	if(pTeam && m_pMagic->GetInt(MAGICDATA_MULTI))
	{
		for(int i = 0; i < pTeam->GetMemberAmount(); i++)
		{
			OBJID idTarget = pTeam->GetMemberByIndex(i);
			IRole* pRole = m_pOwner->FindAroundRole(idTarget);
			if(!pRole)
				continue;
			pRole = pRole->QuerySelfRole();
			CNpc* pNpc;
			if(!pRole || !pRole->IsAlive() || pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
				continue;
			setRole.push_back(pRole);

			if (m_pOwner->GetID() != pRole->GetID())
				m_setTargetLocked.push_back(pRole->GetID());
		}
	}
	else
	{
		IRole* pRole = m_pOwner->FindAroundRole(m_idTarget);
		if(!pRole)
			return false;
		pRole = pRole->QuerySelfRole();
		if(!pRole || !pRole->IsAlive())
			return false;
		setRole.push_back(pRole);

		m_setTargetLocked.push_back(pRole->GetID());
	}

	if (m_pMagic->GetSTrackAmount() > 0)
		LockTarget(true);

	for (int k=0; k<m_nApplyTimes; k++)
	{
		CMsgMagicEffect	msg;
		IF_OK(msg.Create(m_pOwner->GetID(), m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), m_idTarget, m_pOwner->GetDir()))
		{
			for(int i = 0; i < setRole.size(); i++)
			{
				IRole* pRole = setRole[i];
				if (pRole && pRole->IsAlive())
				{
					int nPower = GetPower(k);
					if (nPower == ADJUST_FULL)
						nPower = pRole->GetMaxLife(1) - pRole->GetLife();
					if(!m_pOwner->IsObjType(OBJ_MONSTER) && m_pMagic && m_pMagic->GetInt(MAGICDATA_TYPE)>=SUPER_MAGIC_RECRUIT)
						nPower *= m_pOwner->GetSoulSum();
					setPower.push_back(nPower);
					msg.AppendRole(setRole[i], nPower);
				}
				else
					setPower.push_back(0);
			}
			m_pOwner->BroadcastRoomMsg(&msg, INCLUDE_SELF);
		}

		for(int i = 0; i < setRole.size(); i++)
		{
			if (!setRole[i]->IsAlive())
				continue;

			int nAddLife = ::CutOverflow(setPower[i], ::CutTrail(0, (int)(setRole[i]->GetMaxLife(1)-setRole[i]->GetLife())));
			if(nAddLife > 0)
				setRole[i]->AddAttrib(_USERATTRIB_LIFE, nAddLife, SYNCHRO_TRUE);
		}

		if (m_pMagic->GetSTrackAmount() > 0)
			AdjustPosByTrack(k, false, false);
	}

	return true;
}

bool CMagic::ProcessCross()
{
	CHECKF(m_pMagic);

	int	nRange1	= m_pMagic->GetInt(MAGICDATA_RANGE) % 100;
	int	nRange2	= m_pMagic->GetInt(MAGICDATA_RANGE) / 100;

	int	nSize		= nRange1*2 + 1;
	int	nBufSize	= nSize * nSize;
	MAPTHING_SET	setTarget;
	vector<IRole*>	setRole;
	vector<int>		setPower;
	POINT	pos;

	int nPowerSum = 0;

	for (int k=0; k<m_nApplyTimes; k++)
	{
		int nKillCount = 0, nFullKillCount = 0;
		CUser* pXpUser = GetXpFullUser(m_pOwner);
		{
			m_setTargetLocked.clear();
			setTarget.clear();
			setRole.clear();
			setPower.clear();

			int nDir	= ::GetDirByPos(m_pOwner->GetPosX(), m_pOwner->GetPosY(), m_pos.x, m_pos.y);
			pos.x		= m_pOwner->GetPosX();
			pos.y		= m_pOwner->GetPosY();

			m_pOwner->GetMap()->CollectMapThing(setTarget, pos, nRange1, OBJ_USER|OBJ_MONSTER|OBJ_EUDEMON|OBJ_NPC);

			int nThisDir = nDir;
			for(int i = 0; i < 4; i++)
			{
				POINT	posThis = pos;
				for(int j = 0; j < (i%2 ? nRange1 : nRange2); j++)
				{
					MovePos(&posThis, nThisDir);
					if(!m_pOwner->GetMap()->IsValidPoint(posThis))
						continue;
					if(!m_pOwner->GetMap()->IsAltEnable(pos, posThis, MAGICDAMAGE_ALT))
						continue;

					int idx = POS2INDEX(posThis.x - pos.x + nRange1, posThis.y - pos.y + nRange1, nSize, nSize);
					ASSERT(idx>=0 && idx<setTarget.size());
					if(setTarget[idx])
					{
						IRole* pRole = NULL;
						if(setTarget[idx]->QueryRole(IPP_OF(pRole)) && pRole->IsAlive() && !IsImmunity(pRole, 0))
						{
							pRole = pRole->QuerySelfRole();
							if(pRole && pRole->IsAlive() && !IsImmunity(pRole, 0))
							{
								setRole.push_back(pRole);
								if (pRole->GetID() == m_idTarget)
									m_setTargetLocked.push_back(pRole->GetID());
							}
						}
					}
				}
				nThisDir = (nThisDir+2) % 8;
			}
		}

		if (m_pMagic->GetSTrackAmount() > 0)
			LockTarget(true);

		int nPower = GetPower(k);
		CMsgMagicEffect	msg;
		IF_OK(msg.CreateByPos(m_pOwner->GetID(), m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), pos.x, pos.y, m_pOwner->GetDir()))
		{
			for(int i = 0; i < setRole.size(); i++)
			{
				IRole* pRole = setRole[i];
				if (pRole && pRole->IsAlive())
				{
					DAMAGE_INFO dmgInfo = { 0 };
					int nRolePower = CBattleSystem::CalcPowerCached(GetDmgInfo(&dmgInfo), m_pOwner, pRole, nPower, 0, false);
					setPower.push_back(nRolePower);
					msg.AppendRole(pRole, nRolePower);
				}
				else
					setPower.push_back(0);
			}
			m_pOwner->BroadcastRoomMsg(&msg, INCLUDE_SELF);
		}
		CBattleSystem::ResetPowerCache();

		CheckCrime(&setRole);

		for (int i = 0; i < setRole.size(); i++)
		{
			if (!setRole[i]->IsAlive())
				continue;

			nPowerSum += setPower[i];
			int nLifeLost = setPower[i];
			if (setPower[i] && setRole[i]->TransferShield(HitByMagic() != 0, m_pOwner, setPower[i]))
			{
			}
			else
			{
				if (pXpUser)
					CountMonsterKill(setRole[i], setPower[i], &nKillCount, &nFullKillCount);
				nLifeLost = __min(setRole[i]->GetLife(), setPower[i]);
				setRole[i]->AddAttrib(_USERATTRIB_LIFE, -1*nLifeLost, SYNCHRO_TRUE);
				setRole[i]->BeAttack(HitByMagic() != 0, m_pOwner, setPower[i], true);
			}
			AwardExpOfLife(setRole[i], nLifeLost, false);
		}

		if (m_pMagic->GetSTrackAmount() > 0)
			AdjustPosByTrack(k, false, false);

		for (int i = 0; i < setRole.size(); i++)
		{
			if(!setRole[i]->IsAlive())
				m_pOwner->Kill(setRole[i], GetDieMode());
		}

		SendXpKillCount(pXpUser, nKillCount, nFullKillCount);
	}

	IStatus* pStatus = m_pOwner->QueryStatus(STATUS_DMG2LIFE);
	if (pStatus)
	{
		int nLifeGot = MulDiv(nPowerSum, pStatus->GetPower(), 100);
		if (nLifeGot > 0)
			m_pOwner->AddAttrib(_USERATTRIB_LIFE, nLifeGot, SYNCHRO_TRUE);
	}

	return true;
}

bool CMagic::ProcessLine()
{
	CHECKF(m_pMagic);

	vector<IRole*>	setTarget;
	vector<int>		setPower;
	vector<POINT>	setPoint;

	int nPowerSum = 0;
	bool bAtkerPenetrable	= (m_pMagic->GetInt(MAGICDATA_SORT) == MAGICSORT_LINE_PENETRABLE);
	for (int k=0; k<m_nApplyTimes; k++)
	{
		int nKillCount = 0, nFullKillCount = 0;
		CUser* pXpUser = GetXpFullUser(m_pOwner);
		{
			m_setTargetLocked.clear();
			setTarget.clear();
			setPower.clear();
			setPoint.clear();

			POINT pos;
			pos.x	= m_pOwner->GetPosX();
			pos.y	= m_pOwner->GetPosY();

			DDALine(pos.x, pos.y, m_pos.x, m_pos.y, m_pMagic->GetInt(MAGICDATA_RANGE), setPoint);

			for(int i = 0; i < setPoint.size(); i++)
			{
				POINT posThis = setPoint[i];
				if(!m_pOwner->GetMap()->IsValidPoint(posThis))
					continue;

				if(!m_pOwner->GetMap()->IsAltEnable(pos, posThis, MAGICDAMAGE_ALT))
					continue;

				IRole* pTarget = m_pOwner->GetMap()->QueryRole(setPoint[i].x, setPoint[i].y, ID_NONE);
				if(!pTarget)
					continue;
				pTarget = pTarget->QuerySelfRole();
				if(!pTarget || !pTarget->IsAlive() || this->IsImmunity(pTarget, 0))
					continue;

				setTarget.push_back(pTarget);
				if (m_pOwner->GetID() != pTarget->GetID())
					m_setTargetLocked.push_back(pTarget->GetID());
			}
		}

		if (m_pMagic->GetSTrackAmount() > 0)
			LockTarget(true);

		int nPower = GetPower(k);
		CMsgMagicEffect	msg;
		IF_OK(msg.CreateByPos(m_pOwner->GetID(), m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), m_pos.x, m_pos.y, m_pOwner->GetDir()))
		{
			for(int i = 0; i < setTarget.size(); i++)
			{
				IRole* pRole = setTarget[i];
				if (pRole && pRole->IsAlive())
				{
					DAMAGE_INFO dmgInfo = { 0 };
					int nRolePower = CBattleSystem::CalcPowerCached(GetDmgInfo(&dmgInfo), m_pOwner, pRole, nPower, 0, false);
					setPower.push_back(nRolePower);
					msg.AppendRole(pRole, nRolePower);
				}
				else
					setPower.push_back(0);
			}
			m_pOwner->BroadcastRoomMsg(&msg, INCLUDE_SELF);
		}
		CBattleSystem::ResetPowerCache();

		CheckCrime(&setTarget);

		for (int i = 0; i < setTarget.size(); i++)
		{
			if (!setTarget[i]->IsAlive())
				continue;

			nPowerSum += setPower[i];
			int nLifeLost = setPower[i];
			if (setPower[i] && setTarget[i]->TransferShield(HitByMagic() != 0, m_pOwner, setPower[i]))
			{
			}
			else
			{
				if (pXpUser)
					CountMonsterKill(setTarget[i], setPower[i], &nKillCount, &nFullKillCount);
				nLifeLost = __min(setTarget[i]->GetLife(), setPower[i]);
				setTarget[i]->AddAttrib(_USERATTRIB_LIFE, -1*nLifeLost, SYNCHRO_TRUE);

				setTarget[i]->BeAttack(HitByMagic() != 0, m_pOwner, setPower[i], true);
			}
			AwardExpOfLife(setTarget[i], nLifeLost, false);
		}

		if (m_pMagic->GetSTrackAmount() > 0)
			AdjustPosByTrack(k, bAtkerPenetrable, false);

		for (int i = 0; i < setTarget.size(); i++)
		{
			if(!setTarget[i]->IsAlive())
				m_pOwner->Kill(setTarget[i], GetDieMode());
		}

		SendXpKillCount(pXpUser, nKillCount, nFullKillCount);
	}

	if(HitByWeapon() && !(m_pOwner->GetMap()->GetType() & 0x8000) && !m_pOwner->GetMap()->IsInRegionType(0x2000, m_pOwner->GetPosX(), m_pOwner->GetPosY()) && !(m_pOwner->GetMap()->GetType() & 0x200))
	{
		m_pOwner->AddEquipmentDurability(ITEMPOSITION_WEAPONR, -1*LINE_WEAPON_DURABILITY);
		m_pOwner->AddEquipmentDurability(ITEMPOSITION_WEAPONL, -1*LINE_WEAPON_DURABILITY);
	}

	IStatus* pStatus = m_pOwner->QueryStatus(STATUS_DMG2LIFE);
	if (pStatus)
	{
		int nLifeGot = MulDiv(nPowerSum, pStatus->GetPower(), 100);
		if (nLifeGot > 0)
			m_pOwner->AddAttrib(_USERATTRIB_LIFE, nLifeGot, SYNCHRO_TRUE);
	}
	return true;
}

bool CMagic::ProcessFan()
{
	CHECKF(m_pMagic);

	MAPTHING_SET	setTarget;
	vector<IRole*>	setRole;
	vector<int>		setPower;
	POINT	pos;

	int	nRange	= m_pMagic->GetInt(MAGICDATA_RANGE)+MAX_SIZEADD;
	int nWidth	= m_pMagic->GetInt(MAGICDATA_WIDTH);
	if(!nWidth)
		nWidth = DEFAULT_MAGIC_FAN;

	int nPowerSum = 0;
	for (int k=0; k<m_nApplyTimes; k++)
	{
		int nKillCount = 0, nFullKillCount = 0;
		CUser* pXpUser = GetXpFullUser(m_pOwner);
		{
			m_setTargetLocked.clear();
			setTarget.clear();
			setRole.clear();
			setPower.clear();

			if(m_pMagic->GetInt(MAGICDATA_GROUND))
			{
				pos.x		= m_pOwner->GetPosX();
				pos.y		= m_pOwner->GetPosY();
			}
			else
			{
				IRole* pTarget = m_pOwner->FindAroundRole(m_idTarget);
				if(!pTarget || !pTarget->IsAlive())
					return false;

				pos.x		= pTarget->GetPosX();
				pos.y		= pTarget->GetPosY();

				setRole.push_back(pTarget);
				m_setTargetLocked.push_back(pTarget->GetID());
			}

			m_pOwner->GetMap()->CollectTargetByFan(setTarget, OBJ_USER|OBJ_MONSTER|OBJ_EUDEMON|OBJ_NPC, pos, m_pos, nRange, nWidth);

			for(int i = 0; i < setTarget.size(); i++)
			{
				IRole* pRole = NULL;
				if(setTarget[i] && setTarget[i]->QueryRole(IPP_OF(pRole)) && pRole->IsAlive())
				{
					pRole = pRole->QuerySelfRole();
					if(pRole && pRole->IsAlive() && !IsImmunity(pRole, 0))
					{
						if (pRole->GetID() != m_idTarget)
							setRole.push_back(pRole);
					}
				}
			}
		}

		if (m_pMagic->GetSTrackAmount() > 0)
			LockTarget(true);

		int nPower = GetPower(k);
		CMsgMagicEffect	msg;
		IF_OK(msg.CreateByPos(m_pOwner->GetID(), m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), pos.x, pos.y, m_pOwner->GetDir()))
		{
			for(int i = 0; i < setRole.size(); i++)
			{
				IRole* pRole = setRole[i];
				if (pRole)
				{
					DAMAGE_INFO dmgInfo = { 0 };
					int nRolePower = CBattleSystem::CalcPowerCached(GetDmgInfo(&dmgInfo), m_pOwner, pRole, nPower, 0, false);
					setPower.push_back(nRolePower);
					msg.AppendRole(pRole, nRolePower);
				}
				else
					setPower.push_back(0);
			}
			m_pOwner->BroadcastRoomMsg(&msg, INCLUDE_SELF);
		}
		CBattleSystem::ResetPowerCache();

		CheckCrime(&setRole);

		for (int i = 0; i < setRole.size(); i++)
		{
			if (!setRole[i]->IsAlive())
				continue;

			nPowerSum += setPower[i];
			int nLifeLost = setPower[i];
			if (setPower[i] && setRole[i]->TransferShield(HitByMagic() != 0, m_pOwner, setPower[i]))
			{
			}
			else
			{
				if (pXpUser)
					CountMonsterKill(setRole[i], setPower[i], &nKillCount, &nFullKillCount);
				nLifeLost = __min(setRole[i]->GetLife(), setPower[i]);
				setRole[i]->AddAttrib(_USERATTRIB_LIFE, -1*nLifeLost, SYNCHRO_TRUE);

				setRole[i]->BeAttack(HitByMagic() != 0, m_pOwner, setPower[i], true);
			}
			AwardExpOfLife(setRole[i], nLifeLost, false);
		}

		if (m_pMagic->GetSTrackAmount() > 0)
			AdjustPosByTrack(k, false, false);

		for (int i = 0; i < setRole.size(); i++)
		{
			if(!setRole[i]->IsAlive())
				m_pOwner->Kill(setRole[i], GetDieMode());
		}

		SendXpKillCount(pXpUser, nKillCount, nFullKillCount);
	}

	IStatus* pStatus = m_pOwner->QueryStatus(STATUS_DMG2LIFE);
	if (pStatus)
	{
		int nLifeGot = MulDiv(nPowerSum, pStatus->GetPower(), 100);
		if (nLifeGot > 0)
			m_pOwner->AddAttrib(_USERATTRIB_LIFE, nLifeGot, SYNCHRO_TRUE);
	}

	return true;
}

bool CMagic::ProcessBomb()
{
	CHECKF(m_pMagic);

	ROLE_SET		setRole;
	vector<int>		setPower;
	POINT	pos;

	int nPowerSum = 0;
	for (int k=0; k<m_nApplyTimes; k++)
	{
		int nKillCount = 0, nFullKillCount = 0;
		CUser* pXpUser = GetXpFullUser(m_pOwner);
		{
			setRole.clear();
			setPower.clear();

			CollectTargetSet_Bomb(setRole, pos, LOCK_NONE);
		}

		if (m_pMagic->GetSTrackAmount() > 0)
			LockTarget(true);

		int nPower = GetPower(k);
		CMsgMagicEffect	msg;
		IF_OK(msg.CreateByPos(m_pOwner->GetID(), m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), pos.x, pos.y, m_pOwner->GetDir()))
		{
			for(int i = 0; i < setRole.size(); i++)
			{
				IRole* pRole = setRole[i];
				if (pRole && pRole->IsAlive())
				{
					DAMAGE_INFO dmgInfo = { 0 };
					int nRolePower = CBattleSystem::CalcPowerCached(GetDmgInfo(&dmgInfo), m_pOwner, pRole, nPower, 0, false);
					setPower.push_back(nRolePower);
					msg.AppendRole(pRole, nRolePower);
				}
				else
					setPower.push_back(0);
			}
			m_pOwner->BroadcastRoomMsg(&msg, INCLUDE_SELF);
		}
		CBattleSystem::ResetPowerCache();

		CheckCrime(&setRole);

		for (int i = 0; i < setRole.size(); i++)
		{
			if (!setRole[i]->IsAlive())
				continue;

			nPowerSum += setPower[i];
			int nLifeLost = setPower[i];
			if (setPower[i] && setRole[i]->TransferShield(HitByMagic() != 0, m_pOwner, setPower[i]))
			{
			}
			else
			{
				if (pXpUser)
					CountMonsterKill(setRole[i], setPower[i], &nKillCount, &nFullKillCount);
				nLifeLost = __min(setRole[i]->GetLife(), setPower[i]);
				setRole[i]->AddAttrib(_USERATTRIB_LIFE, -1*nLifeLost, SYNCHRO_TRUE);

				setRole[i]->BeAttack(HitByMagic() != 0, m_pOwner, setPower[i], true);
			}

			AwardExpOfLife(setRole[i], nLifeLost, false);
		}

		if (m_pMagic->GetSTrackAmount() > 0)
			AdjustPosByTrack(k, false, false);

		for (int i = 0; i < setRole.size(); i++)
		{
			if(!setRole[i]->IsAlive())
				m_pOwner->Kill(setRole[i], GetDieMode());
		}

		SendXpKillCount(pXpUser, nKillCount, nFullKillCount);
	}

	IStatus* pStatus = m_pOwner->QueryStatus(STATUS_DMG2LIFE);
	if (pStatus)
	{
		int nLifeGot = MulDiv(nPowerSum, pStatus->GetPower(), 100);
		if (nLifeGot > 0)
			m_pOwner->AddAttrib(_USERATTRIB_LIFE, nLifeGot, SYNCHRO_TRUE);
	}

	return true;
}

bool CMagic::ProcessBombLockAll()
{
	CHECKF(m_pMagic);

	POINT	pos;
	ROLE_SET		setRole;
	vector<int>		setPower;

	CollectTargetSet_Bomb(setRole, pos, LOCK_ALL);

	if (m_pMagic->GetSTrackAmount() > 0)
		LockTarget(true);

	int nPowerSum = 0;
	for (int k=0; k<m_nApplyTimes; k++)
	{
		int nKillCount = 0, nFullKillCount = 0;
		CUser* pXpUser = GetXpFullUser(m_pOwner);
		int nPower = GetPower(k);
		CMsgMagicEffect	msg;
		IF_OK(msg.CreateByPos(m_pOwner->GetID(), m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), pos.x, pos.y, m_pOwner->GetDir()))
		{
			for(int i = 0; i < setRole.size(); i++)
			{
				IRole* pRole = setRole[i];
				if (pRole && pRole->IsAlive())
				{
					DAMAGE_INFO dmgInfo = { 0 };
					int nRolePower = CBattleSystem::CalcPowerCached(GetDmgInfo(&dmgInfo), m_pOwner, pRole, nPower, 0, false);
					setPower.push_back(nRolePower);
					msg.AppendRole(pRole, nRolePower);
				}
				else
					setPower.push_back(0);
			}
			m_pOwner->BroadcastRoomMsg(&msg, INCLUDE_SELF);
		}
		CBattleSystem::ResetPowerCache();

		CheckCrime(&setRole);

		for (int i = 0; i < setRole.size(); i++)
		{
			if (!setRole[i]->IsAlive())
				continue;

			nPowerSum += setPower[i];
			int nLifeLost = setPower[i];
			if (setPower[i] && setRole[i]->TransferShield(HitByMagic() != 0, m_pOwner, setPower[i]))
			{
			}
			else
			{
				if (pXpUser)
					CountMonsterKill(setRole[i], setPower[i], &nKillCount, &nFullKillCount);
				nLifeLost = __min(setRole[i]->GetLife(), setPower[i]);
				setRole[i]->AddAttrib(_USERATTRIB_LIFE, -1*nLifeLost, SYNCHRO_TRUE);

				setRole[i]->BeAttack(HitByMagic() != 0, m_pOwner, setPower[i], true);
			}

			AwardExpOfLife(setRole[i], nLifeLost, false);
		}

		if (m_pMagic->GetSTrackAmount() > 0)
			AdjustPosByTrack(k, false, false);

		for (int i = 0; i < setRole.size(); i++)
		{
			if(!setRole[i]->IsAlive())
				m_pOwner->Kill(setRole[i], GetDieMode());
		}

		SendXpKillCount(pXpUser, nKillCount, nFullKillCount);
	}

	IStatus* pStatus = m_pOwner->QueryStatus(STATUS_DMG2LIFE);
	if (pStatus)
	{
		int nLifeGot = MulDiv(nPowerSum, pStatus->GetPower(), 100);
		if (nLifeGot > 0)
			m_pOwner->AddAttrib(_USERATTRIB_LIFE, nLifeGot, SYNCHRO_TRUE);
	}

	return true;
}

bool CMagic::ProcessSquare()
{
	CHECKF(m_pMagic);

	MAPTHING_SET	setTarget;
	vector<IRole*>	setRole;
	vector<int>		setPower;
	POINT	pos;

	int	nRange	= m_pMagic->GetInt(MAGICDATA_RANGE);
	if(HitByWeapon())
		nRange	= m_pOwner->GetAttackRange(MAX_SIZEADD);

	int	nSize		= nRange*2 + 1;
	int	nBufSize	= nSize * nSize;

	int nPowerSum = 0;
	for (int k=0; k<m_nApplyTimes; k++)
	{
		int nKillCount = 0, nFullKillCount = 0;
		CUser* pXpUser = GetXpFullUser(m_pOwner);
		{
			m_setTargetLocked.clear();
			setTarget.clear();
			setRole.clear();
			setPower.clear();

			int nDir	= m_pOwner->GetDir();
			if(m_pMagic->GetInt(MAGICDATA_GROUND))
			{
				pos.x		= m_pos.x;
				pos.y		= m_pos.y;
			}
			else
			{
				IRole* pTarget = m_pOwner->FindAroundRole(m_idTarget);
				if(!pTarget || !pTarget->IsAlive())
					return false;

				pos.x		= pTarget->GetPosX();
				pos.y		= pTarget->GetPosY();
			}

			m_pOwner->GetMap()->CollectMapThing(setTarget, pos, nRange, OBJ_USER|OBJ_MONSTER|OBJ_EUDEMON|OBJ_NPC);

			for(int i = ::CutTrail<int>(pos.x-nRange, 0); i <= pos.x+nRange && i < m_pOwner->GetMap()->GetWidth(); i++)
			{
				for(int j = ::CutTrail<int>(pos.y-nRange, 0); j <= pos.y+nRange && j < m_pOwner->GetMap()->GetHeight(); j++)
				{
					POINT posThis;
					posThis.x	= i;
					posThis.y	= j;
					int idx = POS2INDEX(posThis.x - pos.x + nRange, posThis.y - pos.y + nRange, nSize, nSize);
					ASSERT(idx>=0 && idx<setTarget.size());
					if(setTarget[idx])
					{
						IRole* pRole = NULL;
						if(setTarget[idx]->QueryRole(IPP_OF(pRole)) && pRole->IsAlive() && !IsImmunity(pRole, 0)
								&& m_pOwner->GetDistance(pRole->QueryMapThing()) <= m_pOwner->GetAttackRange(pRole->GetSizeAdd()))
						{
							pRole = pRole->QuerySelfRole();
							if(pRole && pRole->IsAlive() && !IsImmunity(pRole, 0))
							{
								setRole.push_back(pRole);
								if (pRole->GetID() == m_idTarget)
									m_setTargetLocked.push_back(pRole->GetID());
							}
						}
					}
				}
			}
		}

		if (m_pMagic->GetSTrackAmount() > 0)
			LockTarget(true);

		int nPower = GetPower(k);
		CMsgMagicEffect	msg;
		IF_OK(msg.CreateByPos(m_pOwner->GetID(), m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), pos.x, pos.y, m_pOwner->GetDir()))
		{
			for(int i = 0; i < setRole.size(); i++)
			{
				IRole* pRole = setRole[i];
				if (pRole && pRole->IsAlive())
				{
					DAMAGE_INFO dmgInfo = { 0 };
					int nRolePower = CBattleSystem::CalcPowerCached(GetDmgInfo(&dmgInfo), m_pOwner, pRole, nPower, 0, false);
					setPower.push_back(nRolePower);
					msg.AppendRole(pRole, nRolePower);
				}
				else
					setPower.push_back(0);
			}
			m_pOwner->BroadcastRoomMsg(&msg, INCLUDE_SELF);
		}
		CBattleSystem::ResetPowerCache();

		CheckCrime(&setRole);

		for (int i = 0; i < setRole.size(); i++)
		{
			if (!setRole[i]->IsAlive())
				continue;

			nPowerSum += setPower[i];
			int nLifeLost = setPower[i];
			if (setPower[i] && setRole[i]->TransferShield(HitByMagic() != 0, m_pOwner, setPower[i]))
			{
			}
			else
			{
				if (pXpUser)
					CountMonsterKill(setRole[i], setPower[i], &nKillCount, &nFullKillCount);
				nLifeLost = __min(setRole[i]->GetLife(), setPower[i]);
				setRole[i]->AddAttrib(_USERATTRIB_LIFE, -1*nLifeLost, SYNCHRO_TRUE);
				setRole[i]->BeAttack(HitByMagic() != 0, m_pOwner, setPower[i], true);
			}
			AwardExpOfLife(setRole[i], nLifeLost, false);
		}

		if (m_pMagic->GetSTrackAmount() > 0)
			AdjustPosByTrack(k, false, false);

		for (int i = 0; i < setRole.size(); i++)
		{
			if(!setRole[i]->IsAlive())
				m_pOwner->Kill(setRole[i], GetDieMode());
		}

		SendXpKillCount(pXpUser, nKillCount, nFullKillCount);
	}

	IStatus* pStatus = m_pOwner->QueryStatus(STATUS_DMG2LIFE);
	if (pStatus)
	{
		int nLifeGot = MulDiv(nPowerSum, pStatus->GetPower(), 100);
		if (nLifeGot > 0)
			m_pOwner->AddAttrib(_USERATTRIB_LIFE, nLifeGot, SYNCHRO_TRUE);
	}

	return true;
}

bool CMagic::ProcessOfficialAttach()
{
	CHECKF(m_pMagic && m_pOwner);

	m_setTargetLocked.clear();
	IRole* pRole = m_pOwner->FindAroundRole(m_idTarget);
	if (!pRole)
		return false;
	CUser* pUser = NULL;
	if (!m_pOwner->QueryObj(OBJ_USER, IPP_OF(pUser)))
		return false;
	CUser* pTargetUser = NULL;
	if (!pRole->QueryObj(OBJ_USER, IPP_OF(pTargetUser)))
		return false;
	if (m_pOwner->GetDistance(pTargetUser->GetPosX(), pTargetUser->GetPosY()) > m_pMagic->GetInt(MAGICDATA_DISTANCE))
		return false;
	if (!pUser->IsAlive() || !pTargetUser->IsAlive())
		return false;
	if (this->IsImmunity(pTargetUser, 0))
		return false;

	CEudemonOfficial* pOfficial = pUser->QueryEudemonOfficial();
	if (!pOfficial || !pOfficial->IsRankEnable(11))
		return false;

	int nStatus	= m_pMagic->GetInt(MAGICDATA_STATUS);
	int nPower	= m_pMagic->GetInt(MAGICDATA_POWER);
	int nSecs	= m_pMagic->GetInt(MAGICDATA_STEP);
	int nTimes	= m_pMagic->GetInt(MAGICDATA_TIMES);
	DWORD dwData = pOfficial->GetPart52();

	CMsgMagicEffect	msg;
	IF_OK(msg.Create(pUser->GetID(), m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), m_idTarget, 1, pUser->GetDir()))
		pUser->BroadcastRoomMsg(&msg, INCLUDE_SELF);

	CheckCrime(pTargetUser);
	if (pTargetUser->AttachStatus(nStatus, nPower, nSecs, nTimes, dwData, 0, 0))
		pTargetUser->SetStatus(nStatus, SYNCHRO_TRUE);
	return true;
}

bool CMagic::ProcessOfficialUnmount()
{
	CHECKF(m_pMagic && m_pOwner);

	m_setTargetLocked.clear();
	IRole* pRole = m_pOwner->FindAroundRole(m_idTarget);
	if (!pRole)
		return false;
	CUser* pUser = NULL;
	if (!m_pOwner->QueryObj(OBJ_USER, IPP_OF(pUser)))
		return false;
	CUser* pTargetUser = NULL;
	if (!pRole->QueryObj(OBJ_USER, IPP_OF(pTargetUser)))
		return false;
	if (m_pOwner->GetDistance(pTargetUser->GetPosX(), pTargetUser->GetPosY()) > m_pMagic->GetInt(MAGICDATA_DISTANCE))
		return false;
	if (!pUser->IsAlive() || !pTargetUser->IsAlive())
		return false;
	if (this->IsImmunity(pTargetUser, 0))
		return false;

	CEudemonOfficial* pOfficial = pUser->QueryEudemonOfficial();
	if (!pOfficial || !pOfficial->IsRankEnable(11))
		return false;

	int nStatus	= m_pMagic->GetInt(MAGICDATA_STATUS);
	int nPower	= m_pMagic->GetInt(MAGICDATA_POWER);
	int nSecs	= m_pMagic->GetInt(MAGICDATA_STEP);
	int nTimes	= m_pMagic->GetInt(MAGICDATA_TIMES);
	nSecs = MulDiv(nSecs, pOfficial->GetPart49() + 1000, 1000);

	CMsgMagicEffect	msg;
	IF_OK(msg.Create(pUser->GetID(), m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), m_idTarget, 1, pUser->GetDir()))
		pUser->BroadcastRoomMsg(&msg, INCLUDE_SELF);

	CheckCrime(pTargetUser);
	if (pTargetUser->IsMounted())
		pTargetUser->Dismount(false);
	if (pTargetUser->AttachStatus(nStatus, nPower, nSecs, nTimes, 0, 0, 0))
	{
		pTargetUser->SetStatus(nStatus, SYNCHRO_TRUE);
		pTargetUser->SendSysMsg("You are forbidden to ride and cannot ride for now!");
	}
	return true;
}

bool CMagic::ProcessOfficialSeal()
{
	CHECKF(m_pMagic && m_pOwner);

	m_setTargetLocked.clear();
	IRole* pRole = m_pOwner->FindAroundRole(m_idTarget);
	if (!pRole)
		return false;
	CUser* pUser = NULL;
	if (!m_pOwner->QueryObj(OBJ_USER, IPP_OF(pUser)))
		return false;
	if (!pRole->IsObjType(OBJ_USER))
		return false;
	if (m_pOwner->GetDistance(pRole->GetPosX(), pRole->GetPosY()) > m_pMagic->GetInt(MAGICDATA_DISTANCE))
		return false;
	if (!pUser->IsAlive() || !pRole->IsAlive())
		return false;
	if (this->IsImmunity(pRole, 0))
		return false;
	if (pRole->QueryStatus(174) || m_pOwner->QueryStatus(164))
		return false;

	CEudemonOfficial* pOfficial = pUser->QueryEudemonOfficial();
	if (!pOfficial || !pOfficial->IsRankEnable(11))
		return false;

	int nStatus	= m_pMagic->GetInt(MAGICDATA_STATUS);
	int nPower	= m_pMagic->GetInt(MAGICDATA_POWER);
	int nSecs	= m_pMagic->GetInt(MAGICDATA_STEP);
	int nTimes	= m_pMagic->GetInt(MAGICDATA_TIMES);
	int nMagic1	= m_pMagic->GetInt(MAGICDATA_MAGIC1);
	int nToSec	= m_pMagic->GetInt(MAGICDATA_DELAY)/1000 + pOfficial->GetPart51();

	char szMagicType[32];
	sprintf(szMagicType, "%d", m_pMagic->GetInt(MAGICDATA_SORT));
	CMsgName msgDelay;
	IF_OK(msgDelay.Create(NAMEACT_GET_MAGIC_REMAIN_DELAY_SEC, szMagicType, nToSec))
		pUser->SendMsg(&msgDelay);
	VariableSet()->SetCoolDown(pUser->GetID(), 12, ::TimeGet(TIME_SECOND) + nToSec);

	CheckCrime(pRole);
	int nChance = GetLevDiffPercent(pUser, pRole);
	if (::RandGet(100) >= nChance)
	{
		if (pUser->IsMounted())
			pUser->Dismount(false);
		if (pUser->QueryStatus(164))
			pUser->DetachStatus(164);
		int nLife = pUser->GetLife() >> 1;
		if (nLife < 1)
			nLife = 1;
		pUser->SetAttrib(_USERATTRIB_LIFE, nLife, SYNCHRO_TRUE);
		if (pUser->AttachStatus(nStatus, nPower, nSecs, nTimes, nMagic1, 0, 0))
		{
			char szMsg[256] = "";
			sprintf(szMsg, "%s failed against %s with the skill %s and suffered its backlash!", pUser->GetName(), pRole->GetName(), m_pMagic->GetName());
			CMsgTalk msgTalk;
			if (msgTalk.Create("SYSTEM", "ALLUSERS", szMsg, NULL, 0xFF0000, _TXTATR_SYSTEM, 0, 0))
				pUser->BroadcastRoomMsg(&msgTalk, INCLUDE_SELF);
		}

		CMsgMagicEffect	msg;
		IF_OK(msg.Create(pUser->GetID(), m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), m_idTarget, 0, pUser->GetDir()))
			pUser->BroadcastRoomMsg(&msg, INCLUDE_SELF);
		return false;
	}

	CMsgMagicEffect	msg;
	IF_OK(msg.Create(pUser->GetID(), m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), m_idTarget, 1, pUser->GetDir()))
		pUser->BroadcastRoomMsg(&msg, INCLUDE_SELF);

	CUser* pTargetUser = NULL;
	if (pRole->QueryObj(OBJ_USER, IPP_OF(pTargetUser)) && pTargetUser->IsMounted())
		pTargetUser->Dismount(false);
	if (pRole->QueryStatus(164))
		pRole->DetachStatus(164);
	pRole->AttachStatus(nStatus, nPower, nSecs, nTimes, nMagic1, 0, 0);
	return true;
}
bool CMagic::ProcessOfficialLimit()
{
	CHECKF(m_pMagic && m_pOwner);

	m_setTargetLocked.clear();
	IRole* pRole = m_pOwner->FindAroundRole(m_idTarget);
	if (!pRole)
		return false;
	CUser* pUser = NULL;
	if (!m_pOwner->QueryObj(OBJ_USER, IPP_OF(pUser)))
		return false;
	CUser* pTargetUser = NULL;
	if (!pRole->QueryObj(OBJ_USER, IPP_OF(pTargetUser)))
		return false;
	if (pTargetUser->QueryStatus(182))
		return false;
	if (m_pOwner->GetDistance(pRole->GetPosX(), pRole->GetPosY()) > m_pMagic->GetInt(MAGICDATA_DISTANCE))
		return false;
	if (!pUser->IsAlive() || !pTargetUser->IsAlive())
		return false;
	if (this->IsImmunity(pRole, 0))
		return false;

	CEudemonOfficial* pOfficial = pUser->QueryEudemonOfficial();
	if (!pOfficial || !pOfficial->IsRankEnable(11))
		return false;

	int nStatus	= m_pMagic->GetInt(MAGICDATA_STATUS);
	int nPower	= m_pMagic->GetInt(MAGICDATA_POWER);
	int nSecs	= m_pMagic->GetInt(MAGICDATA_STEP);
	int nTimes	= m_pMagic->GetInt(MAGICDATA_TIMES);
	nPower = MulDiv(nPower, pOfficial->GetPart41() + 1000, 1000);
	if (nPower >= 70)
		nPower = 70;
	int nToSec	= m_pMagic->GetInt(MAGICDATA_DELAY)/1000;

	char szMagicType[32];
	sprintf(szMagicType, "%d", m_pMagic->GetInt(MAGICDATA_SORT));
	CMsgName msgDelay;
	IF_OK(msgDelay.Create(NAMEACT_GET_MAGIC_REMAIN_DELAY_SEC, szMagicType, nToSec))
		pUser->SendMsg(&msgDelay);
	VariableSet()->SetCoolDown(pUser->GetID(), 13, ::TimeGet(TIME_SECOND) + nToSec);

	CheckCrime(pRole);
	CMsgMagicEffect	msg;
	IF_OK(msg.Create(pUser->GetID(), m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), m_idTarget, 1, pUser->GetDir()))
		pUser->BroadcastRoomMsg(&msg, INCLUDE_SELF);

	if (pTargetUser->AttachStatus(nStatus, nPower, nSecs, nTimes, 0, 0, 0))
		pTargetUser->SetStatus(nStatus, SYNCHRO_TRUE);
	return true;
}

bool CMagic::ProcessOfficialDelay()
{
	CHECKF(m_pMagic && m_pOwner);

	m_setTargetLocked.clear();
	IRole* pRole = m_pOwner->FindAroundRole(m_idTarget);
	if (!pRole)
		return false;
	CUser* pUser = NULL;
	if (!m_pOwner->QueryObj(OBJ_USER, IPP_OF(pUser)))
		return false;
	CUser* pTargetUser = NULL;
	if (!pRole->QueryObj(OBJ_USER, IPP_OF(pTargetUser)))
		return false;
	if (pTargetUser->QueryStatus(183))
		return false;
	if (m_pOwner->GetDistance(pRole->GetPosX(), pRole->GetPosY()) > m_pMagic->GetInt(MAGICDATA_DISTANCE))
		return false;
	if (!pUser->IsAlive() || !pTargetUser->IsAlive())
		return false;
	if (this->IsImmunity(pRole, 0))
		return false;

	CEudemonOfficial* pOfficial = pUser->QueryEudemonOfficial();
	if (!pOfficial || !pOfficial->IsRankEnable(11))
		return false;

	int nStatus	= m_pMagic->GetInt(MAGICDATA_STATUS);
	int nPower	= m_pMagic->GetInt(MAGICDATA_POWER);
	int nSecs	= m_pMagic->GetInt(MAGICDATA_STEP);
	int nTimes	= m_pMagic->GetInt(MAGICDATA_TIMES);
	nSecs = MulDiv(nSecs, pOfficial->GetPart42() + 1000, 1000);
	int nToSec	= m_pMagic->GetInt(MAGICDATA_DELAY)/1000 + nSecs;

	char szMagicType[32];
	sprintf(szMagicType, "%d", m_pMagic->GetInt(MAGICDATA_SORT));
	CMsgName msgDelay;
	IF_OK(msgDelay.Create(NAMEACT_GET_MAGIC_REMAIN_DELAY_SEC, szMagicType, nToSec))
		pUser->SendMsg(&msgDelay);
	VariableSet()->SetCoolDown(pUser->GetID(), 14, ::TimeGet(TIME_SECOND) + nToSec);

	CheckCrime(pRole);
	CMsgMagicEffect	msg;
	IF_OK(msg.Create(pUser->GetID(), m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), m_idTarget, 1, pUser->GetDir()))
		pUser->BroadcastRoomMsg(&msg, INCLUDE_SELF);

	if (pTargetUser->AttachStatus(nStatus, nPower, nSecs, nTimes, 0, 0, 0))
		pTargetUser->SetStatus(nStatus, SYNCHRO_TRUE);
	return true;
}
bool CMagic::ProcessAttach()
{
	CHECKF(m_pMagic);

	m_setTargetLocked.clear();
	IRole* pRole = m_pOwner->FindAroundRole(m_idTarget);
	if(!pRole || !pRole->IsAlive())
		return false;

	if (m_pMagic->GetInt(MAGICDATA_STATUS) == STATUS_HIDDEN && (pRole->GetMap()->GetType() & 0x20000))
	{
		pRole->SendSysMsg("Unable to use the skill %s on this map.", m_pMagic->GetName());
		return false;
	}
	if (m_pMagic->GetInt(MAGICDATA_STATUS) == 129)
	{
		CMonster* pMonster = NULL;
		if (pRole->IsObjType(OBJ_USER) || pRole->IsObjType(OBJ_EUDEMON)
				|| pRole->QueryObj(OBJ_MONSTER, IPP_OF(pMonster)) && pMonster->IsMonsterTypeFlag())
			return false;
	}

	DWORD nStatus	= m_pMagic->GetInt(MAGICDATA_STATUS);
	int nPower	= m_pMagic->GetInt(MAGICDATA_POWER);
	int nSecs	= m_pMagic->GetInt(MAGICDATA_STEP);
	int	nTimes	= m_pMagic->GetInt(MAGICDATA_TIMES);
	ASSERT(nPower > 0);
	ROLE_SET setRole;
	{
		ROLE_SET setTarget;
		setTarget.push_back(pRole);
		ExpandCombine(setRole, &setTarget, 1);
	}
	CMsgMagicEffect	msg;
	IF_OK(msg.Create(m_pOwner->GetID(), m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), m_idTarget, 0, m_pOwner->GetDir()))
		m_pOwner->BroadcastRoomMsg(&msg, INCLUDE_SELF);

	CUser* pTargetUser = NULL;
	pRole->QueryObj(OBJ_USER, IPP_OF(pTargetUser));
	if (pTargetUser && nStatus == STATUS_LURKER)
	{
		for (int i = 0; i < pTargetUser->QueryEudemonPackage()->Size(); i++)
		{
			CEudemon* pEudemon = pTargetUser->QueryEudemonPackage()->QueryEudemonByIndex(i);
			if (pEudemon && pEudemon->IsAlive())
			{
				pEudemon->AttachStatus(STATUS_LURKER, nPower, nSecs, nTimes, 0, 0, 0);
				pEudemon->ClrAttackTarget();
			}
		}
		pTargetUser->ClrAttackTarget();
	}

	for (int i = 0; i < setRole.size(); i++)
	{
		IRole* pTarget = setRole[i];
		if (!pTarget || !pTarget->IsAlive())
			continue;

		if (!pTarget->IsObjType(OBJ_USER) && (nStatus == STATUS_REFLECT || nStatus == STATUS_REFLECTMAGIC))
			continue;

		CheckCrime(pTarget);

		pTarget->AttachStatus(nStatus, nPower, nSecs, nTimes, 0, 0, 0);
		if (nStatus == 125)
		{
			CUser* pOwnerUser = NULL;
			if (m_pOwner->QueryObj(OBJ_USER, IPP_OF(pOwnerUser)))
				pOwnerUser->OnTargetStatus125(pTarget->GetID());
		}
		else if (nStatus == 74 || nStatus == 141)
			pTarget->SetStatus(nStatus, SYNCHRO_TRUE);

		if(nPower > 30000)
		{
			int nPowerTimes = nPower-30000;
			MSGBUF	szMsg;
			switch(nStatus)
			{
			case	STATUS_DEFENCE1:
			case	STATUS_DEFENCE2:
			case	STATUS_DEFENCE3:
				{
					sprintf(szMsg, STR_DEFENCE_ADD, nSecs, nPowerTimes);
					pTarget->SendSysMsg(szMsg, 0);
				}
				break;
			case	STATUS_ATTACK:
				{
					sprintf(szMsg, STR_ATTACK_ADD, nSecs, nPowerTimes);
					pTarget->SendSysMsg(szMsg, 0);
				}
				break;
			}
		}
		else
		{
			int nPowerTimes = nPower;
			MSGBUF	szMsg;
			switch(nStatus)
			{
			case	STATUS_DEFENCE1:
			case	STATUS_DEFENCE2:
			case	STATUS_DEFENCE3:
				{
					sprintf(szMsg, STR_DEFENCE_ADD2, nSecs, nPowerTimes);
					pTarget->SendSysMsg(szMsg);
				}
				break;
			case	STATUS_ATTACK:
				{
					sprintf(szMsg, STR_ATTACK_ADD2, nSecs, nPowerTimes);
					pTarget->SendSysMsg(szMsg);
				}
				break;
			case	STATUS_SUPER_ATK:
				{
					sprintf(szMsg, STR_SUPER_ATK_ADD, nSecs, nPowerTimes);
					pTarget->SendSysMsg(szMsg);
				}
				break;
			case	STATUS_SUPER_DEF:
				{
					sprintf(szMsg, STR_SUPER_DEF_ADD, nSecs, nPowerTimes);
					pTarget->SendSysMsg(szMsg);
				}
				break;
			case	STATUS_SUPER_MATK:
				{
					sprintf(szMsg, STR_SUPER_MATK_ADD, nSecs, nPowerTimes);
					pTarget->SendSysMsg(szMsg);
				}
				break;
			case	STATUS_SUPER_MDEF:
				{
					sprintf(szMsg, STR_SUPER_MDEF_ADD, nSecs, nPowerTimes);
					pTarget->SendSysMsg(szMsg);
				}
				break;
			}
		}
		if (m_pMagic->GetInt(MAGICDATA_SORT) == MAGICSORT_TEAM_MAGIC)
		{
			CUser* pUser = NULL;
			if (m_pOwner->QueryObj(OBJ_USER, IPP_OF(pUser)))
			{
				CTeam* pTeam = pUser->GetTeam();
				if (pTeam && pTeam->GetMemberAmount() >= TEAM_STATUS_REQ_ROLES)
				{
					char szMsg[256] = "";
					if (pTeam->GetMemberAmount() == TEAM_STATUS_REQ_ROLES)
						sprintf(szMsg, STR_TEAM_MAGIC, m_pMagic->GetName());
					else
						sprintf(szMsg, STR_TEAM_MAGIC2, m_pMagic->GetName(), 10*(pTeam->GetMemberAmount()-TEAM_STATUS_REQ_ROLES));

					CMsgTalk msg;
					if (msg.Create(SYSTEM_NAME, ALLUSERS_NAME, szMsg, NULL, 0xff0000, _TXTATR_SYSTEM, 0, 0))
						pTeam->BroadcastTeamMsg(&msg, NULL);
				}
			}
		}
	}

	if (pTargetUser && nStatus == 153)
		m_pOwner->SendSysMsg("%s has been muted!", pTargetUser->GetName());

	return true;
}

bool CMagic::ProcessDetach()
{
	CHECKF(m_pMagic);

	m_setTargetLocked.clear();
	IRole* pRole = m_pOwner->FindAroundRole(m_idTarget);
	if(!pRole)
		return false;

	int nSecs	= m_pMagic->GetInt(MAGICDATA_STEP);
	int	nTimes	= m_pMagic->GetInt(MAGICDATA_TIMES);
	int nStatus	= m_pMagic->GetInt(MAGICDATA_STATUS);

	CMsgMagicEffect	msgEffect;
	IF_NOT(msgEffect.Create(m_pOwner->GetID(), m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), m_idTarget, nStatus, m_pOwner->GetDir()))
		return false;

	if (STATUS_DIE == nStatus)
	{
		if (pRole->IsAlive())
			return false;
		if (!pRole->IsObjType(OBJ_USER))
			return false;

		CGameMap* pMap = m_pOwner->GetMap();
		if (pMap && (pMap->IsPkField() || pMap->IsInRegionType(0x10, m_pOwner->GetPosX(), m_pOwner->GetPosY())))
			return false;

		m_pOwner->BroadcastRoomMsg(&msgEffect, INCLUDE_SELF);

		CheckCrime(pRole);

		pRole->ClsStatus(nStatus, SYNCHRO_TRUE);

		CUser* pUser = NULL;
		pRole->QueryObj(OBJ_USER, IPP_OF(pUser));
		if (pUser)
		{
			bool bChgPos = false;
			pUser->Reborn(bChgPos, false, 0);
		}
		return true;
	}

	ROLE_SET setRole;
	{
		ROLE_SET setTarget;
		setTarget.push_back(pRole);
		ExpandCombine(setRole, &setTarget, 1);
	}

	m_pOwner->BroadcastRoomMsg(&msgEffect, INCLUDE_SELF);

	for (int i = 0; i < setRole.size(); i++)
	{
		IRole* pTarget = setRole[i];
		if (!pTarget || !pTarget->IsAlive())
			continue;

		if(nStatus == STATUS_DETACH_ALL)
		{
			pTarget->DetachAllStatus();
		}
		else if(nStatus == STATUS_DETACH_BADLY)
		{
			pTarget->DetachBadlyStatus();
		}
		else
		{
			IStatus* pStatus = pTarget->QueryStatus(nStatus);
			if(pStatus)
				pStatus->ChangeData(0, nSecs, nTimes, 0, 0);
		}

		CheckCrime(pTarget);

		pTarget->ClsStatus(nStatus, SYNCHRO_TRUE);
	}

	return true;
}

bool CMagic::ProcessJumpAttackFaild(int x, int y)
{
	CHECKF(m_pMagic);

	m_setTargetLocked.clear();
	int		nPower		= 0;
	OBJID	idTarget	= ID_NONE;

	CMsgMagicEffect	msg;
	IF_OK(msg.CreateByPos(m_pOwner->GetID(), m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), x, y, idTarget, nPower, m_pOwner->GetDir()))
		m_pOwner->BroadcastRoomMsg(&msg, INCLUDE_SELF);

	m_pOwner->ProcessOnMove(MOVEMODE_JUMPMAGICATTCK);
	m_pOwner->JumpPos(x, y);

	return true;
}

bool CMagic::ProcessJumpAtk()
{
	CHECKF(m_pMagic);
	m_setTargetLocked.clear();
	POINT	pos;
	IRole* pTarget	= NULL;
	if(m_pMagic->GetInt(MAGICDATA_GROUND))
	{
		pos.x		= m_pos.x;
		pos.y		= m_pos.y;
	}
	else
	{
		pTarget = m_pOwner->FindAroundRole(m_idTarget);
		if(!pTarget)
			return false;
		pTarget = pTarget->QuerySelfRole();
		if(!pTarget || !pTarget->IsAlive())
			return false;

		if(pTarget->GetDistance(m_pos.x, m_pos.y) > m_pMagic->GetInt(MAGICDATA_RANGE))
			return false;

		if (this->IsImmunity(pTarget, 0))
			return false;

		pos.x		= pTarget->GetPosX();
		pos.y		= pTarget->GetPosY();
	}

	int	nRange	= m_pMagic->GetInt(MAGICDATA_RANGE);

	int	nPower	= 0;
	if(pTarget)
	{
		DAMAGE_INFO dmgInfo = { 0 };
		int nAdjustDef = 0;
		int nAdjustAtk = GetPower();
		nPower = CBattleSystem::CalcPower(GetDmgInfo(&dmgInfo), m_pOwner, pTarget, &nAdjustAtk, &nAdjustDef, false);
	}

	CMsgMagicEffect	msg;
	IF_OK(msg.CreateByPos(m_pOwner->GetID(), m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), m_pos.x, m_pos.y, m_idTarget, nPower, m_pOwner->GetDir()))
		m_pOwner->BroadcastRoomMsg(&msg, INCLUDE_SELF);

	if(pTarget)
		CheckCrime(pTarget);

	m_pOwner->ProcessOnMove(MOVEMODE_JUMPMAGICATTCK);
	m_pOwner->JumpPos(m_pos.x, m_pos.y);

	if (nPower && pTarget)
	{
		int nKillCount = 0, nFullKillCount = 0;
		CUser* pXpUser = GetXpFullUser(m_pOwner);
		int nLifeLost = nPower;
		if (pTarget->TransferShield(HitByMagic() != 0, m_pOwner, nPower))
		{
		}
		else
		{
			if (pXpUser)
				CountMonsterKill(pTarget, nPower, &nKillCount, &nFullKillCount);
			nLifeLost = __min(pTarget->GetLife(), nPower);
			pTarget->AddAttrib(_USERATTRIB_LIFE, -1*nLifeLost, SYNCHRO_TRUE);

			pTarget->BeAttack(HitByMagic() != 0, m_pOwner, nPower, true);
		}
		AwardExpOfLife(pTarget, nLifeLost, false);

		if (!pTarget->IsAlive())
			m_pOwner->Kill(pTarget, GetDieMode());

		IStatus* pStatus = m_pOwner->QueryStatus(STATUS_DMG2LIFE);
		if (pStatus)
		{
			int nLifeGot = MulDiv(nPower, pStatus->GetPower(), 100);
			if (nLifeGot > 0)
				m_pOwner->AddAttrib(_USERATTRIB_LIFE, nLifeGot, SYNCHRO_TRUE);
		}

		SendXpKillCount(pXpUser, nKillCount, nFullKillCount);
	}

	return true;
}

bool CMagic::ProcessRandomTrans()
{
	CHECKF(m_pMagic);

	m_setTargetLocked.clear();
	int nWidth = GetPower() * 2 + 1;

	for(int i = 0; i < RANDOMTRANS_TRY_TIMES; i++)
	{
		int x = (int)m_pOwner->GetPosX()+nWidth/2-::RandGet(nWidth);
		int y = (int)m_pOwner->GetPosY()+nWidth/2-::RandGet(nWidth);
		if(m_pOwner->GetMap()->IsStandEnable(x, y))
		{
			CMsgMagicEffect	msg;
			IF_OK(msg.CreateByPos(m_pOwner->GetID(), m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), x, y, m_pOwner->GetDir()))
				m_pOwner->BroadcastRoomMsg(&msg, INCLUDE_SELF);

			m_pOwner->ProcessOnMove(MOVEMODE_TRANS);
			m_pOwner->TransPos(x, y);
			m_pOwner->Synchro();

			return true;
		}
	}

	m_pOwner->SendSysMsg(STR_MAGIC_FAILED);
	return false;
}

bool CMagic::ProcessDispatchXP()
{
	CHECKF(m_pMagic);

	m_setTargetLocked.clear();
	vector<CUser*>	setUser;
	vector<int>		setPower;
	CTeam* pTeam = m_pOwner->GetTeam();
	if(pTeam)
	{
		MSGBUF	szMsg;
		sprintf(szMsg, STR_DISPATCHXP_s, m_pOwner->GetName());
		for(int i = 0; i < pTeam->GetMemberAmount(); i++)
		{
			OBJID idUser = pTeam->GetMemberByIndex(i);
			IRole* pRole = m_pOwner->FindAroundRole(idUser);
			CUser* pUser = NULL;
			if (pRole)
				pRole->QueryObj(OBJ_USER, IPP_OF(pUser));
			if(idUser != ID_NONE && pUser && pUser->IsAlive() && pUser->GetID() != m_pOwner->GetID())
			{
				pUser->AddXp(DISPATCHXP_NUMBER);
				setUser.push_back(pUser);
				setPower.push_back(DISPATCHXP_NUMBER);
				pUser->SendSysMsg(szMsg);
			}
		}
	}

	CMsgMagicEffect	msg;
	IF_OK(msg.CreateByPos(m_pOwner->GetID(), m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), m_pos.x, m_pos.y, m_pOwner->GetDir()))
	{
		for(int i = 0; i < setUser.size(); i++)
			msg.AppendRole(setUser[i], setPower[i]);
		m_pOwner->BroadcastRoomMsg(&msg, INCLUDE_SELF);
	}

	return true;
}

bool CMagic::ProcessCollideFail(int x, int y, int nDir)
{
	m_setTargetLocked.clear();
	int nTargetX	= m_pos.x+_DELTA_X[nDir];
	int nTargetY	= m_pos.y+_DELTA_Y[nDir];
	int	nPower		= 0;
	OBJID	idTarget	= ID_NONE;

	IF_NOT(m_pOwner->GetMap()->IsStandEnable(nTargetX, nTargetY))
	{
		m_pOwner->SendSysMsg(STR_INVALID_MSG);
		CUser* pUser = NULL;
		if (m_pOwner->QueryObj(OBJ_USER, IPP_OF(pUser)))
			UserManager()->KickOutSocket(pUser->GetSocketID(), "COLLIDE coord!");
		return false;
	}

	CMsgInteract msg;
	IF_OK (msg.Create(INTERACT_BUMP, m_pOwner->GetID(), idTarget, nTargetX, nTargetY, nDir*0x01000000+nPower))
		m_pOwner->BroadcastRoomMsg(&msg, INCLUDE_SELF);

	{
		m_pOwner->ProcessOnMove(MOVEMODE_COLLIDE);
		m_pOwner->MoveToward(nDir, true);
	}

	return true;
}

bool CMagic::ProcessCollide()
{
	CHECKF(m_pMagic);
	CHECKF(m_pOwner);

	m_setTargetLocked.clear();
	IF_NOT(m_pOwner->SynPosition(m_pos.x, m_pos.y))
	{
		CUser* pUser = NULL;
		if (m_pOwner->QueryObj(OBJ_USER, IPP_OF(pUser)))
			UserManager()->KickOutSocket(pUser->GetSocketID(), "ProcessCollide SynPosition");
		return false;
	}

	int nDir		= m_nData;
	int nTargetX	= m_pos.x+_DELTA_X[nDir];
	int nTargetY	= m_pos.y+_DELTA_Y[nDir];

	IF_NOT(m_pOwner->GetMap()->IsStandEnable(nTargetX, nTargetY))
	{
		m_pOwner->SendSysMsg(STR_INVALID_MSG);
		CUser* pUser = NULL;
		if (m_pOwner->QueryObj(OBJ_USER, IPP_OF(pUser)))
			UserManager()->KickOutSocket(pUser->GetSocketID(), "COLLIDE coord!");
		return false;
	}
	bool bSuc = true;
	IRole* pTarget = m_pOwner->GetMap()->QueryRole(nTargetX, nTargetY, ID_NONE);
	if(pTarget)
		pTarget = pTarget->QuerySelfRole();
	if(!pTarget || !pTarget->IsAlive())
		bSuc = false;

	if (!pTarget || this->IsImmunity(pTarget, 0))
		bSuc = false;

	int	nPower	= 0;
	bool bBackEnable = false;
	OBJID idTarget = ID_NONE;

	CNpc* pNpc = NULL;
	if (pTarget)
	{
		pTarget->QueryObj(OBJ_NPC, IPP_OF(pNpc));

		if (bSuc)
		{
			bBackEnable	= pTarget->GetMap()->IsStandEnable(nTargetX+_DELTA_X[nDir], nTargetY+_DELTA_Y[nDir]);
			if(pNpc)
				bBackEnable = false;

			if (!bBackEnable)
				nDir = MAX_DIRSIZE;

			if (HitByWeapon())
			{
				DAMAGE_INFO dmgInfo = { 0 };
				int nAdjustDef = 0;
				int nAdjustAtk = GetPower();
				nPower += CBattleSystem::CalcPower(GetDmgInfo(&dmgInfo), m_pOwner, pTarget, &nAdjustAtk, &nAdjustDef, false);

				if(bBackEnable || pNpc)
					nPower	= MulDiv(nPower, COLLIDE_POWER_PERCENT, 100);
				else
					nPower	= m_pOwner->AdjustData(nPower, GetPower(), 0);
			}

			if(!(m_pOwner->GetMap()->GetType() & 0x8000) && !m_pOwner->GetMap()->IsInRegionType(0x2000, m_pOwner->GetPosX(), m_pOwner->GetPosY()) && !(m_pOwner->GetMap()->GetType() & 0x200))
				m_pOwner->AddEquipmentDurability(ITEMPOSITION_WEAPONL, -1*COLLIDE_SHIELD_DURABILITY);
		}

		idTarget = pTarget->GetID();
	}

	CMsgInteract msg;
	DWORD dwData = nDir*0x01000000+nPower;
	if (!bBackEnable)
		dwData += 1*0x10000000;

	IF_OK (msg.Create(INTERACT_BUMP, m_pOwner->GetID(), idTarget, nTargetX, nTargetY, dwData))
		m_pOwner->BroadcastRoomMsg(&msg, INCLUDE_SELF);

	if (m_pOwner->IsPM())
	{
		CUser* pUser = NULL;
		if (m_pOwner->QueryObj(OBJ_USER, IPP_OF(pUser)))
			pUser->SendSysMsg(_TXTATR_NORMAL, "bump move:(%u, %u)->(%u, %u)",
								pUser->GetPosX(), pUser->GetPosY(),
								nTargetX, nTargetY);
	}

	if (bBackEnable)
	{
		m_pOwner->ProcessOnMove(MOVEMODE_COLLIDE);
		m_pOwner->MoveToward(nDir, true);
	}

	if (pTarget && bBackEnable && bSuc)
	{
		pTarget->ProcessOnMove(MOVEMODE_COLLIDE);
		pTarget->MoveToward(nDir, true);

		CUser* pTargetUser;
		if(pTarget->QueryObj(OBJ_USER, IPP_OF(pTargetUser)))
		{
			pTargetUser->SetSynchro(false);
		}
	}

	if(pTarget)
		CheckCrime(pTarget);

	if (nPower && pTarget)
	{
		int nKillCount = 0, nFullKillCount = 0;
		CUser* pXpUser = GetXpFullUser(m_pOwner);
		int nLifeLost = nPower;
		if (pTarget->TransferShield(HitByMagic() != 0, m_pOwner, nPower))
		{
		}
		else
		{
			if (pXpUser)
				CountMonsterKill(pTarget, nPower, &nKillCount, &nFullKillCount);
			nLifeLost = __min(pTarget->GetLife(), nPower);
			pTarget->AddAttrib(_USERATTRIB_LIFE, -1*nLifeLost, SYNCHRO_TRUE);

			pTarget->BeAttack(HitByMagic() != 0, m_pOwner, nPower, true);
		}

		AwardExpOfLife(pTarget, nLifeLost, false);

		if (!pTarget->IsAlive())
			m_pOwner->Kill(pTarget, GetDieMode());

		IStatus* pStatus = m_pOwner->QueryStatus(STATUS_DMG2LIFE);
		if (pStatus)
		{
			int nLifeGot = MulDiv(nPower, pStatus->GetPower(), 100);
			if (nLifeGot > 0)
				m_pOwner->AddAttrib(_USERATTRIB_LIFE, nLifeGot, SYNCHRO_TRUE);
		}

		SendXpKillCount(pXpUser, nKillCount, nFullKillCount);
	}

	return true;
}

bool CMagic::ProcessSerialCut()
{
	CHECKF(m_pMagic);

	m_setTargetLocked.clear();
	POINT pos;
	pos.x	= m_pos.x;
	pos.y	= m_pos.y;

	int	nRange	= 1;

	int	nSize		= nRange*2 + 1;
	int	nBufSize	= nSize * nSize;
	vector<IRole*>	setRole;
	vector<int>		setPower;

	int nAdjustAtk = GetPower();
	for(int i = 0; i < MAX_SERIALCUTSIZE; i++)
	{
		MAPTHING_SET	setTarget;
		m_pOwner->GetMap()->CollectMapThing(setTarget, pos, nRange, OBJ_USER|OBJ_MONSTER|OBJ_EUDEMON|OBJ_NPC);
		IRole* pTarget = NULL;
		for(int j = 0; j < setTarget.size(); j++)
		{
			int idx = j;
			ASSERT(idx>=0 && idx<setTarget.size());
			if(setTarget[idx])
			{
				IRole* pRole = NULL;
				if(setTarget[idx]->QueryRole(IPP_OF(pRole)) && pRole->IsAlive() && !IsImmunity(pRole, 0))
				{
					DAMAGE_INFO dmgInfo = { 0 };
					int nAdjust = nAdjustAtk;
					int nAdjustDef = 0;
					int	nPower = CBattleSystem::CalcPower(GetDmgInfo(&dmgInfo), m_pOwner, pRole, &nAdjust, &nAdjustDef, false);
					{
						setRole.push_back(pRole);
						setPower.push_back(nPower);

						if(nPower >= pRole->GetLife())
							pTarget = pRole;
						break;
					}
				}
			}
		}
		if(!pTarget)
			break;
		pos.x = pTarget->GetPosX();
		pos.y = pTarget->GetPosY();
	}
	CMsgMagicEffect	msg;
	IF_OK(msg.CreateByPos(m_pOwner->GetID(), m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), pos.x, pos.y, m_pOwner->GetDir()))
	{
		for(int i = 0; i < setRole.size(); i++)
			msg.AppendRole(setRole[i], setPower[i]);
		m_pOwner->BroadcastRoomMsg(&msg, INCLUDE_SELF);
	}

	int nKillCount = 0, nFullKillCount = 0;
	CUser* pXpUser = GetXpFullUser(m_pOwner);
	int nPowerSum = 0;
	for (int i = 0; i < setRole.size(); i++)
	{
		nPowerSum += setPower[i];
		int nLifeLost = setPower[i];
		if (setPower[i] && setRole[i]->TransferShield(HitByMagic() != 0, m_pOwner, setPower[i]))
		{
		}
		else
		{
			if (pXpUser)
				CountMonsterKill(setRole[i], setPower[i], &nKillCount, &nFullKillCount);
			nLifeLost = __min(setRole[i]->GetLife(), setPower[i]);
			setRole[i]->AddAttrib(_USERATTRIB_LIFE, -1*nLifeLost, SYNCHRO_TRUE);

			setRole[i]->BeAttack(HitByMagic() != 0, m_pOwner, setPower[i], true);
		}

		AwardExpOfLife(setRole[i], nLifeLost, false);

		if(!setRole[i]->IsAlive())
			m_pOwner->Kill(setRole[i], GetDieMode());
	}

	IStatus* pStatus = m_pOwner->QueryStatus(STATUS_DMG2LIFE);
	if (pStatus)
	{
		int nLifeGot = MulDiv(nPowerSum, pStatus->GetPower(), 100);
		if (nLifeGot > 0)
			m_pOwner->AddAttrib(_USERATTRIB_LIFE, nLifeGot, SYNCHRO_TRUE);
	}
	SendXpKillCount(pXpUser, nKillCount, nFullKillCount);

	return true;
}

bool CMagic::ProcessCallTeamMember()
{
	CHECKF(m_pMagic);

	m_setTargetLocked.clear();
	CTeam* pTeam = m_pOwner->GetTeam();
	if(!pTeam)
		return false;
	if (!m_pOwner->GetMap())
		return false;

	CMsgMagicEffect	msg;
	IF_OK(msg.Create(m_pOwner->GetID(), m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), m_pOwner->GetID(), 0, m_pOwner->GetDir()))
		m_pOwner->BroadcastRoomMsg(&msg, INCLUDE_SELF);

	for(int i = 0; i < pTeam->GetMemberAmount(); i++)
	{
		OBJID idTarget = pTeam->GetMemberByIndex(i);
		if(idTarget != ID_NONE && idTarget != m_pOwner->GetID())
		{
			CUser* pTarget = UserManager()->GetUser(idTarget);
			if(pTarget)
			{
				if (!pTarget->IsAlive())
					return false;

				pTarget->FlyMap(m_pOwner->GetMap()->GetID(), m_pOwner->GetPosX(), m_pOwner->GetPosY());
			}
			else
				MapGroup(PID)->QueryIntraMsg()->ChangeTeam(CHANGETEAM_FLY, m_pOwner->GetMap()->GetID(), idTarget, MAKELONG(m_pOwner->GetPosX(), m_pOwner->GetPosY()));
		}
	}

	return true;
}

bool CMagic::ProcessRecordTransSpell()
{
	CHECKF(m_pMagic);

	m_setTargetLocked.clear();
	CMsgMagicEffect	msg;
	IF_OK(msg.Create(m_pOwner->GetID(), m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), m_idTarget, 0, m_pOwner->GetDir()))
		m_pOwner->BroadcastRoomMsg(&msg, INCLUDE_SELF);

	CItem* pItem = m_pOwner->FindSpaceTransSpell();
	if(pItem)
	{
		OBJID idMap = ID_NONE;
		if (m_pOwner->GetMap())
			idMap = m_pOwner->GetMap()->GetID();
		pItem->SetInt(ITEMDATA_DATA, idMap, UPDATE_FALSE);
		pItem->SetInt(ITEMDATA_AMOUNT, m_pOwner->GetPosX(), UPDATE_FALSE);
		pItem->SetInt(ITEMDATA_AMOUNTLIMIT, m_pOwner->GetPosY(), UPDATE_TRUE);

		CMsgItemInfo	msg;
		msg.Create(pItem, ITEMINFO_UPDATE);
		m_pOwner->SendMsg(&msg);
	}

	return true;
}

bool CMagic::ProcessTransform()
{
	CHECKF(m_pMagic);

	m_setTargetLocked.clear();
	CMsgMagicEffect	msg;
	IF_OK(msg.Create(m_pOwner->GetID(), m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), m_idTarget, 0, m_pOwner->GetDir()))
		m_pOwner->BroadcastRoomMsg(&msg, INCLUDE_SELF);

	m_pOwner->Transform(m_pMagic->GetInt(MAGICDATA_POWER), m_pMagic->GetApplyMS(), true);

	return true;
}

bool CMagic::ProcessAddMana()
{
	CHECKF(m_pMagic);

	m_setTargetLocked.clear();
	int	nAddMana = GetPower();
	nAddMana = ::CutOverflow(nAddMana, (int)m_pOwner->GetMaxMana()-(int)m_pOwner->GetMana());

	CMsgMagicEffect	msg;
	IF_OK(msg.Create(m_pOwner->GetID(), m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), m_pOwner->GetID(), nAddMana, m_pOwner->GetDir()))
		m_pOwner->BroadcastRoomMsg(&msg, INCLUDE_SELF);

	int nExp = m_pOwner->GetMaxMana() - m_pOwner->GetMana();
	m_pOwner->AddAttrib(_USERATTRIB_MANA, nAddMana, SYNCHRO_TRUE);

	return true;
}

bool CMagic::ProcessLayTrap()
{
	CHECKF(m_pMagic);

	m_setTargetLocked.clear();
	int	nTrapType = m_pMagic->GetInt(MAGICDATA_POWER);
	CTrapTypeData* pType = TrapTypeSet()->GetObj(nTrapType);
	CHECKF(pType);
	int nKind = pType->GetInt(TRAPTYPEDATA_SORT);
	if (nKind == 12 && m_pMagic->GetInt(MAGICDATA_MAGIC1) <= m_setOwnTrap.size())
	{
		if (m_pOwner)
			m_pOwner->SendSysMsg("You have reached the trap limit; unable to place a new lure trap for now.");
		return false;
	}

	CMsgMagicEffect	msg;
	IF_OK(msg.Create(m_pOwner->GetID(), m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), m_pOwner->GetID(), 0, m_pOwner->GetDir()))
		m_pOwner->BroadcastRoomMsg(&msg, INCLUDE_SELF);

	int nCostDir	= abs(m_pOwner->GetPosX() - m_pos.x) < abs(m_pOwner->GetPosY() - m_pos.y) ? 0 : 2;

	TRAP_INFO	info = { 0 };
	info.id				= ID_NONE;
	info.idMap			= ID_NONE;
	if (m_pOwner->GetMap())
		info.idMap	= m_pOwner->GetMap()->GetID();
	info.idOwner		= m_pOwner->GetID();
	info.usLook			= (nCostDir + 4) % MAX_DIRSIZE;
	info.usPosX			= m_pos.x;
	info.usPosY			= m_pos.y;
	info.usType			= nTrapType;
	info.dwPart4			= m_pMagic->GetInt(MAGICDATA_STEP);
	CUser* pUser = NULL;
	if (m_pOwner->QueryObj(OBJ_USER, IPP_OF(pUser)))
	{
		CMapTrap* pTrap	= CMapTrap::CreateNew(m_idProcess, &info, pUser);
		if(pTrap)
		{
			RoleManager()->QuerySet()->AddObj(pTrap->QueryRole());

			if (nKind == 12)
				AddOwnTrap(pTrap->GetID());
			if (pTrap->IsTeamSort() && m_pOwner->GetTeam())
			{
				CMsgMapItem msgTrap;
				if (msgTrap.Create(MSGMAPITEM_TRAP_CREATE, pTrap))
					m_pOwner->GetTeam()->BroadcastTeamMsg(&msgTrap, NULL);
			}
			if (nKind == 13)
			{
				pTrap->QueryRole()->AttachStatus(104, m_pMagic->GetInt(MAGICDATA_MAGIC1), pTrap->GetLifePeriod(), 1, 0, 0, 0);
				pTrap->SetBlastRange(m_pMagic->GetInt(MAGICDATA_MAGIC2));
			}
		}
	}

	return true;
}

bool CMagic::ProcessCallPet()
{
	CHECKF(m_pMagic);
	CUser* pUser = NULL;
	if (!m_pOwner->QueryObj(OBJ_USER, IPP_OF(pUser)))
		return false;

	m_setTargetLocked.clear();
	CMsgMagicEffect	msg;
	IF_OK(msg.CreateByPos(m_pOwner->GetID(), m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), m_pos.x, m_pos.y, m_pOwner->GetDir()))
		m_pOwner->BroadcastRoomMsg(&msg, INCLUDE_SELF);

	pUser->CallPet(GetPower(), m_pos.x, m_pos.y, m_pMagic->GetInt(MAGICDATA_STEP));

	return true;
}

bool CMagic::ProcessDecLife()
{
	CHECKF(m_pMagic);

	m_setTargetLocked.clear();
	IRole* pTarget = m_pOwner->FindAroundRole(m_idTarget);
	if(!pTarget)
		return false;
	pTarget = pTarget->QuerySelfRole();
	if(!pTarget || !pTarget->IsAlive())
		return false;

	if (this->IsImmunity(pTarget, 0))
		return false;

	int	nPower	= ::CutTrail(0, CRole::AdjustDataEx(pTarget->GetLife(), GetPower()));

	CMsgMagicEffect	msg;
	IF_OK(msg.Create(m_pOwner->GetID(), m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), m_idTarget, nPower, m_pOwner->GetDir()))
		m_pOwner->BroadcastRoomMsg(&msg, INCLUDE_SELF);

	CheckCrime(pTarget);

	if (nPower)
	{
		int nKillCount = 0, nFullKillCount = 0;
		CUser* pXpUser = GetXpFullUser(m_pOwner);
		int nLifeLost = nPower;
		if (pTarget->TransferShield(HitByMagic() != 0, m_pOwner, nPower))
		{
		}
		else
		{
			if (pXpUser)
				CountMonsterKill(pTarget, nPower, &nKillCount, &nFullKillCount);
			nLifeLost = __min(pTarget->GetLife(), nPower);
			pTarget->AddAttrib(_USERATTRIB_LIFE, -1*nLifeLost, SYNCHRO_TRUE);

			pTarget->BeAttack(HitByMagic() != 0, m_pOwner, nPower, true);
		}
		AwardExpOfLife(pTarget, nLifeLost, false);

		if (!pTarget->IsAlive())
			m_pOwner->Kill(pTarget, GetDieMode());

		IStatus* pStatus = m_pOwner->QueryStatus(STATUS_DMG2LIFE);
		if (pStatus)
		{
			int nLifeGot = MulDiv(nPower, pStatus->GetPower(), 100);
			if (nLifeGot > 0)
				m_pOwner->AddAttrib(_USERATTRIB_LIFE, nLifeGot, SYNCHRO_TRUE);
		}

		SendXpKillCount(pXpUser, nKillCount, nFullKillCount);
	}

	return true;
}

bool CMagic::ProcessGroundSting()
{
	CHECKF(m_pMagic);

	vector<IRole*>	setRole;
	vector<int>		setPower;
	POINT	pos;

	int	nCount = ::CutOverflow(4, m_pMagic->GetInt(MAGICDATA_LEVEL) + 2);

	int nPowerSum = 0;
	for (int k=0; k<m_nApplyTimes; k++)
	{
		int nKillCount = 0, nFullKillCount = 0;
		CUser* pXpUser = GetXpFullUser(m_pOwner);
		{
			m_setTargetLocked.clear();
			setRole.clear();
			setPower.clear();

			if(m_pMagic->GetInt(MAGICDATA_GROUND))
			{
				pos.x		= m_pos.x;
				pos.y		= m_pos.y;
			}
			else
			{
				IRole* pTarget = m_pOwner->FindAroundRole(m_idTarget);
				if(!pTarget || !pTarget->IsAlive())
					return false;

				pos.x		= pTarget->GetPosX();
				pos.y		= pTarget->GetPosY();
			}

			switch(nCount)
			{
			case 2:
				if(::RandGet(2) == 0)
				{
					AddRoleAt(setRole, pos.x-1, pos.y);
					AddRoleAt(setRole, pos.x+1, pos.y);
				}
				else
				{
					AddRoleAt(setRole, pos.x, pos.y-1);
					AddRoleAt(setRole, pos.x, pos.y+1);
				}
				break;

			case 3:
				{
					int nRand = ::RandGet(4);
					if(nRand != 0)
						AddRoleAt(setRole, pos.x-1, pos.y);
					if(nRand != 1)
						AddRoleAt(setRole, pos.x+1, pos.y);
					if(nRand != 2)
						AddRoleAt(setRole, pos.x, pos.y-1);
					if(nRand != 3)
						AddRoleAt(setRole, pos.x, pos.y+1);
				}
				break;

			case 4:
				{
					AddRoleAt(setRole, pos.x-1, pos.y);
					AddRoleAt(setRole, pos.x+1, pos.y);
					AddRoleAt(setRole, pos.x, pos.y-1);
					AddRoleAt(setRole, pos.x, pos.y+1);
				}
				break;
			}
		}

		if (m_pMagic->GetSTrackAmount() > 0)
			LockTarget(true);

		int nPower = GetPower(k);
		CMsgMagicEffect	msg;
		IF_OK(msg.CreateByPos(m_pOwner->GetID(), m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), pos.x, pos.y, m_pOwner->GetDir()))
		{
			for(int i = 0; i < setRole.size(); i++)
			{
				IRole* pRole = setRole[i];
				if (pRole && pRole->IsAlive())
				{
					DAMAGE_INFO dmgInfo = { 0 };
					int nRolePower = CBattleSystem::CalcPowerCached(GetDmgInfo(&dmgInfo), m_pOwner, pRole, nPower, 0, false);
					setPower.push_back(nRolePower);
					msg.AppendRole(pRole, nRolePower);
				}
				else
					setPower.push_back(0);
			}
			m_pOwner->BroadcastRoomMsg(&msg, INCLUDE_SELF);
		}
		CBattleSystem::ResetPowerCache();

		CheckCrime(&setRole);

		for (int i = 0; i < setRole.size(); i++)
		{
			if (!setRole[i]->IsAlive())
				continue;

			nPowerSum += setPower[i];
			int nLifeLost = setPower[i];
			if (setPower[i] && setRole[i]->TransferShield(HitByMagic() != 0, m_pOwner, setPower[i]))
			{
			}
			else
			{
				if (pXpUser)
					CountMonsterKill(setRole[i], setPower[i], &nKillCount, &nFullKillCount);
				nLifeLost = __min(setRole[i]->GetLife(), setPower[i]);
				setRole[i]->AddAttrib(_USERATTRIB_LIFE, -1*nLifeLost, SYNCHRO_TRUE);

				setRole[i]->BeAttack(HitByMagic() != 0, m_pOwner, setPower[i], true);
			}
			AwardExpOfLife(setRole[i], nLifeLost, false);
		}

		if (m_pMagic->GetSTrackAmount() > 0)
			AdjustPosByTrack(k, false, false);

		for (int i = 0; i < setRole.size(); i++)
		{
			if(!setRole[i]->IsAlive())
				m_pOwner->Kill(setRole[i], GetDieMode());
		}

		SendXpKillCount(pXpUser, nKillCount, nFullKillCount);
	}

	IStatus* pStatus = m_pOwner->QueryStatus(STATUS_DMG2LIFE);
	if (pStatus)
	{
		int nLifeGot = MulDiv(nPowerSum, pStatus->GetPower(), 100);
		if (nLifeGot > 0)
			m_pOwner->AddAttrib(_USERATTRIB_LIFE, nLifeGot, SYNCHRO_TRUE);
	}

	return true;
}

bool CMagic::ProcessRebornAll()
{
	CHECKF(m_pMagic);

	m_setTargetLocked.clear();
	IRole* pRole = m_pOwner->FindAroundRole(m_idTarget);
	if (!pRole || pRole->IsAlive())
		return false;
	CUser* pUser = NULL;
	if (!m_pOwner->QueryObj(OBJ_USER, IPP_OF(pUser)) || !pUser->IsAlive())
		return false;
	CUser* pRoleUser = pRole->QueryOwnerUser();
	if (!pRoleUser)
		return false;
	if (m_pOwner->GetDistance(pRole->GetPosX(), pRole->GetPosY()) > m_pMagic->GetInt(MAGICDATA_DISTANCE))
		return false;

	CEudemonOfficial* pOfficial = pUser->QueryEudemonOfficial();
	if (!pOfficial || !pOfficial->IsRankEnable(10))
		return false;

	if (pRole->IsObjType(OBJ_USER))
		pRoleUser->RebornByLife(MulDiv(::CutTrail(0, CRole::AdjustDataEx(pRoleUser->GetMaxLife(1), GetPower())), pOfficial->GetPart39() + 1000, 1000));

	int nAmount = pRoleUser->GetEudemonAmount();
	for (int i = 0; i < nAmount; i++)
	{
		CEudemon* pEudemon = pRoleUser->GetEudemonByIndex(i);
		if (pEudemon && !pEudemon->IsAlive())
		{
			int nLife = MulDiv(::CutTrail(0, CRole::AdjustDataEx(pEudemon->GetMaxLife(1), GetPower())), pOfficial->GetPart39() + 1000, 1000);
			pEudemon->Reborn(false);
			pEudemon->AddAttrib(_USERATTRIB_LIFE, nLife, SYNCHRO_TRUE);
		}
	}

	CMsgMagicEffect	msg;
	IF_OK(msg.Create(m_pOwner->GetID(), m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), pRole->GetID(), 1, m_pOwner->GetDir()))
		m_pOwner->BroadcastRoomMsg(&msg, INCLUDE_SELF);

	int nToSec	= m_pMagic->GetInt(MAGICDATA_DELAY)/1000 + pOfficial->GetPart48();
	char szMagicType[32];
	sprintf(szMagicType, "%d", m_pMagic->GetInt(MAGICDATA_SORT));
	CMsgName msgDelay;
	IF_OK(msgDelay.Create(NAMEACT_GET_MAGIC_REMAIN_DELAY_SEC, szMagicType, nToSec))
		pUser->SendMsg(&msgDelay);
	VariableSet()->SetCoolDown(pUser->GetID(), 11, ::TimeGet(TIME_SECOND) + nToSec);
	return true;
}

bool CMagic::ProcessReborn()
{
	CHECKF (m_pMagic);

	m_setTargetLocked.clear();
	IRole* pRole = m_pOwner->FindAroundRole(m_idTarget);
	if(!pRole || pRole->IsAlive())
		return false;

	CUser* pUser = NULL;
	if (!m_pOwner->QueryObj(OBJ_USER, IPP_OF(pUser)) || !pUser->IsAlive())
		return false;

	CUser* pTarget = NULL;
	pRole->QueryObj(OBJ_USER, IPP_OF(pTarget));
	CEudemon* pEudemon = NULL;
	if (!pTarget && !pRole->QueryObj(OBJ_EUDEMON, IPP_OF(pEudemon)))
		return false;

	if(m_pOwner->GetDistance(pRole->GetPosX(), pRole->GetPosY()) > m_pMagic->GetInt(MAGICDATA_DISTANCE))
		return false;

	CEudemonOfficial* pOfficial = pUser->QueryEudemonOfficial();
	if (!pOfficial || !pOfficial->IsRankEnable(10))
		return false;

	int	nPower	= MulDiv(::CutTrail(0, CRole::AdjustDataEx(pRole->GetMaxLife(1), GetPower())), pOfficial->GetPart47() + 1000, 1000);

	int nToSec	= m_pMagic->GetInt(MAGICDATA_DELAY)/1000 + pOfficial->GetPart14();
	char szMagicType[32];
	sprintf(szMagicType, "%d", m_pMagic->GetInt(MAGICDATA_SORT));
	CMsgName msgDelay;
	IF_OK(msgDelay.Create(NAMEACT_GET_MAGIC_REMAIN_DELAY_SEC, szMagicType, nToSec))
		pUser->SendMsg(&msgDelay);
	VariableSet()->SetCoolDown(pUser->GetID(), 10, ::TimeGet(TIME_SECOND) + nToSec);
	CMsgMagicEffect	msg;
	IF_OK(msg.Create(m_pOwner->GetID(), m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), pRole->GetID(), 1, m_pOwner->GetDir()))
		m_pOwner->BroadcastRoomMsg(&msg, INCLUDE_SELF);

	if (pTarget)
		return pTarget->RebornByLife(nPower);
	if (pEudemon)
	{
		pEudemon->Reborn(false);
		pEudemon->AddAttrib(_USERATTRIB_LIFE, nPower, SYNCHRO_TRUE);
		return true;
	}
	return false;
}

bool CMagic::ProcessSorbSoul()
{
	CHECKF (m_pMagic);
	m_setTargetLocked.clear();
	IRole* pRole = m_pOwner->FindAroundRole(m_idTarget);
	if (!pRole || pRole->IsAlive() || !pRole->IsMonster())
		return false;

	int nPower = GetPower();

	CMsgMagicEffect	msg;
	IF_OK(msg.Create(m_pOwner->GetID(), m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), m_idTarget, nPower, m_pOwner->GetDir()))
		m_pOwner->BroadcastRoomMsg(&msg, INCLUDE_SELF);

	CMonster* pMonster = NULL;
	if (pRole->QueryObj(OBJ_MONSTER, IPP_OF(pMonster))
		&& (pMonster->GetMaskData() & MASK_DISABLE_SORB_SOUL) == 0)
	{
		pMonster->SetMaskData(MASK_DISABLE_SORB_SOUL);
		pMonster->DelMonster(true);
		pMonster->SetStatus(STATUS_DISAPPEARING);

		m_pOwner->AddAttrib(_USERATTRIB_MANA, nPower, SYNCHRO_TRUE);
	}

	return true;
}

bool CMagic::ProcessSteal()
{
	CHECKF(m_pMagic);
	CHECKF(m_pOwner);

	IRole* pTarget = m_pOwner->FindAroundRole(m_idTarget);
	if(!pTarget || !pTarget->IsAlive())
		return false;

	CUser* pTargetUser = NULL;
	if (!pTarget->QueryObj(OBJ_USER, IPP_OF(pTargetUser)))
		return false;

	m_setTargetLocked.clear();
	int	nPower = GetPower();

	CMsgMagicEffect	msg;
	IF_OK(msg.Create(m_pOwner->GetID(), m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), m_idTarget, nPower, m_pOwner->GetDir()))
		m_pOwner->BroadcastRoomMsg(&msg, INCLUDE_SELF);

	CheckCrime(pTarget);

	if (nPower)
	{
		CItem* pItem = pTargetUser->GetItemByType(GHOST_GEM_AVOID_STEAL);
		if (pItem)
		{
			pTargetUser->SendSysMsg(STR_AUTO_USE_ANTISTEAL, pItem->GetStr(ITEMDATA_NAME));
			pTargetUser->SendSysMsg(STR_AVOID_STEAL, m_pOwner->GetName());
			pTargetUser->EraseItem(pItem->GetID(), true, true);
			return false;
		}
		else
		{
			IUserPackage* pPackage = pTargetUser->QueryPackage();
			if (pPackage)
			{
				int nStealNum = __min(nPower, pPackage->GetAmount());
				for (int i=0; i<nStealNum; i++)
				{
					OBJID idItem = pPackage->RandGetItem();
					CItem* pItem = pTargetUser->PopItem(idItem, true, true);
					if (pItem)
					{
						pTargetUser->SendSysMsg(STR_STOLEN, m_pOwner->GetName(), pItem->GetStr(ITEMDATA_NAME));
						if (!m_pOwner->AddItem(pItem, true))
						{
							pItem->DeleteRecord();
							pItem->ReleaseByOwner();
						}
					}
				}
			}
		}
	}

	return true;
}

bool CMagic::ProcessBlastThunder()
{
	CHECKF(m_pMagic);
	CHECKF(m_pOwner);

	vector<IRole*>		setRole;
	vector<int>			setPower;

	POINT	pos;

	m_setTargetLocked.clear();
	IRole* pTarget = m_pOwner->FindAroundRole(m_idTarget);
	if(!pTarget || !pTarget->IsAlive())
		return false;
	pos.x = m_pOwner->GetPosX();
	pos.y = m_pOwner->GetPosY();

	int nDistance = GetMgcAtkDistance(m_pMagic);
	while (pTarget)
	{
		pTarget = pTarget->QuerySelfRole();
		if (m_pOwner->GetDistance(pos.x, pos.y) > nDistance
			|| !pTarget->IsAlive()
			|| IsImmunity(pTarget, 0))
		{
			break;
		}
		setRole.push_back(pTarget);
		pTarget = NULL;

		int nDirX = ::RandGet(MAX_DIRSIZE);
		int nDirY = ::RandGet(MAX_DIRSIZE);
		POINT pt = {pos.x, pos.y};
		for (int i=0; i<nDistance; i++)
		{
			pt.x += _DELTA_X[nDirX];
			pt.y += _DELTA_Y[nDirY];
			IRole* pRole = m_pOwner->GetMap()->QueryRoleByPos(pt.x, pt.y);
			if (pRole)
				pRole = pRole->QuerySelfRole();
			if (pRole && pRole->IsAlive() && !IsImmunity(pRole, 0)
				&& m_pOwner->FindAroundRole(pRole->GetID()))
			{
				bool bInTargetSet = false;
				for (int k=0; k<setRole.size(); k++)
				{
					if (setRole[k] && setRole[k]->GetID() == pRole->GetID())
					{
						bInTargetSet = true;
						break;
					}
				}
				if (!bInTargetSet)
					pTarget = pRole;
			}
		}
	}

	int nPower = GetPower();
	CMsgMagicEffect	msg;
	IF_OK(msg.CreateByPos(m_pOwner->GetID(), m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), m_pOwner->GetPosX(), m_pOwner->GetPosY(), m_pOwner->GetDir()))
	{
		for(int i = 0; i < setRole.size(); i++)
		{
			IRole* pRole = setRole[i];
			if (pRole && pRole->IsAlive())
			{
				DAMAGE_INFO dmgInfo = { 0 };
				int nRolePower = CBattleSystem::CalcPowerCached(GetDmgInfo(&dmgInfo), m_pOwner, pRole, nPower, 0, false);
				setPower.push_back(nRolePower);
				msg.AppendRole(pRole, nRolePower);
			}
			else
				setPower.push_back(0);
		}
		m_pOwner->BroadcastRoomMsg(&msg, INCLUDE_SELF);
	}
	CBattleSystem::ResetPowerCache();

	CheckCrime(&setRole);

	int nKillCount = 0, nFullKillCount = 0;
	CUser* pXpUser = GetXpFullUser(m_pOwner);
	int nPowerSum = 0;
	for (int i = 0; i < setRole.size(); i++)
	{
		if (!setRole[i]->IsAlive())
			continue;

		nPowerSum += setPower[i];
		int nLifeLost = setPower[i];
		if (setPower[i] && setRole[i]->TransferShield(HitByMagic() != 0, m_pOwner, setPower[i]))
		{
		}
		else
		{
			if (pXpUser)
				CountMonsterKill(setRole[i], setPower[i], &nKillCount, &nFullKillCount);
			nLifeLost = __min(setRole[i]->GetLife(), setPower[i]);
			setRole[i]->AddAttrib(_USERATTRIB_LIFE, -1*nLifeLost, SYNCHRO_TRUE);

			setRole[i]->BeAttack(HitByMagic() != 0, m_pOwner, setPower[i], true);
		}
		AwardExpOfLife(setRole[i], nLifeLost, false);
		if(!setRole[i]->IsAlive())
			m_pOwner->Kill(setRole[i], GetDieMode());
	}

	IStatus* pStatus = m_pOwner->QueryStatus(STATUS_DMG2LIFE);
	if (pStatus)
	{
		int nLifeGot = MulDiv(nPowerSum, pStatus->GetPower(), 100);
		if (nLifeGot > 0)
			m_pOwner->AddAttrib(_USERATTRIB_LIFE, nLifeGot, SYNCHRO_TRUE);
	}
	SendXpKillCount(pXpUser, nKillCount, nFullKillCount);

	return true;
}

bool CMagic::CollectTargetSet_Bomb6(ROLE_SET& setRole, POINT& pos)
{
	CHECKF (m_pMagic);

	ROLE_SET		setTarget;
	setRole.clear();

	int nDir	= m_pOwner->GetDir();
	if (m_pMagic->GetInt(MAGICDATA_GROUND))
	{
		pos.x		= m_pOwner->GetPosX();
		pos.y		= m_pOwner->GetPosY();
	}
	else
	{
		IRole* pTarget = m_pOwner->FindAroundRole(m_idTarget);
		if(!pTarget || !pTarget->IsAlive())
			return false;
		pos.x		= pTarget->GetPosX();
		pos.y		= pTarget->GetPosY();
	}

	MAPTHING_SET	setThing;
	m_pOwner->GetMap()->CollectTargetByCircle(setThing, OBJ_USER|OBJ_MONSTER|OBJ_EUDEMON|OBJ_NPC, pos, 6);
	for(int i = 0; i < setThing.size(); i++)
	{
		IRole* pRole = NULL;
		if(setThing[i] && setThing[i]->QueryRole(IPP_OF(pRole)) && pRole->IsAlive() && !IsImmunity(pRole, 0))
			setTarget.push_back(pRole);
	}

	ExpandCombine(setRole, &setTarget, m_pMagic->GetInt(MAGICDATA_ATTACK_COMBINE));
	return !setRole.empty();
}

bool CMagic::CollectTargetSet_Bomb(ROLE_SET& setRole, POINT& pos, int nLockType)
{
	CHECKF (m_pMagic);

	int	nRange	= m_pMagic->GetInt(MAGICDATA_RANGE);

	ROLE_SET		setTarget;

	m_setTargetLocked.clear();
	setRole.clear();

	int nDir	= m_pOwner->GetDir();
	if (m_pMagic->GetInt(MAGICDATA_GROUND))
	{
		pos.x		= m_pOwner->GetPosX();
		pos.y		= m_pOwner->GetPosY();
	}
	else
	{
		IRole* pTarget = m_pOwner->FindAroundRole(m_idTarget);
		if(!pTarget || !pTarget->IsAlive())
			return false;
		pos.x		= pTarget->GetPosX();
		pos.y		= pTarget->GetPosY();
	}

	MAPTHING_SET	setThing;
	m_pOwner->GetMap()->CollectTargetByCircle(setThing, OBJ_USER|OBJ_MONSTER|OBJ_EUDEMON|OBJ_NPC, pos, nRange);
	for(int i = 0; i < setThing.size(); i++)
	{
		IRole* pRole = NULL;
		if(setThing[i] && setThing[i]->QueryRole(IPP_OF(pRole)) && pRole->IsAlive() && !IsImmunity(pRole, 0))
		{
			{
				setTarget.push_back(pRole);
				if ((nLockType == LOCK_ONE && pRole->GetID() == m_idTarget)
					|| nLockType == LOCK_ALL)
				{
					m_setTargetLocked.push_back(pRole->GetID());
				}
			}
		}
	}

	ExpandCombine(setRole, &setTarget, m_pMagic->GetInt(MAGICDATA_ATTACK_COMBINE));
	return true;
}

bool CMagic::CollectTargetSet_Team(ROLE_SET& setRole)
{
	CUser* pUser = NULL;
	CMonster* pMonster = NULL;
	if (m_pOwner->QueryObj(OBJ_MONSTER, IPP_OF(pMonster)))
		pUser = pMonster->QueryOwnerUser();
	else
		m_pOwner->QueryObj(OBJ_USER, IPP_OF(pUser));
	if (!pUser)
		return false;

	int		nRange	= m_pMagic->GetInt(MAGICDATA_RANGE);
	POINT	pos = { m_pOwner->GetPosX(), m_pOwner->GetPosY() };

	vector<CUser*>	setUser;
	setUser.push_back(pUser);

	CTeam* pTeam = pUser->GetTeam();
	if (pTeam)
	{
		for (int i=0; i<pTeam->GetMemberAmount(); i++)
		{
			OBJID idMember = pTeam->GetMemberByIndex(i);
			IRole* pMember = m_pOwner->FindAroundRole(idMember);
			CUser* pMemberUser = NULL;
			if (pMember && pMember->GetID() != pUser->GetID()
				&& pMember->QueryObj(OBJ_USER, IPP_OF(pMemberUser)))
			{
				setUser.push_back(pMemberUser);
			}
		}
	}

	ROLE_SET	setTarget;
	POINT	posThis;
	for (int i=0; i<setUser.size(); i++)
	{
		CUser* pTarget = setUser[i];
		posThis.x = pTarget->GetPosX();
		posThis.y = pTarget->GetPosY();
		if (pTarget->IsAlive() && ::IsInCircle(posThis, pos, nRange))
			setTarget.push_back(pTarget->QueryRole());
		for (int k=0; k<pTarget->GetEudemonAmount(); k++)
		{
			CEudemon* pEudemon = pTarget->GetEudemonByIndex(i);
			if (pEudemon)
			{
				posThis.x = pEudemon->GetPosX();
				posThis.y = pEudemon->GetPosY();
				if (pEudemon->IsAlive() && ::IsInCircle(posThis, pos, nRange))
					setTarget.push_back(pEudemon->QueryRole());
			}
		}
	}

	ExpandCombine(setRole, &setTarget, m_pMagic->GetInt(MAGICDATA_ATTACK_COMBINE));
	return true;
}

bool CMagic::ProcessMultiAttach()
{
	CHECKF (m_pMagic);
	CHECKF (m_pOwner);

	ROLE_SET	setRole;
	POINT		pos;

	if (m_pMagic->GetInt(MAGICDATA_CRIME))
	{
		if (!CollectTargetSet_Bomb(setRole, pos, LOCK_NONE))
			return false;
	}
	else
	{
		pos.x = m_pOwner->GetPosX();
		pos.y = m_pOwner->GetPosY();
		if (!CollectTargetSet_Team(setRole))
			return false;
	}

	int nPower	= GetPower();
	int nSecs	= m_pMagic->GetInt(MAGICDATA_STEP);
	int nTimes	= m_pMagic->GetInt(MAGICDATA_TIMES);
	DWORD nStatus = m_pMagic->GetInt(MAGICDATA_STATUS);
	ASSERT(nPower>0);

	CMsgMagicEffect	msg;
	IF_OK(msg.Create(m_pOwner->GetID(), m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), pos.x, pos.y, m_pOwner->GetDir()))
	{
		for (int i=0; i<setRole.size(); i++)
		{
			IRole* pRole = setRole[i];
			if (pRole && pRole->IsAlive())
			{
				msg.AppendRole(pRole, 0);
			}
		}
		m_pOwner->BroadcastRoomMsg(&msg, INCLUDE_SELF);
	}

	CheckCrime(&setRole);

	for (int i=0; i<setRole.size(); i++)
	{
		IRole* pRole = setRole[i];
		if (!pRole || !pRole->IsAlive())
			continue;

		void* pTemp = NULL;
		if(!pRole->QueryObj(OBJ_USER, IPP_OF(pTemp))
				&& (nStatus == STATUS_REFLECT || nStatus == STATUS_REFLECTMAGIC))
			continue;
		if(nStatus == STATUS_LURKER || nStatus == STATUS_ATKSPEED)
			pRole->DetachWellStatus();

		if (nStatus == STATUS_PELT && pRole->QueryStatus(STATUS_PELT))
			pRole->DetachStatus(nStatus);
		else
		{
			pRole->AttachStatus(nStatus, nPower, nSecs, nTimes, 0, 0, 0);

			CUser* pTargetUser = NULL;
			pRole->QueryObj(OBJ_USER, IPP_OF(pTargetUser));
			if (pTargetUser && nStatus == STATUS_LURKER)
			{
				for (int k = 0; k < pTargetUser->QueryEudemonPackage()->Size(); k++)
				{
					CEudemon* pEudemon = pTargetUser->QueryEudemonPackage()->QueryEudemonByIndex(k);
					if (pEudemon && pEudemon->IsAlive())
					{
						pEudemon->AttachStatus(STATUS_LURKER, nPower, nSecs, nTimes, 0, 0, 0);
						pEudemon->ClrAttackTarget();
					}
				}
				pTargetUser->ClrAttackTarget();
			}
		}

		if(nPower >= 30000)
		{
			int nPowerTimes = (nPower-30000) / 100;
			MSGBUF	szMsg;
			switch (nStatus)
			{
			case	STATUS_DEFENCE1:
			case	STATUS_DEFENCE2:
			case	STATUS_DEFENCE3:
				{
					sprintf(szMsg, STR_DEFENCE_ADD, nSecs, nPowerTimes);
					pRole->SendSysMsg(szMsg, 0);
				}
				break;
			case	STATUS_ATTACK:
				{
					sprintf(szMsg, STR_ATTACK_ADD, nSecs, nPowerTimes);
					pRole->SendSysMsg(szMsg, 0);
				}
				break;
			}
		}
		else
		{
			int nPowerTimes = nPower;
			MSGBUF	szMsg;
			switch(nStatus)
			{
			case	STATUS_DEFENCE1:
			case	STATUS_DEFENCE2:
			case	STATUS_DEFENCE3:
				{
					sprintf(szMsg, STR_DEFENCE_ADD2, nSecs, nPowerTimes);
					pRole->SendSysMsg(szMsg);
				}
				break;
			case	STATUS_ATTACK:
				{
					sprintf(szMsg, STR_ATTACK_ADD2, nSecs, nPowerTimes);
					pRole->SendSysMsg(szMsg);
				}
				break;
			case	STATUS_SUPER_ATK:
				{
					sprintf(szMsg, STR_SUPER_ATK_ADD, nSecs, nPowerTimes);
					pRole->SendSysMsg(szMsg);
				}
				break;
			case	STATUS_SUPER_DEF:
				{
					sprintf(szMsg, STR_SUPER_DEF_ADD, nSecs, nPowerTimes);
					pRole->SendSysMsg(szMsg);
				}
				break;
			case	STATUS_SUPER_MATK:
				{
					sprintf(szMsg, STR_SUPER_MATK_ADD, nSecs, nPowerTimes);
					pRole->SendSysMsg(szMsg);
				}
				break;
			case	STATUS_SUPER_MDEF:
				{
					sprintf(szMsg, STR_SUPER_MDEF_ADD, nSecs, nPowerTimes);
					pRole->SendSysMsg(szMsg);
				}
				break;
			}
		}
	}

	return true;
}

bool CMagic::ProcessMultiDetach()
{
	CHECKF (m_pMagic);
	CHECKF (m_pOwner);

	int nPower	= 0;
	int nSecs	= m_pMagic->GetInt(MAGICDATA_STEP);
	int nTimes	= m_pMagic->GetInt(MAGICDATA_TIMES);
	DWORD nStatus = m_pMagic->GetInt(MAGICDATA_STATUS);

	if (STATUS_DIE == nStatus)
	{
		if (m_pOwner->GetMap() && (m_pOwner->GetMap()->IsPkField() || m_pOwner->GetMap()->IsInRegionType(0x10, m_pOwner->GetPosX(), m_pOwner->GetPosY())))
			return false;
	}

	ROLE_SET	setRole;
	POINT		pos;

	if (m_pMagic->GetInt(MAGICDATA_CRIME))
	{
		if (!CollectTargetSet_Bomb(setRole, pos, LOCK_NONE))
			return false;
	}
	else
	{
		pos.x = m_pOwner->GetPosX();
		pos.y = m_pOwner->GetPosY();
		if (!CollectTargetSet_Team(setRole))
			return false;
	}

	CMsgMagicEffect	msg;
	IF_OK(msg.Create(m_pOwner->GetID(), m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), pos.x, pos.y, m_pOwner->GetDir()))
	{
		for (int i=0; i<setRole.size(); i++)
		{
			IRole* pRole = setRole[i];
			if (!pRole)
				continue;
			if (!pRole->IsAlive())
			{
				if (STATUS_DIE !=nStatus)
					continue;
				void* pTemp;
				if (!pRole->QueryObj(OBJ_USER, IPP_OF(pTemp)))
					continue;
			}
			msg.AppendRole(pRole, 0);
		}
		m_pOwner->BroadcastRoomMsg(&msg, INCLUDE_SELF);
	}

	CheckCrime(&setRole);

	for (int i=0; i<setRole.size(); i++)
	{
		IRole* pRole = setRole[i];
		if (!pRole || !pRole->IsAlive())
			continue;

		if (STATUS_DETACH_ALL == nStatus)
		{
			pRole->DetachAllStatus();
		}
		else if (STATUS_DETACH_BADLY == nStatus)
		{
			pRole->DetachBadlyStatus();
		}
		else
		{
			IStatus* pStatus = pRole->QueryStatus(nStatus);
			if (pStatus)
				pStatus->ChangeData(nPower, nSecs, nTimes, 0, 0);
		}
		pRole->ClsStatus(nStatus, SYNCHRO_TRUE);
		if (STATUS_DIE == nStatus)
		{
			CUser* pUser = NULL;
			if (pRole->QueryObj(OBJ_USER, IPP_OF(pUser)))
			{
				bool bChgPos = false;
				pUser->Reborn(bChgPos, false, 0);
			}
		}
	}

	return true;
}

bool CMagic::ProcessMultiCure()
{
	CHECKF(m_pMagic);

	ROLE_SET	setRole;
	vector<int>	setPower;
	POINT		pos;

	if (m_pMagic->GetInt(MAGICDATA_CRIME))
	{
		if (!CollectTargetSet_Bomb(setRole, pos, LOCK_NONE))
			return false;
	}
	else
	{
		pos.x = m_pOwner->GetPosX();
		pos.y = m_pOwner->GetPosY();
		if (!CollectTargetSet_Team(setRole))
			return false;
	}

	int	nExp = 0;
	{
		CMsgMagicEffect	msg;
		IF_OK(msg.Create(m_pOwner->GetID(), m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), m_idTarget, m_pOwner->GetDir()))
		{
			for(int i = 0; i < setRole.size(); i++)
			{
				IRole* pRole = setRole[i];
				if (pRole && pRole->IsAlive())
				{
					int nPower = GetPower();
					if (nPower == ADJUST_FULL)
						nPower = pRole->GetMaxLife(1) - pRole->GetLife();
					setPower.push_back(nPower);
					msg.AppendRole(setRole[i], nPower);
				}
				else
					setPower.push_back(0);
			}
			m_pOwner->BroadcastRoomMsg(&msg, INCLUDE_SELF);
		}

		for(int i = 0; i < setRole.size(); i++)
		{
			if (!setRole[i]->IsAlive())
				continue;

			int nAddLife = ::CutOverflow(setPower[i], ::CutTrail(0, (int)(setRole[i]->GetMaxLife(1)-setRole[i]->GetLife())));
			if(nAddLife > 0)
				setRole[i]->AddAttrib(_USERATTRIB_LIFE, nAddLife, SYNCHRO_TRUE);

			CNpc* pNpc = NULL;
			if (setRole[i])
			{
				setRole[i]->QueryObj(OBJ_NPC, IPP_OF(pNpc));
				if(pNpc && pNpc->IsGoal())
				{
					nAddLife = nAddLife*GOAL_EXP_PERCENT/100;
				}
			}

			nExp += nAddLife;
		}

	}

	return true;
}

bool CMagic::ProcessStealMoney()
{
	CHECKF (m_pMagic);
	CHECKF (m_pOwner);

	m_setTargetLocked.clear();
	IRole* pRole = m_pOwner->FindAroundRole(m_idTarget);
	if (!(pRole && pRole->IsAlive()))
		return false;

	CMsgMagicEffect	msg;
	IF_OK(msg.Create(m_pOwner->GetID(), m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), m_idTarget, 0, m_pOwner->GetDir()))
		m_pOwner->BroadcastRoomMsg(&msg, INCLUDE_SELF);

	int nMoneyStolen = 0;
	CMonster* pMonster = NULL;
	CUser* pUser = NULL;
	if (pRole->QueryObj(OBJ_MONSTER, IPP_OF(pMonster)))
	{
		if ((pMonster->GetMaskData() & MASK_DISABLE_STEAL_MONEY) == 0)
		{
			pMonster->SetMaskData(MASK_DISABLE_STEAL_MONEY);

			nMoneyStolen = pMonster->GetDropMoneyAvg()*(::RandGet(50)+1)/100;
		}
	}
	else if (pRole->QueryObj(OBJ_USER, IPP_OF(pUser)))
	{
		nMoneyStolen = pUser->GetMoney()*(::RandGet(10)+1)/100;
		pUser->SpendMoney(nMoneyStolen, true);
	}

	if (nMoneyStolen > 0)
	{
		if (!m_pOwner->QueryObj(OBJ_USER, IPP_OF(pUser)))
			pUser = m_pOwner->QueryOwnerUser();
		if (pUser)
			pUser->AddMoney(nMoneyStolen);
	}

	return true;
}

bool CMagic::ProcessKO()
{
	CHECKF (m_pMagic);
	CHECKF (m_pOwner);

	IRole* pRole = m_pOwner->FindAroundRole(m_idTarget);
	if (!pRole)
		return false;
	pRole = pRole->QuerySelfRole();
	if (!(pRole && pRole->IsAlive()))
		return false;

	if (pRole->GetLife()*100 / pRole->GetMaxLife(1) > MAGIC_KO_LIFE_PERCENT)
		return false;

	int nPower = pRole->GetLife();
	int nExp = nPower;

	if (nPower)
	{
		int nKillCount = 0, nFullKillCount = 0;
		CUser* pXpUser = GetXpFullUser(m_pOwner);
		if (pRole->TransferShield(HitByMagic() != 0, m_pOwner, nPower))
		{
		}
		else
		{
			if (pXpUser)
				CountMonsterKill(pRole, nPower, &nKillCount, &nFullKillCount);
			pRole->AddAttrib(_USERATTRIB_LIFE, -1*nPower, SYNCHRO_TRUE);

			pRole->BeAttack(HitByMagic() != 0, m_pOwner, nPower, true);
			if (!pRole->IsAlive())
				m_pOwner->Kill(pRole, GetDieMode());
		}

		IStatus* pStatus = m_pOwner->QueryStatus(STATUS_DMG2LIFE);
		if (pStatus)
		{
			int nLifeGot = MulDiv(nPower, pStatus->GetPower(), 100);
			if (nLifeGot > 0)
				m_pOwner->AddAttrib(_USERATTRIB_LIFE, nLifeGot, SYNCHRO_TRUE);
		}

		SendXpKillCount(pXpUser, nKillCount, nFullKillCount);
	}
	AwardExpOfLife(pRole, nExp, false);

	return true;
}

bool CMagic::ProcessEscape()
{
	CHECKF (m_pMagic);
	CHECKF (m_pOwner);

	IRole* pRole = m_pOwner->FindAroundRole(m_idTarget);
	if(!pRole || !pRole->IsAlive())
		return false;

	const int	MIN_TRANS_DISTANCE	= 5;
	const int	MAX_TRANS_DISTANCE	= 20;
	const int	DIV_DIR[]	= {-1, 1};
	const int	MAX_TRY_TIMES	= 20;

	int nPosX = 0;
	int nPosY = 0;
	int i=0;
	for (i=0; i<MAX_TRY_TIMES; i++)
	{
		int nDivX = ::RandGet(MAX_TRANS_DISTANCE - MIN_TRANS_DISTANCE + 1) + MIN_TRANS_DISTANCE;
		int nDivY = ::RandGet(MAX_TRANS_DISTANCE - MIN_TRANS_DISTANCE + 1) + MIN_TRANS_DISTANCE;
		nPosX = pRole->GetPosX() + DIV_DIR[::RandGet(2)] * nDivX;
		nPosY = pRole->GetPosY() + DIV_DIR[::RandGet(2)] * nDivY;

		if (pRole->GetMap() && pRole->GetMap()->IsStandEnable(nPosX, nPosY))
			break;
	}
	if (i >= MAX_TRY_TIMES)
		return false;

	pRole->ActiveTransPos(nPosX, nPosY);

	return true;
}

bool CMagic::ProcessSelfStatus()
{
	CHECKF(m_pMagic);
	CHECKF(m_pOwner);

	CUser* pUser = NULL;
	if (!m_pOwner->QueryObj(OBJ_USER, IPP_OF(pUser)))
		return false;

	CMsgMagicEffect	msg;
	IF_OK(msg.Create(m_pOwner->GetID(), m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), m_idTarget, 0, m_pOwner->GetDir()))
		m_pOwner->BroadcastRoomMsg(&msg, INCLUDE_SELF);

	m_pOwner->SetStatus(45, SYNCHRO_TRUE);
	return true;
}

bool CMagic::ProcessDashAttack()
{
	CHECKF(m_pMagic);

	m_setTargetLocked.clear();
	POINT pos;
	IRole* pTarget = NULL;
	if (m_pMagic->GetInt(MAGICDATA_GROUND))
	{
		pos.x = m_pos.x;
		pos.y = m_pos.y;
	}
	else
	{
		IRole* pRole = m_pOwner->FindAroundRole(m_idTarget);
		if (!pRole)
			return false;
		pTarget = pRole->QuerySelfRole();
		if (!pTarget || !pTarget->IsAlive())
			return false;
		if (pTarget->GetDistance(m_pos.x, m_pos.y) > GetMgcAtkDistance(m_pMagic))
			return false;
		if (this->IsImmunity(pTarget, 0))
			return false;
		pos.x = pTarget->GetPosX();
		pos.y = pTarget->GetPosY();
	}

	vector<POINT> setPoint;
	POINT posOwner;
	posOwner.x = m_pOwner->GetPosX();
	posOwner.y = m_pOwner->GetPosY();
	DDALine(posOwner.x, posOwner.y, pos.x, pos.y, m_pMagic->GetInt(MAGICDATA_RANGE), setPoint);

	int nRange = m_pMagic->GetInt(MAGICDATA_RANGE);
	int nPower = 0;
	if (pTarget)
	{
		DAMAGE_INFO dmgInfo = { 0 };
		int nAdjustDef = 0;
		int nAdjustAtk = GetPower();
		nPower = CBattleSystem::CalcPower(GetDmgInfo(&dmgInfo), m_pOwner, pTarget, &nAdjustAtk, &nAdjustDef, false);
	}

	CMsgMagicEffect	msg;
	IF_OK(msg.CreateByPos(m_pOwner->GetID(), m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), m_pos.x, m_pos.y, m_idTarget, nPower, m_pOwner->GetDir()))
		m_pOwner->BroadcastRoomMsg(&msg, INCLUDE_SELF);

	if (pTarget)
		CheckCrime(pTarget);

	CGameMap* pMap = m_pOwner->GetMap();
	CHECKF(pMap);
	int i = setPoint.size() - 1;
	for (; i >= 0; i--)
	{
		if (pMap->IsStandEnable(setPoint[i].x, setPoint[i].y))
			break;
	}
	if (i == -1)
		return false;

	m_pOwner->ProcessOnMove(MOVEMODE_JUMPMAGICATTCK);
	m_pOwner->ActiveTransPos(setPoint[i].x, setPoint[i].y);

	if (nPower && pTarget)
	{
		int nKillCount = 0, nFullKillCount = 0;
		CUser* pXpUser = GetXpFullUser(m_pOwner);
		int nLifeLost = nPower;
		if (pTarget->TransferShield(HitByMagic() != 0, m_pOwner, nPower))
		{
		}
		else
		{
			if (pXpUser)
				CountMonsterKill(pTarget, nPower, &nKillCount, &nFullKillCount);
			nLifeLost = __min(pTarget->GetLife(), nPower);
			pTarget->AddAttrib(_USERATTRIB_LIFE, -1*nLifeLost, SYNCHRO_TRUE);
			pTarget->BeAttack(HitByMagic() != 0, m_pOwner, nPower, true);
		}
		AwardExpOfLife(pTarget, nLifeLost, false);
		if (!pTarget->IsAlive())
			m_pOwner->Kill(pTarget, GetDieMode());

		IStatus* pStatus = m_pOwner->QueryStatus(STATUS_DMG2LIFE);
		if (pStatus)
		{
			int nLifeGot = MulDiv(nPower, pStatus->GetPower(), 100);
			if (nLifeGot > 0)
				m_pOwner->AddAttrib(_USERATTRIB_LIFE, nLifeGot, SYNCHRO_TRUE);
		}

		SendXpKillCount(pXpUser, nKillCount, nFullKillCount);
	}
	return true;
}

void CMagic::ExpandCombine(ROLE_SET& setOut, ROLE_SET* pSetIn, int nCombine)
{
	setOut.clear();
	std::set<IRole*>	setTarget;
	for (int i = 0; i < pSetIn->size(); i++)
	{
		IRole* pRole = (*pSetIn)[i];
		if (!pRole)
			continue;
		CCombineRole* pCombine = NULL;
		if (pRole->QueryObj(0x1000000, IPP_OF(pCombine)))
		{
			if (!m_pMagic)
				continue;
			if (nCombine == 0)
			{
				IRole* pMain = pCombine->GetMainRole();
				if (pMain)
					setTarget.insert(pMain);
			}
			else
			{
				IRole* pLeader = pCombine->GetLeaderRole();
				if (pLeader)
					setTarget.insert(pLeader);
				for (int j = 0; j < pCombine->GetMemberAmount(); j++)
				{
					IRole* pMember = pCombine->GetMemberByIndex(j);
					if (pMember)
						setTarget.insert(pMember);
				}
			}
		}
		else
			setTarget.insert(pRole);
	}
	for (std::set<IRole*>::iterator it = setTarget.begin(); it != setTarget.end(); it++)
		setOut.push_back(*it);
}

void CMagic::AddRoleAt(ROLE_SET& setRole, int x, int y)
{
	IRole* pRole = m_pOwner->GetMap()->QueryRoleByPos(x, y);
	if (!pRole)
		return;
	pRole = pRole->QuerySelfRole();
	if (!pRole || !pRole->IsAlive() || IsImmunity(pRole, 0))
		return;
	m_setTargetLocked.push_back(pRole->GetID());
	setRole.push_back(pRole);
}

bool CMagic::ProcessTransNear()
{
	CUser* pUser = NULL;
	if (!m_pOwner->QueryObj(OBJ_USER, IPP_OF(pUser)))
		return false;
	POINT pos = { -1, -1 };
	if (!pUser->GetMap()->FindStandPos(m_pos.x, m_pos.y, m_pMagic->GetInt(MAGICDATA_RANGE), &pos))
		return false;
	pUser->ActiveTransPos(pos.x, pos.y);
	return true;
}

bool CMagic::ProcessLifeLine()
{
	CHECKF(m_pMagic);
	CHECKF(m_pOwner);

	m_setTargetLocked.clear();
	IRole* pRole = m_pOwner->FindAroundRole(m_idTarget);
	if (!pRole)
		return false;
	IRole* pTarget = pRole->QuerySelfRole();
	if (!pTarget || !pTarget->IsAlive())
		return false;
	if (this->IsImmunity(pTarget, 0))
		return false;

	int nLine = ::CutTrail(0, CRole::AdjustDataEx(pTarget->GetMaxLife(1), GetPower()));
	if (pTarget->GetLife() < nLine)
	{
		int nLifeLost = pTarget->GetLife();
		pTarget->AddAttrib(_USERATTRIB_LIFE, -1*nLifeLost, SYNCHRO_TRUE);
		pTarget->BeAttack(HitByMagic() != 0, m_pOwner, nLifeLost, true);
		if (!pTarget->IsAlive())
			m_pOwner->Kill(pTarget, GetDieMode());

		CMsgMagicEffect	msg;
		IF_OK(msg.Create(m_pOwner->GetID(), m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), m_idTarget, nLifeLost, m_pOwner->GetDir()))
			m_pOwner->BroadcastRoomMsg(&msg, INCLUDE_SELF);
	}
	return true;
}

bool CMagic::ProcessMultiHit()
{
	CHECKF(m_pMagic && m_pOwner);

	IRole* pRole = m_pOwner->FindAroundRole(m_idTarget);
	if (!pRole)
		return false;
	IRole* pTarget = pRole->QuerySelfRole();
	if (!pTarget || !pTarget->IsAlive())
		return false;
	if (this->IsImmunity(pTarget, 1))
		return false;

	int nTotalLifeLost = 0;
	for (int k = 0; k < m_nApplyTimes; k++)
	{
		int nKillCount = 0, nFullKillCount = 0;
		CUser* pXpUser = GetXpFullUser(m_pOwner);
		DAMAGE_INFO dmgInfo = { 0 };
		int nAdjustDef = 0;
		int nAdjustAtk = GetPower(k);
		int nPower = CBattleSystem::CalcPower(GetDmgInfo(&dmgInfo), m_pOwner, pTarget, &nAdjustAtk, &nAdjustDef, false);

		CMsgMagicEffect	msg;
		IF_OK(msg.Create(m_pOwner->GetID(), m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), m_idTarget, nPower, m_pOwner->GetDir()))
			m_pOwner->BroadcastRoomMsg(&msg, INCLUDE_SELF);

		CheckCrime(pTarget);
		if (nPower)
		{
			int nLifeLost = nPower;
			if (!pTarget->TransferShield(HitByMagic() != 0, m_pOwner, nPower))
			{
				if (pXpUser)
					CountMonsterKill(pTarget, nPower, &nKillCount, &nFullKillCount);
				nLifeLost = __min(pTarget->GetLife(), nPower);
				pTarget->AddAttrib(_USERATTRIB_LIFE, -1*nLifeLost, SYNCHRO_TRUE);
				pTarget->BeAttack(HitByMagic() != 0, m_pOwner, nPower, true);
			}
			nTotalLifeLost += nLifeLost;

			IStatus* pStatus = m_pOwner->QueryStatus(STATUS_DMG2LIFE);
			if (pStatus)
			{
				int nLifeGot = MulDiv(nPower, pStatus->GetPower(), 100);
				if (nLifeGot > 0)
					m_pOwner->AddAttrib(_USERATTRIB_LIFE, nLifeGot, SYNCHRO_TRUE);
			}
		}

		if (m_pMagic->GetSTrackAmount() > 0)
			AdjustPosByTrack(k, false, false);

		SendXpKillCount(pXpUser, nKillCount, nFullKillCount);
	}
	if (nTotalLifeLost > 0)
		AwardExpOfLife(pTarget, nTotalLifeLost, false);
	if (!pTarget->IsAlive())
		m_pOwner->Kill(pTarget, GetDieMode());
	return true;
}

bool CMagic::ProcessSoulGhost()
{
	IRole* pRole = m_pOwner->FindAroundRole(m_idTarget);
	if (!pRole || pRole->IsAlive())
		return false;
	if (pRole->GetLev() > m_pOwner->GetLev() + 10)
		return false;
	if (!pRole->IsObjType(OBJ_MONSTER))
		return false;
	CMonster* pMonster = NULL;
	if (!pRole->QueryObj(OBJ_MONSTER, IPP_OF(pMonster)))
		return false;
	CUser* pUser = NULL;
	if (!m_pOwner->QueryObj(OBJ_USER, IPP_OF(pUser)))
		return false;

	pUser->AwardBattleExp(::CutTrail(0, CRole::AdjustDataEx(pMonster->GetMaxLife(1), m_pMagic->GetInt(MAGICDATA_POWER))), true, 0);

	int nGhostNum = 0;
	IRole* pGhost = pMonster->QueryGhostRole(m_pOwner);
	if (pGhost)
	{
		float fRate = ::RandGet(4) + 2;
		int nRand = ::RandGet(71) + 30;
		nGhostNum = (int)((double)nRand * (double)fRate * (double)0.01f + 0.5);
		if (nGhostNum < 1)
			nGhostNum = 1;
		pGhost->SelfRoleAction((DWORD)(IRole*)pMonster, nGhostNum, 30100);
	}

	CMsgMagicEffect	msg;
	IF_OK(msg.Create(m_pOwner->GetID(), m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), m_idTarget, nGhostNum, m_pOwner->GetDir()))
		m_pOwner->BroadcastRoomMsg(&msg, INCLUDE_SELF);

	pMonster->DelMonster(true);
	pMonster->SetStatus(STATUS_DISAPPEARING);
	return true;
}

bool CMagic::ProcessBite()
{
	CHECKF(m_pMagic);
	CHECKF(m_pOwner);

	m_setTargetLocked.clear();
	CUser* pAtker = NULL;
	if (!m_pOwner->QueryObj(OBJ_USER, IPP_OF(pAtker)))
		return false;
	if (!pAtker->QueryStatus(164))
		return false;

	IRole* pTarget = RoleManager()->QueryRole(m_idTarget);
	CGameMap* pMap = pTarget->GetMap();
	CHECKF(pMap);
	if (pMap->GetID() != pAtker->GetMapID())
		return false;
	if (pAtker->GetDistance(pTarget->GetPosX(), pTarget->GetPosY()) > m_pMagic->GetInt(MAGICDATA_DISTANCE))
		return false;
	if (this->IsImmunity(pTarget, 0))
		return false;

	CheckCrime(pTarget);
	CUser* pUserTarget = NULL;
	pTarget->QueryObj(OBJ_USER, IPP_OF(pUserTarget));
	bool bBiteUser = true;
	if (!pUserTarget || pUserTarget->GetLev() < 10 || pAtker->GetInfoWord14A() < BITE_COST_EP || pUserTarget->GetLevTotal(0) == 0
			|| abs(pUserTarget->GetBittenBattleLev()) >= 109)
		bBiteUser = false;

	bool bUserBitten = false;
	bool bHit = false;
	IRole* pTargetRole = pTarget->QuerySelfRole();
	CHECKF(pTargetRole);

	if (pAtker->GetInfoWord14A() >= BITE_COST_EP)
	{
		IF_OK(pAtker->AddAttrib(_USERATTRIB_ENERGY, -1*BITE_COST_EP, SYNCHRO_TRUE)) {}
	}

	int nLostLife = 0;
	int nRand = ::RandGet(100);
	int setBite[3];
	CBattleSystem::GetBiteData(setBite, pAtker->GetLevTotal(0), false);
	if (nRand <= setBite[2])
	{
		bHit = true;
		CUser* pTargetOwner = pTarget->QueryOwnerUser();
		if (pTargetOwner && pTargetOwner->QueryStatus(164))
		{
			int setBiteOwner[3];
			CBattleSystem::GetBiteData(setBiteOwner, pTargetOwner->GetLevTotal(0), false);
			nLostLife = MulDiv(pTargetRole->GetMaxLife(1), setBiteOwner[0], 10000);
		}
		else
			nLostLife = MulDiv(pTargetRole->GetMaxLife(1), setBite[1], 1000);
		if (nLostLife >= pTargetRole->GetLife())
			nLostLife = pTargetRole->GetLife();
	}

	CMsgMagicEffect	msg;
	IF_OK(msg.Create(m_pOwner->GetID(), m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), m_idTarget, nLostLife, m_pOwner->GetDir()))
		m_pOwner->BroadcastRoomMsg(&msg, INCLUDE_SELF);

	if (bBiteUser && pUserTarget)
	{
		int nRandUser = ::RandGet(100);
		int nChance = pAtker->GetBiteUserChance(pUserTarget->GetBittenBattleLev(), pAtker->GetLevTotal(0), pUserTarget->GetLevTotal(0));
		if (nChance > 0 ? nRandUser > nChance : nRandUser > 50)
		{
			CMsgName msg;
			IF_OK(msg.Create(NAMEACT_BITE_NONE, pUserTarget->GetName(), pAtker->GetID()))
				pAtker->BroadcastRoomMsg(&msg, INCLUDE_SELF);
		}
		else
		{
			pAtker->BiteUser(pUserTarget, nChance > 0 ? 10 : 1);
			bUserBitten = true;
		}
	}

	if (bHit && nLostLife > 0)
	{
		pTargetRole->AddAttrib(_USERATTRIB_LIFE, -1*nLostLife, SYNCHRO_TRUE);
		pTargetRole->BeAttack(false, pAtker, nLostLife, false);
		if (!pTargetRole->IsAlive())
			pTargetRole->BeKill(pAtker);
	}

	if (bUserBitten && pUserTarget)
		pAtker->AwardBiteExp(pUserTarget);
	return true;
}

bool CMagic::ProcessProfAttach()
{
	CHECKF(m_pMagic);
	CHECKF(m_pOwner);

	m_setTargetLocked.clear();
	CUser* pUser = NULL;
	if (!m_pOwner->QueryObj(OBJ_USER, IPP_OF(pUser)))
		return false;
	if ((pUser->GetProfessionByte() % 1000) / 10 != 3)
		return false;

	CUser* pTarget = UserManager()->GetUser(m_idTarget);
	if (!pTarget || !pTarget->IsAlive())
		return false;
	if (pTarget->QueryStatus(171))
		return false;

	CEudemonOfficial* pOfficial = pUser->QueryEudemonOfficial();
	if (!pOfficial || !pOfficial->IsOfficialRank(11))
		return false;

	CGameMap* pMap = pTarget->GetMap();
	CHECKF(pMap);
	if (pMap->GetID() != pUser->GetMapID())
		return false;
	if (pUser->GetDistance(pTarget->GetPosX(), pTarget->GetPosY()) > m_pMagic->GetInt(MAGICDATA_DISTANCE))
		return false;
	if (this->IsImmunity(pTarget, 0))
		return false;

	CheckCrime(pTarget);
	CMsgMagicEffect	msg;
	IF_OK(msg.Create(m_pOwner->GetID(), m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), m_idTarget, 1, m_pOwner->GetDir()))
		m_pOwner->BroadcastRoomMsg(&msg, INCLUDE_SELF);

	int nPower	= m_pMagic->GetInt(MAGICDATA_POWER);
	int nSecs	= m_pMagic->GetInt(MAGICDATA_STEP);
	int nTimes	= m_pMagic->GetInt(MAGICDATA_TIMES);
	int nStatus	= m_pMagic->GetInt(MAGICDATA_STATUS);
	nSecs += MulDiv(nSecs, pOfficial->GetPart50(), 1000);
	pTarget->AttachStatus(nStatus, nPower, nSecs, nTimes, 0, 0, 0);
	return true;
}

bool CMagic::AddOwnTrap(OBJID idTrap)
{
	if (m_setOwnTrap.find(idTrap) != m_setOwnTrap.end())
		return false;
	m_setOwnTrap.insert(idTrap);
	return true;
}

bool CMagic::DelOwnTrap(OBJID idTrap)
{
	std::set<OBJID>::iterator it = m_setOwnTrap.find(idTrap);
	if (it == m_setOwnTrap.end())
		return false;
	m_setOwnTrap.erase(it);
	return true;
}

CUser* CMagic::GetXpFullUser(IRole* pRole)
{
	if (!pRole)
		return NULL;
	CUser* pUser = NULL;
	if (!m_pOwner->QueryObj(OBJ_USER, IPP_OF(pUser)) || !pUser)
		return NULL;
	if (!pUser->QueryStatus(STATUS_XPFULL))
		return NULL;
	return pUser;
}

void CMagic::CountMonsterKill(IRole* pTarget, int nPower, int* pKillCount, int* pFullKillCount)
{
	if (!pTarget)
		return;
	CMonster* pMonster = NULL;
	if (!pTarget->QueryObj(OBJ_MONSTER, IPP_OF(pMonster)) || !pMonster)
		return;
	if (pMonster->GetLife() > nPower)
		return;
	if (pMonster->GetLife() == pMonster->GetMaxLife(1))
		(*pFullKillCount)++;
	else
		(*pKillCount)++;
}

void CMagic::SendXpKillCount(CUser* pUser, int nKillCount, int nFullKillCount)
{
	if (pUser && nFullKillCount > 0)
	{
		WORD wData = nFullKillCount;
		CMsgDataArray msg;
		msg.Create(72, 1, &wData);
		pUser->SendMsg(&msg);
	}
}

static double MkFpatan(double y, double x, double a)	{ double r; __asm { fld y } __asm { fld x } __asm { fpatan } __asm { fadd a } __asm { fstp r } return r; }
static double MkFsinMul(double a, double m)		{ double r; __asm { fld m } __asm { fld a } __asm { fsin } __asm { fmul st, st(1) } __asm { fstp r } __asm { fstp st(0) } return r; }
static double MkFcosMul(double a, double m)		{ double r; __asm { fld m } __asm { fld a } __asm { fcos } __asm { fmul st, st(1) } __asm { fstp r } __asm { fstp st(0) } return r; }

bool CMagic::CollectRect(ROLE_SET* pSetRole, POINT* pFrom, POINT* pTo, int nRange, int nHalfWidth)
{
	int nDeltaX = pTo->x - pFrom->x;
	int nDeltaY = pTo->y - pFrom->y;
	double dAngle = MkFpatan(nDeltaY, nDeltaX, 0.0);
	float fHalfWidth = nHalfWidth;
	double dSinAngle = dAngle + 0.785375;
	int nAddLength = abs((int)MkFsinMul(dSinAngle, (double)nRange * (double)0.33333334f));
	nAddLength = (int)((double)nAddLength + (double)nRange);
	int nCutWidth = abs((int)MkFsinMul(dSinAngle, (double)fHalfWidth * (double)0.33333334f));
	int nWidth = (int)((double)fHalfWidth - (double)nCutWidth);
	int nLength = (int)(sqrt((double)(nDeltaY*nDeltaY + nDeltaX*nDeltaX)) + (double)nAddLength);

	POINT setVertex[4] = { { 0, -nWidth }, { nLength, -nWidth }, { nLength, nWidth }, { 0, nWidth } };
	for (int i = 0; i < 4; i++)
	{
		Rotate(&setVertex[i].x, &setVertex[i].y, MkFpatan(setVertex[i].y, setVertex[i].x, dAngle));
		setVertex[i].x += pFrom->x;
		setVertex[i].y += pFrom->y;
	}

	MAPTHING_SET	setThing;
	m_pOwner->GetMap()->CollectTargetByPolygon(setThing, OBJ_USER|OBJ_MONSTER|OBJ_EUDEMON|OBJ_NPC, *pFrom, setVertex, 4);
	for (int i = 0; i < setThing.size(); i++)
	{
		IRole* pRole = NULL;
		if (setThing[i] && setThing[i]->QueryRole(IPP_OF(pRole)))
		{
			pRole = pRole->QuerySelfRole();
			if (pRole && pRole->IsAlive() && !IsImmunity(pRole, 0))
				pSetRole->push_back(pRole);
		}
	}
	return true;
}

void CMagic::Rotate(LONG* pX, LONG* pY, double dAngle)
{
	double dRadius = sqrt((double)(*pX * *pX + *pY * *pY));
	*pX = (int)MkFcosMul(dAngle, dRadius);
	*pY = (int)MkFsinMul(dAngle, dRadius);
}

bool CMagic::ProcessRect()
{
	CHECKF(m_pMagic);

	CUser* pUser = NULL;
	if (!m_pOwner->QueryObj(OBJ_USER, IPP_OF(pUser)))
		return false;
	if ((pUser->GetProfessionByte() % 1000) / 10 != 3)
		return false;
	if (m_pOwner->GetDistance(m_pos.x, m_pos.y) > m_pMagic->GetInt(MAGICDATA_DISTANCE))
		return false;

	ROLE_SET		setRole;
	vector<int>		setPower;
	int nPowerSum = 0;
	for (int k = 0; k < m_nApplyTimes; k++)
	{
		int nKillCount = 0, nFullKillCount = 0;
		CUser* pXpUser = GetXpFullUser(m_pOwner);
		m_setTargetLocked.clear();
		setRole.clear();
		setPower.clear();

		POINT posOwner;
		posOwner.x = m_pOwner->GetPosX();
		posOwner.y = m_pOwner->GetPosY();
		CollectRect(&setRole, &posOwner, &m_pos, m_pMagic->GetInt(MAGICDATA_RANGE), m_pMagic->GetInt(MAGICDATA_WIDTH)/2);
		for (int i = 0; i < setRole.size(); i++)
		{
			IRole* pRole = setRole[i];
			if (pRole && pRole->GetID() != m_pOwner->GetID())
				m_setTargetLocked.push_back(pRole->GetID());
		}

		if (m_pMagic->GetSTrackAmount() > 0)
			LockTarget(true);

		int nPower = GetPower();
		CMsgMagicEffect	msg;
		IF_OK(msg.CreateByPos(m_pOwner->GetID(), m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), m_pos.x, m_pos.y, m_pOwner->GetDir()))
		{
			for (int i = 0; i < setRole.size(); i++)
			{
				IRole* pRole = setRole[i];
				if (pRole && pRole->IsAlive())
				{
					DAMAGE_INFO dmgInfo = { 0 };
					int nRolePower = CBattleSystem::CalcPowerCached(GetDmgInfo(&dmgInfo), m_pOwner, pRole, nPower, 0, false);
					setPower.push_back(nRolePower);
					msg.AppendRole(pRole, nRolePower);
				}
				else
					setPower.push_back(0);
			}
			m_pOwner->BroadcastRoomMsg(&msg, INCLUDE_SELF);
		}
		CBattleSystem::ResetPowerCache();

		CheckCrime(&setRole);

		for (int i = 0; i < setRole.size(); i++)
		{
			if (!setRole[i]->IsAlive())
				continue;

			nPowerSum += setPower[i];
			if (pXpUser)
				CountMonsterKill(setRole[i], setPower[i], &nKillCount, &nFullKillCount);
			int nLifeLost = __min(setRole[i]->GetLife(), setPower[i]);
			setRole[i]->AddAttrib(_USERATTRIB_LIFE, -1*nLifeLost, SYNCHRO_TRUE);
			setRole[i]->BeAttack(HitByMagic() != 0, m_pOwner, setPower[i], true);
			AwardExpOfLife(setRole[i], nLifeLost, false);
		}

		for (int i = 0; i < setRole.size(); i++)
		{
			if (!setRole[i]->IsAlive())
				m_pOwner->Kill(setRole[i], GetDieMode());
		}

		SendXpKillCount(pXpUser, nKillCount, nFullKillCount);
		if (pXpUser)
		{
			DWORD setData[2] = { pXpUser->GetID(), pXpUser->GetPart5() };
			CMsgDataArray msgData;
			if (msgData.Create(230, 2, (long*)setData))
				pXpUser->SendMsg(&msgData);
		}
	}

	if(HitByWeapon() && !(m_pOwner->GetMap()->GetType() & 0x8000) && !m_pOwner->GetMap()->IsInRegionType(0x2000, m_pOwner->GetPosX(), m_pOwner->GetPosY()) && !(m_pOwner->GetMap()->GetType() & 0x200))
	{
		m_pOwner->AddEquipmentDurability(ITEMPOSITION_WEAPONR, -1*LINE_WEAPON_DURABILITY);
		m_pOwner->AddEquipmentDurability(ITEMPOSITION_WEAPONL, -1*LINE_WEAPON_DURABILITY);
	}

	IStatus* pStatus = m_pOwner->QueryStatus(STATUS_DMG2LIFE);
	if (pStatus)
	{
		int nLifeGot = MulDiv(nPowerSum, pStatus->GetPower(), 100);
		if (nLifeGot > 0)
			m_pOwner->AddAttrib(_USERATTRIB_LIFE, nLifeGot, SYNCHRO_TRUE);
	}
	return true;
}

bool CMagic::ProcessEvocator()
{
	CMsgMagicEffect	msg;
	IF_OK(msg.Create(m_pOwner->GetID(), m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), m_pOwner->GetID(), 0, m_pOwner->GetDir()))
		m_pOwner->BroadcastRoomMsg(&msg, INCLUDE_SELF);

	CUser* pUser = m_pOwner->QueryOwnerUser();
	IF_OK(pUser)
	{
		int nSecs = m_pMagic->GetInt(MAGICDATA_STEP);
		int nDelay = m_pMagic->GetInt(MAGICDATA_DELAY)/1000;
		pUser->AttachStatus(184, 0, nSecs, 0, 0, 0, 0);
		CGameMap* pMap = pUser->GetMap();
		if (pMap && !pMap->IsInRegionType(0x80, pUser->GetPosX(), pUser->GetPosY()))
			pUser->StartEvocatorDelay(nDelay);
	}
	return true;
}
