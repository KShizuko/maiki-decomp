#if !defined(MK_EUDPACKAGE_H)
#define MK_EUDPACKAGE_H
#include "define.h"
#include "Package.h"
#include "MyHeap.h"
class CUser; class CItem; class IDatabase; struct EUDPACKAGE_RECORD;
enum { _STORE_EUDEMONBROODER_VIP = 210, _STORE_EUDTRUSTEESHIP = 211, _STORE_EUDBATCHBROOD_PACKAGE = 212, _STORE_EUDEMONITEM_VIP = 213, };
class CEudPackage
{
public:
	CEudPackage(int nSize);
	static CEudPackage*	CreateNew(int nSize)		{ return new CEudPackage(nSize); }
	virtual void	Release()		{ delete this; }
	virtual bool	Create(int nType, OBJID idOwner, OBJID idPlayer, IDatabase* pDb);
	virtual bool	CheckIn(CUser* pUser, CItem* pItem, bool bUpdate);
	virtual CItem*	CheckOut(CUser* pUser, OBJID idItem, bool bUpdate);
	virtual bool	SendInfo(CUser* pUser);
	virtual bool	IsPlayerPackage()		{ return true; }
	virtual int		GetAmount()		{ CHECKF(m_setItem); return m_setItem->GetAmount(); }
	virtual int		GetPackageSize()		{ return m_nSize; }
	virtual CItem*	GetItemByIndex(int nIndex);
	virtual CItem*	GetItemByID(OBJID idItem);
	virtual bool	IsOwner(OBJID idUser)		{ CHECKF(idUser); return m_idPlayer == idUser; }
protected:
	virtual ~CEudPackage();
	bool			FillRecord(EUDPACKAGE_RECORD* pInfo, CItem* pItem, CUser* pUser);

protected:
	IItemSet*		m_setItem;
	int				m_nType;
	OBJID			m_idOwner;
	OBJID			m_idPlayer;
	int				m_nSize;
	UCHAR			m_ucMsgType;
public:
	MYHEAP_DECLARATION(s_heap)
};
#endif
