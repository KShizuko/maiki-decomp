#if !defined(AFX_BOOTHRECORD_H__INCLUDED_)
#define AFX_BOOTHRECORD_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "BaseFunc.h"
#include <vector>

struct BOOTH_RECORD
{
	OBJID		idItem;
	DWORD		dwType;
	DWORD		dwPrice;
	DWORD		dwAddition;
	DWORD		dwMoney;
	DWORD		dwState;
};
typedef std::vector<BOOTH_RECORD>	VECTOR_BOOTHRECORD;

class CBoothRecord
{
public:
	CBoothRecord();
	~CBoothRecord();

	static CBoothRecord*	GetInstance	();

public:
	virtual void			AddRecord	(OBJID idItem, DWORD dwType, DWORD dwPrice, DWORD dwAddition, DWORD dwMoney);
	virtual void			DelRecord	(OBJID idItem);
	virtual void			SellRecord	(OBJID idItem, DWORD dwState);
	virtual __int64			GetSum		(DWORD dwMoney, DWORD dwState);
	virtual void			AddCount	(BOOL bData);
	virtual DWORD			GetCount	(BOOL bData);
	virtual DWORD			GetAmount	(BOOL bSold);
	virtual BOOTH_RECORD*	GetRecord	(int nIndex, BOOL bSold);
	virtual void			Clear		();
	virtual void			Release		();

private:
	VECTOR_BOOTHRECORD	m_setRecord;
	VECTOR_BOOTHRECORD	m_setSold;
	DWORD				m_dwCount[2];
};

CBoothRecord*	BoothRecordQuery();

#endif
