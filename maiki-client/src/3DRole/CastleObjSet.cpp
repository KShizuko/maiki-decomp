#include "CastleObjSet.h"
#include "GamePlayerSet.h"
#include "CastleManager.h"

void CCastleObjSet::Add(OBJID idType, OBJID id, DWORD dwData, const CMyPos* pPos)
{
	const CastleObjTypeInfo* pInfo = MyGameDataImpQuery()->GetBuildingType(idType);
	if (!pInfo)
		return;

	CastleObj* pObj = new CastleObj;
	pObj->idType	= idType;
	pObj->id		= id;
	pObj->dwData20	= dwData;
	pObj->ucData28	= pInfo->ucData15;
	pObj->ucData29	= pInfo->ucData14;
	pObj->dwData24	= pInfo->dwData98;
	pObj->ucData2A	= pInfo->ucData16;
	pObj->dwData24	= pInfo->dwData98;
	pObj->dwData30	= pInfo->dwDataA0;
	pObj->dwData34	= pInfo->dwDataA4;
	pObj->dwData38	= pInfo->dwDataA8;
	pObj->dwData3C	= pInfo->dwDataAC;
	pObj->ucData2B	= pInfo->ucData9C;
	pObj->ucData2C	= pInfo->ucData9D;
	pObj->pszStr0	= pInfo->str18.c_str();
	pObj->pszStr2	= pInfo->str28.c_str();
	pObj->pszStr1	= pInfo->str38.c_str();
	pObj->pszStr3	= pInfo->str48.c_str();

	int nKind = CastleManagerQuery()->GetKind(idType);
	if (nKind == CASTLEOBJ_KIND_FIX)
	{
		pObj->nPosX = pInfo->dwPosX;
		pObj->nPosY = pInfo->dwPosY;
	}
	else if (nKind == CASTLEOBJ_KIND_POS)
	{
		if (pPos)
		{
			pObj->nPosX = pPos->x;
			pObj->nPosY = pPos->y;
		}
	}

	m_setObj.push_back(pObj);
}

void CCastleObjSet::Update(OBJID id, OBJID idType, DWORD dwData, WORD usPosX, WORD usPosY)
{
	int nKind = CastleManagerQuery()->GetKind(idType);
	if (nKind != CASTLEOBJ_KIND_FIX && nKind != CASTLEOBJ_KIND_POS)
		return;

	CastleObj* pObj = this->GetObj(id);
	if (!pObj)
		return;

	const CastleObjTypeInfo* pInfo = MyGameDataImpQuery()->GetBuildingType(idType);
	if (!pInfo)
		return;

	pObj->idType	= idType;
	pObj->dwData20	= dwData;
	pObj->ucData28	= pInfo->ucData15;
	pObj->ucData29	= pInfo->ucData14;
	pObj->dwData24	= pInfo->dwData98;
	pObj->ucData2A	= pInfo->ucData16;
	pObj->dwData24	= pInfo->dwData98;
	pObj->dwData30	= pInfo->dwDataA0;
	pObj->dwData34	= pInfo->dwDataA4;
	pObj->dwData38	= pInfo->dwDataA8;
	pObj->dwData3C	= pInfo->dwDataAC;
	pObj->ucData2B	= pInfo->ucData9C;
	pObj->ucData2C	= pInfo->ucData9D;
	pObj->pszStr0	= pInfo->str18.c_str();
	pObj->pszStr2	= pInfo->str28.c_str();
	pObj->pszStr1	= pInfo->str38.c_str();
	pObj->pszStr3	= pInfo->str48.c_str();

	if (nKind == CASTLEOBJ_KIND_FIX)
	{
		pObj->nPosX = pInfo->dwPosX;
		pObj->nPosY = pInfo->dwPosY;
	}
	else if (nKind == CASTLEOBJ_KIND_POS)
	{
		pObj->nPosX = usPosX;
		pObj->nPosY = usPosY;
	}
}

void CCastleObjSet::Clear(void)
{
	for (int i = 0; i < m_setObj.size(); i ++)
	{
		g_objPlayerSet.DelPlayer(m_setObj[i]->id, true);
		if (m_setObj[i])
			delete m_setObj[i];
		m_setObj[i] = NULL;
	}
	m_setObj.clear();
}

void CCastleObjSet::Del(OBJID id)
{
	for (int i = 0; i < m_setObj.size(); i ++)
	{
		CastleObj* pObj = m_setObj[i];
		if (pObj && pObj->id == id)
		{
			m_setObj.erase(m_setObj.begin() + i);
			SAFE_DELETE(pObj);
			return;
		}
	}
}

CastleObj* CCastleObjSet::GetObjByIndex(int nIndex)
{
	if (nIndex < 0 || nIndex >= m_setObj.size())
		return NULL;
	return m_setObj[nIndex];
}

CastleObj* CCastleObjSet::GetObj(OBJID id)
{
	for (int i = 0; i < m_setObj.size(); i ++)
	{
		if (m_setObj[i]->id == id)
			return m_setObj[i];
	}
	return NULL;
}

int CCastleObjSet::GetAmount(void)
{
	return m_setObj.size();
}
