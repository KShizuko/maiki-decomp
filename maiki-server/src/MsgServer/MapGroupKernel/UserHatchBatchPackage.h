#if !defined(MK_USERHATCHBATCHPACKAGE_H)
#define MK_USERHATCHBATCHPACKAGE_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "define.h"
#include "Package.h"
#include "MyHeap.h"

class CUser;
class CItem;
class IDatabase;
class IRecordset;

const int	_STORE_USERHATCHBATCHPACKAGE	= 215;

class CUserHatchBatchPackage
{
protected:
	CUserHatchBatchPackage();
public:
	virtual ~CUserHatchBatchPackage();
	virtual void	Release()			{ delete this; }
	virtual bool	Create(CUser* pUser, int nType, int nMaxAmount, IDatabase* pDb, IRecordset* pRes);
	virtual bool	CheckIn(CItem* pItem, bool bUpdate);
	virtual CItem*	CheckOut(OBJID idItem, bool bUpdate);
	virtual bool	SendInfo();
	virtual int		GetAmount();
	virtual int		GetLimit();
	virtual CItem*	GetItemByID(OBJID idItem);
	virtual CItem*	GetItemByIndex(int nIndex);

public:
	static CUserHatchBatchPackage*	CreateNew()		{ return new CUserHatchBatchPackage; }
	void	OpenHatchShip();
	bool	HasHatched();
	void	ProcessHatch(bool bForce);
	int		GetHatchTime();
	int		GetRemainTime(CItem* pEgg, int nHatchTime);
	void	CheckHatchNotify(int nArg);

protected:
	CUser*		m_pOwner;
	IItemSet*	m_setItem;
	int			m_nType;
	UCHAR		m_ucMsgType;
	bool		m_bNotified;

	MYHEAP_DECLARATION(s_heap)
};

#endif
