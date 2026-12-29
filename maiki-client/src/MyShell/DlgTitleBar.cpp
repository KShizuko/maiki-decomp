#include "stdafx.h"
#include "myshell.h"
#include "DlgTitleBar.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	TTB_EXIT_LOGIN		= 0x01 ;
const int	TTB_MIN				= 0x02 ;
const int	TTB_OWNER_MOVE		= 0x52 ;
const int	TTB_DLGTASK_CLOSE	= 0xA8 ;

CDlgTitleBar::CDlgTitleBar(CWnd* pParent )
	: CDialog(CDlgTitleBar::IDD, pParent)
{
	m_bLBtnDown = false ;
	m_pParentWnd = NULL ;
	m_hBmp = NULL ;
	m_hCursor = AfxGetApp()->LoadCursor(IDC_CURSOR_POINT) ;
}


void CDlgTitleBar::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_BTN_MIN, m_BtnMin);
	DDX_Control(pDX, IDC_BTN_CLOSE, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgTitleBar, CDialog)
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_SETCURSOR()
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDC_BTN_CLOSE, OnBtnClose)
	ON_BN_CLICKED(IDC_BTN_MIN, OnBtnMin)
	ON_WM_DESTROY()
END_MESSAGE_MAP()

BOOL CDlgTitleBar::OnInitDialog()
{
	CDialog::OnInitDialog();

	return TRUE;
}

void CDlgTitleBar::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_bLBtnDown = true ;
	GetCursorPos ( &m_InitDlgPnt ) ;
	m_MouseMovePnt = point ;
	CDlgTitleBar::GetWindowRect ( m_InitDlgRect ) ;
	if ( m_pParentWnd )
	{
		m_pParentWnd->PostMessage( WM_MY_MESSAGE, TTB_OWNER_MOVE ) ;
	}
	CDialog::OnLButtonDown(nFlags, point);
}

void CDlgTitleBar::OnLButtonUp(UINT nFlags, CPoint point)
{
	CDialog::OnLButtonUp(nFlags, point);
}

void CDlgTitleBar::OnMouseMove(UINT nFlags, CPoint point)
{
	if ( m_bLBtnDown )
	{

	}
	CDialog::OnMouseMove(nFlags, point);
}

BOOL CDlgTitleBar::OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message)
{
	::SetCursor ( m_hCursor ) ;
	return true ;
}

LRESULT CDlgTitleBar::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_COMMAND )
	{
		if ( wParam == 1 || wParam == 2 )
			return true ;
	}
	else if ( message == 43 )
		return true ;

	return CDialog::WindowProc(message, wParam, lParam);
}

CPoint CDlgTitleBar::GetOffset()
{
	CPoint pt ;
	GetCursorPos ( &pt ) ;
	CDlgTitleBar::MoveWindow ( pt.x - m_MouseMovePnt.x,
							   pt.y - m_MouseMovePnt.y,
							   m_InitDlgRect.Width (),
							   m_InitDlgRect.Height () ) ;
	return CPoint ( pt.x - m_InitDlgPnt.x, pt.y - m_InitDlgPnt.y ) ;
}


HBRUSH CDlgTitleBar::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;
	return m_Hbr ;
}

void CDlgTitleBar::OnBtnClose()
{
	if ( m_pParentWnd )
	{
		m_pParentWnd->PostMessage( WM_MY_MESSAGE,TTB_DLGTASK_CLOSE);
		m_pParentWnd->PostMessage( WM_MY_MESSAGE, TTB_EXIT_LOGIN ) ;
	}
}

void CDlgTitleBar::OnBtnMin()
{
	if ( m_pParentWnd )
	{
		m_pParentWnd->PostMessage( WM_MY_MESSAGE, TTB_MIN ) ;
	}
}

void CDlgTitleBar::OnDestroy()
{
	CDialog::OnDestroy();
	DeleteObject( m_Hbr ) ;
	if ( m_hBmp )
		DeleteObject( m_hBmp ) ;
}

void CDlgTitleBar::ResetBk(int nMode)
{
	char strTemp[32] ;
	if ( nMode == 0 )
		strcpy ( strTemp, "Data/Main/TitleBarBk.bmp" ) ;
	else
		sprintf ( strTemp, "Data/Main%d/TitleBarBk.bmp", nMode ) ;

	if ( m_hBmp )
		DeleteObject ( m_hBmp ) ;
	m_hBmp =  (HBITMAP )::LoadImage ( AfxGetInstanceHandle(),
									strTemp,
									IMAGE_BITMAP,
									0,
									0,
									LR_LOADFROMFILE ) ;
	m_Hbr = CreatePatternBrush ( m_hBmp ) ;
	CDlgTitleBar::RedrawWindow () ;
}
