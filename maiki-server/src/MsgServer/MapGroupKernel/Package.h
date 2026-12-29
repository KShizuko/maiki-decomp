#if !defined(AFX_PACKAGE_H__DBC395BA_5C4A_40B5_944A_329D547BFBE5__INCLUDED_)
#define AFX_PACKAGE_H__DBC395BA_5C4A_40B5_944A_329D547BFBE5__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "Item.h"
#include "GameObjSet.h"
#include "Myheap.h"
#include <vector>
enum {
		_STORE_NONE				=0, 
		_STORE_NPCITEM			=ITEMPOSITION_STORAGE,
		_STORE_TRUNKITEM		=ITEMPOSITION_TRUNK,
		_STORE_USERPACK_ITEM	=ITEMPOSITION_CHEST,
		_STORE_EUDEMONBROODER	=ITEMPOSITION_EUDEMON_BROODER,
		_STORE_EUDEMONITEM		=ITEMPOSITION_EUDEMON_STORAGE,
		_STORE_AUCTION          =ITEMPOSITION_AUCTION_STORAGE,	_STORE_USERLOSTITEM_STORAGE = ITEMPOSITION_USERLOSTITEM_STORAGE,
};
enum{
	GOODS,
	MONEY,
};
const int	PACKAGE_LIMIT			= 50;
const int   PACKAGE_AUCTION_LIMIT   = 5;
typedef	IGameObjSet<CItem>	IItemSet;
typedef	CGameObjSet<CItem>	CItemSet;

class CPackage
{
protected:
	CPackage();
	virtual ~CPackage();
public:
	static CPackage* CreateNew()							{ return new CPackage; }
	virtual void	Release()								{ delete this; }

public:
	int GetItemType(int index);
    bool	Create(int nType, OBJID idOwner, OBJID idPlayer, IDatabase* pDb);	bool	Create(int nType, OBJID idOwner, OBJID idPlayer, IRecordset* pRes);
    CItem*	AuctionGoodsBackOff(OBJID idPlayer,OBJID idItem, bool bUpdate = true);
	virtual bool	CheckIn(CUser* pUser, CItem* pItem, bool bUpdate = true);
	virtual bool    CheckIn(CItem* pItem){CHECKF(pItem);if(m_setItem->AddObj(pItem)) return true;else return false;}
	virtual CItem*	CheckOut(OBJID idItem);
	virtual CItem*	CheckOut(CUser* pUser, OBJID idItem, bool bUpdate);
	bool	SendInfo(CUser* pUser);
	bool	IsPlayerPackage()								{ return m_nType == ITEMPOSITION_STORAGE || m_nType == ITEMPOSITION_CHEST 
																	|| m_nType == ITEMPOSITION_EUDEMON_BROODER || m_nType == ITEMPOSITION_EUDEMON_STORAGE
		                                                      ||m_nType == ITEMPOSITION_AUCTION_STORAGE; }
	int		GetAmount()										{ return m_setItem->GetAmount(); }
	int		GetWeight(OBJID idItem);
	OBJID	GetItemTypeByID(OBJID idItem);
	DWORD	GetItemAmountLimitByID(OBJID idItem);
	CItem*	GetItemByIndex(int index){CHECKF(index >= 0 && index < GetAmount());return(m_setItem->GetObjByIndex(index));}
	CItem*  GetItemByID(OBJID idItem){CHECKF(idItem > 0);CHECKF(m_nType != _STORE_NONE);return(m_setItem->GetObj(idItem));}
	bool    CAuctionChip( OBJID idUser,DWORD value,IRecordset* pRecordset,IDatabase* pDb);
protected:
	IItemSet*	m_setItem;
	int			m_nType;
	OBJID		m_idOwner;
	OBJID		m_idPlayer;
	UCHAR		m_ucMsgType;
protected:
	MYHEAP_DECLARATION(s_heap)
};

class CUserStorage
{
public:
	CUserStorage()					{ m_pUser = NULL; m_pPackage = NULL; }
public:
	virtual void	Release()		{ delete this; }
	virtual bool	Create(CUser* pUser, IRecordset* pRes);
	virtual bool	SendInfo()								{ CHECKF(m_pPackage && m_pUser); return m_pPackage->SendInfo(m_pUser); }
	virtual bool	SendInfoTo(CUser* pTarget)				{ CHECKF(m_pPackage && pTarget); return m_pPackage->SendInfo(pTarget); }
	virtual bool	CheckIn(CItem* pItem, bool bUpdate)		{ CHECKF(m_pPackage && m_pUser); return m_pPackage->CheckIn(m_pUser, pItem, bUpdate); }
	virtual CItem*	CheckOut(OBJID idItem, bool bUpdate)	{ CHECKF(m_pPackage && m_pUser); return m_pPackage->CheckOut(m_pUser, idItem, bUpdate); }
	virtual int		GetAmount()								{ CHECKF(m_pPackage && m_pUser); return m_pPackage->GetAmount(); }
	virtual CItem*	GetItemByID(OBJID idItem)				{ CHECKF(m_pPackage && m_pUser); return m_pPackage->GetItemByID(idItem); }
	virtual CPackage*	QueryPackage()						{ CHECKF(m_pPackage && m_pUser); return m_pPackage; }
protected:
	virtual ~CUserStorage();
protected:
	CUser*			m_pUser;
	CPackage*		m_pPackage;
public:
	MYHEAP_DECLARATION(s_heap)
};

#endif
