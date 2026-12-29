#include "BeautyManager.h"
#include <math.h>
#include "NpcWorld.h"
bool GetCirclePos(const POINT& posCenter, int nRadius, int index, int amount, POINT* pPos)
{
	CHECKF(amount > 0);
	CHECKF(index < amount);

	double	dAngle	= index * 6.28318 / amount;
	pPos->x	= cos(dAngle) * nRadius;
	pPos->y	= sin(dAngle) * nRadius;
	return true;
}

bool CBeautyManager::CreateBeauty(const CMsgBeauty::MSG_Info* pInfo)
{
	OBJID	idMap	= pInfo->idMap;
	CGameMap* pMap	= MapManager()->QueryMap(idMap);

	CHECKF(pMap);

	POINT	posCenter;
	posCenter.x	= pInfo->usPosX;
	posCenter.y	= pInfo->usPosY;

	OBJID	idNpc	= NpcManager()->SpawnNewNpcID();
	CMsgAiNpcInfo	msg;
	if(msg.Create(MSGAINPCINFO_CREATENEW, idNpc, ID_NONE, pInfo->dwType, idMap, posCenter.x, posCenter.y, 0, 1, pInfo->idOwner))
		NpcWorld()->SendMsg(ID_NONE, &msg);

	int nTotal = 0;
	for(int i = 0; i < pInfo->nAmount; i++)
		nTotal	+= pInfo->setInfo[i].nAmount;

	int nIndex = 0;
	for(int i = 0; i < pInfo->nAmount; i++)
	{
		DWORD	dwType	= pInfo->setInfo[i].dwType;
		int		nAmount	= pInfo->setInfo[i].nAmount;
		for(int j = 0; j < nAmount; j++)
		{
			POINT	pos = { 0, 0 };
			::GetCirclePos(posCenter, 5, nIndex++, nTotal, &pos);
			pos.x	+= posCenter.x;
			pos.y	+= posCenter.y;

			OBJID	idNpc	= NpcManager()->SpawnNewNpcID();
			CMsgAiNpcInfo	msg;
			if(msg.Create(MSGAINPCINFO_CREATENEW, idNpc, ID_NONE, dwType, idMap, pos.x, pos.y, 0, 2, pInfo->idOwner))
				NpcWorld()->SendMsg(ID_NONE, &msg);
		}
	}
	return false;
}
