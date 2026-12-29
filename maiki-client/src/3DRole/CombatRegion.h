#if !defined(AFX_COMBATREGION_H__INCLUDED_)
#define AFX_COMBATREGION_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "BaseFunc.h"
#include <map>


class C3DMapEffect;

class CCombatRegion
{
public:
	CCombatRegion();
	BOOL			operator==(const CCombatRegion& region);
	CCombatRegion&	operator=(const CCombatRegion& region);
	void			SetRect(int nX0, int nY0, int nX1, int nY1);

public:
	OBJID			m_id;
	CMyPos			m_posCorner[4];
	int				m_nOwner;
	C3DMapEffect*	m_pEffect[4];

	static OBJID	s_idNext;
};

class CCombatRegionSet
{
public:
	void			Clear();
	CCombatRegion*	Find(const CCombatRegion& region);
	void			Add(const CCombatRegion& region, OBJID idOwner, int nPosX, int nPosY);
	void			Process(int nPosX, int nPosY);
	BOOL			Remove(OBJID idOwner);

private:
	typedef struct { OBJID idRegion; int nPosX, nPosY; } RegionOwner;
	typedef std::map<OBJID, CCombatRegion*>	MAP_REGION;
	typedef std::map<OBJID, RegionOwner>		MAP_OWNER;
	MAP_REGION		m_mapRegion;
	MAP_OWNER		m_mapOwner;
};

#endif
