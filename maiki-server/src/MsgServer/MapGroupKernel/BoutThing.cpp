#include "windows.h"
#include "BoutThing.h"
#include "MapGroup.h"
#include "GameMap.h"
#include "MapManager.h"
#include "AllMsg.h"
#include "MsgNpcInfo.h"
#include "MsgNpc.h"
const int	nBoutType		= 122;
MYHEAP_IMPLEMENTATION(CBoutThing,s_heap)
CBoutThing::CBoutThing()
{
	m_pMap = NULL;	m_idProcess = 0;	m_id = ID_NONE;	m_nPosX = 0;	m_nPosY = 0;	m_bInMap = false;
}
CBoutThing::~CBoutThing()
{
	if(m_pMap)
		LeaveMap();
	if(m_id != ID_NONE)
		MapManager()->RecycleDynaNpcID(m_id);
}
bool CBoutThing::Create(PROCESS_ID idProcess, CGameMap* pMap, int nPosX, int nPosY, int nPosX1, int nPosY1)
{
	CHECKF(pMap);

	m_idProcess	= idProcess;
	m_nPosX		= nPosX;
	m_nPosY		= nPosY;
	m_nPosX1	= nPosX1;
	m_nPosY1	= nPosY1;
	m_pMap		= pMap;
	m_id		= MapManager()->SpawnNewNpcID();

	EnterMap(nPosX, nPosY, nPosX1, nPosY1);
	return true;
}

void CBoutThing::EnterMap(int nPosX, int nPosY, int nPosX1, int nPosY1)
{
	if(m_bInMap)
		return ;
	m_pMap->EnterRoom(this);
	CMsgNpcInfo msg;
	IF_OK(msg.Create(GetID(), nBoutType, nPosY1, nPosX1, GetPosX(), GetPosY(), 0, 0))
		m_pMap->BroadcastBlockMsg(this, &msg);
	m_bInMap	= true;
}

void CBoutThing::LeaveMap()
{
	if(!m_bInMap)
		return ;
	CMsgNpc msg;
	IF_OK(msg.Create(EVENT_LEAVEMAP, GetID()))
		m_pMap->BroadcastBlockMsg(this, &msg);
	m_pMap->LeaveRoom(this);
	m_bInMap	= false;
}

void CBoutThing::SendShow(IRole* pRole)
{
	CMsgNpcInfo msg;
	IF_OK(msg.Create(GetID(), nBoutType, m_nPosY1, m_nPosX1, GetPosX(), GetPosY(), 0, 0))
		pRole->SendMsg(&msg);
}
