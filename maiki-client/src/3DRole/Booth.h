#if !defined(AFX_BOOTH_H__50B7A090_A2BB_4D63_8806_74FDFDA86C51__INCLUDED_)
#define AFX_BOOTH_H__50B7A090_A2BB_4D63_8806_74FDFDA86C51__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "Item.h"
class CBooth
{
	friend struct BoothProbe;
public:
	CBooth();
	virtual ~CBooth();

public:
	DWORD	GetItemAmount();
	CItem*	GetItemByIndex(int nIndex);
	CItem*	GetItem(OBJID idItem);
	BOOL	Open(OBJID idBooth);
	void	Close();
	void	AddItem(CItem* pItem);
	void	DelItem(OBJID idItem);
	void	BuyItem(OBJID idItem, BYTE ucBooth2 = 0);
	char*	GetName(){return m_szName;}
	OBJID	GetID(){return m_idNpc;}
	void	SetID(OBJID idNpc){m_idNpc = idNpc;}
private:
	OBJID		m_idNpc;
	DEQUE_ITEM	m_dequeItem;
	char		m_szName[32];
};

#endif
