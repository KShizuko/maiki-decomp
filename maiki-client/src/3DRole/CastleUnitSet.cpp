#include "CastleUnitSet.h"
#include "GamePlayerSet.h"
#include "CastleManager.h"
#include "GameDataSet.h"
#include "ItemData.h"
#include <stdio.h>

CCastleUnitSet::CCastleUnitSet()
{
	m_bTypeIdLoaded = false;
}

void CCastleUnitSet::Add(OBJID idType, OBJID id, DWORD dwData, const CMyPos& posCell)
{
	switch ((idType / 10000) % 10)
	{
	case 0:
		{
			const CastleUnitTypeInfo0* pInfo = MyGameDataImpQuery()->GetScene(idType, 0);
			if (!pInfo)
				return;

			CastleUnit* pUnit = new CastleUnit;
			pUnit->id		= id;
			pUnit->dwData	= dwData;
			pUnit->idType	= idType;
			pUnit->dwData14	= pInfo->dwData04;
			pUnit->nPosX	= posCell.x;
			pUnit->nPosY	= posCell.y;
			pUnit->pszName	= pInfo->str10.c_str();
			pUnit->pszKind	= pInfo->str20.c_str();
			m_setUnit.push_back(pUnit);
		}
		break;
	case 1:
		{
			const CastleUnitTypeInfo1* pInfo = MyGameDataImpQuery()->GetFurniture(idType, 0);
			if (!pInfo)
				return;

			CastleUnit* pUnit = new CastleUnit;
			pUnit->id		= id;
			pUnit->dwData	= dwData;
			pUnit->idType	= idType;
			pUnit->dwData14	= pInfo->dwData04;
			pUnit->nPosX	= posCell.x;
			pUnit->nPosY	= posCell.y;
			pUnit->pszName	= pInfo->str20.c_str();
			pUnit->pszKind	= pInfo->str30.c_str();
			m_setUnit.push_back(pUnit);
		}
		break;
	case 2:
		{
			const CastleObjTypeInfo* pInfo = MyGameDataImpQuery()->GetBuildingType(idType);
			if (!pInfo)
				return;

			CastleUnit* pUnit = new CastleUnit;
			pUnit->id		= id;
			pUnit->dwData	= dwData;
			pUnit->idType	= idType;
			pUnit->dwData14	= 0;
			pUnit->nPosX	= posCell.x;
			pUnit->nPosY	= posCell.y;
			pUnit->pszName	= pInfo->str58[0].c_str();
			pUnit->pszKind	= GameDataSetQuery()->GetStr(145561);
			m_setUnit.push_back(pUnit);
		}
		break;
	case 3:
	case 4:
	case 5:
		{
			CastleUnit* pUnit = new CastleUnit;
			pUnit->id		= id;
			pUnit->dwData	= dwData;
			pUnit->idType	= idType;
			pUnit->dwData14	= 0;
			pUnit->nPosX	= posCell.x;
			pUnit->nPosY	= posCell.y;

			const CastleUnitNameInfo* pName = MyGameDataImpQuery()->GetNpcInfo((idType / 10) % 1000);
			if (pName)
				pUnit->pszName = pName->strName.c_str();
			else
				pUnit->pszName = "";
			pUnit->pszKind	= GameDataSetQuery()->GetStr(145560);
			m_setUnit.push_back(pUnit);
		}
		break;
	}
}

void CCastleUnitSet::Update(OBJID id, OBJID idType, DWORD dwData, WORD usPosX, WORD usPosY)
{
	CastleUnit* pUnit = this->GetUnit(id);
	if (!pUnit)
		return;

	switch ((idType / 10000) % 10)
	{
	case 0:
		{
			const CastleUnitTypeInfo0* pInfo = MyGameDataImpQuery()->GetScene(idType, 0);
			if (!pInfo)
				return;

			pUnit->idType	= idType;
			pUnit->dwData	= dwData;
			pUnit->dwData14	= pInfo->dwData04;
			pUnit->nPosX	= usPosX;
			pUnit->nPosY	= usPosY;
			pUnit->pszName	= pInfo->str10.c_str();
			pUnit->pszKind	= pInfo->str20.c_str();
		}
		break;
	case 1:
		{
			const CastleUnitTypeInfo1* pInfo = MyGameDataImpQuery()->GetFurniture(idType, 0);
			if (!pInfo)
				return;

			pUnit->idType	= idType;
			pUnit->dwData	= dwData;
			pUnit->dwData14	= pInfo->dwData04;
			pUnit->nPosX	= usPosX;
			pUnit->nPosY	= usPosY;
			pUnit->pszName	= pInfo->str20.c_str();
			pUnit->pszKind	= pInfo->str30.c_str();
		}
		break;
	case 2:
		{
			const CastleObjTypeInfo* pInfo = MyGameDataImpQuery()->GetBuildingType(idType);
			if (!pInfo)
				return;

			pUnit->nPosX	= usPosX;
			pUnit->idType	= idType;
			pUnit->dwData	= dwData;
			pUnit->dwData14	= 0;
			pUnit->nPosY	= usPosY;
			pUnit->pszName	= pInfo->str58[0].c_str();
			pUnit->pszKind	= GameDataSetQuery()->GetStr(145561);
		}
		break;
	case 3:
	case 4:
	case 5:
		{
			pUnit->nPosX	= usPosX;
			pUnit->idType	= idType;
			pUnit->dwData	= dwData;
			pUnit->dwData14	= 0;
			pUnit->nPosY	= usPosY;

			const CastleUnitNameInfo* pName = MyGameDataImpQuery()->GetNpcInfo((idType / 10) % 1000);
			if (pName)
				pUnit->pszName = pName->strName.c_str();
			else
				pUnit->pszName = "";
			pUnit->pszKind	= GameDataSetQuery()->GetStr(145560);
		}
		break;
	}
}

void CCastleUnitSet::Del(OBJID id)
{
	for (int i = 0; i < m_setUnit.size(); i ++)
	{
		CastleUnit* pUnit = m_setUnit[i];
		if (pUnit && pUnit->id == id)
		{
			SAFE_DELETE(pUnit);
			m_setUnit.erase(m_setUnit.begin() + i);
			return;
		}
	}
}

void CCastleUnitSet::Clear(void)
{
	for (int i = 0; i < m_setUnit.size(); i ++)
	{
		g_objPlayerSet.DelPlayer(m_setUnit[i]->id, true);
		if (m_setUnit[i])
			delete m_setUnit[i];
		m_setUnit[i] = NULL;
	}
	m_setUnit.clear();
	m_setTypeId.clear();
	m_bTypeIdLoaded = false;
}

void CCastleUnitSet::LoadTypeId(void)
{
	if (m_bTypeIdLoaded)
		return;
	m_bTypeIdLoaded = true;

	VECTOR_CASTLEOBJTYPEINFO setObjTypeInfo;
	MyGameDataImpQuery()->ListBuildingType(setObjTypeInfo);
	CastleManagerQuery()->GetCastleData(3);
	for (int i = 0; i < setObjTypeInfo.size(); i ++)
	{
	}

	VECTOR_CASTLEUNITTYPEINFO0 setTypeInfo0;
	MyGameDataImpQuery()->ListScene(setTypeInfo0);
	for (int i = 0; i < setTypeInfo0.size(); i ++)
	{
		if (setTypeInfo0[i])
			m_setTypeId.push_back(setTypeInfo0[i]->id + 200000);
	}

	VECTOR_CASTLEUNITTYPEINFO1 setTypeInfo1;
	MyGameDataImpQuery()->ListFurniture(setTypeInfo1);
	for (int i = 0; i < setTypeInfo1.size(); i ++)
	{
		if (setTypeInfo1[i])
			m_setTypeId.push_back(setTypeInfo1[i]->id + 200000);
	}

	char szFilename[]="ini/itemtype.dat";
	FILE* fp = fopen(szFilename, "rb");
	if (fp)
	{
		DWORD dwAmount = 0;
		fread(&dwAmount, sizeof(DWORD), 1, fp);
		fseek(fp, (WORD)dwAmount * sizeof(OBJID) + sizeof(DWORD), SEEK_SET);
		for (int i = 0; i < (WORD)dwAmount; i ++)
		{
			ItemTypeFile info;
			fread(&info, sizeof(ItemTypeFile), 1, fp);
			if (info.uID / 10000 == 23 || info.uID / 10000 == 24)
				m_setTypeId.push_back(info.uID);
		}
		fclose(fp);
	}
}

int CCastleUnitSet::GetTypeIdAmount(void)
{
	this->LoadTypeId();
	return m_setTypeId.size();
}

OBJID CCastleUnitSet::GetTypeIdByIndex(int nIndex)
{
	this->LoadTypeId();
	if (nIndex < 0 || nIndex >= m_setTypeId.size())
		return 0;
	return m_setTypeId[nIndex];
}

CastleUnit* CCastleUnitSet::GetUnitByData(DWORD dwData)
{
	for (int i = 0; i < m_setUnit.size(); i ++)
	{
		CastleUnit* pUnit = m_setUnit[i];
		if (pUnit && pUnit->dwData == dwData)
			return pUnit;
	}
	return NULL;
}

CastleUnit* CCastleUnitSet::GetUnit(OBJID id)
{
	for (int i = 0; i < m_setUnit.size(); i ++)
	{
		CastleUnit* pUnit = m_setUnit[i];
		if (pUnit && pUnit->id == id)
			return pUnit;
	}
	return NULL;
}

int CCastleUnitSet::GetAmount(void)
{
	return m_setUnit.size();
}

CastleUnit* CCastleUnitSet::GetUnitByIndex(int nIndex)
{
	if (nIndex < 0 || nIndex >= m_setUnit.size())
		return NULL;
	return m_setUnit[nIndex];
}

const char* CCastleUnitSet::GetTypeName(OBJID idType)
{
	switch ((idType / 10000) % 10)
	{
	case 0:
		{
			const CastleUnitTypeInfo0* pInfo = MyGameDataImpQuery()->GetScene(idType, 0);
			if (pInfo)
				return pInfo->str10.c_str();
		}
		break;
	case 1:
		{
			const CastleUnitTypeInfo1* pInfo = MyGameDataImpQuery()->GetFurniture(idType, 0);
			if (pInfo)
				return pInfo->str20.c_str();
		}
		break;
	case 2:
		{
			const CastleObjTypeInfo* pInfo = MyGameDataImpQuery()->GetBuildingType(idType);
			if (pInfo)
				return pInfo->str18.c_str();
		}
		break;
	case 3:
	case 4:
	case 5:
		{
			const CastleUnitNameInfo* pName = MyGameDataImpQuery()->GetNpcInfo((idType / 10) % 1000);
			if (pName)
				return pName->strName.c_str();
		}
		break;
	}
	return NULL;
}
