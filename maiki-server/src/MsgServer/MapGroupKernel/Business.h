#if !defined(MK_BUSINESS_H)
#define MK_BUSINESS_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "define.h"
#include "AutoLink.h"

class CUser;
class CBusiness
{
public:
	CBusiness();
	virtual ~CBusiness();
	virtual void	Release()		{ delete this; }

public:
	bool	Create			(PROCESS_ID idProcess, CUser* pUser);
	bool	StartBusiness	(OBJID idType, DWORD dwAmount, int nPrice, DWORD dwSecs);
	DWORD	GetType			();
	bool	SetGoodsAttrib	(OBJID idType);
	bool	ResumeBusiness	();
	bool	BusinessFail	();
	bool	BeKillByUser	(CUser* pKiller);
	bool	DropMoney		(__int64 i64Money, int x, int y);
	bool	SellGoods		();
	bool	CheckTimeOut	();
	bool	QueryProvinceInfo(OBJID idProvince, DWORD dwPrice);
	bool	AddBankMoney	(__int64 i64Money);
	bool	SpendBankMoney	(__int64 i64Money);
	__int64	GetBankMoney	(OBJID idProvince);
	DWORD	GetShopPrice	(OBJID idProvince);
	bool	AddIncome		(__int64 i64Money);
	bool	CanStartBusiness();

protected:
	CAutoLink<CUser>	m_pOwner;
	PROCESS_ID			m_idProcess;
	OBJID				m_idGoodsType;
};

#endif
