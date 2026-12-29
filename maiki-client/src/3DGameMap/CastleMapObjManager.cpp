#include "CastleMapObjManager.h"
#include "3DGameMap.h"
#include "InteractiveLayer.h"
#include "2DMapTerrainObj.h"
#include "2DMapCastleItem.h"
#include "MyGameDataImp.h"
#include "GamePlayerSet.h"
#include "Hero.h"
#include "ND_Bitmap.h"
#include <new>

static const char*	s_pszCastleItemAni	= "ani\\CastleItem.ani";

CCastleMapObjManager::CCastleMapObjManager()
{
	m_pMouseObj = NULL;
}

CCastleMapObjManager::~CCastleMapObjManager()
{
	this->Clear();
}

void CCastleMapObjManager::Process()
{
	this->ProcessMouseObj();
}

void CCastleMapObjManager::Clear()
{
	m_pMouseObj = NULL;
	int nAmount = m_setObj.size();
	for (int i = 0; i < nAmount; i++)
	{
		CASTLEMAPOBJ_INFO* pInfo = m_setObj[i];
		if (pInfo)
			delete pInfo;
		m_setObj[i] = NULL;
	}
	m_setObj.clear();
}

BOOL CCastleMapObjManager::CreateScene(CASTLEMAPOBJ_INFO* pInfo, OBJID idType, int nMode, int nDir, OBJID id, int nPosX, int nPosY)
{
	CastleUnitTypeInfo0* pType = MyGameDataImpQuery()->GetScene((int)idType / 10 * 10 + nDir, 0);
	if (!pType)
	{
		pType = MyGameDataImpQuery()->GetScene(idType, nMode);
		if (!pType)
			return false;
	}

	CInteractiveLayer* pLayer = g_objGameMap.GetInteractiveLayer();
	if (pInfo->pObj && pLayer)
		pLayer->DelObj(pInfo->pObj, true);

	C2DMapTerrainObj* pObj = new (std::nothrow) C2DMapTerrainObj;
	pObj->Load(const_cast<char*>(pType->strSeason[0].c_str()));
	pInfo->pObj = pObj;
	pInfo->idType = pType->id;
	pInfo->nDir = pType->id % 10;
	pInfo->nRangeX = pType->nBaseX;
	pInfo->nRangeY = pType->nBaseY;
	pInfo->nScopeX = 0;
	pInfo->nScopeY = 0;
	pInfo->pSetForbidTerrain = &pType->setForbidTerrain;
	CMyPos posCell = { pInfo->nPosX, pInfo->nPosY };
	pObj->SetPos(posCell);
	pInfo->nKind = 2;
	if (id == MOUSE_PLAYER_ID)
		pObj->SetFixed(false);
	return true;
}

BOOL CCastleMapObjManager::CreateBuilding(CASTLEMAPOBJ_INFO* pInfo, OBJID idType, int nPosX, int nPosY, BOOL bFlag)
{
	CastleObjTypeInfo* pType = MyGameDataImpQuery()->GetBuildingType(idType);
	if (!pType)
		return false;

	CInteractiveLayer* pLayer = g_objGameMap.GetInteractiveLayer();
	if (pInfo->pObj && pLayer)
		pLayer->DelObj(pInfo->pObj, true);

	C2DMapTerrainObj* pObj = new (std::nothrow) C2DMapTerrainObj;
	pObj->Load(const_cast<char*>(pType->str58[0].c_str()));
	pInfo->pObj = pObj;
	pInfo->pSetForbidTerrain = &pType->setData;
	pInfo->idType = pType->id;
	pInfo->nDir = 0;
	pInfo->nRangeX = pType->dwData0C;
	pInfo->nRangeY = pType->dwData10;
	pInfo->nScopeX = 0;
	pInfo->nScopeY = 0;
	CMyPos posCell = { pInfo->nPosX, pInfo->nPosY };
	pObj->SetPos(posCell);
	pInfo->nKind = (bFlag != 0);
	return true;
}

BOOL CCastleMapObjManager::CreateFurniture(CASTLEMAPOBJ_INFO* pInfo, OBJID idType, int nMode, int nDir, OBJID id, int nPosX, int nPosY)
{
	CastleUnitTypeInfo1* pType = MyGameDataImpQuery()->GetFurniture((int)idType / 10 * 10 + nDir, 0);
	if (!pType)
	{
		pType = MyGameDataImpQuery()->GetFurniture(idType, nMode);
		if (!pType)
			return false;
	}

	CInteractiveLayer* pLayer = g_objGameMap.GetInteractiveLayer();
	if (pInfo->pObj && pLayer)
		pLayer->DelObj(pInfo->pObj, true);

	pInfo->nDir = pType->id % 10;
	C2DMapCastleItem* pObj = new (std::nothrow) C2DMapCastleItem;
	pInfo->pObj = pObj;
	pInfo->pSetForbidTerrain = &pType->setForbidTerrain;
	pInfo->idType = pType->id;
	pInfo->nScopeX = pType->nScopeX;
	pInfo->nScopeY = pType->nScopeY;
	pInfo->nRangeX = pType->nBaseX;
	pInfo->nRangeY = pType->nBaseY;
	pInfo->strAniFile = s_pszCastleItemAni;
	pInfo->strAniTitle = pType->strSeason[0];
	pInfo->nKind = 3;
	pObj->Create(pInfo->strAniFile.c_str(), pInfo->strAniTitle.c_str());
	CMyPos posCell = { pInfo->nPosX, pInfo->nPosY };
	pObj->SetPos(posCell);
	pObj->SetOffset(pType->nCenterX, pType->nCenterY);
	CMySize sizeBase = { pType->nBaseX, pType->nBaseY };
	pObj->SetBase(sizeBase);
	if (id == MOUSE_PLAYER_ID)
		pObj->SetData3C(0);
	return true;
}

BOOL CCastleMapObjManager::AddMapObj(OBJID idType, int nDir, OBJID id, int nPosX, int nPosY, int nKind)
{
	CASTLEMAPOBJ_INFO* pInfo = new (std::nothrow) CASTLEMAPOBJ_INFO;
	pInfo->id = id;
	pInfo->nDir = nDir;
	pInfo->nPosX = nPosX;
	pInfo->nPosY = nPosY;
	pInfo->pObj = NULL;

	BOOL bSuc = false;
	switch (nKind)
	{
	case 0:
		bSuc = this->CreateBuilding(pInfo, idType, nPosX, nPosY, false);
		break;
	case 1:
		bSuc = this->CreateBuilding(pInfo, idType, nPosX, nPosY, true);
		break;
	case 2:
		bSuc = this->CreateScene(pInfo, idType * 10 + nDir, 0, nDir, id, nPosX, nPosY);
		break;
	case 3:
		bSuc = this->CreateFurniture(pInfo, idType * 10 + nDir, 0, nDir, id, nPosX, nPosY);
		break;
	}
	if (!bSuc)
	{
		delete pInfo;
		return false;
	}

	if (id == MOUSE_PLAYER_ID)
		m_pMouseObj = pInfo;
	else
		this->SetMask(pInfo);

	CInteractiveLayer* pLayer = g_objGameMap.GetInteractiveLayer();
	if (pLayer)
		pLayer->AddMapObj(pInfo->pObj);
	m_setObj.push_back(pInfo);
	return true;
}

BOOL CCastleMapObjManager::AddRole(CRole* pRole, OBJID id, OBJID idType, int nPosX, int nPosY, int nKind)
{
	if (!pRole)
		return false;
	CastleUnitNameInfo* pNpcInfo = MyGameDataImpQuery()->GetNpcInfo(idType / 10 % 1000);
	if (!pNpcInfo)
		return false;

	CASTLEMAPOBJ_INFO* pInfo = new (std::nothrow) CASTLEMAPOBJ_INFO;
	pInfo->id = id;
	pInfo->nDir = (int)pRole->m_pIRoleView->GetVariable(_VAR_DIR);
	pInfo->nPosX = nPosX;
	pInfo->nPosY = nPosY;
	pInfo->idType = idType;
	pInfo->pObj = pRole;
	pInfo->nKind = nKind;
	pInfo->pSetForbidTerrain = &pNpcInfo->setForbidTerrain;
	pInfo->nRangeY = 0;
	pInfo->nRangeX = 0;
	pInfo->nScopeY = 0;
	pInfo->nScopeX = 0;
	if (nKind == 5)
	{
		pInfo->nRangeY = pNpcInfo->ucRangeX;
		pInfo->nRangeX = pNpcInfo->ucRangeY;
	}

	if (id == MOUSE_PLAYER_ID)
		m_pMouseObj = pInfo;
	else
		this->SetMask(pInfo);
	m_setObj.push_back(pInfo);
	return true;
}

BOOL CCastleMapObjManager::DelObj(OBJID id)
{
	int nAmount = m_setObj.size();
	for (int i = 0; i < nAmount; i++)
	{
		CASTLEMAPOBJ_INFO* pInfo = m_setObj[i];
		if (pInfo && pInfo->id == id)
		{
			if (pInfo->nKind == 4 || pInfo->nKind == 5)
				g_objPlayerSet.DelPlayer(id, true);
			else
			{
				CInteractiveLayer* pLayer = g_objGameMap.GetInteractiveLayer();
				if (pLayer)
					pLayer->DelObj(pInfo->pObj, true);
			}

			if (id == MOUSE_PLAYER_ID)
				m_pMouseObj = NULL;
			else
				this->ClearMask(pInfo);

			m_setObj.erase(m_setObj.begin() + i);
			delete pInfo;
			return true;
		}
	}
	return false;
}

int CCastleMapObjManager::GetDir(OBJID id)
{
	int nAmount = m_setObj.size();
	for (int i = 0; i < nAmount; i++)
	{
		CASTLEMAPOBJ_INFO* pInfo = m_setObj[i];
		if (pInfo && pInfo->id == id)
		{
			switch (pInfo->nKind)
			{
			case 2:
			case 3:
				return pInfo->nDir;
			case 4:
			case 5:
				return ((CRole*)pInfo->pObj)->GetDir();
			}
			return 0;
		}
	}
	return 0;
}

int CCastleMapObjManager::SetDir(OBJID id, int nDir)
{
	int nAmount = m_setObj.size();
	for (int i = 0; i < nAmount; i++)
	{
		CASTLEMAPOBJ_INFO* pInfo = m_setObj[i];
		if (pInfo && pInfo->id == id)
		{
			if (pInfo->nDir == nDir)
				return nDir;
			if (id != MOUSE_PLAYER_ID)
				this->ClearMask(pInfo);

			int nMode = (nDir >= pInfo->nDir) + 1;
			int nNewDir = nDir < 0 ? 7 : nDir;
			switch (pInfo->nKind)
			{
			case 0:
			case 1:
				return nDir;
			case 2:
				if (!this->CreateScene(pInfo, pInfo->idType, nMode, nNewDir, pInfo->id, pInfo->nPosX, pInfo->nPosY))
					return nDir;
				break;
			case 3:
				if (!this->CreateFurniture(pInfo, pInfo->idType, nMode, nNewDir, pInfo->id, pInfo->nPosX, pInfo->nPosY))
					return nDir;
				break;
			case 4:
			case 5:
				{
					nNewDir = nNewDir % 8;
					if (pInfo->pObj)
						((CRole*)pInfo->pObj)->SetDir(nNewDir);
					return nNewDir;
				}
			}

			if (id != MOUSE_PLAYER_ID)
				this->SetMask(pInfo);
			CInteractiveLayer* pLayer = g_objGameMap.GetInteractiveLayer();
			if (pLayer)
				pLayer->AddMapObj(pInfo->pObj);
			return pInfo->nDir;
		}
	}
	return 0;
}

void CCastleMapObjManager::ClearMask(CASTLEMAPOBJ_INFO* pInfo)
{
	if (!pInfo || pInfo->nKind == 0 || pInfo->nKind == 5)
		return;
	if (pInfo->nKind == 4)
	{
		if (g_objGameMap.GetGroundMask(pInfo->nPosX, pInfo->nPosY) == 1)
			g_objGameMap.SetGroundMask(pInfo->nPosX, pInfo->nPosY, 0);
		return;
	}
	if (pInfo->nKind == 3)
	{
		RECT rcObj;
		rcObj.left = pInfo->nPosX - pInfo->nRangeX;
		rcObj.right = pInfo->nPosX + pInfo->nRangeX;
		rcObj.top = pInfo->nPosY - pInfo->nRangeY;
		rcObj.bottom = pInfo->nPosY + pInfo->nRangeY;
		int nAmount = m_setObj.size();
		for (int i = 0; i < nAmount; i++)
		{
			CASTLEMAPOBJ_INFO* pScene = m_setObj[i];
			if (pScene && pScene->nKind == 2 && pScene->id != MOUSE_PLAYER_ID)
			{
				RECT rcScene;
				rcScene.left = pScene->nPosX - pScene->nRangeX;
				rcScene.right = pScene->nPosX + pScene->nRangeX;
				rcScene.top = pScene->nPosY - pScene->nRangeY;
				rcScene.bottom = pScene->nPosY + pScene->nRangeY;
				RECT rc;
				if (::IntersectRect(&rc, &rcObj, &rcScene))
					return;
			}
		}
	}
	for (int nPosX = pInfo->nPosX - pInfo->nRangeX; nPosX <= pInfo->nPosX + pInfo->nRangeX; nPosX++)
	{
		for (int nPosY = pInfo->nPosY - pInfo->nRangeY; nPosY <= pInfo->nPosY + pInfo->nRangeY; nPosY++)
		{
			if (g_objGameMap.GetGroundMask(nPosX, nPosY) == 1)
				g_objGameMap.SetGroundMask(nPosX, nPosY, 0);
		}
	}
}

void CCastleMapObjManager::SetMask(CASTLEMAPOBJ_INFO* pInfo)
{
	if (!pInfo || pInfo->nKind == 5 || pInfo->nKind == 0 || pInfo->nKind == 1 || pInfo->nKind == 2)
		return;
	if (pInfo->nKind == 4)
	{
		g_objGameMap.SetGroundMask(pInfo->nPosX, pInfo->nPosY, 0);
		return;
	}
	for (int nPosX = pInfo->nPosX - pInfo->nRangeX; nPosX <= pInfo->nPosX + pInfo->nRangeX; nPosX++)
	{
		for (int nPosY = pInfo->nPosY - pInfo->nRangeY; nPosY <= pInfo->nPosY + pInfo->nRangeY; nPosY++)
			g_objGameMap.SetGroundMask(nPosX, nPosY, 1);
	}
}

void CCastleMapObjManager::SetPos(OBJID id, int nPosX, int nPosY)
{
	int nAmount = m_setObj.size();
	for (int i = 0; i < nAmount; i++)
	{
		CASTLEMAPOBJ_INFO* pInfo = m_setObj[i];
		if (pInfo && pInfo->id == id)
		{
			CMyPos posCell = { nPosX, nPosY };
			pInfo->pObj->SetPos(posCell);
			if (id == MOUSE_PLAYER_ID)
			{
				if (pInfo->nKind == 4 || pInfo->nKind == 5)
				{
					int nWorldX = nPosX, nWorldY = nPosY;
					g_objGameMap.Cell2World(nPosX, nPosY, nWorldX, nWorldY);
					((CRole*)pInfo->pObj)->m_Info.posWorld.x = nWorldX;
					((CRole*)pInfo->pObj)->m_Info.posWorld.y = nWorldY;
				}
				pInfo->nPosX = nPosX;
				pInfo->nPosY = nPosY;
				return;
			}
			this->ClearMask(pInfo);
			pInfo->nPosX = nPosX;
			pInfo->nPosY = nPosY;
			this->SetMask(pInfo);
			return;
		}
	}
}

void CCastleMapObjManager::GetPos(OBJID id, CMyPos& posCell)
{
	int nAmount = m_setObj.size();
	for (int i = 0; i < nAmount; i++)
	{
		CASTLEMAPOBJ_INFO* pInfo = m_setObj[i];
		if (pInfo && pInfo->id == id)
		{
			posCell.x = pInfo->nPosX;
			posCell.y = pInfo->nPosY;
			return;
		}
	}
}

BOOL CCastleMapObjManager::IsFocus(OBJID id)
{
	int nAmount = m_setObj.size();
	for (int i = 0; i < nAmount; i++)
	{
		CASTLEMAPOBJ_INFO* pInfo = m_setObj[i];
		if (pInfo && pInfo->id == id)
			return pInfo->pObj->IsFocus();
	}
	return false;
}

void CCastleMapObjManager::ProcessMouseObj()
{
	if (!m_pMouseObj)
		return;
	m_setRect.clear();

	RECT rcMouse;
	rcMouse.left = m_pMouseObj->nPosX - m_pMouseObj->nRangeX;
	rcMouse.right = m_pMouseObj->nPosX + m_pMouseObj->nRangeX + 1;
	rcMouse.top = m_pMouseObj->nPosY - m_pMouseObj->nRangeY;
	rcMouse.bottom = m_pMouseObj->nPosY + m_pMouseObj->nRangeY + 1;

	int nHeroX = g_objHero.m_Info.posMap.x;
	int nHeroY = g_objHero.m_Info.posMap.y;
	if (m_pMouseObj->nKind != 5 && nHeroX >= rcMouse.left && nHeroX < rcMouse.right
			&& nHeroY >= rcMouse.top && nHeroY < rcMouse.bottom)
	{
		RECT rc = { nHeroX, nHeroY, nHeroX + 1, nHeroY + 1 };
		m_setRect.push_back(rc);
	}

	BOOL bCheckMask = false;
	int nKind = m_pMouseObj->nKind;
	if (nKind == 3)
	{
		RECT rcScope;
		rcScope.left = m_pMouseObj->nPosX - m_pMouseObj->nScopeX;
		rcScope.right = m_pMouseObj->nPosX + m_pMouseObj->nScopeX + 1;
		rcScope.top = m_pMouseObj->nPosY - m_pMouseObj->nScopeY;
		rcScope.bottom = m_pMouseObj->nPosY + m_pMouseObj->nScopeY + 1;

		BOOL bInScene = false;
		int nAmount = m_setObj.size();
		for (int i = 0; i < nAmount; i++)
		{
			CASTLEMAPOBJ_INFO* pInfo = m_setObj[i];
			if (!pInfo || pInfo->id == MOUSE_PLAYER_ID)
				continue;
			if (pInfo->nKind == 3 && (pInfo->nScopeX > 0 || pInfo->nScopeY > 0))
			{
				RECT rcObjScope;
				rcObjScope.left = pInfo->nPosX - pInfo->nScopeX;
				rcObjScope.top = pInfo->nPosY - pInfo->nScopeY;
				rcObjScope.right = pInfo->nPosX + pInfo->nScopeX + 1;
				rcObjScope.bottom = pInfo->nPosY + pInfo->nScopeY + 1;
				RECT rc;
				if (::IntersectRect(&rc, &rcScope, &rcObjScope))
					m_setRect.push_back(rc);
				RECT rcObj;
				rcObj.left = pInfo->nPosX - pInfo->nRangeX;
				rcObj.right = pInfo->nPosX + pInfo->nRangeX + 1;
				rcObj.top = pInfo->nPosY - pInfo->nRangeY;
				rcObj.bottom = pInfo->nPosY + pInfo->nRangeY + 1;
				if (::IntersectRect(&rc, &rcMouse, &rcObj))
					m_setRect.push_back(rc);
			}
			else if (pInfo->nKind == 2)
			{
				if (bInScene)
					continue;
				RECT rcObj;
				rcObj.left = pInfo->nPosX - pInfo->nRangeX;
				rcObj.right = pInfo->nPosX + pInfo->nRangeX + 1;
				rcObj.top = pInfo->nPosY - pInfo->nRangeY;
				rcObj.bottom = pInfo->nPosY + pInfo->nRangeY + 1;
				RECT rc;
				if (::IntersectRect(&rc, &rcMouse, &rcObj))
				{
					if (rc.left == rcMouse.left && rc.top == rcMouse.top && rc.right == rcMouse.right && rc.bottom == rcMouse.bottom)
						bInScene = true;
					else
					{
						m_setRect.push_back(rc);
						bInScene = false;
					}
				}
			}
			else if (pInfo->nKind == 5)
			{
				RECT rcObj;
				rcObj.left = pInfo->nPosX - pInfo->nRangeX;
				rcObj.right = pInfo->nPosX + pInfo->nRangeX + 1;
				rcObj.top = pInfo->nPosY - pInfo->nRangeY;
				rcObj.bottom = pInfo->nPosY + pInfo->nRangeY + 1;
				RECT rc;
				if (::IntersectRect(&rc, &rcMouse, &rcObj)
						&& rc.left == rcObj.left && rc.top == rcObj.top && rc.right == rcObj.right && rc.bottom == rcObj.bottom)
					m_setRect.push_back(rc);
			}
			else
			{
				RECT rcObj;
				rcObj.left = pInfo->nPosX - pInfo->nRangeX;
				rcObj.right = pInfo->nPosX + pInfo->nRangeX + 1;
				rcObj.top = pInfo->nPosY - pInfo->nRangeY;
				rcObj.bottom = pInfo->nPosY + pInfo->nRangeY + 1;
				RECT rc;
				if (::IntersectRect(&rc, &rcMouse, &rcObj))
					m_setRect.push_back(rc);
			}
		}
		if (!bInScene)
			bCheckMask = true;
	}
	else if (nKind == 2 || nKind == 1 || nKind == 0)
	{
		bCheckMask = true;
		int nAmount = m_setObj.size();
		for (int i = 0; i < nAmount; i++)
		{
			CASTLEMAPOBJ_INFO* pInfo = m_setObj[i];
			if (!pInfo || pInfo->id == MOUSE_PLAYER_ID || pInfo->nKind != 5)
				continue;
			RECT rcObj;
			rcObj.left = pInfo->nPosX - pInfo->nRangeX;
			rcObj.right = pInfo->nPosX + pInfo->nRangeX + 1;
			rcObj.top = pInfo->nPosY - pInfo->nRangeY;
			rcObj.bottom = pInfo->nPosY + pInfo->nRangeY + 1;
			RECT rc;
			if (::IntersectRect(&rc, &rcMouse, &rcObj)
					&& rc.left == rcObj.left && rc.top == rcObj.top && rc.right == rcObj.right && rc.bottom == rcObj.bottom)
				m_setRect.push_back(rc);
		}
	}
	else if (nKind == 4 || nKind == 5)
	{
		if (nKind == 5)
		{
			BOOL bAllMasked = true;
			for (int nPosX = m_pMouseObj->nPosX - m_pMouseObj->nRangeX; nPosX <= m_pMouseObj->nPosX + m_pMouseObj->nRangeX; nPosX++)
			{
				for (int nPosY = m_pMouseObj->nPosY - m_pMouseObj->nRangeY; nPosY <= m_pMouseObj->nPosY + m_pMouseObj->nRangeY; nPosY++)
				{
					if (!g_objGameMap.GetGroundMask(nPosX, nPosY))
						bAllMasked = false;
				}
			}
			if (bAllMasked)
				m_setRect.push_back(rcMouse);
		}

		bCheckMask = (m_pMouseObj->nKind == 4);
		int nAmount = m_setObj.size();
		for (int i = 0; i < nAmount; i++)
		{
			CASTLEMAPOBJ_INFO* pInfo = m_setObj[i];
			if (!pInfo || pInfo->id == MOUSE_PLAYER_ID)
				continue;
			if (pInfo->nKind == 4 || pInfo->nKind == 5)
			{
				if (pInfo->nPosX == m_pMouseObj->nPosX && pInfo->nPosY == m_pMouseObj->nPosY)
				{
					RECT rc = { pInfo->nPosX, pInfo->nPosY, pInfo->nPosX + 1, pInfo->nPosY + 1 };
					m_setRect.push_back(rc);
				}
			}
			else
			{
				if (m_pMouseObj->nKind != 5)
					continue;
				RECT rcObj;
				rcObj.left = pInfo->nPosX - pInfo->nRangeX;
				rcObj.right = pInfo->nPosX + pInfo->nRangeX + 1;
				rcObj.top = pInfo->nPosY - pInfo->nRangeY;
				rcObj.bottom = pInfo->nPosY + pInfo->nRangeY + 1;
				RECT rc;
				if (::IntersectRect(&rc, &rcMouse, &rcObj)
						&& rc.left == rcMouse.left && rc.top == rcMouse.top && rc.right == rcMouse.right && rc.bottom == rcMouse.bottom)
					m_setRect.push_back(rcMouse);
			}
		}
	}
	else
		bCheckMask = true;

	for (int nPosX = m_pMouseObj->nPosX - m_pMouseObj->nRangeX - 1; nPosX <= m_pMouseObj->nPosX + m_pMouseObj->nRangeX + 1; nPosX++)
	{
		for (int nPosY = m_pMouseObj->nPosY - m_pMouseObj->nRangeY - 1; nPosY <= m_pMouseObj->nPosY + m_pMouseObj->nRangeY + 1; nPosY++)
		{
			unsigned short usTerrain = g_objGameMap.GetTerrain(nPosX, nPosY);
			if ((bCheckMask && g_objGameMap.GetGroundMask(nPosX, nPosY))
					|| CCastleMapObjManager::IsForbidTerrain(usTerrain, m_pMouseObj->pSetForbidTerrain))
			{
				RECT rc = { nPosX, nPosY, nPosX + 1, nPosY + 1 };
				m_setRect.push_back(rc);
			}
		}
	}
}

void CCastleMapObjManager::ShowCell(int nPosX, int nPosY, DWORD dwColor)
{
	CMyPos posScr;
	g_objGameMap.Cell2Screen(nPosX, nPosY, posScr.x, posScr.y);
	g_objGameMap.MapScaleShowPos(posScr.x, posScr.y);
	CMyPos posA, posB, posC, posD;
	posA.x = (int)(posScr.x - g_objGameMap.GetScale() * 0.25f);
	posB.y = (int)(posScr.y - g_objGameMap.GetScale() * 0.125f);
	posC.y = (int)(g_objGameMap.GetScale() * 0.125f + posScr.y + 0.5f);
	posD.x = (int)(g_objGameMap.GetScale() * 0.25f + posScr.x + 0.5f);
	posA.y = posScr.y;
	posB.x = posScr.x;
	posC.x = posScr.x;
	posD.y = posScr.y;
	CMyBitmap::ShowBlock(posA, posB, posC, posD, dwColor);
}

void CCastleMapObjManager::Show()
{
	if (!m_pMouseObj)
		return;
	if (m_pMouseObj->nKind == 3 && (m_pMouseObj->nScopeX > 0 || m_pMouseObj->nScopeY > 0))
	{
		for (int nPosX = m_pMouseObj->nPosX - m_pMouseObj->nScopeX; nPosX < m_pMouseObj->nPosX + m_pMouseObj->nScopeX + 1; nPosX++)
		{
			for (int nPosY = m_pMouseObj->nPosY - m_pMouseObj->nScopeY; nPosY < m_pMouseObj->nPosY + m_pMouseObj->nScopeY + 1; nPosY++)
				this->ShowCell(nPosX, nPosY, 0xFFFFFF00);
		}
	}
	for (int nPosX = m_pMouseObj->nPosX - m_pMouseObj->nRangeX - 1; nPosX < m_pMouseObj->nPosX + m_pMouseObj->nRangeX + 2; nPosX++)
	{
		for (int nPosY = m_pMouseObj->nPosY - m_pMouseObj->nRangeY - 1; nPosY < m_pMouseObj->nPosY + m_pMouseObj->nRangeY + 2; nPosY++)
			this->ShowCell(nPosX, nPosY, 0xFF00FF00);
	}
	if (m_setRect.size() != 0)
	{
		for (std::vector<RECT>::iterator it = m_setRect.begin(); it != m_setRect.end(); it++)
		{
			for (int nPosX = it->left; nPosX < it->right; nPosX++)
			{
				for (int nPosY = it->top; nPosY < it->bottom; nPosY++)
					this->ShowCell(nPosX, nPosY, 0xFFFF0000);
			}
		}
		m_pMouseObj->pObj->SetARGB(0xFFFF0000);
	}
	else
		m_pMouseObj->pObj->SetARGB(0xFFFFFFFF);
}

void CCastleMapObjManager::SetARGB(OBJID id, DWORD dwARGB)
{
	int nAmount = m_setObj.size();
	for (int i = 0; i < nAmount; i++)
	{
		CASTLEMAPOBJ_INFO* pInfo = m_setObj[i];
		if (pInfo && pInfo->id == id)
		{
			pInfo->pObj->SetARGB(dwARGB);
			return;
		}
	}
}

BOOL CCastleMapObjManager::CanPlace()
{
	return m_setRect.size() == 0;
}

BOOL CCastleMapObjManager::IsForbidTerrain(DWORD dwTerrain, std::vector<int>* pSetTerrain)
{
	if (pSetTerrain)
	{
		for (unsigned int i = 0; i < pSetTerrain->size(); i++)
		{
			if ((*pSetTerrain)[i] == (int)(dwTerrain & 0xFFFF))
				return true;
		}
	}
	return false;
}
