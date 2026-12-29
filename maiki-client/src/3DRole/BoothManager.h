#if !defined(AFX_BOOTHMANAGER_H__18780E75_C33E_46DC_9296_113A56A4820F__INCLUDED_)
#define AFX_BOOTHMANAGER_H__18780E75_C33E_46DC_9296_113A56A4820F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "Item.h"
#include "BoothRecord.h"

class CBoothManager
{
	friend struct BoothManagerProbe;
public:
	CBoothManager();
	virtual ~CBoothManager();

public:
	DWORD	GetItemAmount();
	CItem*	GetItemByIndex(int nIndex);
	CItem*	GetItem(OBJID idItem);
	BOOL	Open(OBJID idBooth=ID_NONE, DWORD dwData=0);
	DWORD	GetOpenTime();
	void	Close();
	void	SendDestroy();
	BOOL	ClearItem();
	void	AddItem(OBJID idItem, DWORD dwBoothPrice, BOOL bMsg = true, BOOL bEmoney = false);
	void	DelItem(OBJID idItem, int nType);
	void	SendDelItem(OBJID idItem, BOOL bBooth2);
	OBJID	GetID(){return m_idNpc;}
	OBJID	GetData04(){return m_idData04;}
	void	SetData04(OBJID idData){m_idData04 = idData;}
	void	SetActive(BOOL bActive){m_bActive = bActive;}
	BOOL	IsActive(){return m_bActive;}
	void	SetCryOut(char* pszStr);
private:
	OBJID		m_idData04;
	OBJID		m_idNpc;
	BOOL		m_bActive;
	char		m_szCryOut[512];
	DWORD		m_dwData210;
	DWORD		m_dwData214;
public:
	DEQUE_ITEM	m_dequeItem;
private:
	CBoothRecord*	m_pData248;
};

#endif
