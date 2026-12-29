#if !defined(MK_BROODPACKAGE_H)
#define MK_BROODPACKAGE_H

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

const int	_STORE_EUD_BROOD_PACKAGE	= 209;

class CBroodPackage
{
public:
	CBroodPackage();
	static CBroodPackage*	CreateNew()		{ return new CBroodPackage; }
	virtual ~CBroodPackage();
	virtual void	Release()		{ delete this; }
	virtual bool	Create(CUser* pUser, int nType, int nSize, IDatabase* pDb, IRecordset* pRes);
	virtual bool	CheckIn(CItem* pItem, bool bUpdate);
	virtual CItem*	CheckOut(OBJID idItem, bool bUpdate);
	virtual bool	SendInfo(int nSpeedUpMinutes);
	virtual CItem*	GetItemByID(OBJID idItem);
	virtual int		GetAmount();
	virtual int		GetPackageSize()		{ return m_nSize; }
	virtual bool	SetPackageSize(int nSize);
	virtual CItem*	GetItemByIndex(int nIndex);
	virtual void	Part14();

public:
	void			HatchEggs(bool bForce, int nSpeedUpMinutes);
	static int		GetHatchLeftTime(CItem* pEgg, int nHatchSecs);

protected:
	CUser*			m_pOwner;
	IItemSet*		m_setItem;
	int				m_nType;
	UCHAR			m_ucMsgType;
	bool			m_bPart13;
	int				m_nSize;

	MYHEAP_DECLARATION(s_heap)
};

#endif
