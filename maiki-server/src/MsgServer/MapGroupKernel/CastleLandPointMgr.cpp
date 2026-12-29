#include "CastleLandPointMgr.h"

MYHEAP_IMPLEMENTATION(CCastleLandPointMgr,s_heap)

CCastleLandPointMgr::CCastleLandPointMgr()
{
	m_mapNpc.clear();
	m_mapPoint.clear();
}

CCastleLandPointMgr::~CCastleLandPointMgr()
{
	m_mapNpc.clear();
	m_mapPoint.clear();
}

bool CCastleLandPointMgr::AddLandNpc(OBJID idNpc, int nData)
{
	if(idNpc == ID_NONE || nData == 0)
		return false;

	AddLandPoint(nData, idNpc);

	if(m_mapNpc.find(idNpc) != m_mapNpc.end())
		return false;

	m_mapNpc.insert(MAP_LAND::value_type(idNpc, nData));
	return true;
}

bool CCastleLandPointMgr::DelLandNpc(OBJID idNpc)
{
	OBJID idPoint = ID_NONE;
	MAP_LAND::iterator iter = m_mapNpc.find(idNpc);
	if(iter != m_mapNpc.end())
	{
		idPoint = iter->second;
		m_mapNpc.erase(iter);
	}

	DelLandPoint(idPoint);
	return true;
}

bool CCastleLandPointMgr::AddLandPoint(OBJID idPoint, OBJID idNpc)
{
	if(idPoint == ID_NONE || idNpc == ID_NONE)
		return false;

	if(m_mapPoint.find(idPoint) != m_mapPoint.end())
		return false;

	m_mapPoint.insert(MAP_LAND::value_type(idPoint, idNpc));
	return true;
}

bool CCastleLandPointMgr::DelLandPoint(OBJID idPoint)
{
	MAP_LAND::iterator iter = m_mapPoint.find(idPoint);
	if(iter != m_mapPoint.end())
		m_mapPoint.erase(iter);
	return true;
}

OBJID CCastleLandPointMgr::GetLandNpc(OBJID idPoint)
{
	MAP_LAND::iterator iter = m_mapPoint.find(idPoint);
	if(iter != m_mapPoint.end())
		return iter->second;
	return ID_NONE;
}
