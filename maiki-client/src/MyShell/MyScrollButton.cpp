#include "stdafx.h"
#include "MyShell.h"
#include "MyScrollButton.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CMyScrollButton::CMyScrollButton()
{
	m_bDrpValue = false ;
	m_uFrame = 0 ;
	m_uElapse = 100 ;
}

CMyScrollButton::~CMyScrollButton()
{
}


BEGIN_MESSAGE_MAP(CMyScrollButton, CButton)
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONDBLCLK()
	ON_WM_LBUTTONUP()
	ON_WM_TIMER()
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
END_MESSAGE_MAP()

void CMyScrollButton::OnLButtonDown(UINT nFlags, CPoint point)
{
	CMyScrollButton::SetCapture () ;
	m_uFrame = 1 ;
	SetTimer( 1, m_uElapse, NULL ) ;
	DWORD wparam ;
	switch ( m_btScrBtnType )
	{
	case MYSCROLL_UP:
		wparam = MAKELONG ( SB_LINEUP, 0 ) ;
		m_ParentWnd->PostMessage ( WM_VSCROLL, wparam, NULL ) ;
		break ;
	case MYSCROLL_DOWN:
		wparam = MAKELONG ( SB_LINEDOWN, 0 ) ;
		m_ParentWnd->PostMessage ( WM_VSCROLL, wparam, NULL ) ;
		break ;
	case MYSCROLL_ROLL:
		break ;
	case MYSCROLL_DROP:
		m_bDrpValue = !m_bDrpValue ;
		wparam = m_bDrpValue ;
		m_ParentWnd->PostMessage ( CB_SHOWDROPDOWN, wparam, 1 ) ;
		break ;
	case MYSCROLL_PAGEUP:
		wparam = MAKELONG ( SB_PAGEUP, 0 ) ;
		m_ParentWnd->PostMessage ( WM_VSCROLL, wparam, NULL ) ;
		break ;
	case MYSCROLL_PAGEDOWN:
		wparam = MAKELONG ( SB_PAGEDOWN, 0 ) ;
		m_ParentWnd->PostMessage ( WM_VSCROLL, wparam, NULL ) ;
		break ;
	}
}

void CMyScrollButton::Init(CWnd *ListWnd, BYTE btScrBtnType, int nPosX, int nPosY)
{
	g_objFontScale.Adjust ( this, GetDlgCtrlID () ) ;
	m_ParentWnd = ListWnd ;
	m_btScrBtnType = btScrBtnType ;

	CRect rect ;
	CMyScrollButton::GetWindowRect( rect ) ;
	m_ScrBtnPnt.x = rect.left - nPosX;
	m_ScrBtnPnt.y = rect.top - nPosY;
}

void CMyScrollButton::OnLButtonDblClk(UINT nFlags, CPoint point)
{
}

void CMyScrollButton::OnLButtonUp(UINT nFlags, CPoint point)
{
	::ReleaseCapture () ;
	KillTimer ( 1 ) ;
	m_uFrame = 0 ;
	DWORD wparam ;
	if ( m_btScrBtnType != MYSCROLL_DROP )
	{
		wparam = MAKELONG ( SB_ENDSCROLL, 0 ) ;
		m_ParentWnd->PostMessage ( WM_VSCROLL, wparam, NULL ) ;
	}
}

void CMyScrollButton::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{
}

void CMyScrollButton::OnTimer(UINT nIDEvent)
{
	DWORD wparam ;
	switch ( m_btScrBtnType )
	{
	case MYSCROLL_UP:
		wparam = MAKELONG ( SB_LINEUP, 0 ) ;
		m_ParentWnd->PostMessage ( WM_VSCROLL, wparam, NULL ) ;
		break ;
	case MYSCROLL_DOWN:
		wparam = MAKELONG ( SB_LINEDOWN, 0 ) ;
		m_ParentWnd->PostMessage ( WM_VSCROLL, wparam, NULL ) ;
		break ;
	}
	CButton::OnTimer(nIDEvent);
}

BOOL CMyScrollButton::Load(char *ScrButtonID)
{
	strcpy ( m_strScrButtonID, ScrButtonID ) ;
		return true ;
}

void CMyScrollButton::Show(int xPos, int yPos)
{
	if ( g_objFontScale.m_bDisplayTitle && this->GetSafeHwnd () != NULL && this->GetSafeHwnd () == g_objFontScale.m_hTitleWnd )
	{
		char szTitle[256] = "" ;
		sprintf ( szTitle, "ScrollButton=[%s]", m_strScrButtonID ) ;
		g_objFontScale.m_strDisplayTitle = "" ;
		char* pszTitle = szTitle ;
		if ( pszTitle != NULL )
			g_objFontScale.m_strDisplayTitle = pszTitle ;
	}
	IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * ) g_strControlAni,
													  m_strScrButtonID,
													  EXIGENCE_IMMEDIATE ) ;
	if ( ShowAni != NULL )
	{
		ShowAni->Show ( m_uFrame,
						xPos + m_ScrBtnPnt.x,
					    yPos + m_ScrBtnPnt.y ) ;
	}
}

HBRUSH CMyScrollButton::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode(TRANSPARENT);
	return g_StockBrush;
}

void CMyScrollButton::OnMove(int x, int y)
{
	CButton::OnMove ( x, y ) ;
	m_ScrBtnPnt.x = x ;
	m_ScrBtnPnt.y = y ;
}

LRESULT CMyScrollButton::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_PAINT:
		{
			PAINTSTRUCT ps ;
			::BeginPaint ( m_hWnd, &ps ) ;
			::EndPaint ( m_hWnd, &ps ) ;
		}
		return 0 ;
	case WM_ERASEBKGND:
		return 1 ;
	case WM_DRAWITEM:
	case WM_NCPAINT:
		return 0 ;
	default:
		break ;
	}
	return CButton::WindowProc(message, wParam, lParam);
}
