#include "stdafx.h"
#include "MyShell.h"
#include "MySlider.h"
#include "3DRoleData.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CMySlider::CMySlider()
{
	m_SliPar.m_bBtnDown = false ;
	m_SliPar.m_nSliderPos = 0 ;
	m_SliPar.m_nSliderCurPos = 0 ;
	m_SliPar.m_wdSliderWidth = 0 ;
	m_SliPar.m_MousePoint = CPoint ( 0, 0 ) ;
	m_SliPar.m_uFrame = 0 ;
	m_SliPar.m_OffsetPoint = CPoint ( 0, 0 ) ;
	m_SliPar.m_pParent = NULL ;
	m_SliPar.m_nThumbSize = 0 ;
}

CMySlider::~CMySlider()
{
}


BEGIN_MESSAGE_MAP(CMySlider, CButton)
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
END_MESSAGE_MAP()

void CMySlider::OnLButtonDown(UINT nFlags, CPoint point)
{
	const char* pszSound = g_objFontScale.GetString ( this, GetDlgCtrlID (), "Sound" ) ;
	if ( pszSound && pszSound[0] != 0 )
		RoleDataQuery()->PlaySound ( pszSound, 0, 0, 0, 0, 100 ) ;
	m_SliPar.m_bBtnDown = true ;
	m_SliPar.m_uFrame = 1 ;
	GetCursorPos ( &m_SliPar.m_MousePoint ) ;
	CButton::OnLButtonDown(nFlags, point);
}

void CMySlider::OnLButtonUp(UINT nFlags, CPoint point)
{
	const char* pszSound = g_objFontScale.GetString ( this, GetDlgCtrlID (), "SoundUp" ) ;
	if ( pszSound && pszSound[0] != 0 )
		RoleDataQuery()->PlaySound ( pszSound, 0, 0, 0, 0, 100 ) ;
	m_SliPar.m_bBtnDown = false ;
	m_SliPar.m_uFrame = 0 ;

	m_SliPar.m_nSliderCurPos = m_SliPar.m_nSliderPos ;
	CRect rect ;
	CMySlider::GetWindowRect ( rect ) ;
	if ( !m_SliPar.m_bV )
	{
		m_SliPar.m_pParent->PostMessage ( WM_HSCROLL, 0x65 ) ;
	}
	else
	{
		m_SliPar.m_pParent->PostMessage ( WM_VSCROLL, 0x65 ) ;
	}



	CButton::OnLButtonUp(nFlags, point);
}



void CMySlider::OnMouseMove(UINT nFlags, CPoint point)
{
	if ( m_SliPar.m_bBtnDown )
	{
		CPoint MousePoint ;
		GetCursorPos( &MousePoint ) ;
		CRect rect ;
		CMySlider::GetWindowRect ( rect ) ;
		if ( !m_SliPar.m_bV )
		{
			m_SliPar.m_nSliderPos = ( ( MousePoint.x - m_SliPar.m_MousePoint.x + m_SliPar.m_nSliderCurPos  ) < 0 ) ? 0 : ( MousePoint.x - m_SliPar.m_MousePoint.x + m_SliPar.m_nSliderCurPos) ;
			m_SliPar.m_nSliderPos = ( m_SliPar.m_nSliderPos > this->GetSliderWidth () ) ? this->GetSliderWidth () : m_SliPar.m_nSliderPos ;

			if ( m_SliPar.m_pParent )
				m_SliPar.m_pParent->PostMessage ( WM_HSCROLL, 0x64 ) ;
		}
		else
		{
			m_SliPar.m_nSliderPos = ( ( MousePoint.y - m_SliPar.m_MousePoint.y + m_SliPar.m_nSliderCurPos  ) < 0 ) ? 0 : ( MousePoint.y - m_SliPar.m_MousePoint.y + m_SliPar.m_nSliderCurPos) ;
			m_SliPar.m_nSliderPos = ( m_SliPar.m_nSliderPos > this->GetSliderWidth () ) ? this->GetSliderWidth () : m_SliPar.m_nSliderPos ;

			if ( m_SliPar.m_pParent )
				m_SliPar.m_pParent->PostMessage ( WM_VSCROLL, 0x64 ) ;
		}

	}
	CButton::OnMouseMove(nFlags, point);
}


void CMySlider::Show(int x, int y)
{
	if ( g_objFontScale.m_bDisplayTitle && this->GetSafeHwnd () != NULL && this->GetSafeHwnd () == g_objFontScale.m_hTitleWnd )
	{
		char szTitle[256] = "" ;
		if ( strcmp ( m_SliPar.m_strSliderBkID, "NULL" ) != 0 )
			sprintf ( szTitle, "All=[Back=%s; Slider=%s]", m_SliPar.m_strSliderBkID, m_SliPar.m_strSliderID ) ;
		else
			sprintf ( szTitle, "Slider=[%s]", m_SliPar.m_strSliderID ) ;
		g_objFontScale.m_strDisplayTitle = "" ;
		char* pszTitle = szTitle ;
		if ( pszTitle != NULL )
			g_objFontScale.m_strDisplayTitle = pszTitle ;
	}
	if ( strcmp ( m_SliPar.m_strSliderBkID, "NULL" ) != 0 )
	{
		IAni* BkAni = GameDataSetQuery()->GetDataAni ( ( char * ) g_strControlAni,
													m_SliPar.m_strSliderBkID,
													EXIGENCE_IMMEDIATE ) ;
		if ( BkAni != NULL )
			BkAni->Show ( 0,
						  m_SliPar.m_IntPoint.x + x,
						  m_SliPar.m_IntPoint.y + y ) ;
	}
	if ( strcmp ( m_SliPar.m_strSliderID, "NULL" ) == 0 )
		return ;
	IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * ) g_strControlAni,
												  m_SliPar.m_strSliderID,
												  EXIGENCE_IMMEDIATE ) ;
	if ( ShowAni != NULL )
	{
		CMyBitmap* pBmp = ShowAni->GetFrame ( 0 ) ;
		if ( pBmp == NULL )
			return ;
		int nWidth, nHeight ;
		pBmp->GetSize ( nWidth, nHeight ) ;
		CRect rect ;
		CMySlider::GetWindowRect ( rect ) ;
		if ( !m_SliPar.m_bV )
		{
			int nOffset = ( rect.bottom - rect.top ) / 2 - nHeight / 2 ;
			if ( nOffset < 0 )
				nOffset = 0 ;
			ShowAni->Show ( m_SliPar.m_uFrame,
							m_SliPar.m_IntPoint.x + x + m_SliPar.m_nSliderPos + m_SliPar.m_OffsetPoint.x,
							m_SliPar.m_IntPoint.y + y + nOffset + m_SliPar.m_OffsetPoint.y) ;
		}
		else
		{
			int nOffset = ( rect.right - rect.left ) / 2 - nWidth / 2 ;
			if ( nOffset < 0 )
				nOffset = 0 ;
			ShowAni->Show ( m_SliPar.m_uFrame,
							m_SliPar.m_IntPoint.x + x + nOffset + m_SliPar.m_OffsetPoint.x,
							m_SliPar.m_IntPoint.y + y + m_SliPar.m_nSliderPos + m_SliPar.m_OffsetPoint.y) ;
		}
	}
}

void CMySlider::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{
}

void CMySlider::SetSliderWidth(int nWidth)
{
	m_SliPar.m_wdSliderWidth = nWidth ;
}

void CMySlider::SetMaxValue(int nValue)
{
	m_SliPar.m_wdSliderMaxValue = nValue ;
}

int CMySlider::GetMaxValue()
{
	return m_SliPar.m_wdSliderMaxValue ;
}

int CMySlider::GetSliderWidth()
{
	return m_SliPar.m_wdSliderWidth - m_SliPar.m_nThumbSize ;
}

int CMySlider::GetSliderValue()
{
	return ScaleValue ( m_SliPar.m_nSliderPos, m_SliPar.m_wdSliderMaxValue, this->GetSliderWidth () ) ;
}

BOOL CMySlider::Init(int xPos, int yPos, char *SliderID, BOOL bType, const char *SliderBkID)
{
	g_objFontScale.Adjust ( this, GetDlgCtrlID () ) ;
	CRect rect ;
	CMySlider::GetWindowRect ( rect ) ;
	m_SliPar.m_IntPoint.x = rect.left - xPos ;
	m_SliPar.m_IntPoint.y = rect.top - yPos ;
	m_SliPar.m_bV = bType ;

	strcpy ( m_SliPar.m_strSliderBkID, SliderBkID ) ;
	strcpy ( m_SliPar.m_strSliderID, SliderID ) ;

	if ( bType )
		m_SliPar.m_wdSliderWidth = rect.bottom - rect.top ;
	else
		m_SliPar.m_wdSliderWidth = rect.right - rect.left ;
	m_SliPar.m_pParent = CMySlider::GetParent () ;

	return true ;
}

void CMySlider::SetOffset(int x, int y)
{
	m_SliPar.m_OffsetPoint.x = x ;
	m_SliPar.m_OffsetPoint.y = y ;
}

void CMySlider::SetSliderValue(int nValue, BOOL bPost)
{
	if ( nValue >= 0 && nValue <= m_SliPar.m_wdSliderMaxValue )
	{
		m_SliPar.m_nSliderPos = 0 ;
		if ( m_SliPar.m_wdSliderMaxValue != 0 )
			m_SliPar.m_nSliderPos = ( this->GetSliderWidth () * nValue ) / m_SliPar.m_wdSliderMaxValue ;
		m_SliPar.m_nSliderCurPos = m_SliPar.m_nSliderPos ;
		if ( bPost )
		{
			if ( !m_SliPar.m_bV )
m_SliPar.m_pParent->PostMessage ( WM_HSCROLL, 0x66 ) ;
			else
m_SliPar.m_pParent->PostMessage ( WM_VSCROLL, 0x66 ) ;
		}
	}
}

void CMySlider::OnMove(int x, int y)
{
	CButton::OnMove ( x, y ) ;
	m_SliPar.m_IntPoint.x = x ;
	m_SliPar.m_IntPoint.y = y ;
}

LRESULT CMySlider::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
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

void CMySlider::SetThumbSize(int nSize)
{
	m_SliPar.m_nThumbSize = nSize ;
}

void CMySlider::SetParentWnd(CWnd* pParent)
{
	m_SliPar.m_pParent = pParent ;
}

HBRUSH CMySlider::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode(TRANSPARENT);
	return g_StockBrush;
}
