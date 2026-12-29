#include "User.h"
#include "NpcWorld.h"
MYHEAP_IMPLEMENTATION(CUser,s_heap)
CUser::CUser()
{
	memset(&m_Info, 0, sizeof(ST_USERINFO));
	SetObjType(OBJ_USER);
	m_pMap = NULL;
	m_bInvalidPos = false;
	m_lnkThis.Init(Cast<IRole>(this));
	memset(&m_Info.setEffect, 0, sizeof(m_Info.setEffect));
}

CUser::~CUser()
{
	if(m_pMap)
		m_pMap->LeaveMap(this);
}

bool CUser::Create(ST_USERINFO* pInfo, OBJID idMap)
{
	memcpy(&m_Info, pInfo, sizeof(ST_USERINFO));

	m_pMap	= MapManager()->QueryMap(idMap);
	if(!m_pMap)
		return false;
	m_pMap->EnterMap(this);

	m_tActive.SetInterval(PLAYERACTIVE_SECS);
	m_tActive.Update();

	return true;
}

void CUser::UpdateInfo(ST_USERINFO* pInfo, OBJID idMap)
{
	CHECK(idMap != ID_NONE);
	CMapPtr pMap = GetMap();
	CHECK(pMap);

	if(idMap != pMap->GetID())
	{
		CMapPtr pTargetMap = MapManager()->QueryMap(idMap);

		CHECK(pTargetMap);
		IF_NOT(pTargetMap->IsValidPoint(pInfo->usPosX, pInfo->usPosY))
		{
			m_bInvalidPos = true;
			return;
		}

		pMap->LeaveMap(this);
		memcpy(&m_Info, pInfo, sizeof(ST_USERINFO));
		pTargetMap->EnterMap(this);
		m_pMap = pTargetMap;
		return;
	}

	if(!SetPos(pInfo->usPosX, pInfo->usPosY))
	{
		m_bInvalidPos = true;
		return;
	}
	memcpy(&m_Info, pInfo, sizeof(ST_USERINFO));
}

void CUser::OnTimer()
{
}

void CUser::FlyMap(OBJID idMap, int nPosX, int nPosY)
{
	CMapPtr pMap = GetMap();
	CMapPtr pTarget = MapManager()->QueryMap(idMap);
	if(!pMap || !pTarget)
		return ;

	IF_NOT(pTarget->IsValidPoint(nPosX, nPosY))
		return ;

	pMap->LeaveMap(this);
	m_pMap = pTarget;
	SetPos(nPosX, nPosY);
	pTarget->EnterMap(this);
}

bool CUser::MoveForward(int nDir)
{
	m_Info.ucDir	= nDir%8;
	int	nDirX	= _DELTA_X[GetDir()];
	int	nDirY	= _DELTA_Y[GetDir()];

	int nNewPosX = GetPosX() + nDirX;
	int nNewPosY = GetPosY() + nDirY;
	IF_NOT(GetMap()->IsValidPoint(nNewPosX, nNewPosY))
		return false;

	SetPos(nNewPosX, nNewPosY);

	return true;
}

void CUser::JumpPos(int nPosX, int nPosY, int nDir)
{
	IF_NOT(GetMap()->IsValidPoint(nPosX, nPosY))
		return ;

	SetPos(nPosX, nPosY);
	SetDir(nDir);
}

void CUser::SetSizeAdd(int nSizeAdd)
{
	if(nSizeAdd != m_Info.ucSizeAdd)
	{
		GetMap()->LeaveMap(this);
		m_Info.ucSizeAdd	= nSizeAdd;
		GetMap()->EnterMap(this);
	}
}

void CUser::SetEffect(const EFFECT_SET& setEffect)
{
	if(::TestEffect(m_Info.setEffect, KEEPEFFECT_NOT_BLOCKNPC) != ::TestEffect(setEffect, KEEPEFFECT_NOT_BLOCKNPC))
	{
		GetMap()->LeaveMap(this);
		m_Info.setEffect = setEffect;
		GetMap()->EnterMap(this);
	}
	else
		m_Info.setEffect = setEffect;
}

bool CUser::SetPos(int nPosX, int nPosY)
{
	CMapPtr pMap = GetMap();
	IF_OK(pMap)
	{
		CHECKF(pMap->IsValidPoint(nPosX, nPosY));
		pMap->MoveTo(this, nPosX, nPosY);
		m_Info.usPosX = nPosX;
		m_Info.usPosY = nPosY;
	}
	return true;
}

OBJID CUser::GetMapID()
{
	CHECKF(m_pMap);
	return m_pMap->GetID();
}

int	 CUser::GetAttackRange(int nSizeAdd)
{
	int nItemType = GetWeaponRType();
	if(nItemType)
	{
		CItemTypeData* pType = NpcWorld()->GetItemType()->QueryItemType(nItemType);
		if(pType)
			return pType->GetInt(ITEMTYPEDATA_ATKRANGE) + (GetSizeAdd()+nSizeAdd+1)/2;
	}

	return 1 + (GetSizeAdd()+nSizeAdd+1)/2;
}
