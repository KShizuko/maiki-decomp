#pragma warning(disable:4786)
#include "basefunc.H"
#include "ani.H"
#include "3dgamemap.H"
#include "role.H"
#include "3droledata.H"
#include "Item.h"
#include <new>

int CRole::GetDir(CMyPos posTarget) const
{
	int nDir	=CGameMap::GetDirection(m_Info.posMap.x, m_Info.posMap.y, posTarget.x, posTarget.y);
	return (nDir+1)%8;
}

int CRole::GetDir(CRole* pTarget) const
{
	if (!pTarget)
		return this->GetDir();

	CMyPos posTarget;
	pTarget->GetPos(posTarget);

	return this->GetDir(posTarget);
}

DWORD CRole::GetDistance(CRole* pTarget)
{
	CMyPos posTarget;
	pTarget->GetPos(posTarget);

	return __max(abs(m_Info.posMap.x-posTarget.x), abs(m_Info.posMap.y-posTarget.y));
}

BOOL CRole::SetPos(int iPosX, int iPosY)
{
	{
		m_Info.posMap.x	= iPosX;
		m_Info.posMap.y	= iPosY;

		g_objGameMap.Cell2World(m_Info.posMap.x, m_Info.posMap.y, m_Info.posWorld.x,m_Info.posWorld.y);
		g_objGameMap.World2Screen(m_Info.posWorld.x, m_Info.posWorld.y, m_Info.posScr.x, m_Info.posScr.y);

		m_Info.posActionBegin = m_Info.posActionEnd = m_Info.posWorld;
	}

	return true;
}

void CRole::Say(const char* pszWords, DWORD dwShowTime, float fScale)
{
	if (!pszWords)
		return;

	m_objSayHello.SetWords(pszWords, dwShowTime, fScale);
}

BOOL CRole::IsMouseFocus(int evtMouse)
{
	if(this->TestStatus(USERSTATUS_INVISIBLE))
		return false;
	if(!this->IsVisible())
		return false;
	if(!m_pIRoleView)
		return false;
	int nMouseX, nMouseY;
	int evtNow	=::MouseCheck(nMouseX, nMouseY);
	if(_MOUSE_NONE != evtMouse && evtMouse != evtNow)
		return false;

	int nBgViewportX, nBgViewportY;
	g_objGameMap.GetBgViewport(nBgViewportX, nBgViewportY);
	g_objGameMap.MapScaleMousePos(nMouseX, nMouseY);
	if(this->GetRoleType() == _ROLE_BOOTH_NPC || this->GetRoleType() == 0x22)
	{
		CMyPos posCell;
		this->GetPos(posCell);
		nBgViewportX = posCell.x;
		nBgViewportY = posCell.y;
		CMyPos posMyCell;
		g_objGameMap.Screen2Cell(nMouseX, nMouseY, posMyCell.x, posMyCell.y);
		nMouseX	= posMyCell.x;
		nMouseY = posMyCell.y;
	}
	else if(this->GetRoleType() >= 0x23 && this->GetRoleType() <= 0x26)
	{
		return g_objGameMap.IsCastleMapObjFocus(m_Info.id);
	}

	if(m_nViewType == _ROLE_VIEW_TERRAIN)
		return g_objGameMap.IsTerrainNpcFocus(m_Info.id);

	if(!m_bFlagB64)
		return false;

	if (!m_pIRoleView->HitTest(nMouseX, nMouseY+m_Info.nFlyOffset, nBgViewportX, nBgViewportY))
		return false;

	return true;
}

BOOL CRole::IsVisible(void)
{
	CMyPos posCell;
	this->GetPos(posCell);
	return g_objGameMap.IsPosVisible(posCell, 2);
}

BOOL CRole::IsRunning(void)
{
	switch (this->GetActionType())
	{
	case _ACTION_RUNL:
	case _ACTION_RUNR:
	case _ACTION_RUNL_I:
	case _ACTION_RUNR_I:
	case _ACTION_JUMP:
	case _ACTION_JUMP_BACK:
		return true;
	}
	return false;
}

BOOL CRole::IsMoving(void)
{
	BOOL bReal = m_Info.posWorld.x != m_Info.posActionEnd.x || m_Info.posWorld.y != m_Info.posActionEnd.y;
	switch (this->GetActionType())
	{
	case _ACTION_WALKL:
	case _ACTION_WALKR:
	case _ACTION_WALKL_I:
	case _ACTION_WALKR_I:
	case _ACTION_RUNL:
	case _ACTION_RUNR:
	case _ACTION_RUNL_I:
	case _ACTION_RUNR_I:
	case _ACTION_JUMP2:
	case _ACTION_JUMP_BACK:
	case _ACTION_JUMP_RUN:
	case _ACTION_JUMP_ATK:

	case _ACTION_BUMP:
	case _ACTION_BRUISE0:
		bReal = true;
		break;

	default:
		break;
	}

	return bReal;
}

BOOL CRole::IsIdle(void)
{
	switch (this->GetCommandType())
	{
	case _COMMAND_POSE:
	case _COMMAND_STANDBY:
	case _COMMAND_EMOTION:
	case _COMMAND_ACTION:
	case _COMMAND_MINE:
	case _COMMAND_WOUND:
	case _COMMAND_DEFEND:
		return true;
	default:
		return false;
	}
}

BOOL CRole::IsStandBy(void)
{
	BOOL bStandBy = false;

	if (_COMMAND_EMOTION == m_Info.cmdProc.iType
			|| _COMMAND_STANDBY == m_Info.cmdProc.iType)
		bStandBy = true;

	switch (this->GetActionType())
	{
	case _ACTION_STANDBY:
	case _ACTION_REST1:
	case _ACTION_REST2:
	case _ACTION_REST3:
	case _ACTION_STANDBY_I:
	case _ACTION_ALERT:
	case _ACTION_ALERT_I:
		bStandBy = true;
		break;

	default:
		break;
	}

	return bStandBy;
}

BOOL CRole::IsBumpBackEnable(void)
{
	BOOL bBackEnable = false;
	switch(this->GetRoleType())
	{
	case _ROLE_PLAYER:
	case _ROLE_HERO:
	case _ROLE_MONSTER:
		bBackEnable = true;
		break;
	}

	return bBackEnable;
}

void CRole::GetPrePos(int& nPosX, int& nPosY, int nSteps)
{
	nPosX	=m_Info.posMap.x-_DELTA_X[m_Info.iDirection]*nSteps;
	nPosY	=m_Info.posMap.y-_DELTA_Y[m_Info.iDirection]*nSteps;
}

void CRole::ResetStatus(void)
{
	m_dwStatus = USERSTATUS_NORMAL;
}

void CRole::ClrStatus(CRoleStatus dwStatus)
{
	m_dwStatus &= ~dwStatus;
}

void CRole::SetStatus(CRoleStatus dwStatus)
{
	m_dwStatus |= dwStatus;
}

BOOL CRole::TestStatus(CRoleStatus dwStatus)
{
	return ((m_dwStatus&dwStatus) == dwStatus);
}

void CRole::SetName	(const char* pszName)
{
	if (!pszName || strlen(pszName) >= _MAX_NAMESIZE)
		return;

	m_Info.szName.SetString(pszName);
}

int CRole::TestAniEffect(const char* pszEffect)
{
	int nAmount = m_dequeAniEffect.size();
	if(nAmount == 0)
		return 0;
	for(int i = 0; i < nAmount; i ++)
	{
		CAniEffect* pAniEffect = m_dequeAniEffect[i];
		if(pAniEffect && (0 == strcmp(pszEffect, pAniEffect->GetIndex())))
			return pAniEffect->GetLoopTime();		
	}
	return 0;
}

BOOL CRole::AddAniEffect(const char* pszEffect)
{
	CAniEffect* pAniEffect	=new (std::nothrow) CAniEffect;
	if (!pAniEffect)
		return false;

	if (!pAniEffect->Create(pszEffect))
	{
		SAFE_DELETE(pAniEffect);
		return false;
	}

	m_dequeAniEffect.push_back(pAniEffect);
	return true;
}

void CRole::ProcessAniEffect()
{
	int nEffectCount	=m_dequeAniEffect.size();
	for (int i=nEffectCount-1; i>=0 ; i--)
	{
		CAniEffect* pAniEffect	=m_dequeAniEffect[i];
		if (pAniEffect)
		{
			if (!pAniEffect->Process())
			{
				m_dequeAniEffect.erase(m_dequeAniEffect.begin()+i);
				SAFE_DELETE(pAniEffect);
			}
		}
	}

	m_objEffect.Process();
}

void CRole::ShowAniEffect(int nPosX, int nPosY)
{
	int nEffectCount	=m_dequeAniEffect.size();
	for (int i=nEffectCount-1; i>=0 ; i--)
	{
		CAniEffect* pAniEffect	=m_dequeAniEffect[i];
		if (pAniEffect)
			pAniEffect->Show(nPosX, nPosY);
	}
}

void CRole::ClrAniEffect(const char* pszEffect)
{
	if (!pszEffect)
	{
		int nEffectCount	=m_dequeAniEffect.size();
		for (int i=0; i<nEffectCount; i++)
		{
			CAniEffect* pAniEffect	=m_dequeAniEffect[i];
			if (pAniEffect)
				SAFE_DELETE(pAniEffect);
		}

		m_dequeAniEffect.clear();
	}
	else
	{
		int nEffectCount	=m_dequeAniEffect.size();
		for (int i=0; i<nEffectCount; i++)
		{
			CAniEffect* pAniEffect	=m_dequeAniEffect[i];
			if (pAniEffect)
			{
				if (0 == strcmp(pszEffect, pAniEffect->GetIndex()))
					pAniEffect->Init();
			}
		}
	}
}

void CRole::SetArmor	(OBJID idType)
{
	if (!m_bVisible)
		return;
	m_Info.idArmorType = idType;
	if (m_pIRoleView && m_Info.nTransformLook == 0)
		m_pIRoleView->SetVariable(_VAR_ARMOR, idType);
}

void CRole::SetMantle	(OBJID idType)
{
	m_Info.idMantleType = idType;
	if (m_pIRoleView)
		m_pIRoleView->SetVariable(_VAR_MANTLE, idType);
}
void CRole::SetArmet	(OBJID idType)
{
	m_Info.idArmetType = idType;
	if (m_pIRoleView)
		m_pIRoleView->SetVariable(_VAR_ARMET, idType);
}

void CRole::SetRWeapon	(OBJID idType)
{
	m_Info.idRWeaponType = idType;
	if (m_pIRoleView && m_Info.nTransformLook == 0)
		m_pIRoleView->SetVariable(_VAR_RWEAPON, idType);
}

void CRole::SetLWeapon	(OBJID idType)
{
	m_Info.idLWeaponType = idType;
	if (idType == _ARROW || idType == _DART)
		return;
	if (m_pIRoleView && m_Info.nTransformLook == 0)
		m_pIRoleView->SetVariable(_VAR_LWEAPON, idType);
}
void CRole::SetMount	(OBJID idType)
{
	m_Info.idMountType = idType;
	if (m_pIRoleView)
		m_pIRoleView->SetVariable(_VAR_MOUNT, idType);
}

void CRole::SetMisc	(DWORD dwMisc)
{
	m_Info.dwData80 = dwMisc;
	if (m_pIRoleView)
		m_pIRoleView->SetVariable(_VAR_MISC, dwMisc);
}

BOOL CRole::IsAttacking(void)
{
	return (this->GetActionType() >= _ACTION_ATTACK0 && this->GetActionType() <= _ACTION_ATTACK2);
}

int CRole::GetIDType(OBJID id)
{
	if((id >= MONSTERID_FIRST) && (id <= MONSTERID_LAST))
		return _PLAYER_ID_MONSTER;
	if((id >= PETID_FIRST) && (id <= PETID_LAST))
		return _PLAYER_ID_PET;
	if((id >= SYSNPCID_FIRST) && (id <= SYSNPCID_LAST))
		return _PLAYER_ID_SYSNPC;
	if((id >= DYNANPCID_FIRST) && (id <= DYNANPCID_LAST))
		return _PLAYER_ID_DYNNPC;
	if((id >= CALLPETID_FIRST) && (id <= CALLPETID_LAST))
		return _PLAYER_ID_CALLPET;
	if(id >= PLAYER_ID_FIRST)
		return _PLAYER_ID_PLAYER;
	return 0;
}
DWORD CRole::GetActionDelayInfoKey	(CRole* pTarget)
{
	if (!pTarget)
		return 0;

	DWORD dwWeaponData = 0;
	if (m_pIRoleView)
		dwWeaponData = m_pIRoleView->GetVariable(_VAR_WEAPON_ACTION_DATA);

	DWORD dwActionData = this->GetActionType() % 1000;

	DWORD dwLookData = this->GetLook() % 10;

	DWORD dwKey = dwLookData	* 1000000	+
		dwWeaponData	* 1000		+
		dwActionData;

	return dwKey;
}
DWORD CRole::GetWeaponInfoKey (CRole* pTarget)
{
	DWORD dwKey = 0;
	if (m_pIRoleView)
		dwKey = m_pIRoleView->GetVariable(_VAR_WEAPON_ACTION_DATA);

	if (pTarget && pTarget->IsMonster())
	{
		CONST CMonsterInfo* pInfo = RoleDataQuery()->GetMonsterInfoByType(pTarget->GetMonsterTypeId());
		if (pInfo)
		{
			dwKey += pInfo->idType * 1000;
		}
	}

	return dwKey;
}
