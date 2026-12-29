#include "AStar.h"
#include "3DGameMap.h"
#undef NDEBUG
#include <assert.h>

CAStar::CAStar()
{
	m_pCheckFun = NULL;
	m_nMapWidth = 0;
	m_nMapHeight = 0;
}
CAStar::~CAStar()
{
	this->ClearNodeSet();
}
void CAStar::SetCheckFun(ASTAR_CHECKFUN pFun)
{
	assert(pFun);
	m_pCheckFun = pFun;
}
void CAStar::SetMapSize(int nMapWidth, int nMapHeight)
{
	assert(nMapWidth > 0 && nMapHeight >0);
	m_nMapWidth = nMapWidth;
	m_nMapHeight = nMapHeight;
}
void CAStar::Stop()
{
	m_bSearch = false;
}
bool CAStar::FindPath(CMyPos posStart, CMyPos posTarget, DWORD dwTimeOut)
{
	assert(m_nMapWidth > 0 && m_nMapHeight >0);
	assert(m_pCheckFun);
	m_bSearch = true;
	if((posStart.x == posTarget.x) && (posStart.y == posTarget.y))
		return true;
	m_posRealTarget = posStart;
	m_posStart = posStart;
	m_posTarget = posTarget;
	m_setPath.clear();
	m_mapClose.clear();
	m_mapOpen.clear();
	m_nNodeIndex = 0;
	m_pRealTargetNode = NULL;
	AStarNode* pNode = this->CreateNewNode();
	if(pNode)
	{
		pNode->nX = m_posStart.x;
		pNode->nY = m_posStart.y;
		pNode->nG = 0;
		pNode->nH = this->GetHValue(m_posStart);
		pNode->nF = pNode->nG + pNode->nH;
		pNode->nStep = 0;
		pNode->pParent = NULL;
		pNode->nChildAmount = 0;
		pNode->nDir = 0;
		pNode->nKey = (m_posStart.x << 16) | m_posStart.y;
		m_mapOpen[pNode->nKey] = pNode;
	}
	DWORD dwBegin = ::timeGetTime();
	while(::timeGetTime() - dwBegin <= dwTimeOut)
	{
		if(!m_bSearch)
			return false;
		AStarNode* pBestNode = this->GetBestNode();
		if(!pBestNode)
			break;
		if((pBestNode->nX == m_posTarget.x) && (pBestNode->nY == m_posTarget.y))
		{
			this->GetPath(pBestNode);
			break;
		}
		m_mapClose.insert(MAP_ASTARNODE::value_type(pBestNode->nKey, pBestNode));
		this->AddSucNode(pBestNode);
	}
	if(m_setPath.size() != 0)
		return true;
	if(m_pRealTargetNode)
		this->GetPath(m_pRealTargetNode);
	return false;
}
AStarNode* CAStar::GetBestNode()
{
	if(m_mapOpen.size() == 0)
		return NULL;
	MAP_ASTARNODE::iterator itBest = m_mapOpen.begin();
	MAP_ASTARNODE::iterator it = m_mapOpen.begin();
	if(it != m_mapOpen.end())
	{
		for(it++; it != m_mapOpen.end(); it++)
		{
			if(it->second->nF < itBest->second->nF)
				itBest = it;
		}
	}
	AStarNode* pBestNode = itBest->second;
	m_mapOpen.erase(itBest);
	return pBestNode;
}
void CAStar::PropagateDown(AStarNode* pNode)
{
	int nG = pNode->nG + 1;
	DEQUE_ASTARNODE setNode;
	for(int i = 0; i < pNode->nChildAmount; i++)
	{
		AStarNode* pChild = pNode->pChild[i];
		if(nG < pChild->nG)
		{
			pChild->nG = nG;
			pChild->nF = pChild->nH + nG;
			pChild->pParent = pNode;
			pChild->nStep = pNode->nStep + 1;
			setNode.push_back(pChild);
		}
	}
	while(setNode.size() != 0)
	{
		AStarNode* pFather = setNode.back();
		setNode.pop_back();
		for(int j = 0; j < pFather->nChildAmount; j++)
		{
			AStarNode* pChild = pFather->pChild[j];
			if(pFather->nG + 1 < pChild->nG)
			{
				pChild->nG = pFather->nG + 1;
				pChild->nF = pChild->nH + nG;
				pChild->pParent = pFather;
				pChild->nStep = pNode->nStep + 1;
				setNode.push_back(pChild);
			}
		}
	}
}
void CAStar::AddSucNode(AStarNode* pNode)
{
	if(!pNode)
		return;
	CMyPos posNode;
	posNode.x = pNode->nX;
	posNode.y = pNode->nY;
	CMyPos posNewNode;
	int nArrayX[8] = {0, -1, -1, -1,  0,  1, 1, 1};
	int nArrayY[8] = {1,  1,  0, -1, -1, -1, 0, 1};
	for(int i = 0; i < 8; i++)
	{
		posNewNode.x = posNode.x+nArrayX[i];
		posNewNode.y = posNode.y+nArrayY[i];
		if(posNewNode.x < 0)
			continue;
		if(posNewNode.y < 0)
			continue;
		if(posNewNode.x > m_nMapWidth)
			continue;
		if(posNewNode.y > m_nMapHeight)
			continue;
		if(!m_pCheckFun(posNode, posNewNode))
			continue;
		int nKey = (posNewNode.x << 16) | posNewNode.y;
		int nG = pNode->nG + 1;
		MAP_ASTARNODE::iterator it = m_mapOpen.find(nKey);
		if(it != m_mapOpen.end() && it->second)
		{
			AStarNode* pOldNode = it->second;
			pNode->pChild[pNode->nChildAmount++] = pOldNode;
			if(nG < pOldNode->nG)
			{
				pOldNode->pParent = pNode;
				pOldNode->nG = nG;
				pOldNode->nF = pOldNode->nH + nG;
				pOldNode->nDir = i;
				pOldNode->nStep = pNode->nStep + 1;
			}
			continue;
		}
		it = m_mapClose.find(nKey);
		if(it != m_mapClose.end() && it->second)
		{
			AStarNode* pOldNode = it->second;
			pNode->pChild[pNode->nChildAmount++] = pOldNode;
			if(nG < pOldNode->nG)
			{
				pOldNode->pParent = pNode;
				pOldNode->nG = nG;
				pOldNode->nF = pOldNode->nH + nG;
				pOldNode->nDir = i;
				pOldNode->nStep = pNode->nStep + 1;
			}
			this->PropagateDown(pOldNode);
			continue;
		}
		AStarNode* pNewNode = this->CreateNewNode();
		if(!pNewNode)
			continue;
		pNewNode->nX = posNewNode.x;
		pNewNode->nY = posNewNode.y;
		pNewNode->nG = nG;
		pNewNode->nH = this->GetHValue(posNewNode);
		pNewNode->nF = pNewNode->nH + nG;
		pNewNode->nStep = pNode->nStep + 1;
		pNewNode->pParent = pNode;
		pNewNode->nDir = i;
		pNewNode->nChildAmount = 0;
		pNewNode->nKey = nKey;
		pNode->pChild[pNode->nChildAmount++] = pNewNode;
		m_mapOpen.insert(MAP_ASTARNODE::value_type(pNewNode->nKey, pNewNode));
		DWORD dwOldV =(m_posRealTarget.x-m_posTarget.x) *
			(m_posRealTarget.x-m_posTarget.x) +
			(m_posRealTarget.y-m_posTarget.y) *
			(m_posRealTarget.y-m_posTarget.y);
		DWORD dwNewV =(pNewNode->nX-m_posTarget.x) *
			(pNewNode->nX-m_posTarget.x) +
			(pNewNode->nY-m_posTarget.y) *
			(pNewNode->nY-m_posTarget.y);
		if(dwNewV < dwOldV)
		{
			m_posRealTarget.x = pNewNode->nX;
			m_posRealTarget.y = pNewNode->nY;
			m_pRealTargetNode = pNewNode;
		}
	}
}
void CAStar::GetPath(AStarNode* pNode)
{
	while(pNode->pParent)
	{
		m_setPath.push_front(pNode);
		pNode = pNode->pParent;
	}
	DEQUE_ASTARNODE setPath;
	AStarNode* pStartNode = this->CreateNewNode();
	if(pStartNode)
	{
		pStartNode->nX = m_posStart.x;
		pStartNode->nY = m_posStart.y;
		setPath.push_front(pStartNode);
	}
	setPath.insert(setPath.end(), m_setPath.begin(), m_setPath.end());
	for(UINT i = 0; i < setPath.size() - 1; i++)
	{
		AStarNode* pFromNode = setPath[i];
		AStarNode* pToNode = setPath[i+1];
		pToNode->nDir = (CGameMap::GetDirection(pFromNode->nX, pFromNode->nY, pToNode->nX, pToNode->nY) + 1) % 8;
	}
}
int CAStar::GetPathAmount()
{
	return m_setPath.size();
}
AStarNode* CAStar::GetNodeByIndex(int nIndex)
{
	int nAmount = m_setPath.size();
	if(nIndex >= 0 && nIndex < nAmount)
		return m_setPath[nIndex];
	return NULL;
}
void CAStar::ClearNodeSet()
{
	int nAmount = m_setNode.size();
	for(int i = 0; i < nAmount; i++)
	{
		AStarNode* pNod = m_setNode[i];
		if(pNod)
			delete pNod;
	}
	m_setNode.clear();
	m_nNodeIndex=0;
}
