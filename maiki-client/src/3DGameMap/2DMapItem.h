#if !defined(AFX_2DMAPITEM_H__BEB266A1_58BE_4541_8B61_DC18A5BF9C9A__INCLUDED_)
#define AFX_2DMAPITEM_H__BEB266A1_58BE_4541_8B61_DC18A5BF9C9A__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "2DMapObj.h"
#include "AniEffect.h"
#include "Game3DEffectEx.h"
#include "EncryptData.h"

class C2DMapItem  : public C2DMapObj
{
	friend struct MapItem2DProbe;
public:
	C2DMapItem(OBJID idItemType);
	C2DMapItem() {}
	virtual ~C2DMapItem();

	OBJID	GetItemType() {return m_idItemType;}
	OBJID	GetItemID() {return m_idItem;}
private:
	CMyPos	m_posWorld;
	DWORD	m_dwReserved[4];
	DWORD	m_dwBegin;
	DWORD	m_dwFrame;
	OBJID	m_idItem;
	OBJID	m_idItemType;
	BOOL	m_bShowName;
	int		m_nData40;
	int		m_nData44;
	CEncryptString	m_szName;
	IGame3DEffect*	m_p3DEffect;
	BOOL	m_bDisappear;

public:
	void SetShowName(const char* szName) {m_szName.SetString(szName);}
	void Show(void* pInfo);
	void Process(void* pInfo);
	int	 GetObjType(){return MAP_2DITEM;}
	BOOL IsFocus();
	void BeShowName(BOOL bShow){m_bShowName = bShow;}
	void AddEffect(const char* pszEffect);
	void SetDisappear();

public:
	static C2DMapItem* CreateNew(CMyPos posCell, OBJID idItem, OBJID idItemType, char* szName = NULL);
};

#endif
