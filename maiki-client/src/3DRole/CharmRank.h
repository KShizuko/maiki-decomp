#if !defined(AFX_CHARMRANK_H__INCLUDED_)
#define AFX_CHARMRANK_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "BaseFunc.h"
#include <new>

typedef struct
{
	UCHAR	ucPlace;
	int		nDynaRank;
	UCHAR	ucPriority;
}CharmRankInfo;

class CCharmRank
{
public:
	CCharmRank();

	static CCharmRank*	CreateNew();

public:
	virtual void	SetRedRose		(UCHAR ucHistory, UCHAR ucToday);
	virtual void	SetWhiteRose	(UCHAR ucHistory, UCHAR ucToday);
	virtual bool	IsInRank		();
	virtual int		GetDynaRank		();
	virtual void	Clear			();
	virtual void	GetRank			(int* pRedHistory, int* pRedToday, int* pWhiteHistory, int* pWhiteToday);

private:
	UCHAR	m_ucRedRoseHistory;
	UCHAR	m_ucRedRoseToday;
	UCHAR	m_ucWhiteRoseHistory;
	UCHAR	m_ucWhiteRoseToday;
};

BOOL			CompareCharmRank	(const CharmRankInfo& info1, const CharmRankInfo& info2);
CCharmRank*		CreateCharmRank		();

#endif
