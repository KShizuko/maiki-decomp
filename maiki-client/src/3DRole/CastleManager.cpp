#include "CastleManager.h"
#include "AllMsg.h"
#include "Hero.h"
#include "Player.h"
#include "WanderNpc.h"
#include "GamePlayerSet.h"
#include "3DGameMap.h"
#include "Path.h"
#include "AutoRun.h"
#include "GameDataSet.h"
#include "3DRoleData.h"
#include "3DRoleDataEx.h"
#include "GameMsg.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#include "FeatureHub.h"
static const char*	s_pszBuildingAni	="ani\\CastileBuilding.ani";

static CCastleManager*	s_pCastleManager	=NULL;

CCastleManager::CCastleManager()
{
	this->Reset();
}

CCastleManager::~CCastleManager()
{

}

ICastleManager* CCastleManager::GetInstance()
{
	if (!s_pCastleManager)
		s_pCastleManager	=new (std::nothrow) CCastleManager;
	return s_pCastleManager;
}

ICastleManager* CastleManagerQuery()
{
	return CCastleManager::GetInstance();
}

void CCastleManager::Destroy()
{
	delete s_pCastleManager;
	s_pCastleManager	=NULL;
}

void CastleManagerDestroy()
{
	CCastleManager::Destroy();
}

void CCastleManager::Reset()
{
	m_idEffect238	=0;
	m_dwFlag230		=0;
	m_dwData234		=0;
	m_dwData244		=0;
	m_bData04		=false;
	m_dwData264		=0;
	memset(m_szName254, 0, sizeof(m_szName254));
}

void CCastleManager::Init()
{
	m_idNext[0]	=4000020000u;
	m_idNext[1]	=4000030000u;
	m_idNext[2]	=4000040000u;
	m_idNext[3]	=4000050000u;
	m_idNext[4]	=4000060000u;
	m_idNext[5]	=4000070000u;
	m_idNext[6]	=4000000002u;
	memset(m_dwCastleData, 0, sizeof(m_dwCastleData));
	memset(m_szCastleText, 0, sizeof(m_szCastleText));
	m_bScaleFlag	=1;
	m_id1A0			=0;
	m_dwData1A8		=0;
	m_dwData1A4		=0;
	g_objGameMap.ClearCastleMapObj();
	m_objObjSet.Clear();
	m_objUnitSet.Clear();
	m_setTask17C.clear();
	m_setTask18C.clear();
	m_setItem.clear();
	m_setPair1F0.clear();
	m_idEffect238	=0;
	m_dwFlag230		=0;
	m_dwData234		=0;
	m_dwState		=0;
	m_bData04		=false;
	m_dwData264		=0;
	::PostCmd(CMD_NORMAL + 1202, 0);
}

CMyPos CCastleManager::FindFreePos(OBJID idType, int nPosX, int nPosY, int nRangeX, int nRangeY)
{
	CMyPos pos;
	if (g_objGameMap.GetGroundMask(nPosX, nPosY) == 1)
	{
		for (int x = nPosX - nRangeX; x <= nPosX + nRangeX; x++)
		{
			for (int y = nPosY - nRangeY; y <= nPosY + nRangeY; y++)
			{
				if (g_objGameMap.GetGroundMask(x, y) == 0)
				{
					pos.x = x;
					pos.y = y;
					return pos;
				}
			}
		}
	}
	pos.x = nPosX;
	pos.y = nPosY;
	return pos;
}

void CCastleManager::Reinit()
{
	this->Init();
}

void CCastleManager::SetObjByDigits(int nIndex, DWORD dwValue)
{
	char szValue[128] = "";
	_itoa(dwValue, szValue, 10);
	int nLen = strlen(szValue);
	if (nLen > 9)
		return;
	for (int i = 0; i < nLen; i++)
	{
		char szDigit[2] = {0, 0};
		strncpy(szDigit, szValue + i, 1);
		szDigit[1] = 0;
		OBJID idType = atoi(szDigit) + (nIndex * 100 + nLen * 10 + 110000) - i * 10;
		if (idType % 10 != 0)
		{
			OBJID id = this->GetId(6);
			if (this->CreateRole(id, idType, 0, 0, 6))
			{
				this->SetRoleData(id, idType);
				m_objObjSet.Add(idType, id, idType, NULL);
			}
		}
	}
}

void CCastleManager::AddUnit(DWORD dwData, OBJID idType, WORD usPosX, WORD usPosY)
{
	int nKind = this->GetKind(idType);
	OBJID id = this->GetId(nKind);
	if (!this->CreateRole(id, idType, usPosX, usPosY, nKind))
		return;
	this->SetRoleData(id, dwData);
	CMyPos posCell = {usPosX, usPosY};
	m_objUnitSet.Add(idType, id, dwData, posCell);
	if (nKind == 2)
		m_objObjSet.Add(idType, id, dwData, &posCell);
}

void CCastleManager::DelRole(OBJID id, BOOL bList)
{
	g_objGameMap.DelCastleMapObj(id);
	g_objPlayerSet.DelPlayer(id, true);
	if (bList)
	{
		m_objObjSet.Del(id);
		m_objUnitSet.Del(id);
	}
}

IAni* CCastleManager::LoadAni(int nIndex)
{
	char szTitle[256];
	sprintf(szTitle, "%d", nIndex);
	return GameDataSetQuery()->GetDataAni(s_pszBuildingAni, szTitle, EXIGENCE_IMMEDIATE, 30000);
}

int CCastleManager::GetKind(OBJID idType)
{
	if (idType / 100000)
		return 6;
	return idType / 10000;
}

IAni* CCastleManager::GetIcon(OBJID idType)
{
	int nKind = this->GetKind(idType);
	if (nKind == 3 || nKind == 4 || nKind == 5)
		idType = idType / 10 * 10;
	return RoleDataQuery()->GetItemMinIcon(idType + 200000, EXIGENCE_NORMAL);
}

BOOL CCastleManager::IsState0()
{
	return this->GetState() == 0;
}

int CCastleManager::GetObjAmount()
{
	return m_objObjSet.GetAmount();
}

CastleObj* CCastleManager::GetObjByIndex(int nIndex)
{
	return m_objObjSet.GetObjByIndex(nIndex);
}

CastleObj* CCastleManager::GetObj(OBJID id)
{
	return m_objObjSet.GetObj(id);
}

BOOL CCastleManager::TestUpgrade(OBJID id, int* pnResult)
{
	CastleObj* pObj = this->GetObj(id);
	if (!pObj)
		return false;

	CastleObj objNext;
	if (!this->GetNextLevelObj(pObj->idType, &objNext))
		return false;

	if (g_objHero.GetMoney() < objNext.dwData30)
	{
		*pnResult = 1;
		return false;
	}
	if (!g_objHero.TestEmoney(objNext.dwData34, true))
	{
		*pnResult = 1;
		return false;
	}
	if ((DWORD)g_objHero.m_dataData664C.GetValue() < objNext.dwData38)
	{
		*pnResult = 1;
		return false;
	}
	if (CastleManagerQuery()->GetCastleData(3) < objNext.ucData2B)
	{
		*pnResult = 2;
		return false;
	}
	if (pObj->dwData3C)
	{
		for (int i = 0; i < (WORD)m_objObjSet.GetAmount(); i++)
		{
			CastleObj* pOther = m_objObjSet.GetObjByIndex(i);
			if (pOther && pOther->dwData3C / 10 == pOther->idType / 10)
				return true;
		}
		*pnResult = 3;
		return false;
	}
	return true;
}

BOOL CCastleManager::GetNextLevelObj(OBJID idType, CastleObj* pObj)
{
	if (idType % 10 >= 9)
		return false;
	const CastleObjTypeInfo* pInfo = MyGameDataImpQuery()->GetBuildingType(idType + 1);
	if (!pInfo)
		return false;
	pObj->id		=0;
	pObj->dwData20	=0;
	pObj->dwData3C	=pInfo->dwDataAC;
	pObj->idType	=pInfo->id;
	pObj->ucData28	=pInfo->ucData15;
	pObj->dwData24	=pInfo->dwData98;
	pObj->ucData29	=pInfo->ucData14;
	pObj->ucData2B	=pInfo->ucData9C;
	pObj->ucData2C	=pInfo->ucData9D;
	pObj->dwData34	=pInfo->dwDataA4;
	pObj->dwData30	=pInfo->dwDataA0;
	pObj->dwData38	=pInfo->dwDataA8;
	pObj->pszStr2	=pInfo->str18.c_str();
	pObj->pszStr3	=pInfo->str48.c_str();
	pObj->pszStr1	=pInfo->str38.c_str();
	pObj->pszStr0	=pInfo->str18.c_str();
	return true;
}

BOOL CCastleManager::GetObjInfo(OBJID idType, CastleObj* pObj)
{
	const CastleObjTypeInfo* pInfo = MyGameDataImpQuery()->GetBuildingType(idType);
	if (!pInfo)
		return false;
	pObj->id		=0;
	pObj->dwData20	=0;
	pObj->dwData3C	=pInfo->dwDataAC;
	pObj->idType	=pInfo->id;
	pObj->ucData28	=pInfo->ucData15;
	pObj->dwData24	=pInfo->dwData98;
	pObj->ucData2A	=pInfo->ucData16;
	pObj->ucData29	=pInfo->ucData14;
	pObj->ucData2B	=pInfo->ucData9C;
	pObj->ucData2C	=pInfo->ucData9D;
	pObj->dwData34	=pInfo->dwDataA4;
	pObj->dwData30	=pInfo->dwDataA0;
	pObj->dwData38	=pInfo->dwDataA8;
	pObj->pszStr2	=pInfo->str18.c_str();
	pObj->pszStr3	=pInfo->str48.c_str();
	pObj->pszStr1	=pInfo->str38.c_str();
	pObj->pszStr0	=pInfo->str18.c_str();
	return true;
}

void CCastleManager::Upgrade(OBJID id)
{
	CastleObj* pObj = m_objObjSet.GetObj(id);
	if (!pObj)
		return;
	OBJID idOld = pObj->idType;
	OBJID idType = idOld + 1;
	if (idType % 10 == 0)
		return;
	this->DelRole(id, false);
	if (!this->CreateRole(pObj->id, idType, 0, 0, 6))
		return;
	m_objObjSet.Update(pObj->id, idType, pObj->dwData20, 0, 0);
	::PostCmd(CMD_NORMAL + 855, pObj->id);
	::PostCmd(CMD_NORMAL + 864, 0);
	CMsg1032 msg;
	if (msg.Create(14, this->GetCastleData(0), 0, 0, 0, idOld, 0))
		msg.Send();
}

void CCastleManager::GetObjBelowLevel(VECTOR_CASTLEOBJ& setObj)
{
	int nLevel = this->GetCastleData(3) + 1;
	int nAmount = (WORD)m_objObjSet.GetAmount();
	for (int i = 0; i < nAmount; i++)
	{
		CastleObj* pObj = m_objObjSet.GetObjByIndex(i);
		if (pObj && pObj->ucData2C < nLevel)
			setObj.push_back(pObj);
	}
}

BOOL CCastleManager::GoTo(const char* pszDest, const CMyPos& posTarget)
{
	int nWorldX, nWorldY;
	g_objHero.GetActionEndPos(nWorldX, nWorldY);
	CMyPos posHero;
	g_objGameMap.World2Cell(nWorldX, nWorldY, posHero.x, posHero.y);
	int nDeltaX = posHero.x - posTarget.x;
	int nDeltaY = posHero.y - posTarget.y;
	int nDistX = abs(nDeltaX);
	int nDistY = abs(nDeltaY);
	int nStepX = 0;
	if (nDeltaX != 0)
		nStepX = nDeltaX / nDistX;
	int nStepY = 0;
	if (nDeltaY != 0)
		nStepY = nDeltaY / nDistY;
	if (nDistX < 5 && nDistY < 5)
	{
		::PostCmd(CMD_NORMAL + 607, 4);
		return true;
	}

	CMyPos pos = posTarget;
	int nTimes;
	for (nTimes = 99; nTimes >= 0; nTimes--)
	{
		if (g_objGameMap.GetGroundMask(pos.x, pos.y) == 0)
			break;
		if (nDistX-- > 0)
			pos.x += nStepX;
		if (nDistY-- > 0)
			pos.y += nStepY;
	}
	if (nTimes < 0)
		return false;

	if (g_objGameMap.Outof9Block(posHero, pos))
	{
		this->SendCmd40(&pos);
		return true;
	}
	CPath objPath;
	if (g_objGameMap.FindPath(objPath, posHero, pos, 100, NULL))
	{
		if (g_objHero.QueryAutoRun()->Start(pos.x, pos.y, pszDest, false) == 2)
			::PostCmd(CMD_NORMAL + 607, 4);
	}
	else
	{
		this->SendCmd40(&pos);
	}
	return true;
}

int CCastleManager::GetUnitAmount()
{
	return m_objUnitSet.GetAmount();
}

CastleUnit* CCastleManager::GetUnitByIndex(int nIndex)
{
	return m_objUnitSet.GetUnitByIndex(nIndex);
}

int CCastleManager::GetTypeIdAmount()
{
	return m_objUnitSet.GetTypeIdAmount();
}

OBJID CCastleManager::GetTypeIdByIndex(int nIndex)
{
	return m_objUnitSet.GetTypeIdByIndex(nIndex);
}

BOOL CCastleManager::IsTypeChanged(OBJID idType)
{
	switch (this->GetKind(idType))
	{
	case 0:
		{
			const CastleUnitTypeInfo0* pInfo = MyGameDataImpQuery()->GetScene(idType, 2);
			if (!pInfo)
				return false;
			return pInfo->id != idType;
		}
	case 1:
		{
			const CastleUnitTypeInfo1* pInfo = MyGameDataImpQuery()->GetFurniture(idType, 2);
			if (!pInfo)
				return false;
			return pInfo->id != idType;
		}
	case 3:
	case 4:
	case 5:
		return true;
	}
	return false;
}

void CCastleManager::SetRoleData(OBJID id, DWORD dwData)
{
	m_mapRoleData[id] = dwData;
}

BOOL CCastleManager::GetRoleData(OBJID id, DWORD* pdwData)
{
	MAP_CASTLEROLEDATA::iterator it = m_mapRoleData.find(id);
	if (it == m_mapRoleData.end())
		return false;
	*pdwData = it->second;
	return true;
}

BOOL CCastleManager::GetRoleByData(DWORD dwData, OBJID* pid)
{
	for (MAP_CASTLEROLEDATA::iterator it = m_mapRoleData.begin(); it != m_mapRoleData.end(); it++)
	{
		if (it->second == dwData)
		{
			*pid = it->first;
			return true;
		}
	}
	return false;
}

void CCastleManager::ApplyBuild(OBJID id, BYTE ucLevel, WORD usPosX, WORD usPosY)
{
	for (UINT i = 0; i < m_setTask17C.size(); i++)
	{
		if (m_setTask17C[i].id != id)
			continue;
		CASTLE_TASK& task = m_setTask17C[i];
		task.dwState = 2;
		int nKind = this->GetKind(task.idType);
		OBJID idType = task.idType / 10 * 10 + ucLevel;
		if (!this->CreateRole(id, idType, usPosX, usPosY, nKind))
			return;
		CMyPos posCell = {usPosX, usPosY};
		m_objUnitSet.Add(task.idType, id, task.dwData, posCell);
		if (nKind == 2)
			m_objObjSet.Add(task.idType, id, task.dwData, &posCell);
		this->PostChange(task.id, nKind == 2);
		m_bData04 = true;
		CMsg1032 msg;
		if (msg.Create(20, task.dwData, usPosX, usPosY, ucLevel, id, this->GetCastleData(0)))
			msg.Send();
		return;
	}
}

void CCastleManager::ApplyChange(OBJID id, BYTE ucLevel, WORD usPosX, WORD usPosY)
{
	for (UINT i = 0; i < m_setTask17C.size(); i++)
	{
		if (m_setTask17C[i].id != id)
			continue;
		CASTLE_TASK& task = m_setTask17C[i];
		task.dwState = 2;
		OBJID idType = task.idType / 10 * 10 + ucLevel;
		int nKind = this->GetKind(idType);
		if (!this->CreateRole(task.id, idType, usPosX, usPosY, nKind))
			return;
		CMsg1032 msg;
		if (msg.Create(22, task.dwData, usPosX, usPosY, ucLevel, 0, this->GetCastleData(0)))
			msg.Send();
		m_objUnitSet.Update(task.id, idType, task.dwData, usPosX, usPosY);
		m_objObjSet.Update(task.id, idType, task.dwData, usPosX, usPosY);
		this->PostChange(task.id, nKind == 2);
		this->DelTask(task.id);
		return;
	}
}

void CCastleManager::ApplyLevel(OBJID id, BYTE ucLevel)
{
	for (UINT i = 0; i < m_setTask17C.size(); i++)
	{
		if (m_setTask17C[i].id != id)
			continue;
		CASTLE_TASK& task = m_setTask17C[i];
		task.dwState = 2;
		OBJID idType = task.idType / 10 * 10 + ucLevel;
		int nKind = this->GetKind(idType);
		if (!this->CreateRole(task.id, idType, task.nPosX, task.nPosY, nKind))
			return;
		CMsg1032 msg;
		if (msg.Create(23, task.dwData, 0, 0, ucLevel, 0, this->GetCastleData(0)))
			msg.Send();
		m_objUnitSet.Update(task.id, idType, task.dwData, (WORD)task.nPosX, (WORD)task.nPosY);
		m_objObjSet.Update(task.id, idType, task.dwData, (WORD)task.nPosX, (WORD)task.nPosY);
		this->PostChange(task.id, nKind == 2);
		this->DelTask(task.id);
		return;
	}
}

void CCastleManager::ApplyRemove(OBJID id)
{
	this->DelRole(id, true);
	for (UINT i = 0; i < m_setTask18C.size(); i++)
	{
		if (m_setTask18C[i].id != id)
			continue;
		m_setTask18C[i].dwState = 2;
		CMsg1032 msg;
		if (msg.Create(21, m_setTask18C[i].dwData, 0, 0, 0, 0, this->GetCastleData(0)))
			msg.Send();
		this->DelRemoveTask(id);
		::PostCmd(CMD_NORMAL + 856, 0);
		return;
	}
}

void CCastleManager::SendCmd40(const CMyPos* pPosCell)
{
	CMsg1032 msg;
	if (msg.Create(40, this->GetCastleData(0), (WORD)pPosCell->x, (WORD)pPosCell->y))
		msg.Send();
}

void CCastleManager::SendName146(const char* pszName)
{
	if (!pszName || strlen(pszName) == 0)
		return;
	CMsgName msg;
	if (msg.Create(146, pszName, 0))
		msg.Send();
}

void CCastleManager::SendName143(const char* pszName)
{
	if (!pszName || strlen(pszName) == 0)
		return;
	CMsgName msg;
	if (msg.Create(NAMEACT_143, pszName, this->GetCastleData(0)))
		msg.Send();
}

void CCastleManager::SendCmd25()
{
	CMsg1032 msg;
	if (msg.Create(25, this->GetCastleData(0), 0))
		msg.Send();
}

void CCastleManager::SendCmd29()
{
	CMsg1032 msg;
	if (msg.Create(29, this->GetCastleData(0), 0))
		msg.Send();
}

void CCastleManager::UpgradeByType(OBJID idType)
{
	int nAmount = (WORD)m_objObjSet.GetAmount();
	for (int i = 0; i < nAmount; i++)
	{
		CastleObj* pObj = m_objObjSet.GetObjByIndex(i);
		if (!pObj || pObj->idType != idType - 1)
			continue;
		this->DelRole(pObj->id, false);
		if (this->CreateRole(pObj->id, idType, 0, 0, 6))
		{
			m_objObjSet.Update(pObj->id, idType, pObj->dwData20, 0, 0);
			::PostCmd(CMD_NORMAL + 855, pObj->id);
			m_idEffect238 = pObj->id;
			if (!m_objEffect214.TestEffect("buildlevupeff"))
				m_objEffect214.Add("buildlevupeff", 0, 0, 0, 0);
			m_dwFlag230 |= 4;
			::PostCmd(CMD_NORMAL + 899, 0);
		}
		return;
	}
}

void CCastleManager::ChangeRole(DWORD dwData, OBJID id, OBJID idType, WORD usPosX, WORD usPosY)
{
	if (m_bData04)
	{
		m_bData04 = false;
		m_objObjSet.Update(id, idType, dwData, usPosX, usPosY);
		m_objUnitSet.Update(id, idType, dwData, usPosX, usPosY);
		this->SetRoleData(id, dwData);
		this->DelTask(id);
		return;
	}
	this->AddUnit(dwData, idType, usPosX, usPosY);
	this->PostChange(id, this->GetKind(idType) == 2);
}

void CCastleManager::MoveUnit(DWORD dwData, WORD usPosX, WORD usPosY, WORD usLevel)
{
	CastleUnit* pUnit = m_objUnitSet.GetUnitByData(dwData);
	if (!pUnit)
		return;
	pUnit->nPosY = usPosY;
	pUnit->nPosX = usPosX;
	this->DelRole(pUnit->id, false);
	OBJID idType = pUnit->idType / 10 * 10 + usLevel;
	int nKind = this->GetKind(idType);
	if (!this->CreateRole(pUnit->id, idType, usPosX, usPosY, nKind))
		return;
	m_objUnitSet.Update(pUnit->id, idType, dwData, usPosX, usPosY);
	m_objObjSet.Update(pUnit->id, idType, dwData, usPosX, usPosY);
	this->PostChange(pUnit->id, nKind == 2);
}

void CCastleManager::ChangeUnitLevel(DWORD dwData, WORD usLevel)
{
	CastleUnit* pUnit = m_objUnitSet.GetUnitByData(dwData);
	if (!pUnit)
		return;
	this->DelRole(pUnit->id, false);
	OBJID idType = pUnit->idType / 10 * 10 + usLevel;
	int nKind = this->GetKind(idType);
	if (!this->CreateRole(pUnit->id, idType, pUnit->nPosX, pUnit->nPosY, nKind))
		return;
	m_objUnitSet.Update(pUnit->id, idType, dwData, (WORD)pUnit->nPosX, (WORD)pUnit->nPosY);
	m_objObjSet.Update(pUnit->id, idType, dwData, (WORD)pUnit->nPosX, (WORD)pUnit->nPosY);
	this->PostChange(pUnit->id, nKind == 2);
}

void CCastleManager::DelUnit(DWORD dwData)
{
	CastleUnit* pUnit = m_objUnitSet.GetUnitByData(dwData);
	if (!pUnit)
		return;
	this->PostChange(0, this->GetKind(pUnit->idType) == 2);
	this->DelRole(pUnit->id, true);
	this->DelRemoveTask(pUnit->id);
	this->DelTask(pUnit->id);
}

CPlayer* CCastleManager::CreateRole(OBJID id, OBJID idType, int nPosX, int nPosY, int nKind)
{
	CMyPos posCell;
	posCell.x = nPosX;
	posCell.y = nPosY;
	switch (nKind)
	{
	case 2:
	case 6:
		{
			const CastleObjTypeInfo* pInfo = MyGameDataImpQuery()->GetBuildingType(idType);
			if (!pInfo)
				return NULL;
			int nX, nY;
			if (nKind == 6)
			{
				nX = pInfo->dwPosX;
				nY = pInfo->dwPosY;
			}
			else
			{
				nX = posCell.x;
				nY = posCell.y;
			}
			CPlayer* pPlayer = new CPlayer;
			pPlayer->SetName(pInfo->str18.c_str());
			CMyPos pos = {nX, nY};
			pPlayer->Create(idType, _ROLE_VIEW_TERRAIN2, id, pos);
			pPlayer->SetPos(pos);
			pPlayer->SetRoleType(nKind == 6 ? 0x23 : 0x26);
			g_objPlayerSet.AddPlayer(pPlayer);
			return pPlayer;
		}
	case 0:
	case 1:
		{
			CPlayer* pPlayer = new CPlayer;
			if (nKind == 0)
			{
				const CastleUnitTypeInfo0* pInfo = MyGameDataImpQuery()->GetScene(idType, 0);
				if (pInfo)
					pPlayer->SetName(pInfo->str10.c_str());
			}
			else
			{
				const CastleUnitTypeInfo1* pInfo = MyGameDataImpQuery()->GetFurniture(idType, 0);
				if (pInfo)
					pPlayer->SetName(pInfo->str20.c_str());
			}
			pPlayer->Create(idType, _ROLE_VIEW_TERRAIN2, id, posCell);
			pPlayer->SetRoleType(nKind != 0 ? 0x25 : 0x24);
			pPlayer->SetPos(posCell);
			g_objPlayerSet.AddPlayer(pPlayer);
			return pPlayer;
		}
	case 3:
		{
			CPlayer* pPlayer = new CPlayer;
			const CastleUnitNameInfo* pInfo = MyGameDataImpQuery()->GetNpcInfo((idType / 10) % 1000);
			if (!pInfo)
				return NULL;
			pPlayer->SetName(pInfo->strName.c_str());
			pPlayer->SetDir(idType % 10);
			pPlayer->SetID(id);
			pPlayer->Create(pInfo->dwLook, _ROLE_VIEW_ROLE);
			pPlayer->Disappear(0);
			pPlayer->SetPos(posCell);
			pPlayer->SetRoleType(0x27);
			g_objPlayerSet.AddPlayer(pPlayer);
			g_objGameMap.AddCastleRole(pPlayer, id, idType, nPosX, nPosY, 4);
			return pPlayer;
		}
	case 4:
		{
			CWanderNpc* pNpc = new CWanderNpc;
			const CastleUnitNameInfo* pInfo = MyGameDataImpQuery()->GetNpcInfo((idType / 10) % 1000);
			if (!pInfo)
				return NULL;
			pNpc->SetName(pInfo->strName.c_str());
			pNpc->SetRange(pInfo->ucRangeX, pInfo->ucRangeY);
			CMyPos pos = this->FindFreePos(idType, nPosX, nPosY, pInfo->ucRangeX, pInfo->ucRangeY);
			pNpc->SetDir(idType % 10);
			pNpc->SetID(id);
			pNpc->Create(pInfo->dwLook, _ROLE_VIEW_ROLE);
			pNpc->Disappear(0);
			pNpc->SetPos(pos.x, pos.y);
			pNpc->SetCenter(nPosX, nPosY);
			pNpc->SetRoleType(0x28);
			g_objPlayerSet.AddPlayer(pNpc);
			g_objGameMap.AddCastleRole(pNpc, id, idType, nPosX, nPosY, 5);
			return pNpc;
		}
	}
	return NULL;
}
OBJID CCastleManager::GetId(int nKind)
{
	if (nKind >= 0 && nKind < CASTLE_KIND_AMOUNT)
		return m_idNext[nKind]++;
	MYASSERT("GetId Index Error!");
	return 0;
}
void CCastleManager::SetCastleData(int nIndex, DWORD dwData)
{
	if (nIndex > -1 && nIndex < CASTLE_DATA_AMOUNT)
	{
		m_dwCastleData[nIndex] = dwData;
		if (nIndex == 3 && this->IsState0())
		{
			FeatureHubQuery()->SetData1B8(dwData);
		}
		return;
	}
	MYASSERT("SetCastleData Error!");
}

DWORD CCastleManager::GetCastleData(int nIndex)
{
	if (nIndex > -1 && nIndex < CASTLE_DATA_AMOUNT)
		return m_dwCastleData[nIndex];
	return 0;
}
void CCastleManager::SetCastleText(int nIndex, const char* pszText)
{
	if (nIndex > -1 && nIndex < CASTLE_TEXT_AMOUNT)
	{
		strncpy(m_szCastleText[nIndex], pszText, 256);
		if (strlen(pszText) < 255)
			m_szCastleText[nIndex][strlen(pszText)] = 0;
		else
			m_szCastleText[nIndex][255] = 0;
		return;
	}
	MYASSERT("SetCastleData Error!");
}
char* CCastleManager::GetCastleText(int nIndex)
{
	if (nIndex > -1 && nIndex < CASTLE_DATA_AMOUNT)
		return m_szCastleText[0] + nIndex * 256;
	MYASSERT("GetCastleData Error!");
	return NULL;
}

int CCastleManager::GetItemAmount()
{
	return m_setItem.size();
}

CASTLE_ITEM* CCastleManager::GetItemByIndex(int nIndex)
{
	if (nIndex < 0 || (UINT)nIndex >= m_setItem.size())
		return NULL;
	return &m_setItem[nIndex];
}

CASTLE_ITEM* CCastleManager::GetItem(OBJID id)
{
	for (UINT i = 0; i < m_setItem.size(); i++)
	{
		if (m_setItem[i].id == id)
			return &m_setItem[i];
	}
	return NULL;
}

void CCastleManager::SetScaleFlag(BOOL bFlag)
{
	g_objGameMap.SetScale(bFlag ? 0x60 : 0x4C, true);
	m_bScaleFlag = bFlag;
}

void CCastleManager::TalkToUnit(OBJID id)
{
	CastleUnit* pUnit = m_objUnitSet.GetUnit(id);
	if (!pUnit)
		return;
	const CastleUnitNameInfo* pInfo = MyGameDataImpQuery()->GetNpcInfo((pUnit->idType / 10) % 1000);
	if (!pInfo || pInfo->setTalk.size() == 0)
		return;
	int nTalk = RandBetween(0, pInfo->setTalk.size() - 1);
	m_dwData1A8	=pInfo->setTalk[nTalk];
	m_dwData1A4	=pInfo->dwData18;
	m_id1A0		=id;
	if (this->GetKind(pUnit->idType) == 4)
	{
		CPlayer* pPlayer = g_objPlayerSet.GetPlayer(id, false);
		if (pPlayer)
			((CWanderNpc*)pPlayer)->Pause();
	}
}

void CCastleManager::OpenTalk(int nIndex)
{
	if (nIndex == 0)
	{
		m_id1A0		=0;
		m_dwData1A8	=0;
		m_dwData1A4	=0;
		return;
	}
	const CastleTalkInfo* pInfo = (nIndex == 1) ? MyGameDataImpQuery()->GetTalk(m_dwData1A8) : MyGameDataImpQuery()->GetTalkByIndex(m_dwData1A8, nIndex);
	if (!pInfo)
		return;

	TaskDialogLine* pLine = new TaskDialogLine;
	memset(pLine, 0, sizeof(TaskDialogLine));
	pLine->dwData	=m_dwData1A4;
	pLine->nType	=_TASKDIALOG_PIC;
	g_objHero.AddTaskDialogLine(pLine);

	pLine = new TaskDialogLine;
	memset(pLine, 0, sizeof(TaskDialogLine));
	if (strstr(pInfo->strText.c_str(), "%s"))
	{
		if (g_objHero.GetID() == this->GetCastleData(5))
		{
			sprintf(pLine->szStr, pInfo->strText.c_str(), GameDataSetQuery()->GetStr(143550));
		}
		else
		{
			const ChawDetailInfo* pTitle = RoleDataQueryEx()->GetChawDetail(g_objHero.GetNobilityRank());
			if (pTitle)
			{
				char szName[256];
				sprintf(szName, "%s%s", g_objHero.GetName(), pTitle->strText[0].c_str());
				sprintf(pLine->szStr, pInfo->strText.c_str(), GameDataSetQuery()->GetStr(143551));
			}
		}
	}
	else
	{
		strcpy(pLine->szStr, pInfo->strText.c_str());
	}
	pLine->nType	=_TASKDIALOG_TEXT;
	g_objHero.AddTaskDialogLine(pLine);

	for (UINT i = 0; i < pInfo->setOption.size(); i++)
	{
		pLine = new TaskDialogLine;
		memset(pLine, 0, sizeof(TaskDialogLine));
		strcpy(pLine->szStr, pInfo->setOption[i].strText.c_str());
		pLine->nType	=_TASKDIALOG_LINK;
		pLine->nIndex	=pInfo->setOption[i].dwData10;
		g_objHero.AddTaskDialogLine(pLine);
	}

	pLine = new TaskDialogLine;
	memset(pLine, 0, sizeof(TaskDialogLine));
	CastleUnit* pUnit = m_objUnitSet.GetUnit(m_id1A0);
	if (pUnit && this->GetKind(pUnit->idType) == 4)
		pLine->dwData	=m_id1A0;
	pLine->nType	=_TASKDIALOG_DEFAULT;
	g_objHero.AddTaskDialogLine(pLine);
	g_objHero.CreateTaskDialog();
	::PostCmd(CMD_TASKDIALOGOPEN, 1);
}

void CCastleManager::AddBuildTask(OBJID idType, DWORD dwData)
{
	for (UINT i = 0; i < m_setTask17C.size(); i++)
	{
		if (m_setTask17C[i].dwData == dwData)
			return;
	}
	OBJID idBuild = idType % 100000;
	OBJID id = this->GetId(this->GetKind(idBuild));
	this->SetRoleData(id, 0);
	this->AddTask(idBuild, id, 1, dwData, NULL);
	::PostCmd(CMD_NORMAL + 1203, 0);
	::PostCmd(CMD_NORMAL + 1202, 0);
}

void CCastleManager::DelTaskByData(DWORD dwData)
{
	BOOL bFound = false;
	for (UINT i = 0; i < m_setTask17C.size(); i++)
	{
		if (m_setTask17C[i].dwData == dwData)
		{
			m_setTask17C.erase(m_setTask17C.begin() + i);
			bFound = true;
			break;
		}
	}
	for (UINT j = 0; j < m_setTask18C.size(); j++)
	{
		if (m_setTask18C[j].dwData == dwData)
		{
			m_setTask18C.erase(m_setTask18C.begin() + j);
			bFound = true;
			break;
		}
	}
	if (bFound)
		::PostCmd(CMD_NORMAL + 1202, 0);
}

BOOL CCastleManager::AddTask(OBJID idType, OBJID id, int nAction, DWORD dwData, const CMyPos* pPosCell)
{
	if (this->GetTask(id))
		return false;
	if (m_setTask17C.size() >= 10)
		return false;
	this->DelRemoveTask(id);
	CASTLE_TASK task;
	task.dwAction	=nAction;
	task.dwData		=dwData;
	task.idType		=idType;
	task.id			=id;
	if (pPosCell)
	{
		task.nPosX	=pPosCell->x;
		task.nPosY	=pPosCell->y;
	}
	else
	{
		task.nPosX	=0;
		task.nPosY	=0;
	}
	task.dwState	=0;
	switch (nAction)
	{
	case 3:
		MYASSERT(pPosCell);
		if (!pPosCell)
			break;
		task.nPosX	=pPosCell->x;
		task.nPosY	=pPosCell->y;
		g_objGameMap.SetCastleMapObjARGB(id, 0x7FFFFFFF);
		m_setTask17C.push_back(task);
		break;
	case 4:
		MYASSERT(pPosCell);
		if (!pPosCell)
			break;
		g_objGameMap.GetCastleMapObjPos(id, *(CMyPos*)&task.nPosX);
		m_setTask17C.push_back(task);
		this->DelRole(id, false);
		g_objHero.MoveCastleTask(id, pPosCell);
		break;
	default:
		m_setTask17C.push_back(task);
		break;
	}
	::PostCmd(CMD_NORMAL + 1203, 0);
	::PostCmd(CMD_NORMAL + 1202, 0);
	return true;
}

BOOL CCastleManager::CancelTask(OBJID id)
{
	for (UINT i = 0; i < m_setTask17C.size(); i++)
	{
		CASTLE_TASK* pTask = &m_setTask17C[i];
		if (pTask->id != id)
			continue;
		this->DelRole(pTask->id, false);
		pTask->dwState = 1;
		::PostCmd(CMD_NORMAL + 1202, 0);
		return true;
	}
	return false;
}

void CCastleManager::ProcessTask()
{
	for (UINT i = 0; i < m_setTask17C.size(); i++)
	{
		CASTLE_TASK* pTask = &m_setTask17C[i];
		if (pTask->dwState != 1)
			continue;
		pTask->dwState = 0;
		if (pTask->dwAction != 1)
		{
			if (!this->CreateRole(pTask->id, pTask->idType, pTask->nPosX, pTask->nPosY, this->GetKind(pTask->idType)))
				return;
			if (pTask->dwAction == 4)
			{
				m_setTask17C.erase(m_setTask17C.begin() + i);
				g_objGameMap.SetCastleMapObjARGB(pTask->id, 0xFFFFFFFF);
			}
			else
			{
				g_objGameMap.SetCastleMapObjARGB(pTask->id, 0x7FFFFFFF);
			}
		}
		::PostCmd(CMD_NORMAL + 1202, 0);
		return;
	}
}

void CCastleManager::UndoTask(OBJID id)
{
	for (UINT i = 0; i < m_setTask17C.size(); i++)
	{
		CASTLE_TASK* pTask = &m_setTask17C[i];
		if (pTask->id != id)
			continue;
		if (pTask->dwAction != 1)
		{
			g_objGameMap.SetCastleMapObjARGB(pTask->id, 0xFFFFFFFF);
		}
		if (pTask->dwAction == 4)
			this->CreateRole(pTask->id, pTask->idType, pTask->nPosX, pTask->nPosY, this->GetKind(pTask->idType));
		m_setTask17C.erase(m_setTask17C.begin() + i);
		::PostCmd(CMD_NORMAL + 1203, 0);
		::PostCmd(CMD_NORMAL + 1202, 0);
		return;
	}
}

int CCastleManager::GetTaskAmount()
{
	return m_setTask17C.size();
}

CASTLE_TASK* CCastleManager::GetTaskByIndex(int nIndex)
{
	if (nIndex < 0 || (UINT)nIndex >= m_setTask17C.size())
		return NULL;
	return &m_setTask17C[nIndex];
}

CASTLE_TASK* CCastleManager::GetTask(OBJID id)
{
	for (UINT i = 0; i < m_setTask17C.size(); i++)
	{
		if (m_setTask17C[i].id == id)
			return &m_setTask17C[i];
	}
	return NULL;
}

void CCastleManager::DelTask(OBJID id)
{
	for (UINT i = 0; i < m_setTask17C.size(); i++)
	{
		if (m_setTask17C[i].id != id)
			continue;
		m_setTask17C.erase(m_setTask17C.begin() + i);
		::PostCmd(CMD_NORMAL + 1202, 0);
		return;
	}
}

void CCastleManager::AddRemoveTask(OBJID idType, DWORD dwData, OBJID id, int nPosX, int nPosY)
{
	if (this->GetRemoveTask(id))
		return;
	BOOL bHeroHolds = g_objHero.IsMouseCastleTask(id);
	if (bHeroHolds)
		return;
	this->DelTask(id);
	CASTLE_TASK task;
	task.dwAction	=2;
	task.dwData		=dwData;
	task.idType		=idType;
	task.id			=id;
	task.nPosX		=nPosX;
	task.nPosY		=nPosY;
	task.dwState	=0;
	g_objGameMap.SetCastleMapObjARGB(id, 0xFFFF0000);
	m_setTask18C.push_back(task);
	if (m_setTask18C.size() > 10)
		this->DelRemoveTask(m_setTask18C[0].id);
	::PostCmd(CMD_NORMAL + 1203, 0);
	::PostCmd(CMD_NORMAL + 1202, 0);
}

int CCastleManager::GetRemoveTaskAmount()
{
	return m_setTask18C.size();
}

CASTLE_TASK* CCastleManager::GetRemoveTaskByIndex(int nIndex)
{
	if (nIndex < 0 || (UINT)nIndex >= m_setTask18C.size())
		return NULL;
	return &m_setTask18C[nIndex];
}

void CCastleManager::DelRemoveTask(OBJID id)
{
	for (UINT i = 0; i < m_setTask18C.size(); i++)
	{
		if (m_setTask18C[i].id != id)
			continue;
		g_objGameMap.SetCastleMapObjARGB(id, 0xFFFFFFFF);
		m_setTask18C.erase(m_setTask18C.begin() + i);
		::PostCmd(CMD_NORMAL + 1202, 0);
		return;
	}
}

CASTLE_TASK* CCastleManager::GetRemoveTask(OBJID id)
{
	for (UINT i = 0; i < m_setTask18C.size(); i++)
	{
		if (m_setTask18C[i].id == id)
			return &m_setTask18C[i];
	}
	return NULL;
}

void CCastleManager::RestoreRemoveTask(int nIndex)
{
	if (nIndex < 0 || (UINT)nIndex >= m_setTask18C.size())
		return;
	CASTLE_TASK* pTask = &m_setTask18C[nIndex];
	pTask->dwAction = 3;
	g_objGameMap.SetCastleMapObjARGB(pTask->id, 0x7FFFFFFF);
	m_setTask17C.push_back(*pTask);
	m_setTask18C.erase(m_setTask18C.begin() + nIndex);
	::PostCmd(CMD_NORMAL + 1202, 0);
}

void CCastleManager::PostPairs(DWORD dwMask)
{
	for (int i = (int)m_setPair1F0.size() - 1; i >= 0; i--)
	{
		CASTLE_PAIR& pair = m_setPair1F0[i];
		if (!(dwMask & pair.dwData00))
			continue;
		switch (pair.dwData00)
		{
		case 2:
			::PostCmd(CMD_NORMAL + 853, pair.dwData04);
			break;
		case 4:
			::PostCmd(CMD_NORMAL + 851, pair.dwData04);
			break;
		}
		m_setPair1F0.erase(m_setPair1F0.begin() + i);
	}
}

void CCastleManager::AddPair(DWORD dwData00, DWORD dwData04)
{
	CASTLE_PAIR pair = {dwData00, dwData04};
	m_setPair1F0.push_back(pair);
}

void CCastleManager::PostChange(OBJID id, BOOL bObj)
{
	::PostCmd(CMD_NORMAL + 856, id);
	if (bObj)
		::PostCmd(CMD_NORMAL + 855, id);
}

void CCastleManager::AddText(const CASTLE_TEXT& text)
{
	m_setText1E0.push_back(text);
}

bool CCastleManager::GetText(DWORD dwData04, DWORD dwData00, CASTLE_TEXT* pText)
{
	for (VECTOR_CASTLETEXT::iterator it = m_setText1E0.begin(); it != m_setText1E0.end(); it++)
	{
		if (it->dwData04 == dwData04 && it->dwData00 == dwData00)
		{
			pText->dwData00	=it->dwData00;
			pText->dwData04	=it->dwData04;
			pText->dwData08	=it->dwData08;
			pText->ucData0C	=it->ucData0C;
			pText->str		=it->str;
			return true;
		}
	}
	return false;
}

void CCastleManager::SendCmd15(DWORD dwData)
{
	CMsg1032 msg;
	if (msg.Create(15, dwData, 0))
		msg.Send();
	(void)dwData;
}

void CCastleManager::SendCmd41(OBJID idType, DWORD dwData)
{
	DWORD dwCastle = CastleManagerQuery()->GetCastleData(0);
	BOOL bObj = (this->GetKind(idType) == 2);
	CMsg1032 msg;
	if (msg.Create(41, g_objHero.GetID(), bObj, 0, 0, dwCastle, idType))
		msg.Send();
	(void)idType;
	(void)dwData;
}

void CCastleManager::SendCmd28()
{
	CMsg1032 msg;
	if (msg.Create(28, 0, 0))
		msg.Send();
}

void CCastleManager::ClearText()
{
	m_setText1E0.clear();
}

void CCastleManager::SendCmd27(DWORD dwData)
{
	CMsg1032 msg;
	if (msg.Create(27, dwData, 0))
		msg.Send();
	(void)dwData;
}

void CCastleManager::ProcessEffect()
{
	if (m_dwFlag230 & 2)
	{
		int nHeroX, nHeroY;
		g_objHero.GetPos(nHeroX, nHeroY);
		DWORD dwSeconds = (::TimeGet() - m_dwData234) / 1000;
		if (CastleManagerQuery()->IsState0())
		{
			if (dwSeconds >= 5)
			{
				m_dwData234 = ::TimeGet();
				int nOffsetX	= RandBetween(1, 5);
				int nOffsetY	= RandBetween(1, 5);
				int nSignX		= RandBetween(0, 1);
				int nSignY		= RandBetween(0, 1);
				int nCellX = nSignX ? nHeroX + nOffsetX : nHeroX - nOffsetX;
				int nCellY = nSignY ? nHeroY + nOffsetY : nHeroY - nOffsetY;
				int nWorldX, nWorldY;
				g_objGameMap.Cell2World(nCellX, nCellY, nWorldX, nWorldY);
				int nBgX, nBgY;
				g_objGameMap.World2Bg(nWorldX, nWorldY, nBgX, nBgY);
				m_nEffectX23C	=nBgX;
				m_nEffectY240	=nBgY;
				m_objEffect200.Add(GameDataSetQuery()->GetStr(160856), 0, 0, 0, 0);
			}
		}
		else if (dwSeconds >= 20)
		{
			m_dwData234 = ::TimeGet();
			int nOffsetX	= RandBetween(1, 5);
			int nOffsetY	= RandBetween(1, 5);
			int nSignX		= RandBetween(0, 1);
			int nSignY		= RandBetween(0, 1);
			int nCellX = nSignX ? nHeroX + nOffsetX : nHeroX - nOffsetX;
			int nCellY = nSignY ? nHeroY + nOffsetY : nHeroY - nOffsetY;
			int nWorldX, nWorldY;
			g_objGameMap.Cell2World(nCellX, nCellY, nWorldX, nWorldY);
			int nBgX, nBgY;
			g_objGameMap.World2Bg(nWorldX, nWorldY, nBgX, nBgY);
			m_objEffect200.Add(GameDataSetQuery()->GetStr(160856), 0, 0, 0, 0);
			m_nEffectX23C	=nBgX;
			m_nEffectY240	=nBgY;
		}
	}
	if (m_dwFlag230 & 4)
	{
		if (m_objEffect214.TestEffect("buildlevupeff"))
		{
			CastleObj* pObj = CastleManagerQuery()->GetObj(m_idEffect238);
			if (pObj)
			{
				int nWorldX, nWorldY;
				g_objGameMap.Cell2World(pObj->nPosX, pObj->nPosY, nWorldX, nWorldY);
				int nBgX, nBgY;
				g_objGameMap.World2Bg(nWorldX, nWorldY, nBgX, nBgY);
				m_nEffectX228	=nBgX;
				m_nEffectY22C	=nBgY;
			}
		}
		else
		{
			m_dwFlag230 &= ~4;
		}
	}
	m_objEffect200.Process();
	m_objEffect214.Process();
}

void CCastleManager::SetEffectFlag(DWORD dwFlag, OBJID id)
{
	m_dwFlag230 |= dwFlag;
	if (dwFlag == 2)
	{
		if (CastleManagerQuery()->IsState0())
		{
			g_objHero.m_objEffect.Add(GameDataSetQuery()->GetStr(160852), 0, 0, 0, 0);
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(160853));
		}
		else
		{
			g_objHero.m_objEffect.Add(GameDataSetQuery()->GetStr(160854), 0, 0, 0, 0);
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(160855));
		}
		m_dwData234 = ::TimeGet();
		return;
	}
	if (dwFlag != 4)
		return;
	CastleObj* pObj = this->GetObj(id);
	if (!pObj)
		return;
	int nResult;
	if (!CastleManagerQuery()->TestUpgrade(pObj->id, &nResult))
	{
		if (nResult == 1)
			::PostCmd(CMD_NORMAL + 197, 160858);
		else if (nResult == 3)
			::PostCmd(CMD_NORMAL + 197, 160859);
		else if (nResult == 2)
			::PostCmd(CMD_NORMAL + 197, 160860);
		return;
	}
	if ((int)this->GetLevelLimit() <= 0)
	{
		::PostCmd(CMD_NORMAL + 919, 0);
		return;
	}
	this->Upgrade(pObj->id);
	m_idEffect238 = id;
	if (!m_objEffect214.TestEffect("buildlevupeff"))
		m_objEffect214.Add("buildlevupeff", 0, 0, 0, 0);
	::PostCmd(CMD_NORMAL + 899, 0);
}

CastleObj* CCastleManager::GetObjByLevel(OBJID idType, DWORD dwLevel)
{
	for (int i = 0; i < (WORD)m_objObjSet.GetAmount(); i++)
	{
		CastleObj* pObj = m_objObjSet.GetObjByIndex(i);
		if (pObj && pObj->dwData3C / 10 == idType / 10 && pObj->ucData29 == dwLevel)
			return pObj;
	}
	return NULL;
}

CastleUnit* CCastleManager::GetUnit(OBJID id)
{
	for (int i = 0; i < (WORD)m_objUnitSet.GetAmount(); i++)
	{
		CastleUnit* pUnit = m_objUnitSet.GetUnitByIndex(i);
		if (pUnit && id == pUnit->id)
			return pUnit;
	}
	return NULL;
}

const char* CCastleManager::GetUnitTypeName(OBJID idType)
{
	return CCastleUnitSet::GetTypeName(idType);
}

void CCastleManager::SetData244(DWORD dwData)
{
	m_dwData244 = dwData;
}

BOOL CCastleManager::IsState1()
{
	return this->GetState() == 1;
}

void CCastleManager::ShowEffect()
{
	m_objEffect200.Show(m_nEffectX23C, m_nEffectY240, NULL);
	m_objEffect214.Show(m_nEffectX228, m_nEffectY22C, NULL);
}

int CCastleManager::GetLevelValue()
{
	int nValue = 50;
	switch (this->GetCastleData(3))
	{
	case 1:		nValue = 50;	break;
	case 2:		nValue = 80;	break;
	case 3:		nValue = 100;	break;
	case 4:		nValue = 120;	break;
	case 5:		nValue = 150;	break;
	case 6:		nValue = 180;	break;
	case 7:
	case 8:
	case 9:
	case 10:	nValue = 200;	break;
	}
	return nValue;
}

void CCastleManager::SetState(DWORD dwState)
{
	m_dwState = dwState;
}

DWORD CCastleManager::GetState()
{
	return m_dwState;
}

void CCastleManager::SendCmd29Zero()
{
	CMsg1032 msg;
	if (msg.Create(29, 0, 0))
		msg.Send();
}

void CCastleManager::SendCmd42(OBJID idType)
{
	BOOL bObj = (this->GetKind(idType) == 2);
	CMsg1032 msg;
	if (msg.Create(42, g_objHero.GetID(), bObj, 0, 0, this->GetCastleData(0), idType))
		msg.Send();
}

void CCastleManager::SetData248(DWORD dwData)
{
	m_dwData248 = dwData;
}

void CCastleManager::SetData24C(DWORD dwData)
{
	m_dwData24C = dwData;
}

DWORD CCastleManager::GetData24C()
{
	return m_dwData24C;
}

void CCastleManager::SetName254(const char* pszName)
{
	if (!pszName)
		return;
	strncpy(m_szName254, pszName, 15);
	*(BYTE*)&m_dwData264 = 0;
}

char* CCastleManager::GetName254()
{
	return m_szName254;
}

DWORD CCastleManager::GetLevelLimit()
{
	DWORD dwLevel = this->GetCastleData(3);
	const CastleLevelInfo* pInfo = MyGameDataImpQuery()->GetCastleLevel(dwLevel);
	if (!pInfo)
		return 0;
	return pInfo->dwData14 - this->GetCastleData(13);
}

DWORD CCastleManager::GetData264()
{
	return m_dwData264;
}

void CCastleManager::SetData264(DWORD dwData)
{
	m_dwData264 = dwData;
}

void CCastleManager::Slot2()
{
}

DWORD CCastleManager::GetData244()
{
	return m_dwData244;
}

BOOL CCastleManager::GetScaleFlag()
{
	return m_bScaleFlag;
}

void CCastleManager::Slot99(DWORD, DWORD, DWORD)
{
}

void CCastleManager::Slot100(DWORD)
{
}
