#include "CombatRegion.h"
#include "3DGameMap.h"
#include <vector>

OBJID CCombatRegion::s_idNext = 0;

CCombatRegion::CCombatRegion()
{
	for (int i = 0; i < 4; i++)
	{
		m_posCorner[i].x = 0;
		m_posCorner[i].y = 0;
		m_pEffect[i] = NULL;
	}
	m_nOwner = 0;
	m_id = s_idNext;
	s_idNext++;
}

BOOL CCombatRegion::operator==(const CCombatRegion& region)
{
	for (int i = 0; i < 4; i++)
	{
		if (m_posCorner[i].x != region.m_posCorner[i].x || m_posCorner[i].y != region.m_posCorner[i].y)
			return false;
	}
	return true;
}

CCombatRegion& CCombatRegion::operator=(const CCombatRegion& region)
{
	for (int i = 0; i < 4; i++)
		m_posCorner[i] = region.m_posCorner[i];
	return *this;
}

void CCombatRegion::SetRect(int nX0, int nY0, int nX1, int nY1)
{
	if (nX0 < nX1)
	{
		m_posCorner[0].x = nX0;
		m_posCorner[2].x = nX0;
		m_posCorner[1].x = nX1;
		m_posCorner[3].x = nX1;
	}
	else
	{
		m_posCorner[0].x = nX1;
		m_posCorner[2].x = nX1;
		m_posCorner[1].x = nX0;
		m_posCorner[3].x = nX0;
	}
	if (nY0 < nY1)
	{
		m_posCorner[0].y = nY0;
		m_posCorner[1].y = nY0;
		m_posCorner[2].y = nY1;
		m_posCorner[3].y = nY1;
	}
	else
	{
		m_posCorner[0].y = nY1;
		m_posCorner[1].y = nY1;
		m_posCorner[2].y = nY0;
		m_posCorner[3].y = nY0;
	}
}

void CCombatRegionSet::Clear()
{
	for (MAP_REGION::iterator it = m_mapRegion.begin(); it != m_mapRegion.end(); ++it)
	{
		CCombatRegion* pRegion = it->second;
		for (int i = 0; i < 4; i++)
		{
			if (pRegion->m_pEffect[i])
				g_objGameMap.Del3DMapEffect(pRegion->m_pEffect[i]);
		}
		if (pRegion)
			delete pRegion;
	}
	m_mapRegion.clear();
	m_mapOwner.clear();
}

CCombatRegion* CCombatRegionSet::Find(const CCombatRegion& region)
{
	for (MAP_REGION::iterator it = m_mapRegion.begin(); it != m_mapRegion.end(); ++it)
	{
		if (*it->second == region)
			return it->second;
	}
	return NULL;
}

void CCombatRegionSet::Add(const CCombatRegion& region, OBJID idOwner, int nPosX, int nPosY)
{
	if (m_mapOwner.find(idOwner) != m_mapOwner.end())
		return;
	CCombatRegion* pRegion = this->Find(region);
	if (!pRegion)
	{
		pRegion = new CCombatRegion;
		*pRegion = region;
		const char* pszEffect[4] = {"combatregion04", "combatregion01", "combatregion03", "combatregion02"};
		for (int i = 0; i < 4; i++)
		{
			CMyPos posWorld;
			g_objGameMap.Cell2World(region.m_posCorner[i].x, region.m_posCorner[i].y, posWorld.x, posWorld.y);
			pRegion->m_pEffect[i] = g_objGameMap.Add3DMapEffect(posWorld, (char*)pszEffect[i], false, true);
		}
		pRegion->m_nOwner++;
		RegionOwner infoOwner = {pRegion->m_id, nPosX, nPosY};
		m_mapOwner.insert(MAP_OWNER::value_type(idOwner, infoOwner));
		m_mapRegion[pRegion->m_id] = pRegion;
		return;
	}
	pRegion->m_nOwner++;
	RegionOwner infoOwner = {pRegion->m_id, nPosX, nPosY};
	m_mapOwner.insert(MAP_OWNER::value_type(idOwner, infoOwner));
}

void CCombatRegionSet::Process(int nPosX, int nPosY)
{
	std::vector<OBJID> setOwner;
	for (MAP_OWNER::iterator it = m_mapOwner.begin(); it != m_mapOwner.end(); ++it)
	{
		CMyPos posHero = {nPosX, nPosY};
		CMyPos posOwner = {it->second.nPosX, it->second.nPosY};
		if (g_objGameMap.Outof9Block(posHero, posOwner))
			setOwner.push_back(it->first);
	}
	for (UINT i = 0; i < setOwner.size(); i++)
		this->Remove(setOwner[i]);
}

BOOL CCombatRegionSet::Remove(OBJID idOwner)
{
	MAP_OWNER::iterator itOwner = m_mapOwner.find(idOwner);
	if (itOwner == m_mapOwner.end())
		return false;
	RegionOwner infoOwner = itOwner->second;
	MAP_REGION::iterator itRegion = m_mapRegion.find(infoOwner.idRegion);
	if (itRegion != m_mapRegion.end())
	{
		CCombatRegion* pRegion = itRegion->second;
		pRegion->m_nOwner--;
		if (pRegion->m_nOwner <= 0)
		{
			for (int i = 0; i < 4; i++)
			{
				if (pRegion->m_pEffect[i])
					g_objGameMap.Del3DMapEffect(pRegion->m_pEffect[i]);
			}
			if (pRegion)
				delete pRegion;
			m_mapRegion.erase(itRegion);
		}
	}
	m_mapOwner.erase(itOwner);
	return true;
}
