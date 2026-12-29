#ifndef _ASTAR_H
#define _ASTAR_H

#include <deque>
#include <map>
#include <new>
#include <stdlib.h>
#include "BaseFunc.h"

struct AStarNode
{
	int nX;
	int nY;
	int nG;
	int nH;
	int nF;
	int nStep;
	int nDir;
	int nChildAmount;
	int nKey;
	AStarNode* pParent;
	AStarNode* pChild[8];
};

typedef BOOL (*ASTAR_CHECKFUN)(CMyPos& posFrom, CMyPos& posTo);
typedef std::map<int, AStarNode*> MAP_ASTARNODE;
typedef std::deque<AStarNode*> DEQUE_ASTARNODE;

class CAStar
{
public:
	CAStar();
	~CAStar();

	void	SetCheckFun(ASTAR_CHECKFUN pFun);
	void	SetMapSize(int nMapWidth, int nMapHeight);
	void	Stop();
	bool	FindPath(CMyPos posStart, CMyPos posTarget, DWORD dwTimeOut);
	int		GetPathAmount();
	AStarNode* GetNodeByIndex(int nIndex);
	void	ClearNodeSet();

private:
	AStarNode* GetBestNode();
	void	PropagateDown(AStarNode* pNode);
	void	AddSucNode(AStarNode* pNode);
	void	GetPath(AStarNode* pNode);

	int		GetHValue(CMyPos pos)
	{
		int nDx = abs(m_posTarget.x-pos.x);
		int nDy = abs(m_posTarget.y-pos.y);
		if(nDx > nDy)
			return 10*nDx+6*nDy;
		return 10*nDy+6*nDx;
	}
	AStarNode* CreateNewNode()
	{
		int nAmount = m_setNode.size();
		if(m_nNodeIndex >= nAmount)
		{
			for(int i = 0; i < 1000; i++)
				m_setNode.push_back(new (std::nothrow) AStarNode);
		}
		return m_setNode[m_nNodeIndex++];
	}

private:
	DEQUE_ASTARNODE	m_setNode;
	int				m_nNodeIndex;
	MAP_ASTARNODE	m_mapOpen;
	MAP_ASTARNODE	m_mapClose;
	DEQUE_ASTARNODE	m_setPath;
	CMyPos			m_posStart;
	CMyPos			m_posTarget;
	CMyPos			m_posRealTarget;
	AStarNode*		m_pRealTargetNode;
	DWORD			m_dwUnknown[5];
	ASTAR_CHECKFUN	m_pCheckFun;
	int				m_nMapWidth;
	int				m_nMapHeight;
	bool			m_bSearch;
};

#endif
