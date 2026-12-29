#ifndef _CASTLEUNITSET_H
#define _CASTLEUNITSET_H

#include <vector>
#include <string>
#include "BaseFunc.h"
#include "CastleObjSet.h"

struct CastleUnit
{
	const char*	pszName;
	const char*	pszKind;
	OBJID		idType;
	OBJID		id;
	DWORD		dwData;
	DWORD		dwData14;
	int			nPosX;
	int			nPosY;
	DWORD		dwData20;
	DWORD		dwData24;
};

typedef std::vector<CastleUnit*>			VECTOR_CASTLEUNIT;

class CCastleUnitSet
{
public:
	CCastleUnitSet();

	void		Add				(OBJID idType, OBJID id, DWORD dwData, const CMyPos& posCell);
	void		Update			(OBJID id, OBJID idType, DWORD dwData, WORD usPosX, WORD usPosY);
	void		Del				(OBJID id);
	void		Clear			(void);
	int			GetTypeIdAmount	(void);
	OBJID		GetTypeIdByIndex(int nIndex);
	CastleUnit*	GetUnitByData	(DWORD dwData);
	CastleUnit*	GetUnit			(OBJID id);
	int			GetAmount		(void);
	CastleUnit*	GetUnitByIndex	(int nIndex);

	static const char*	GetTypeName	(OBJID idType);

private:
	void		LoadTypeId		(void);

	VECTOR_CASTLEUNIT	m_setUnit;
	std::vector<OBJID>	m_setTypeId;
	BOOL				m_bTypeIdLoaded;
};

#endif
