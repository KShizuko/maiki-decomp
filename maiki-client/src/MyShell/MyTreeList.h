#if !defined(AFX_MYTREELIST_H__INCLUDED_)
#define AFX_MYTREELIST_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyList.h"
#include <string>
#include <vector>

class CMySlider ;

struct TREELIST_CELL
{
	std::string	strText ;
	DWORD		dwColor ;
};

struct TREELIST_ITEM
{
	DWORD		dwData ;
	std::string	strOpenAni ;
	std::string	strBackAni ;
	std::vector<TREELIST_CELL>	vecCell ;
};

struct TREELIST_ROW : public TREELIST_ITEM
{
	BYTE		btOpen ;
	std::vector<TREELIST_ITEM>	vecChild ;
};

class CMyTreeList : public CMyList
{
public:
	CMyTreeList();

private:
	std::vector<TREELIST_ROW>	m_vecItem ;
	std::string	m_strUnknown590 ;
	int			m_nUnknown5A0 ;
	int			m_nUnknown5A4 ;
	CMySize		m_sizeFont ;
	std::string	m_strUnknown5B0 ;
	CMySlider*	m_pSliderEx ;
	DWORD		m_dwUnknown5C4 ;

public:
	void ClearItems ();
	int AddItem ( const char* pszText, DWORD dwColor, const char* pszOpenAni, const char* pszBackAni, BYTE btOpen, BOOL bRefresh );
	BOOL AddItemText ( int nItem, const char* pszText, DWORD dwColor, BOOL bRefresh );
	int AddChild ( int nItem, const char* pszText, DWORD dwColor, const char* pszOpenAni, const char* pszBackAni, BOOL bRefresh );
	BOOL AddChildText ( int nItem, int nChild, const char* pszText, DWORD dwColor, BOOL bRefresh );
	bool GetLineItem ( int nLine, int* pItem, int* pChild );
	void RefreshList ();
	TREELIST_ITEM* GetItem ( int nItem, int nChild );
	BYTE IsItemOpen ( int nItem );
	int SetItemData ( int nItem, int nChild, DWORD dwData );
	DWORD GetItemData ( int nItem, int nChild );

public:
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	virtual void SetParameter ();
	virtual void ShowChar ();
	virtual void UpdateSlider ();
	virtual BOOL Init ( int xPos, int yPos, char* ListID, BOOL bVShow, CMySlider* pSlider );
	virtual void ShowItem ( int x, int y, TREELIST_ITEM* pItem, UINT uOpenFrame );
	virtual ~CMyTreeList();

protected:
	afx_msg virtual void OnLButtonDown(UINT nFlags, CPoint point);

	friend struct MyTreeListProbe;
};

#endif
