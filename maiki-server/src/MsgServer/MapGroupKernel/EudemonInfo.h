#if !defined(MK_EUDEMONINFO_H__INCLUDED_)
#define MK_EUDEMONINFO_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "Item.h"

class CUser;
class CEudemonInfo
{
public:
	CEudemonInfo(CItem* pItem) : m_pItem(pItem)		{ m_pEudemon = pItem->QueryEudemonData(); }
public:
	int		GetExpType	();
	bool	SendInfo	(CUser* pTarget, int nQueryType, bool bAll);

public:
	int		GetLife		()			{ return m_pEudemon->GetInt(EUDEMONDATA_LIFE); }
	int		GetData		(int nIdx)	{ return m_pEudemon->GetInt((EUDEMONDATA)nIdx); }
	__int64	GetData64	(int nIdx)	{ return m_pEudemon->GetInt64((EUDEMONDATA)nIdx); }

protected:
	CItem*			m_pItem;
	CEudemonData*	m_pEudemon;
};

#endif
