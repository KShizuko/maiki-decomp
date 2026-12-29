#include "TeamShape.h"
#include "User.h"
#include "GameMap.h"
#include <stdlib.h>

CTeamShapeSet::CTeamShapeSet()
{
	m_usMaxAmount	= 5;
}

CTeamShapeSet::~CTeamShapeSet()
{
}

bool CTeamShapeSet::Add(const CTeamShape& shape)
{
	if(m_setShape.size() > m_usMaxAmount)
		return true;

	m_setShape.push_back(shape);
	return true;
}

POINT CTeamShapeSet::GetPos(CUser* pLeader, USHORT nDir, USHORT nIndex)
{
	POINT pt = { 0, 0 };
	IF_NOT(pLeader)
		return pt;

	USHORT	nDirIdx = nDir % MAX_DIR;
	if(nIndex > 0 && nIndex < m_setShape.size())
		pt = m_setShape[nIndex].m_set[nDirIdx];

	pt.x	+= pLeader->GetPosX();
	pt.y	+= pLeader->GetPosY();
	return pt;
}
bool CTeamShapeSet::CheckPos(CUser* pLeader, USHORT nDir, int nPosX, int nPosY, USHORT nIndex)
{
	IF_NOT(pLeader)
		return false;
	POINT pt = GetPos(pLeader, nDir, nIndex);

	IF_NOT(pLeader->GetMap()->IsStandEnable(nPosX,nPosY))
		return false;
	IF_NOT(abs(pt.x-nPosX)<5 && abs(pt.y-nPosY)<5)
		return false;
	return true;
}
