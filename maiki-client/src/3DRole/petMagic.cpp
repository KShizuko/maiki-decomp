#include "Pet.h"
#include "Hero.h"
#include "AllMsg.h"
#include "GameMsg.h"
#include "3DGameMap.h"
#include "MsgInteract.h"
#include "GamePlayerSet.h"
const __int64	USERSTATUS_DATA62	=0x4000000000000000;
void CPet::AddMagic(OBJID idMagic, DWORD dwLevel, DWORD dwExp)
{
	int nAmount = m_setMagic.size();
	for(int i=0;i<nAmount;i++)
	{
		CMagic* pMagic = m_setMagic[i];
		if(pMagic && pMagic->m_infoMagicType.idMagicType == idMagic)
		{
			MagicTypeInfo infoMagicType;
			if(CMagic::s_objMagicData.GetMagicTypeInfo(idMagic, dwLevel, infoMagicType))
			{
				pMagic->m_infoMagicType = infoMagicType;
				pMagic->m_dwExp = dwExp;
				pMagic->m_idOwner = this->GetID();
			}
			return;
		}
	}
	CMagic* pMagic = CMagic::CreateNew(idMagic, dwLevel, dwExp);
	if(pMagic)
	{
		pMagic->m_idOwner = this->GetID();
		m_setMagic.push_back(pMagic);
		::PostCmd(CMD_FLASH_PETSTATUS);
	}
}
void CPet::DelMagic(OBJID idMagicType)
{
	int nAmount = m_setMagic.size();
	for(int i = nAmount-1; i >= 0; i--)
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
int CPet::GetPetMagicSort(OBJID idMagicType)
{
	if (idMagicType/1000 != 6)
		return 0;
	DWORD idType = (idMagicType%1000)/100;
	int nSort = 0;
	switch(idType)
	{
	case 0:
		nSort = _NORMAL_MAGIC;
		break;
	case 1:
		nSort = _ALTITUTE_MAGIC;
		break;
	case 2:
		nSort = _UITIMATE_MAGIC;
		break;
	case 3:
		nSort = _COMBO_MAGIC;
		break;
	default:
		break;
	}
	return nSort;
}
int CPet::GetMagicAmount(int nSort)
{
	int nMagicAmount = 0;
	int nAmount = m_setMagic.size();
	for(int i=0;i<nAmount;i++)
	{
		CMagic* pMagic = m_setMagic[i];
		if (pMagic
			&& (nSort ==0 || (nSort != 0 && this->GetPetMagicSort(pMagic->GetIDType()))))
			nMagicAmount++;
	}
	return nMagicAmount;
}
CMagic* CPet::GetMagicByIndex(int nIndex,int nSort)
{
	int nMagicIndex = 0;
	int nAmount = m_setMagic.size();
	for(int i=0;i<nAmount;i++)
	{
		CMagic* pMagic = m_setMagic[i];
		if (pMagic && (nSort == 0 || this->GetPetMagicSort(pMagic->GetIDType()) == nSort))
		{
			if (nMagicIndex == nIndex)
				return pMagic;
			nMagicIndex++;
		}
	}
	return NULL;
}
CMagic* CPet::GetMagic(OBJID idMagicType)
{
	int nAmount = m_setMagic.size();
	for(int i = 0; i < nAmount; i ++)
	{
		CMagic* pMagic = m_setMagic[i];
		if(pMagic && (pMagic->m_infoMagicType.idMagicType == idMagicType))
		{
			return pMagic;
		}
	}
	return NULL;
}
void CPet::DestroyMagicSet()
{
	int nAmount = m_setMagic.size();
	for(int i = 0; i < nAmount; i ++)
	{
		CMagic* pMagic = m_setMagic[i];
		SAFE_DELETE(pMagic);
	}
	m_setMagic.clear();
}
void CPet::ProcessMagic()
{
	int nAmount, i;
	nAmount = this->GetMagicAmount();
	for(i = 0; i < nAmount; i ++)
	{
		CMagic* pMagic = this->GetMagicByIndex(i);
		if(!pMagic)
			continue;
		pMagic->Process();
	}
}
void CPet::ProcessMagicBusy()
{
	if(!m_bMagicAttackBusy)
		return;

	if(::TimeGet() >= m_dwMagicAttackBegin + m_dwMagicAttackBusy)
		this->EndMagicBusy();
}
void CPet::StartMagicBusy(DWORD dwDuration)
{
	if (m_bMagicAttackBusy)
		return;

	m_dwMagicAttackBegin	= ::TimeGet();
	m_dwMagicAttackBusy		= dwDuration;
	m_bMagicAttackBusy		= true;

	::DebugMsg("Pet magic begin at:%06u --- end at:%06u\n", m_dwMagicAttackBegin, m_dwMagicAttackBegin+m_dwMagicAttackBusy);
}
void CPet::EndMagicBusy()
{
	if(m_bMagicAttackBusy && !this->IsMoving() && !this->IsMagicLock())
		this->StandBy();
	m_bMagicAttackBusy		= false;
}
BOOL   CPet::ProcessAI_MagicAtk()
{
	return this->MagicAttack(m_idMagicType, m_idTarget);
}
BOOL	CPet::MagicAttack(OBJID idMagicType, OBJID idPlayer, BOOL bForce)
{
	if(idMagicType >= 30000)
		return FALSE;

	if(this->TestStatus(USERSTATUS_CANNOTMOVE))
		return FALSE;
	if(this->IsMagicLock())
		return FALSE;
	if(this->IsDead())
		return FALSE;
	if(this->IsGhost())
		return FALSE;
	if(g_objHero.TestStatus(USERSTATUS_DATA62))
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(161071), _TXTATR_SYSTEM, 0xFF0000, 0, false);
		return FALSE;
	}

	if (m_bMagicAttackBusy)
	{
		OBJID idMagicAttackToFast = 100055;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idMagicAttackToFast), _TXTATR_SYSTEM, 0xFF0000, 0, false);
		return FALSE;
	}

	CMagic* pMagic = this->GetMagic(idMagicType);
	if (!pMagic)
	{
		const OBJID idMagicTypeError = 100056;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idMagicTypeError), _TXTATR_SYSTEM, 0xFF0000, 0, false);
		return FALSE;
	}

	if(g_objGameMap.IsRegionFlag80())
	{
		if(!pMagic->m_infoMagicType.dwCanBeusedInMarket)
			return FALSE;
	}

	CMyPos posTarget;
	CPlayer* pTarget = g_objPlayerSet.GetPlayer(idPlayer);
	if (!pTarget && idPlayer == this->GetID())
		pTarget = this;
	if(!pTarget)
		return FALSE;
	if(pTarget->TestStatus(USERSTATUS_PK_PROTECT))
		return FALSE;
	if(pMagic->m_infoMagicType.dwActionSort == MAGIC_SORT_RECOVER_SINGLE_HP ||
		(pMagic->m_infoMagicType.dwActionSort == MAGIC_SORT_RECOVER_SINGLE_STATUS &&
		 !pMagic->m_infoMagicType.dwCrime))
	{
		if(!pTarget->IsPlayer() && pTarget->GetID() != g_objHero.GetID() && pTarget->GetID() != this->GetID() )
			return FALSE;
	}
	pTarget->GetPos(posTarget.x, posTarget.y);
	CMyPos posHero;
	this->GetPos(posHero);

	if(!pMagic->IsEnable())
	{
		OBJID idMagicAttackToFast = 100055;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idMagicAttackToFast), _TXTATR_SYSTEM, 0xFF0000, 0, false);
		return FALSE;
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
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idErrorTarget), _TXTATR_SYSTEM, 0xFF0000, 0, false);
			return FALSE;
		}
	}

	if (pPlayer->IsPlayer() && (pMagic->m_infoMagicType.dwTarget&PLAYER_INCLUDEDEADMONSTER))
	{
		OBJID idErrorTarget = 100060;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idErrorTarget), _TXTATR_SYSTEM, 0xFF0000, 0, false);
		return FALSE;
	}
	if ((pPlayer->TestStatus(USERSTATUS_DISAPPEARING)|| !pPlayer->TestStatus(USERSTATUS_DIE)) && (pMagic->m_infoMagicType.dwTarget&PLAYER_INCLUDEDEADMONSTER))
	{
		OBJID idErrorTarget = 100060;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idErrorTarget), _TXTATR_SYSTEM, 0xFF0000, 0, false);
		return FALSE;
	}
	CMyPos posPet;
	this->GetPos(posPet);

	pPlayer->GetPos(posTarget);

	int nPosX, nPosY;
	this->GetPos(nPosX, nPosY);

	if(pMagic->m_infoMagicType.dwActionSort == MAGIC_SORT_ATTACK_SINGLE_HP ||
			pMagic->m_infoMagicType.dwActionSort == MAGIC_SORT_ATTACK_SINGLE_STATUS)
	{
		nPosX = posTarget.x;
		nPosY = posTarget.y;
	}
	int nLevel	= pMagic->m_infoMagicType.dwLevel;
	CMsgInteract msg;
	OBJID idUser = this->GetID();
	unsigned short usMagicType = (unsigned short)idMagicType;
	OBJID idTarget = idPlayer;
	int nMyPosX = nPosX;
	int nMyPosY = nPosY;
	ENCODE_MAGICATTACK(idUser, usMagicType, idTarget, nMyPosX, nMyPosY)
	if (msg.Create( INTERACT_MAGICATTACK,
					idUser, idTarget,
					nMyPosX, nMyPosY,
					usMagicType, (unsigned short)nLevel, idPlayer))
		msg.CNetMsg::Send();

	m_objEffect.Add(pMagic->m_infoMagicType.szIntoneEffect,false,0,this->GetLook());

	this->StartMagicBusy(pMagic->m_infoMagicType.dwIntoneDuration+pMagic->m_infoMagicType.dwMagicBreak + pMagic->m_infoMagicType.dwDelay);
	return TRUE;
}
void	CPet::MagicAttack(OBJID idMagicType, CMyPos posTarget)
{
	if(idMagicType >= 30000)
		return;
	if(this->IsMagicLock())
		return;
	if(this->IsDead())
		return;
	if(this->IsGhost())
		return;
	if(this->TestStatus(USERSTATUS_CANNOTMOVE))
		return;
	if(g_objHero.TestStatus(USERSTATUS_DATA62))
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(161071), _TXTATR_SYSTEM, 0xFF0000, 0, false);
		return;
	}

	this->Direction(posTarget.x, posTarget.y);

	if (m_bMagicAttackBusy)
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(100055), _TXTATR_SYSTEM, 0xFF0000, 0, false);
		return;
	}

	CMagic* pMagic = this->GetMagic(idMagicType);
	if (!pMagic)
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(100056), _TXTATR_SYSTEM, 0xFF0000, 0, false);
		return;
	}

	if(g_objGameMap.IsRegionFlag80() && !pMagic->m_infoMagicType.dwCanBeusedInMarket)
		return;

	CMyPos posPet;
	this->GetPos(posPet);

	if(!g_objGameMap.IsPkRegion() && pMagic->m_infoMagicType.dwCrime)
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(100157), _TXTATR_SYSTEM, 0xFF0000, 0, false);
		return;
	}
	if(g_objGameMap.IsRegionFlag80() && pMagic->m_infoMagicType.dwCrime)
		return;

	if(!pMagic->IsEnable())
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(100055), _TXTATR_SYSTEM, 0xFF0000, 0, false);
		return;
	}

	if(pMagic->TestTarget(MAGIC_PASSIVE))
		return;
	if(pMagic->m_infoMagicType.dwXp == TYPE_XPSKILL)
		return;

	int nLevel	= pMagic->m_infoMagicType.dwLevel;
	CMsgInteract msg;
	OBJID idUser = this->GetID();
	unsigned short usMagicType = (unsigned short)idMagicType;
	OBJID idTarget = ID_NONE;
	int nMyPosX = posTarget.x;
	int nMyPosY = posTarget.y;
	ENCODE_MAGICATTACK(idUser, usMagicType, idTarget, nMyPosX, nMyPosY)
	if (msg.Create( INTERACT_MAGICATTACK,
					idUser, idTarget,
					nMyPosX, nMyPosY,
					usMagicType, (unsigned short)nLevel, ID_NONE))
		msg.CNetMsg::Send();

	m_objEffect.Add(pMagic->m_infoMagicType.szIntoneEffect,false,0,this->GetLook());

	this->StartMagicBusy(pMagic->m_infoMagicType.dwIntoneDuration+pMagic->m_infoMagicType.dwMagicBreak + pMagic->m_infoMagicType.dwDelay);
	this->SetDir(this->GetDir(posTarget));
}
