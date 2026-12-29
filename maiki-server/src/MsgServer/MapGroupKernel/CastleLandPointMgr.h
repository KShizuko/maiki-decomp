#if !defined(MK_CASTLELANDPOINTMGR_H)
#define MK_CASTLELANDPOINTMGR_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "Myheap.h"
#include <map>

class CCastleLandPointMgr
{
public:
	CCastleLandPointMgr();
	virtual ~CCastleLandPointMgr();
	void	Release()						{ delete this; }

public:
	bool	AddLandNpc(OBJID idNpc, int nData);
	bool	DelLandNpc(OBJID idNpc);
	OBJID	GetLandNpc(OBJID idPoint);

protected:
	bool	AddLandPoint(OBJID idPoint, OBJID idNpc);
	bool	DelLandPoint(OBJID idPoint);

protected:
	typedef std::map<OBJID, OBJID>	MAP_LAND;
	MAP_LAND	m_mapNpc;
	MAP_LAND	m_mapPoint;

public:
	MYHEAP_DECLARATION(s_heap)
};

#endif
