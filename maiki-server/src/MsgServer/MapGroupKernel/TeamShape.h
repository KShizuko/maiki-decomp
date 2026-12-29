#if !defined(MK_TEAMSHAPE_H)
#define MK_TEAMSHAPE_H

#if _MSC_VER > 1000
#pragma once
#endif

#include <windows.h>
#include "common.h"
#include "MyArray.h"

const int	MAX_DIR		= 8;

#include <vector>
class CTeamShape
{
public:
	void	Create(const POINT* pBuf, int nSize)	{ IF_OK(pBuf && nSize && nSize<=MAX_DIR)
		{
			int nDeadLoop = 0;
			for(int i = 0; i < nSize; i++)
			{
				DEAD_LOOP_BREAK(nDeadLoop, MAX_DIR)
				m_set[i] = pBuf[i];
			}
		}
	}

protected:
	CMyArray<POINT, MAX_DIR>	m_set;
	friend class CTeamShapeSet;
};

class CUser;
class CTeamShapeSet
{
public:
	CTeamShapeSet();
	virtual ~CTeamShapeSet();

public:
	bool	Add			(const CTeamShape& shape);
	POINT	GetPos		(CUser* pLeader, USHORT nDir, USHORT nIndex);
	bool	CheckPos	(CUser* pLeader, USHORT nDir, int nPosX, int nPosY, USHORT nIndex);

public:
	WORD						m_usMaxAmount;
protected:
	std::vector<CTeamShape>		m_setShape;
};

#endif
