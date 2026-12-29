#include "Hero.h"
#include "MsgInteract.h"
#include "GamePlayerSet.h"
#include "GameMsg.h"
#include "GameDataSet.h"
#include "3dGameMap.h"
#include "AllMsg.h"
#include "NDsound.h"
#include "Instruct.h"
#include "Nobility.h"
#include "MagicEffect.h"
#include "MsgName.h"
#include "Counsellor.h"

const __int64	USERSTATUS_DATA62	=0x4000000000000000;
const __int64	USERSTATUS_DATA56	=0x0100000000000000;
void CHero::DestroyMagicSet()
{
	int nAmount = m_setMagic.size();
	for(int i = 0; i < nAmount; i ++)
	{
		CMagic* pMagic = m_setMagic[i];
		SAFE_DELETE(pMagic);
	}

	m_setMagic.clear();
	this->DestroyMagicSet2();
}
void CHero::DestroyMagicSet2()
{
	int nAmount = m_setMagic2.size();
	for(int i = 0; i < nAmount; i ++)
	{
		CMagic* pMagic = m_setMagic2[i];
		SAFE_DELETE(pMagic);
	}
	m_setMagic2.clear();
}
CMagic* CHero::GetMagic2(OBJID idType)
{
	int nAmount = m_setMagic2.size();
	for(int i = 0; i < nAmount; i ++)
	{
		CMagic* pMagic = m_setMagic2[i];
		if(pMagic && pMagic->m_infoMagicType.idMagicType == idType)
			return pMagic;
	}
	return NULL;
}
void CHero::AddMagic(OBJID idMagic, DWORD dwLevel, DWORD dwExp)
{
	int nAmount = m_setMagic.size();

	int nInsertIndexTs = 0;
	int nInsertIndexAt = 0;
	int nInsertIndexPs = 0;
	int nInsertIndexXp = 0;
	int nInsertIndexTm = 0;
	for(int i = 0; i < nAmount; i ++)
	{
		CMagic* pMagic = m_setMagic[i];
		if(pMagic && (pMagic->m_infoMagicType.idMagicType == idMagic))
		{
			MagicTypeInfo infoMagicType;
			if(CMagic::s_objMagicData.GetMagicTypeInfo(idMagic, dwLevel, infoMagicType)
				&& pMagic->m_infoMagicType.dwActionSort != 0x4D)
			{
				if (pMagic->m_infoMagicType.dwLevel < infoMagicType.dwLevel )
				{
					char szMsg[256] ="";
					sprintf(szMsg, GameDataSetQuery()->GetStr(100203), infoMagicType.szName);
					g_objGameMsg.AddMsg(szMsg);
					m_objEffect.Add("exercise_body",false,0,this->GetLook());
					if (pMagic->m_infoMagicType.dwXp == 3)
						::PostCmd(CMD_NORMAL + 175, infoMagicType.dwLevel*100+20);
				}
				pMagic->m_infoMagicType = infoMagicType;
				pMagic->m_dwExp = dwExp;
				pMagic->m_idOwner = this->GetID();
			}

			return;
		}
		else
		{
			if (pMagic->m_infoMagicType.dwXp == 3)
				nInsertIndexTs++;
			else if (pMagic->m_infoMagicType.dwActionSort == MAGICSORT_TEAM_MAGIC)
				{
					nInsertIndexTm++;
				}
				else if (pMagic->TestTarget(MAGIC_PASSIVE))
				{
					nInsertIndexPs++;
				}
				else if (pMagic->m_infoMagicType.dwXp == TYPE_XPSKILL)
				{
					nInsertIndexXp++;
				}
				else
					nInsertIndexAt++;
		}
	}

	CMagic* pMagic = CMagic::CreateNew(idMagic, dwLevel, dwExp);
	if(pMagic)
	{
			pMagic->m_idOwner = this->GetID();
			if (pMagic->m_infoMagicType.dwActionSort == MAGICSORT_TEAM_MAGIC && pMagic->m_infoMagicType.dwXp != 3)
			{
				m_setMagic.insert(m_setMagic.begin() + nInsertIndexTm, pMagic);
			}
			else if (pMagic->m_infoMagicType.dwXp == 3)
			{
				if (!m_bTeamSkillEnable)
					m_bTeamSkillEnable = TRUE;
				m_setMagic.insert(m_setMagic.begin() + nInsertIndexTs+nInsertIndexTm, pMagic);
			}
			else if (pMagic->TestTarget(MAGIC_PASSIVE))
			{
				m_setMagic.insert(m_setMagic.begin() + nInsertIndexTs+nInsertIndexTm+nInsertIndexPs+nInsertIndexAt, pMagic);
			}
			else if (pMagic->m_infoMagicType.dwXp == TYPE_XPSKILL)
			{
				if (!this->m_bXpSkillEnable)
					m_bXpSkillEnable = TRUE;
				m_setMagic.insert(m_setMagic.begin() + nInsertIndexTs+nInsertIndexTm+nInsertIndexXp+nInsertIndexPs+nInsertIndexAt, pMagic);
			}
			else
				m_setMagic.insert(m_setMagic.begin() + nInsertIndexTs+nInsertIndexTm+nInsertIndexAt, pMagic);
			if (pMagic->m_infoMagicType.dwActionSort == MAGIC_SORT_ATTACK_SINGLE_STATUS && pMagic->m_infoMagicType.dwStatus == 0x99)
			{
				USHORT usCoolDown = 60000;
				if (g_objHero.GetData11D8())
					usCoolDown = 30000;
				pMagic->SetCoolDown(usCoolDown);
			}
	}
	else
	{
		char szTemp[256];
		sprintf(szTemp, "Not found magic: id=%d, Lev=%d", idMagic, dwLevel);
		g_objGameMsg.AddMsg(szTemp);
	}
}
void CHero::DelMagic(OBJID idMagicType)
{
	int nAmount = m_setMagic.size();
	for(int i = nAmount-1; i >= 0; i --)
	{
		CMagic* pMagic = m_setMagic[i];
		if(pMagic && pMagic->m_infoMagicType.idMagicType == idMagicType)
		{
			SAFE_DELETE(pMagic);
			m_setMagic.erase(m_setMagic.begin() + i);
			return;
		}
	}
}
int CHero::GetMagicAmount()
{
	int nMagicAmount = 0;
	int nAmount = m_setMagic.size();
	for(int i = 0; i < nAmount; i ++)
	{
		CMagic* pMagic = m_setMagic[i];
		if(pMagic
			&& pMagic->m_infoMagicType.dwActionSort != MAGICSORT_TEAM_MAGIC)
		{
			nMagicAmount ++;
		}
	}
	return nMagicAmount + m_setMagic2.size();
}
int CHero::GetTeamMagicAmount()
{
	int nTMagicAmount = 0;
	int nAmount = m_setMagic.size();
	for(int i=0; i< nAmount; i++)
	{
		CMagic* pMagic = m_setMagic[i];
		if(pMagic && pMagic->m_infoMagicType.dwXp == TYPE_MAGIC
			&& pMagic->m_infoMagicType.dwActionSort == MAGICSORT_TEAM_MAGIC)
		{
			nTMagicAmount ++;
		}
	}
	return nTMagicAmount;
}
CMagic*	CHero::GetTeamMagicByIndex(int nIndex)
{
	if(nIndex < 0)
		return NULL;
	int nTMagicIndex = 0;
	int nAmount = m_setMagic.size();
	for(int i = 0; i < nAmount; i ++)
	{
		CMagic* pMagic = m_setMagic[i];
		if(pMagic && pMagic->m_infoMagicType.dwXp == TYPE_MAGIC
			&& pMagic->m_infoMagicType.dwActionSort == MAGICSORT_TEAM_MAGIC)
		{
			if(nTMagicIndex == nIndex)
				return pMagic;
			nTMagicIndex ++;
		}
	}
	return NULL;
}
CMagic*	CHero::GetMagicByIndex(int nIndex)
{
	if(nIndex < 0)
		return NULL;
	int nMagicIndex = 0;
	int nAmount = m_setMagic.size();
	int i;
	for(i = 0; i < nAmount; i ++)
	{
		CMagic* pMagic = m_setMagic[i];
		if(pMagic
			&& pMagic->m_infoMagicType.dwActionSort != MAGICSORT_TEAM_MAGIC)
		{
			if(nMagicIndex == nIndex)
				return pMagic;
			nMagicIndex ++;
		}
	}
	for(i = 0; i < (int)m_setMagic2.size(); i ++)
	{
		CMagic* pMagic = m_setMagic2[i];
		if(pMagic)
		{
			if(nMagicIndex == nIndex)
				return pMagic;
			nMagicIndex ++;
		}
	}
	return NULL;
}
BOOL CHero::CanUseMagicHere(CMagic* pMagic)
{
	if(!pMagic)
		return false;
	if((g_objGameMap.GetType() & 0x20000) && pMagic->m_infoMagicType.dwStatus == 0x0E)
	{
		char szMsg[255] = "";
		sprintf(szMsg, GameDataSetQuery()->GetStr(141911), pMagic->GetName());
		g_objGameMsg.AddMsg(szMsg);
		::DXPlaySound("Sound/error.wav", 0, 0, 0, 0, 100);
		return false;
	}
	return true;
}
void CHero::MagicAttack(OBJID idMagicType, CMyPos posTarget, int nCombie)
{
	if(idMagicType >= 30000)
		return;
	if(this->IsRoleLock())
		return;
	if(this->TestStatus(USERSTATUS_CANNOTMOVE))
		return;
	if(this->QueryInstruct()->GetData71())
		return;
	if(this->TestStatus(USERSTATUS_DATA62) && idMagicType != 1013)
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(161071));
		return;
	}
	this->Direction(posTarget.x, posTarget.y);

	const int MAGIC_CIRCLEATK = 1115;
	if (MAGIC_CIRCLEATK == idMagicType)
	{
		CItem* pWeaponR = this->GetEquipment(ITEMPOSITION_WEAPONR);
		CItem* pWeaponL = this->GetEquipment(ITEMPOSITION_WEAPONL);

		if (!(pWeaponR && pWeaponL
				&& (pWeaponL->GetWeaponSkillType() == pWeaponR->GetWeaponSkillType())))
		{
			const OBJID idStr = 100117;
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idStr));
			return;
		}
	}

	if(m_bMagicAttackBusy)
	{
		OBJID idMagicAttackToFast = 100055;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idMagicAttackToFast));
		return;
	}

	CMagic* pMagic = this->GetMagic(idMagicType);
	if (!pMagic)
	{
		pMagic = this->GetMagic2(idMagicType);
		if (!pMagic)
		{
			const OBJID idMagicTypeError = 100056;
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idMagicTypeError));
			return;
		}
	}
	CMyPos posHero;
	this->GetPos(posHero);
	if(!g_objGameMap.IsPkRegion() && pMagic->m_infoMagicType.dwCrime)
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(100157));
		return;
	}
	if(!this->CanUseMagicHere(pMagic))
		return;
	if(pMagic->TestTarget(MAGIC_PASSIVE))
		return;
	if(pMagic->m_infoMagicType.dwXp == TYPE_XPSKILL && !this->TestStatus(USERSTATUS_XPFULL))
		return;
	if(g_objGameMap.IsRegionFlag80())
	{
		if(!pMagic->m_infoMagicType.dwCanBeusedInMarket)
			return;
	}
	if(pMagic->m_infoMagicType.dwActionSort == MAGICSORT_TEAM_MAGIC )
	{
		if (pMagic->m_infoMagicType.dwXp != 3 && g_objHero.GetTeamMemberAmount() < 3)
		{
			g_objGameMsg.AddMsg((char*)GameDataSetQuery()->GetStr(100171));
			return;
		}
		if (!g_objHero.IsTeamLeader())
			return;
	}
	this->BeginChangeUp(pMagic->GetIDType(), pMagic->GetLevel());

	if (g_objGameMap.IsRegionFlag80())
	{
		if(pMagic->m_infoMagicType.dwCrime)
			return;
	}
	int nManaCost	= pMagic->m_infoMagicType.dwMpCost;
	if (this->GetData(CPlayer::_PLAYER_MANA) < (DWORD)nManaCost)
	{
		OBJID idLowPower = 100057;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idLowPower));
		return;
	}
	if (this->GetData(3) < pMagic->m_infoMagicType.dwData5A4)
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(146089));
		return;
	}
	int nPotential	= pMagic->m_infoMagicType.dwPotential;
	if (this->GetPotential() < nPotential)
	{
		OBJID idLowPotential = 100166;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idLowPotential));
		return;
	}

	if(pMagic->m_infoMagicType.dwActionSort == MAGICSORT_TRANSFORM)
	{
		m_dwBeginUseTransformMagicTime = ::TimeGet();
	}

	int nPhysicalForceCost = pMagic->m_infoMagicType.dwUsePP;
	if (this->GetPhysicalForce() < (DWORD)nPhysicalForceCost)
	{
		OBJID idLowPP = 100118;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idLowPP));
		return;
	}
	int	nRange	= pMagic->m_infoMagicType.dwDistance;

	posHero = this->GetAlignPos();
	if (abs(posTarget.x - posHero.x) > nRange || abs(posTarget.y - posHero.y) > nRange)
	{
		if (!(pMagic->m_infoMagicType.dwActionSort == 0x4A && this->GetProfession() == 30))
		{
			OBJID idNoTarget = 100058;
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idNoTarget));
			return;
		}
	}
	if(!pMagic->IsEnable() && pMagic->m_infoMagicType.dwActionSort != 0x4A)
	{
		OBJID idMagicAttackToFast = 100055;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idMagicAttackToFast));
		return;
	}

	if (pMagic->GetWeaponRequired() != 0)
	{
		CItem* pWeaponR = this->GetEquipment(ITEMPOSITION_WEAPONR);
		CItem* pWeaponL = this->GetEquipment(ITEMPOSITION_WEAPONL);

		BOOL bCanUse = FALSE;
		if ((pWeaponR && pWeaponR->GetWeaponSkillType() == pMagic->GetWeaponRequired())
			|| (pWeaponL && pWeaponL->GetWeaponSkillType() == pMagic->GetWeaponRequired()))
		{
			bCanUse = TRUE;
		}
		if (pMagic->GetWeaponRequired() == 400
			&& ((pWeaponR &&  (pWeaponR->GetWeaponSkillType () == 410 || pWeaponR->GetWeaponSkillType () == 420) )
			|| ( pWeaponL &&  (pWeaponL->GetWeaponSkillType () == 410 || pWeaponL->GetWeaponSkillType () == 420))))
		{
			bCanUse = TRUE;
		}
		if (bCanUse == FALSE)
			return;
	}

	int nLevel	= pMagic->m_infoMagicType.dwLevel;
	CMsgInteract msg;

	OBJID idUser = this->GetID();
	int nPosX = posTarget.x;
	int nPosY = posTarget.y;
	if (pMagic->m_infoMagicType.dwActionSort == 0x4A && pMagic->m_infoMagicType.idMagicType == 2005 && this->GetProfession() == 30)
	{
		if (!g_objHero.TestStatus(USERSTATUS_XPFULL))
			return;
		CMyPos posMe;
		this->GetPos(posMe);
		if (!g_objGameMap.IsRegionFlag80() && g_objGameMap.IsRegionFlag80(posTarget))
			return;
		BOOL bJump = this->JumpToward(pMagic->m_infoMagicType.dwDistance, nPosX, nPosY);
		if (bJump)
		{
			g_objHero.AddMapEffect6718(nPosX, nPosY);
			CMagicEffect* pEffect = CMagicEffect::CreateNewTerrain(g_objHero.GetID(), posTarget, 2005, pMagic->m_infoMagicType.dwLevel, true);
			pEffect->m_nDir = g_objHero.GetDir();
			g_objGameMap.AddMagicEffect(pEffect);
		}
	}
	if (nCombie == 0)
	{
		m_dwData631C = ::TimeGet();
		unsigned short usMagicType = (unsigned short)idMagicType;
		OBJID idTarget = ID_NONE;
		ENCODE_MAGICATTACK(idUser, usMagicType, idTarget, nPosX, nPosY)
		if(msg.Create(INTERACT_MAGICATTACK, idUser, idTarget, nPosX, nPosY, usMagicType, (unsigned short)nLevel, ID_NONE))
			msg.Send();
	}
	else
	{
		CombieSkillInfo* pInfo = g_objHero.GetCombieSkillByIndex(nCombie-1);
		if (!pInfo)
			return;
		CMsg1118 msgCombie;
		OBJID idSkill = pInfo->idSkill;
		OBJID idTarget = ID_NONE;
		USHORT usPosX = (USHORT)nPosX;
		USHORT usPosY = (USHORT)nPosY;
		CMsg1118::Encode(idUser, &idSkill, &idTarget, &usPosX, &usPosY);
		msgCombie.Create(5, idUser, idTarget, usPosX, usPosY, idSkill);
		msgCombie.Send();
	}

	m_objEffect.Add(pMagic->m_infoMagicType.szIntoneEffect,false,0,this->GetLook());

	this->StartMagicBusy(pMagic->m_infoMagicType.dwDelay+pMagic->m_infoMagicType.dwMagicBreak+pMagic->m_infoMagicType.dwIntoneDuration);
	this->SetDir(this->GetDir(posTarget));
	this->Stop();
}

void CHero::StartMagicBusy(DWORD dwDuration)
{
	if (m_bMagicAttackBusy)
		return;

	m_dwMagicAttackBegin	= ::TimeGet();
	m_dwMagicAttackBusy		= dwDuration;
	m_bMagicAttackBusy		= true;
	::PostCmd(CMD_NORMAL + 35);

	::DebugMsg("magic begin at:%06u --- end at:%06u\n", m_dwMagicAttackBegin, m_dwMagicAttackBegin+m_dwMagicAttackBusy);
}
void CHero::EndMagicBusy()
{
	m_bMagicAttackBusy		= false;
	::PostCmd(CMD_NORMAL + 36);
}

void CHero::MagicAttack(OBJID idMagicType, OBJID idPlayer, BOOL bForce, int nCombie)
{
	if(idMagicType >= 30000)
		return;

	if(this->TestStatus(USERSTATUS_CANNOTMOVE))
		return;
	if(this->QueryInstruct()->GetData71())
		return;
	if(this->TestStatus(USERSTATUS_DATA62) && idMagicType != 1013)
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(161071));
		return;
	}
	if(this->IsRoleLock())
	{
		CMagic* pLockMagic = this->GetMagic(idMagicType);
		if(!pLockMagic || pLockMagic->m_infoMagicType.dwActionSort != 0x41)
			return;
	}
	const int MAGIC_BUMP = 1051;
	if (MAGIC_BUMP == idMagicType)
	{
		if (_COMMAND_BUMP == this->GetCommandType())
			return;

		CMagic* pMagic = this->GetMagic(idMagicType);
		if (!pMagic)
		{
			pMagic = this->GetMagic2(idMagicType);
			if (!pMagic)
			{
				const OBJID idMagicTypeError = 100056;
				g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idMagicTypeError));
				return;
			}
		}
		DWORD dwTimeNow = ::TimeGet();
		if (dwTimeNow-m_dwLastBump < 1000)
			return;
		else
			m_dwLastBump = dwTimeNow;


		CPlayer* pTarget = g_objPlayerSet.GetPlayer(idPlayer);
		if (!pTarget)
			return;

		CMyPos posTarget;
		pTarget->GetPos(posTarget.x, posTarget.y);
		CMyPos posHero;
		this->GetPos(posHero);
		if(!g_objGameMap.IsPkRegion() && pMagic->m_infoMagicType.dwCrime && pTarget->IsPlayer())
		{
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(100157));
			return;
		}
		if (pMagic->m_infoMagicType.dwCrime)
		{
			if (!this->CanPk(pTarget, true))
				return;
			if (pMagic->m_infoMagicType.dwCrime && pTarget->IsPlayer() && this->GetSydicateID() != ID_NONE
					&& pTarget->GetSydicateID() == this->GetSydicateID() && !bForce)
			{
				g_objGameMsg.AddMsg(_TXTATR_SYSTEM, GameDataSetQuery()->GetStr(100126));
				return;
			}
			bool bCanAttack = this->CanAttackPlayer(pTarget);
			if (!bCanAttack)
				return;
		}

		const OBJID idGuard = 100028;
		if(pTarget->GetRoleType() == _ROLE_TASK_NPC)
			return;
		if (pTarget->IsNpc() && strstr(pTarget->GetName(), GameDataSetQuery()->GetStr(idGuard)))
		{
			if (!(bForce && PKMODE_FREE == this->GetPkMode()))
			{
				const OBJID idCanNotPkGuard = 100029;
				g_objGameMsg.AddMsg(_TXTATR_SYSTEM, GameDataSetQuery()->GetStr(idCanNotPkGuard));
				return;
			}
		}
		if (pMagic->GetWeaponRequired() != 0)
		{
			CItem* pWeaponR = this->GetEquipment(ITEMPOSITION_WEAPONR);
			CItem* pWeaponL = this->GetEquipment(ITEMPOSITION_WEAPONL);

			BOOL bCanUse = FALSE;
			if ((pWeaponR && pWeaponR->GetWeaponSkillType() == pMagic->GetWeaponRequired())
					|| (pWeaponL && pWeaponL->GetWeaponSkillType() == pMagic->GetWeaponRequired()))
			{
				bCanUse = TRUE;
			}
			if (pMagic->GetWeaponRequired() == 400
				&& ((pWeaponR &&  (pWeaponR->GetWeaponSkillType () == 410 || pWeaponR->GetWeaponSkillType () == 420) )
				    || ( pWeaponL &&  (pWeaponL->GetWeaponSkillType () == 410 || pWeaponL->GetWeaponSkillType () == 420))))
			{
				bCanUse = TRUE;
			}
			if (bCanUse == FALSE)
				return;
		}

		CCommand cmd;
		cmd.iType		=_COMMAND_BUMP;
		cmd.iStatus		=_CMDSTATUS_BEGIN;
		cmd.idTarget	=pTarget->GetID();

		this->SetCommand(&cmd);
		return;
	}

	const int MAGIC_CIRCLEATK = 1115;
	if (MAGIC_CIRCLEATK == idMagicType)
	{
		CItem* pWeaponR = this->GetEquipment(ITEMPOSITION_WEAPONR);
		CItem* pWeaponL = this->GetEquipment(ITEMPOSITION_WEAPONL);

		if (!(pWeaponR && pWeaponL
				&& pWeaponL->GetWeaponSkillType() == pWeaponR->GetWeaponSkillType()))
		{
			const OBJID idStr = 100117;

			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idStr));
			return;
		}
	}

	if (m_bMagicAttackBusy)
	{
		OBJID idMagicAttackToFast = 100055;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idMagicAttackToFast));
		return;
	}

	CMagic* pMagic = this->GetMagic(idMagicType);
	if (pMagic->m_infoMagicType.dwActionSort == 0x4D)
	{
		if (this->IsFlying())
			return;
		if (this->IsDead())
			return;
		if (this->TestStatus(USERSTATUS_DATA62) || this->TestStatus(USERSTATUS_DATA56) || this->TestStatus(USERSTATUS_XPFULL)
			|| this->TestStatus(RoleStatusLow(1)) || m_nMirrorLook || this->GetMount())
		{
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(110116));
			return;
		}
		if (!m_Info.dwData80)
		{
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(110141));
			return;
		}
		if (pMagic->GetData0C() + pMagic->m_infoMagicType.dwActiveTime*1000 >= ::TimeGet() && !g_objGameMap.IsRegionFlag80())
		{
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(110115));
			return;
		}
	}
	if (pMagic)
	{
		if (pMagic->IsCountDown() && !g_objGameMap.IsRegionFlag80())
		{
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(161489));
			return;
		}
		if (pMagic->m_infoMagicType.dwActionSort == 0x2B)
			pMagic = this->GetMagic(pMagic->m_infoMagicType.dwExtra[0]);
	}
	if (!pMagic)
	{
		pMagic = this->GetMagic2(idMagicType);
		if (!pMagic)
		{
			const OBJID idMagicTypeError = 100056;
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idMagicTypeError));
			return;
		}
	}
	if(!this->CanUseMagicHere(pMagic))
		return;
	if (pMagic->TestFlags(8))
	{
		std::string strTip;
		int nAnswer = CounsellorQuery()->GetState(10, strTip);
		if (nAnswer != 3)
		{
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(127681));
			return;
		}
	}
	if (pMagic->TestFlags(0x10))
	{
		std::string strTip;
		int nAnswer = CounsellorQuery()->GetState(11, strTip);
		if (nAnswer != 3)
		{
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(161468));
			return;
		}
	}
	if(pMagic->TestTarget(MAGIC_PASSIVE))
		return;
	if(pMagic->m_infoMagicType.dwXp == TYPE_XPSKILL && !this->TestStatus(USERSTATUS_XPFULL))
		return;
	if(pMagic->m_infoMagicType.dwActionSort == MAGIC_SORT_ATTACK_SINGLE_STATUS && pMagic->m_infoMagicType.dwStatus == 0x99)
	{
		if((DWORD)(pMagic->GetCoolDown() + pMagic->GetLastUse()) >= ::TimeGet())
		{
			if(g_objHero.GetData11D8())
				g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(127001));
			else
				g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(127002));
			return;
		}
	}
	if(pMagic->m_infoMagicType.dwActionSort == MAGICSORT_TEAM_MAGIC )
	{
		if (pMagic->m_infoMagicType.dwXp != 3 && g_objHero.GetTeamMemberAmount() < 3)
		{
			g_objGameMsg.AddMsg((char*)GameDataSetQuery()->GetStr(100171));
			return;
		}
		if (!g_objHero.IsTeamLeader())
			return;
	}
	if (pMagic->m_infoMagicType.dwActionSort == 0x43)
	{
		if (this->TestStatus(USERSTATUS_DATA56))
		{
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(161475));
			return;
		}
		if (this->IsFlying() || m_Info.cmdProc.iType == _COMMAND_LANDING)
		{
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(110146));
			return;
		}
		if (this->IsRoleLock())
			return;
		if (m_setCmd.size() != 0)
			return;
		if (m_Info.cmdProc.iType == _COMMAND_INTONE)
			return;
		if (g_objHero.m_nMirrorLook || g_objHero.m_Info.dwData90)
		{
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(121024));
			return;
		}
		if (!g_objGameMap.IsNotFlag200000())
		{
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(121015));
			return;
		}
		if (!this->TestStatus(USERSTATUS_DATA62))
		{
			CMsgName msgName;
			if (msgName.Create(0x88, NULL, idMagicType))
			{
				msgName.Send();
				g_objHero.QueryNobility()->SetData54(idMagicType);
			}
			return;
		}
		if (idPlayer == this->GetID())
			return;
	}
	if (this->TestStatus(USERSTATUS_DATA62))
	{
		DWORD dwLeft = 0;
		CHero::HeroMapValue* pTime = g_objHero.FindMap1238(USERSTATUS_DATA62);
		if (pTime)
		{
			DWORD dwNow = ::TimeGet();
			if (pTime->dwData0 > dwNow)
				dwLeft = pTime->dwData0 - dwNow;
		}
		if (pMagic->m_infoMagicType.bTrack)
			return;
		if ((int)dwLeft < 3000)
			return;
	}

	CMyPos posTarget;
	CPlayer* pTarget = g_objPlayerSet.GetPlayer(idPlayer, true);
	if (!pTarget)
	{
		if (pMagic->m_infoMagicType.dwActionSort != 0x43)
			return;
		if (this->TestStatus(USERSTATUS_DATA62))
			return;
		pTarget = &g_objHero;
	}
	DWORD dwSort = pMagic->m_infoMagicType.dwActionSort;
	if ((dwSort == 0x48 || dwSort == 0x45 || dwSort == 0x49 || dwSort == 0x47 || dwSort == 0x4B || dwSort == 0x4C) && !pTarget->IsPlayer())
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(100060));
		return;
	}
	if (dwSort == 0x47 && pTarget->TestStatus(USERSTATUS_DATA56))
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(161481));
		return;
	}
	if (pMagic->m_infoMagicType.dwActionSort == 0x4B && pTarget->TestStatus(RoleStatusLow(8)))
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(161490));
		return;
	}
	if (pMagic->m_infoMagicType.dwActionSort == 0x4C && pTarget->TestStatus(RoleStatusLow(0x10)))
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(161491));
		return;
	}
	if(pMagic->m_infoMagicType.dwActionSort == MAGIC_SORT_RECOVER_SINGLE_HP ||
		(pMagic->m_infoMagicType.dwActionSort == MAGIC_SORT_RECOVER_SINGLE_STATUS &&
		 !pMagic->m_infoMagicType.dwCrime))
	{
		if(!pTarget->IsPlayer() && !(pTarget->GetID() == g_objHero.GetID()) )
			return;
	}
	pTarget->GetPos(posTarget.x, posTarget.y);
	this->Direction(posTarget.x, posTarget.y);
	CMyPos posHero;
	this->GetPos(posHero);

	if(!g_objGameMap.IsPkRegion() && pMagic->m_infoMagicType.dwCrime && pTarget->IsPlayer())
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(100157));
		return;
	}
	if(g_objGameMap.IsRegionFlag80())
	{
		if(!pMagic->m_infoMagicType.dwCanBeusedInMarket)
			return;
	}
	if(pTarget->TestStatus(USERSTATUS_PK_PROTECT) && pMagic->GetIDType() != 2011)
		return;

	this->BeginChangeUp(pMagic->GetIDType(), pMagic->GetLevel());

	if(pMagic->m_infoMagicType.dwActionSort == MAGICSORT_DANCE)
	{
		const OBJID idDance = 100030;
		if(this->GetLWeapon() == ID_NONE && this->GetRWeapon() == ID_NONE)
			this->Emotion(pMagic->m_infoMagicType.dwSenderAction);
		else
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(100030));
		return;
	}

	if (pMagic->GetWeaponRequired() != 0)
	{
		CItem* pWeaponR = this->GetEquipment(ITEMPOSITION_WEAPONR);
		CItem* pWeaponL = this->GetEquipment(ITEMPOSITION_WEAPONL);

		BOOL bCanUse = FALSE;
		if ((pWeaponR && pWeaponR->GetWeaponSkillType() == pMagic->GetWeaponRequired())
			|| (pWeaponL && pWeaponL->GetWeaponSkillType() == pMagic->GetWeaponRequired()))
		{
			bCanUse = TRUE;
		}
		if (pMagic->GetWeaponRequired() == 400
			&& ((pWeaponR &&  (pWeaponR->GetWeaponSkillType () == 410 || pWeaponR->GetWeaponSkillType () == 420) )
			|| ( pWeaponL &&  (pWeaponL->GetWeaponSkillType () == 410 || pWeaponL->GetWeaponSkillType () == 420))))
		{
			bCanUse = TRUE;
		}
		if (bCanUse == FALSE)
			return;
	}
	if(pMagic->m_infoMagicType.dwActionSort == MAGICSORT_TRANSFORM)
	{
		m_dwBeginUseTransformMagicTime = ::TimeGet();
	}
	int nManaCost	= pMagic->m_infoMagicType.dwMpCost;
	if (this->GetData(CPlayer::_PLAYER_MANA) < (DWORD)nManaCost)
	{
		OBJID idLowPower = 100057;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idLowPower));
		return;
	}
	if (this->GetData(3) < pMagic->m_infoMagicType.dwData5A4)
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(146089));
		return;
	}
	int nPotential	= pMagic->m_infoMagicType.dwPotential;
	if (this->GetPotential() < nPotential)
	{
		OBJID idLowPotential = 100166;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idLowPotential));
		return;
	}
	int nPhysicalForceCost = pMagic->m_infoMagicType.dwUsePP;
	if (idMagicType != 1013 && this->GetPhysicalForce() < (DWORD)nPhysicalForceCost)
	{
		OBJID idLowPP = 100118;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idLowPP));
		return;
	}
	if(!pMagic->IsEnable())
	{
		OBJID idMagicAttackToFast = 100055;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idMagicAttackToFast));
		return;
	}
	if (pMagic->m_infoMagicType.dwCrime)
	{
		bool bCanAttack = this->CanAttackPlayer(pTarget);
		if (!bCanAttack)
			return;
	}

	CPlayer* pPlayer = g_objPlayerSet.GetPlayer(idPlayer);
	if (!pPlayer)
	{
		if (pMagic->TestTarget(MAGIC_TARGET_SELF)
				|| pMagic->TestTarget(MAGIC_TARGET_NONE)
				|| pMagic->m_infoMagicType.dwActionSort == MAGICSORT_TEAM_MAGIC)
		{
			if (this->GetID() == idPlayer)
				pPlayer = this;
		}

		if (!pPlayer)
		{
			OBJID idErrorTarget = 100059;
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idErrorTarget));
			return;
		}
	}
	const OBJID idGuard = 100028;
	if (pPlayer->IsNpc() && strstr(pPlayer->GetName(), GameDataSetQuery()->GetStr(idGuard)))
	{
		if (!(bForce && PKMODE_FREE == this->GetPkMode()))
		{
			const OBJID idCanNotPkGuard = 100029;
			g_objGameMsg.AddMsg(_TXTATR_SYSTEM, GameDataSetQuery()->GetStr(idCanNotPkGuard));
			return;
		}
	}

	const int MAGIC_REBORN	= 2009;
	const int XP_GETSOUL  = 3012;

	if (pPlayer->IsDead() && XP_GETSOUL != idMagicType && MAGIC_REBORN != idMagicType &&
		!(pMagic->m_infoMagicType.dwTarget&PLAYER_INCLUDEDEADMONSTER)
		&& pMagic->GetActionSort() != 0x1C && pMagic->GetActionSort() != 0x46)
	{
		OBJID idErrorTarget = 100060;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idErrorTarget));
		return;
	}

	if (pPlayer->IsNpc() &&  MAGIC_REBORN == idMagicType)
	{
		OBJID idErrorTarget = 100060;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idErrorTarget));
		return;
	}
	if (pPlayer->IsPlayer() && (pMagic->m_infoMagicType.dwTarget&PLAYER_INCLUDEDEADMONSTER))
	{
		OBJID idErrorTarget = 100060;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idErrorTarget));
		return;
	}
	if ((pPlayer->TestStatus(USERSTATUS_DISAPPEARING) || pPlayer->TestStatus(USERSTATUS_DIE)) && !(pMagic->m_infoMagicType.dwTarget&0x30))
	{
		OBJID idErrorTarget = 100060;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idErrorTarget));
		return;
	}
	if (pTarget->IsGuard() && !(bForce && PKMODE_FREE == this->GetPkMode()))
	{
		g_objGameMsg.AddMsg(_TXTATR_SYSTEM, GameDataSetQuery()->GetStr(100029));
		return;
	}
	if (pMagic->m_infoMagicType.dwCrime)
	{
		if (pTarget->IsPlayer() && this->GetSydicateID() != ID_NONE
				&& pTarget->GetSydicateID() == this->GetSydicateID() && !bForce)
		{
			g_objGameMsg.AddMsg(_TXTATR_SYSTEM, GameDataSetQuery()->GetStr(100126));
			return;
		}
		if (!this->CanPk(pPlayer, true)
				&& (!bForce || this->GetPkMode() != PKMODE_FREE) && pPlayer->GetID() != g_objHero.GetID())
			return;
	}
	if (pMagic->m_infoMagicType.dwTarget & 0x40)
	{
		if (pTarget->IsPlayer() || pTarget->IsPet() || pTarget->IsGuard())
		{
			OBJID idErrorTarget = 100060;
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idErrorTarget));
			return;
		}
	}

	if (pPlayer->GetID() != this->GetID())
	{
	posHero = this->GetAlignPos();

	pPlayer->GetPos(posTarget);

	int	nRange	= pMagic->m_infoMagicType.dwDistance;
	if (abs(posTarget.x - posHero.x) > nRange || abs(posTarget.y - posHero.y) > nRange)
	{
		OBJID idNoTarget = 100058;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idNoTarget));
		return;
	}
	}

	switch(idMagicType)
	{
	case 1015:
		{
		}
		break;

	case 1020:
		{
		}
		break;

	default:
		this->Stop();
		break;
	}

	int nPosX, nPosY;
	this->GetPos(nPosX, nPosY);

	if(pMagic->m_infoMagicType.dwActionSort == MAGIC_SORT_ATTACK_SINGLE_HP ||
			pMagic->m_infoMagicType.dwActionSort == MAGIC_SORT_ATTACK_SINGLE_STATUS ||
			pMagic->m_infoMagicType.dwActionSort == MAGICSORT_LINE_PENETRABLE)
	{
		nPosX = posTarget.x;
		nPosY = posTarget.y;
	}
	if(pMagic->m_infoMagicType.dwActionSort == MAGIC_SORT_ATTACK_SINGLE_STATUS && pMagic->m_infoMagicType.dwStatus == 0x99)
		pMagic->SetLastUse(::TimeGet());
	int nLevel	= pMagic->m_infoMagicType.dwLevel;
	CMsgInteract msg;
	OBJID idUser = this->GetID();
	if (nCombie == 0)
	{
		m_dwData631C = ::TimeGet();
		unsigned short usMagicType = (unsigned short)idMagicType;
		OBJID idTarget = idPlayer;
		int nMyPosX = nPosX;
		int nMyPosY = nPosY;
		ENCODE_MAGICATTACK(idUser, usMagicType, idTarget, nMyPosX, nMyPosY)
		if (msg.Create( INTERACT_MAGICATTACK,
						idUser, idTarget,
						nMyPosX, nMyPosY,
						usMagicType, (unsigned short)nLevel, idPlayer))
			msg.Send();
	}
	else
	{
		CombieSkillInfo* pInfo = g_objHero.GetCombieSkillByIndex(nCombie-1);
		if (!pInfo)
			return;
		CMsg1118 msgCombie;
		OBJID idSkill = pInfo->idSkill;
		OBJID idTarget = idPlayer;
		USHORT usPosX = (USHORT)nPosX;
		USHORT usPosY = (USHORT)nPosY;
		CMsg1118::Encode(idUser, &idSkill, &idTarget, &usPosX, &usPosY);
		msgCombie.Create(5, idUser, idTarget, usPosX, usPosY, idSkill);
		msgCombie.Send();
	}

	m_objEffect.Add(pMagic->m_infoMagicType.szIntoneEffect,false,0,this->GetLook());

	this->StartMagicBusy(pMagic->m_infoMagicType.dwDelay+pMagic->m_infoMagicType.dwMagicBreak+pMagic->m_infoMagicType.dwIntoneDuration);
}

void CHero::ProcessMagicBusy()
{
	if(!m_bMagicAttackBusy)
		return;
	if(this->IsRoleLock())
		return;
	if(::TimeGet() >= m_dwMagicAttackBegin+m_dwMagicAttackBusy)
		this->EndMagicBusy();
}
CMagic* CHero::GetMagic(OBJID idType)
{
	int nAmount = m_setMagic.size();
	for(int i = 0; i < nAmount; i ++)
	{
		CMagic* pMagic = m_setMagic[i];
		if(pMagic && pMagic->m_infoMagicType.idMagicType == idType)
			return pMagic;
	}
	return this->GetMagic2(idType);
}
int CHero::GetXpSkillAmount()
{
	int nXpAmount = 0;
	int nAmount = m_setMagic.size();
	for(int i = 0; i < nAmount; i ++)
	{
		CMagic* pMagic = m_setMagic[i];
		if(pMagic && pMagic->m_infoMagicType.dwXp == TYPE_XPSKILL)
			nXpAmount ++;
	}
	return nXpAmount;
}
int CHero::GetTeamSkillAmount()
{
	int nSkillAmount = 0;
	int nAmount = m_setMagic.size();
	for(int i = 0; i < nAmount; i ++)
	{
		CMagic* pMagic = m_setMagic[i];
		if(pMagic && pMagic->m_infoMagicType.dwXp == 3)
			nSkillAmount ++;
	}
	return nSkillAmount;
}
CMagic* CHero::GetTeamSkillByIndex(int nIndex)
{
	if(nIndex < 0)
		return NULL;
	int nSkillIndex = 0;
	int nAmount = m_setMagic.size();
	for(int i = 0; i < nAmount; i ++)
	{
		CMagic* pMagic = m_setMagic[i];
		if(pMagic && pMagic->m_infoMagicType.dwXp == 3)
		{
			if(nSkillIndex == nIndex)
				return pMagic;
			nSkillIndex ++;
		}
	}
	return NULL;
}
CMagic* CHero::GetXpSkillByIndex(int nIndex)
{
	if(nIndex < 0)
		return NULL;
	int nXpIndex = 0;
	int nAmount = m_setMagic.size();
	for(int i = 0; i < nAmount; i ++)
	{
		CMagic* pMagic = m_setMagic[i];
		if(pMagic && pMagic->m_infoMagicType.dwXp == TYPE_XPSKILL)
		{
			if(nXpIndex == nIndex)
				return pMagic;
			nXpIndex ++;
		}
	}
	return NULL;
}
int CHero::GetKongfuAmount()
{
	int nKongfuAmount = 0;
	int nAmount = m_setMagic.size();
	for(int i = 0; i < nAmount; i ++)
	{
		CMagic* pMagic = m_setMagic[i];
		if(pMagic && pMagic->m_infoMagicType.dwXp == TYPE_KONGFU)
			nKongfuAmount ++;
	}
	return nKongfuAmount;
}
CMagic* CHero::GetKongfuByIndex(int nIndex)
{
	if(nIndex < 0)
		return NULL;
	int nKongfuIndex = 0;
	int nAmount = m_setMagic.size();
	for(int i = 0; i < nAmount; i ++)
	{
		CMagic* pMagic = m_setMagic[i];
		if(pMagic && pMagic->m_infoMagicType.dwXp == TYPE_KONGFU)
		{
			if(nKongfuIndex == nIndex)
				return pMagic;
			nKongfuIndex ++;
		}
	}
	return NULL;
}
void CHero::ProcessMagic()
{
	BOOL bFlash = false;
	int nAmount, i;
	nAmount = this->GetMagicAmount();
	for(i = 0; i < nAmount; i ++)
	{
		CMagic* pMagic = this->GetMagicByIndex(i);
		if(!pMagic)
			continue;
		if(pMagic->Process())
		{
			bFlash = true;
		}
	}
	nAmount = this->GetXpSkillAmount();
	for(i = 0; i < nAmount; i ++)
	{
		CMagic* pMagic = this->GetXpSkillByIndex(i);
		if(!pMagic)
			continue;
		if(pMagic->Process())
		{
			bFlash = true;
		}
	}
	nAmount = this->GetKongfuAmount();
	for(i = 0; i < nAmount; i ++)
	{
		CMagic* pMagic = this->GetKongfuByIndex(i);
		if(!pMagic)
			continue;
		if(pMagic->Process())
		{
			bFlash = true;
		}
	}
	if(this->IsFlying())
		this->ProcessPetLink();
	if(bFlash)
		::PostCmd(CMD_NORMAL + 73);
}
void CHero::BeginChangeUp(OBJID idMagicType, DWORD dwDelay)
{
}
void CHero::ShowChargeUp()
{
	const int nBgSize		= 64;
	const int nBarLength	= 49;
	const int nBarHeight	= 9;
	const int nBarOffsetX	= 7;
	const int nBarOffsetY	= 27;
	const DWORD dwBarColor	= 0xff31A2FF;
	if(m_bChargeUp)
	{
		IAni* pAni = GameDataSetQuery()->GetDataAni("ani/common.ani", "ChargeUp");
		if(!pAni)
			return;
		if(m_dwChargeUpTotalTime == 0)
			m_dwChargeUpTotalTime = 1;
		int nCurrentLength = (nBarLength * ::TimeGet() - nBarLength * m_dwTimeChargeUp)/m_dwChargeUpTotalTime;
		if(nCurrentLength > nBarLength)
			nCurrentLength = nBarLength;
		CMyPos posShow;
		int nNameShowOffset = (this->GetNameOffset() + 0x50)*g_objGameMap.GetScale()/_NORMAL_SCALE;
		int nShowX	=m_Info.posScr.x-nBgSize/2;
		int nShowY	=m_Info.posScr.y-nNameShowOffset;
		posShow.x = nShowX;
		posShow.y = nShowY-this->GetOffsetY();
		int nFrame = 0;

		pAni->Show(nFrame, posShow.x, posShow.y);
		CMyBitmap::ShowBlock(posShow.x+nBarOffsetX, posShow.y+nBarOffsetY,
					posShow.x+nBarOffsetX+nCurrentLength, posShow.y+nBarOffsetY+nBarHeight, dwBarColor);
	}
}
void  CHero::StopChargeUp()
{
	m_bChargeUp = false;
}
void CHero::AddCombieSkill(CombieSkillInfo* pInfo)
{
	if(!pInfo)
	{
		g_objGameMsg.AddMsg("pCombieSkill NULL");
		return;
	}
	pInfo->dwIndex = m_setCombieSkill.size() + 1;
	m_setCombieSkill.push_back(pInfo);
	::PostCmd(CMD_NORMAL + 170, m_setCombieSkill.size());
}
CombieSkillInfo* CHero::GetCombieSkill(OBJID idSkill)
{
	for(DWORD i = 0; i < m_setCombieSkill.size(); i ++)
	{
		CombieSkillInfo* pInfo = m_setCombieSkill[i];
		if(pInfo && pInfo->idSkill == idSkill)
			return pInfo;
	}
	return NULL;
}
void CHero::ClearCombieSkill()
{
	int nAmount = m_setCombieSkill.size();
	for(int i = 0; i < nAmount; i ++)
	{
		CombieSkillInfo* pInfo = m_setCombieSkill[i];
		if(pInfo)
			delete pInfo;
	}
	m_setCombieSkill.clear();
}
CombieSkillInfo* CHero::GetCombieSkillByIndex(int nIndex)
{
	if((DWORD)nIndex >= m_setCombieSkill.size() || nIndex < 0)
		return NULL;
	return m_setCombieSkill[nIndex];
}
void CHero::QueryCombieSkill()
{
	CMsg1118 msg;
	if (msg.Create(0, this->GetID(), ID_NONE))
		msg.Send();
}
int CHero::GetLifeSkillAmount()
{
	return m_objLifeSkill.GetLifeSkillAmount();
}
CLifeSkill* CHero::GetLifeSkillByIndex(int nIndex)
{
	return m_objLifeSkill.GetLifeSkillByIndex(nIndex);
}
CLifeSkill* CHero::GetLifeSkill(OBJID idType)
{
	return m_objLifeSkill.GetLifeSkill(idType);
}
void CHero::StopLifeSkill()
{
	if (m_objLifeSkill.GetData14() && !this->IsMoving())
		this->StandBy();
	m_objLifeSkill.ClearData20();
}
DWORD CHero::GetLifeSkillData14()
{
	return m_objLifeSkill.GetData14();
}
void CHero::EmptyLifeSkillCall(DWORD dwData, OBJID idRole)
{
	m_objLifeSkill.EmptyCall(dwData, idRole);
}
void CHero::AddLifeSkill(OBJID idType, DWORD dwLevel, DWORD dwExp)
{
	m_objLifeSkill.AddLifeSkill(idType, dwLevel, dwExp);
}
void CHero::DestroyLifeSkill()
{
	m_objLifeSkill.Destroy();
}
void CHero::GetMagicTypeBySort(DWORD dwActionSort, vector<DWORD>& setMagicType)
{
	int nAmount = m_setMagic.size();
	int i;
	for(i = 0; i < nAmount; i ++)
	{
		CMagic* pMagic = m_setMagic[i];
		if(pMagic && pMagic->m_infoMagicType.dwActionSort == dwActionSort)
			setMagicType.push_back(pMagic->GetIDType());
	}
	for(i = 0; i < (int)m_setMagic2.size(); i ++)
	{
		CMagic* pMagic = m_setMagic2[i];
		if(pMagic && pMagic->m_infoMagicType.dwActionSort == dwActionSort)
			setMagicType.push_back(pMagic->GetIDType());
	}
}
