#include "3DGameMap.h"
#include "MapObj.h"
#include "Path.h"
#include <stdlib.h>

void CGameMap::SetPathRect(const RECT* pRect)
{
	if(!pRect)
	{
		m_rcPath.left	= 0x80000000;
		m_rcPath.top	= 0x80000000;
		m_rcPath.right	= 0x7fffffff;
		m_rcPath.bottom	= 0x7fffffff;
		return;
	}
	m_rcPath = *pRect;
}
BOOL CGameMap::CheckAStarCell(CMyPos& posFrom, CMyPos& posTo)
{
	int nHeight = g_objGameMap.GetGroundAltitude(posFrom.x, posFrom.y);
	if(!g_objGameMap.GetCell(posTo.x, posTo.y))
		return false;
	if(posTo.x < g_objGameMap.m_rcPath.left || posTo.x > g_objGameMap.m_rcPath.right
		|| posTo.y < g_objGameMap.m_rcPath.top || posTo.y > g_objGameMap.m_rcPath.bottom)
		return false;
	if(g_objGameMap.GetGroundMask(posTo.x, posTo.y))
		return false;
	return abs(nHeight - g_objGameMap.GetGroundAltitude(posTo.x, posTo.y)) <= 25;
}
BOOL CGameMap::GetValidTarget(CMyPos posStart, CMyPos& posTarget)
{
	int nHeight = this->GetGroundAltitude(posTarget.x, posTarget.y);
	if(this->GetCell(posTarget.x, posTarget.y)
		&& posTarget.x >= m_rcPath.left && posTarget.x <= m_rcPath.right
		&& posTarget.y >= m_rcPath.top && posTarget.y <= m_rcPath.bottom
		&& !g_objGameMap.GetGroundMask(posTarget.x, posTarget.y)
		&& abs(nHeight - g_objGameMap.GetGroundAltitude(posTarget.x, posTarget.y)) <= 25)
		return true;
	int nArrayX[8] = {0, -1, -1, -1,  0,  1, 1, 1};
	int nArrayY[8] = {1,  1,  0, -1, -1, -1, 0, 1};
	for(int nRange = 1; nRange <= 15; nRange++)
	{
		for(int i = 0; i < 8; i++)
		{
			int nPosX = nArrayX[i]*nRange+posTarget.x;
			int nPosY = nArrayY[i]*nRange+posTarget.y;
			if(!this->GetCell(nPosX, nPosY))
				continue;
			if(nPosX < m_rcPath.left || nPosX > m_rcPath.right || nPosY < m_rcPath.top || nPosY > m_rcPath.bottom)
				continue;
			if(g_objGameMap.GetGroundMask(nPosX, nPosY))
				continue;
			posTarget.x = nPosX;
			posTarget.y = nPosY;
			return true;
		}
	}
	return false;
}
bool CGameMap::FindPath(CPath& objPath, CMyPos posStart, CMyPos posTarget, DWORD dwTimeOut, CAStar* pAStar)
{
	if(pAStar)
	{
		pAStar->SetCheckFun(CGameMap::CheckAStarCell);
		pAStar->SetMapSize(m_sizeMap.iWidth, m_sizeMap.iHeight);
	}
	else
	{
		MYASSERT(m_pAStar);
		pAStar = m_pAStar;
	}
	objPath.ClearStep();
	if((posStart.x == posTarget.x) && (posStart.y == posTarget.y))
	{
		objPath.SetReachable(true);
		return true;
	}
	if(!this->GetValidTarget(posStart, posTarget))
		return false;
	bool bFound = pAStar->FindPath(posStart, posTarget, dwTimeOut);
	objPath.SetReachable(bFound);
	int nAmount = pAStar->GetPathAmount();
	for(int i = 0; i < nAmount; i++)
	{
		AStarNode* pNode = pAStar->GetNodeByIndex(i);
		if(pNode)
		{ CMyPos posStep = {pNode->nX, pNode->nY}; objPath.AddStep(posStep, (char)pNode->nDir); }
	}
	return bFound;
}
bool CGameMap::TestPath(CMapObj* pObj, CMyPos posTarget, DWORD dwTimeOut)
{
	if(!pObj)
		return false;
	int nType = pObj->GetObjType();
	if(nType == MAP_ROLE || nType == MAP_HERO || nType == MAP_PLAYER)
	{
		CPath objPath;
		CMyPos posObj = {0, 0};
		objPath.SetPlayer(pObj);
		pObj->GetPos(posObj);
		this->FindPath(objPath, posObj, posTarget, dwTimeOut, NULL);
		return objPath.IsReachable();
	}
	return false;
}
