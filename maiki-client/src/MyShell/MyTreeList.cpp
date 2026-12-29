#include "stdafx.h"
#include "MyShell.h"
#include "MyTreeList.h"
#include "GameDataSetProvisional.h"
#include "MySlider.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CMyTreeList::CMyTreeList()
{
	m_nUnknown5A0 = 0x10 ;
	m_nUnknown5A4 = 0x10 ;
	m_pSliderEx = NULL ;
	m_dwUnknown5C4 = 0 ;
	m_sizeFont.iHeight = 0 ;
	m_sizeFont.iWidth = 0 ;
}

CMyTreeList::~CMyTreeList()
{

}

void CMyTreeList::ClearItems()
{
	m_vecItem.clear () ;
	::SendMessage ( m_hWnd, LB_RESETCONTENT, 0, 0 ) ;
}

int CMyTreeList::AddItem(const char* pszText, DWORD dwColor, const char* pszOpenAni, const char* pszBackAni, BYTE btOpen, BOOL bRefresh)
{
	if ( pszText == NULL )
		return -1 ;

	TREELIST_CELL cell ;
	cell.strText = pszText ;
	cell.dwColor = dwColor ;

	TREELIST_ROW item ;
	item.vecCell.push_back ( cell ) ;
	item.btOpen = btOpen ;
	item.dwData = 0 ;
	if ( pszBackAni != NULL )
		item.strBackAni = pszBackAni ;
	if ( pszOpenAni != NULL )
		item.strOpenAni = pszOpenAni ;
	m_vecItem.push_back ( item ) ;
	if ( bRefresh )
		RefreshList () ;
	return m_vecItem.size () - 1 ;
}

BOOL CMyTreeList::AddItemText(int nItem, const char* pszText, DWORD dwColor, BOOL bRefresh)
{
	if ( pszText == NULL || nItem < 0 || nItem >= m_vecItem.size () )
		return false ;

	TREELIST_CELL cell ;
	cell.strText = pszText ;
	cell.dwColor = dwColor ;
	m_vecItem[nItem].vecCell.push_back ( cell ) ;
	if ( bRefresh )
		RefreshList () ;
	return true ;
}

int CMyTreeList::AddChild(int nItem, const char* pszText, DWORD dwColor, const char* pszOpenAni, const char* pszBackAni, BOOL bRefresh)
{
	if ( pszText == NULL || nItem < 0 || nItem >= m_vecItem.size () )
		return -1 ;

	TREELIST_CELL cell ;
	cell.strText = pszText ;
	cell.dwColor = dwColor ;
	TREELIST_ROW& item = m_vecItem[nItem] ;

	TREELIST_ITEM child ;
	child.vecCell.push_back ( cell ) ;
	child.dwData = 0 ;
	if ( pszBackAni != NULL )
		child.strBackAni = pszBackAni ;
	if ( pszOpenAni != NULL )
		child.strOpenAni = pszOpenAni ;
	item.vecChild.push_back ( child ) ;
	if ( bRefresh )
		RefreshList () ;
	return item.vecChild.size () - 1 ;
}

BOOL CMyTreeList::AddChildText(int nItem, int nChild, const char* pszText, DWORD dwColor, BOOL bRefresh)
{
	if ( pszText == NULL || nItem < 0 || nItem >= m_vecItem.size () )
		return false ;
	TREELIST_ROW& item = m_vecItem[nItem] ;
	if ( nChild < 0 || nChild >= item.vecChild.size () )
		return false ;

	TREELIST_CELL cell ;
	cell.strText = pszText ;
	cell.dwColor = dwColor ;
	item.vecChild[nChild].vecCell.push_back ( cell ) ;
	if ( bRefresh )
		RefreshList () ;
	return true ;
}

bool CMyTreeList::GetLineItem(int nLine, int* pItem, int* pChild)
{
	int nIndex = 0 ;
	int nAmount = m_vecItem.size () ;
	for ( int i = 0 ; i < nAmount ; i++ )
	{
		if ( nIndex++ == nLine )
		{
			*pItem = i ;
			*pChild = -1 ;
			return true ;
		}
		TREELIST_ROW& item = m_vecItem[i] ;
		if ( item.btOpen )
		{
			int nChildAmount = item.vecChild.size () ;
			for ( int j = 0 ; j < nChildAmount ; j++ )
			{
				if ( nIndex++ == nLine )
				{
					*pItem = i ;
					*pChild = j ;
					return true ;
				}
			}
		}
	}
	return false ;
}

void CMyTreeList::RefreshList()
{
	if ( this->GetSafeHwnd () == NULL )
		return ;
	::SendMessage ( m_hWnd, LB_RESETCONTENT, 0, 0 ) ;
	int nAmount = m_vecItem.size () ;
	for ( int i = 0 ; i < nAmount ; i++ )
	{
		::SendMessage ( m_hWnd, LB_INSERTSTRING, -1, ( LPARAM ) "A" ) ;
		TREELIST_ROW& item = m_vecItem[i] ;
		if ( item.btOpen )
		{
			int nChildAmount = item.vecChild.size () ;
			for ( int j = 0 ; j < nChildAmount ; j++ )
				::SendMessage ( m_hWnd, LB_INSERTSTRING, -1, ( LPARAM ) "a" ) ;
		}
	}
	SetParameter () ;
}

TREELIST_ITEM* CMyTreeList::GetItem(int nItem, int nChild)
{
	if ( nItem < 0 || nItem >= m_vecItem.size () )
		return NULL ;
	TREELIST_ROW* pItem = &m_vecItem[nItem] ;
	if ( nChild < 0 || nChild >= pItem->vecChild.size () )
		return pItem ;
	return &pItem->vecChild[nChild] ;
}

BYTE CMyTreeList::IsItemOpen(int nItem)
{
	if ( nItem < 0 || nItem >= m_vecItem.size () )
		return 0 ;
	return m_vecItem[nItem].btOpen ;
}

void CMyTreeList::ShowChar()
{
	CMyBitmap::GetFontSize ( m_sizeFont ) ;
	int nLine = m_LstPar.m_nTopIndex ;
	int i = 0 ;
	do
	{
		int nItem = 0 ;
		int nChild = 0 ;
		if ( !GetLineItem ( nLine, &nItem, &nChild ) )
			return ;
		TREELIST_ITEM* pItem = GetItem ( nItem, nChild ) ;
		if ( pItem == NULL )
			return ;
		::SendMessage ( m_hWnd, LB_GETITEMRECT, nLine, ( LPARAM ) &m_LstPar.m_ItemRect ) ;
		int nPosY = m_LstPar.m_ItemRect.top + m_LstPar.m_ListPoint.y ;
		int nPosX = m_LstPar.m_ListPoint.x ;
		if ( nChild >= 0 )
			ShowItem ( nPosX + 16, nPosY, pItem, 0 ) ;
		else
			ShowItem ( nPosX, nPosY, pItem, IsItemOpen ( nItem ) != 0 ) ;
		nLine++ ;
	}
	while ( ++i < m_LstPar.m_btShowLineNum ) ;
}

void CMyTreeList::ShowItem(int x, int y, TREELIST_ITEM* pItem, UINT uOpenFrame)
{
	if ( pItem == NULL )
		return ;
	if ( !pItem->strBackAni.empty () )
	{
		IAni* pAni = GameDataSetQuery()->GetDataAni ( "Ani/Control.ani", pItem->strBackAni.c_str (), EXIGENCE_NORMAL, 30000 ) ;
		if ( pAni != NULL )
			pAni->Show ( 0, x, y ) ;
	}
	int nOffset = 0 ;
	if ( !pItem->strOpenAni.empty () )
	{
		IAni* pAni = GameDataSetQuery()->GetDataAni ( "Ani/Control.ani", pItem->strOpenAni.c_str (), EXIGENCE_NORMAL, 30000 ) ;
		if ( pAni != NULL )
			pAni->Show ( uOpenFrame, x, y ) ;
		nOffset = 20 ;
	}
	for ( std::vector<TREELIST_CELL>::iterator it = pItem->vecCell.begin () ; it != pItem->vecCell.end () ; it++ )
	{
		CMyBitmap::ShowString ( x + nOffset, y, it->dwColor, it->strText.c_str (), NULL, 0, false ) ;
		nOffset += it->strText.size () * m_sizeFont.iWidth ;
	}
}

void CMyTreeList::OnLButtonDown(UINT nFlags, CPoint point)
{
	CMyList::OnLButtonDown ( nFlags, point ) ;
	int nIndex = ( int ) ::SendMessage ( m_hWnd, LB_GETCURSEL, 0, 0 ) ;
	if ( nIndex == LB_ERR )
		return ;
	if ( m_LstPar.m_ParentCob != NULL )
		m_LstPar.m_ParentCob->PostMessage ( CB_GETITEMDATA, 0, nIndex ) ;
	int nItem = 0 ;
	int nChild = 0 ;
	if ( GetLineItem ( nIndex, &nItem, &nChild ) )
	{
		TREELIST_ROW& item = m_vecItem[nItem] ;
		if ( nChild < 0 )
		{
			item.btOpen = !item.btOpen ;
			RefreshList () ;
			if ( ( int ) ::SendMessage ( m_hWnd, LB_GETCOUNT, 0, 0 ) > nIndex )
			{
				::SendMessage ( m_hWnd, LB_SETCURSEL, nIndex, 0 ) ;
				SetParameter () ;
			}
		}
	}
}

int CMyTreeList::SetItemData(int nItem, int nChild, DWORD dwData)
{
	if ( nItem < 0 || nItem >= m_vecItem.size () )
		return -1 ;
	TREELIST_ROW* pItem = &m_vecItem[nItem] ;
	if ( nChild < 0 || nChild >= pItem->vecChild.size () )
		pItem->dwData = dwData ;
	pItem->vecChild[nChild].dwData = dwData ;
	return 0 ;
}

DWORD CMyTreeList::GetItemData(int nItem, int nChild)
{
	if ( nItem < 0 || nItem >= m_vecItem.size () )
		return -1 ;
	TREELIST_ROW* pItem = &m_vecItem[nItem] ;
	if ( nChild < 0 || nChild >= pItem->vecChild.size () )
		return pItem->dwData ;
	return pItem->vecChild[nChild].dwData ;
}

void CMyTreeList::SetParameter()
{
	m_LstPar.m_nLastClkIndex = -1 ;
	m_LstPar.m_btListCount = ( BYTE ) ::SendMessage ( m_hWnd, LB_GETCOUNT, 0, 0 ) ;
	if ( m_LstPar.m_btListLineNum >= m_LstPar.m_btListCount )
		m_LstPar.m_btShowLineNum = m_LstPar.m_btListCount ;
	else
		m_LstPar.m_btShowLineNum = m_LstPar.m_btListLineNum ;
	::SendMessage ( m_hWnd, WM_SETREDRAW, 0, 0 ) ;
	UpdateSlider () ;
}

BOOL CMyTreeList::Init(int xPos, int yPos, char* ListID, BOOL bVShow, CMySlider* pSlider)
{
	CMyList::Init ( xPos, yPos, ListID, 0, 0, 1, NULL, 0 ) ;
	m_LstPar.m_bVShow = bVShow ;
	m_pSliderEx = pSlider ;
	if ( pSlider != NULL )
	{
		pSlider->SetMaxValue ( 100 ) ;
		m_pSliderEx->SetSliderValue ( 0, TRUE ) ;
	}
	return true ;
}

LRESULT CMyTreeList::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_VSCROLL:
		::SendMessage ( m_hWnd, WM_SETREDRAW, 0, 0 ) ;
		if ( wParam == 0x65 || wParam == 0x64 || wParam == 0x66 )
		{
			if ( m_pSliderEx )
			{
				int nValue = m_pSliderEx->GetSliderValue () ;
				int nMax = m_pSliderEx->GetMaxValue () ;
				int nTop = 0 ;
				int nCount = ( int ) ::SendMessage ( m_hWnd, LB_GETCOUNT, 0, 0 ) ;
				if ( nCount != m_LstPar.m_btShowLineNum )
					nTop = ( int ) ( ( double ) nValue / nMax * ( ( int ) ::SendMessage ( m_hWnd, LB_GETCOUNT, 0, 0 ) - m_LstPar.m_btShowLineNum ) ) ;
				::SendMessage ( m_hWnd, LB_SETTOPINDEX, nTop, 0 ) ;
			}
		}
		else
			UpdateSlider () ;
		break ;
	case WM_MOUSEMOVE:
		if ( m_LstPar.m_bLButtonDown )
			UpdateSlider () ;
		break ;
	case WM_MOUSEWHEEL:
		::SendMessage ( m_hWnd, WM_SETREDRAW, 0, 0 ) ;
		UpdateSlider () ;
		break ;
	default:
		break ;
	}
	return CMyList::WindowProc ( message, wParam, lParam ) ;
}

void CMyTreeList::UpdateSlider()
{
	if ( m_pSliderEx )
	{
		int nTop = ( int ) ::SendMessage ( m_hWnd, LB_GETTOPINDEX, 0, 0 ) ;
		int nCount = ( int ) ::SendMessage ( m_hWnd, LB_GETCOUNT, 0, 0 ) ;
		int nMax = m_pSliderEx->GetMaxValue () ;
		double dRate = 0.0f ;
		if ( nCount != m_LstPar.m_btShowLineNum )
			dRate = ( double ) nTop / ( nCount - m_LstPar.m_btShowLineNum ) ;
		int nValue = ( int ) ( nMax * dRate ) ;
		if ( m_pSliderEx->GetSliderValue () != nValue )
			m_pSliderEx->SetSliderValue ( nValue, FALSE ) ;
	}
}
