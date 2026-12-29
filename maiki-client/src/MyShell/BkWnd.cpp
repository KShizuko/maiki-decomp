#include "stdafx.h"
#include "myshell.h"
#include "BkWnd.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CBkWnd::CBkWnd()
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

CBkWnd::~CBkWnd()
{
}

BEGIN_MESSAGE_MAP(CBkWnd, CWnd)
	ON_WM_SHOWWINDOW()
	ON_WM_CLOSE()
	ON_WM_ACTIVATEAPP()
	ON_WM_ACTIVATE()
	ON_WM_MOVE()
END_MESSAGE_MAP()

BOOL CBkWnd::Create()
{
	CRect rect = CRect( 0, 0, 1024, 768 ) ;
	CreateEx( NULL,
			  AfxRegisterWndClass(0,AfxGetApp()->LoadStandardCursor(IDC_ARROW)),
			  "MyWnd",
			  WS_POPUP,
			  rect,
			  NULL,
			  NULL,
			  NULL);
	if ( !m_MyShellDlg.Create( IDD_MYSHELL_DIALOG, this ) )
		return FALSE ;
	m_MyShellDlg.ShowWindow( SW_HIDE ) ;
	m_MyShellDlg.GetWindowRect( rect ) ;
	m_MyShellDlg.m_DlgTitleBar.MoveWindow( rect.left, rect.top - 16, CMyBitmap::GetScreenWidth (), 16, TRUE ) ;
	m_MyShellDlg.m_DlgTitleBar.ShowWindow( SW_SHOWNORMAL ) ;
	return TRUE ;
}

void CBkWnd::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CWnd::OnShowWindow(bShow, nStatus);

	if ( bShow )
	{
		if ( m_MyShellDlg.m_hWnd && m_MyShellDlg.m_bInitSuc )
		{
			m_MyShellDlg.ShowWindow( SW_SHOW ) ;
			m_MyShellDlg.SetWindowPos(&m_MyShellDlg.wndTop,0,0,0,0,SWP_NOMOVE | SWP_NOSIZE);
			m_MyShellDlg.SetFocus() ;
		}

		SetIcon(m_hIcon, TRUE);
		SetIcon(m_hIcon, FALSE);
	}
}
void CBkWnd::OnClose()
{
	m_MyShellDlg.OnExit( 0 );
}

void CBkWnd::OnActivateApp(BOOL bActive, DWORD dwThreadID)
{
	CWnd::OnActivateApp(bActive, dwThreadID);

	if ( bActive && m_MyShellDlg.m_bInitSuc )
	{
		CRect rect ;
		GetWindowRect ( rect ) ;
		if ( m_MyShellDlg.m_DlgTitleBar.GetSafeHwnd () )
		{
			CRect rc ;
			m_MyShellDlg.m_DlgTitleBar.GetWindowRect ( rc ) ;
			m_MyShellDlg.m_DlgTitleBar.MoveWindow ( rect.left, rect.top - rc.Height (), rc.Width (), rc.Height () ) ;
		}
	}
}

void CBkWnd::OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized)
{
	CWnd::OnActivate(nState, pWndOther, bMinimized);

	if ( ( nState == WA_INACTIVE || nState == WA_ACTIVE || nState == WA_CLICKACTIVE ) && !bMinimized )
	{
		m_MyShellDlg.SetWindowPos(&m_MyShellDlg.wndNoTopMost,0,0,0,0,SWP_NOMOVE | SWP_NOSIZE);
		if ( nState == WA_ACTIVE || nState == WA_CLICKACTIVE )
		{
			CRect rect ;
			GetWindowRect ( rect ) ;
			if ( m_MyShellDlg.m_DlgTitleBar.GetSafeHwnd () )
			{
				CRect rc ;
				m_MyShellDlg.m_DlgTitleBar.GetWindowRect ( rc ) ;
				m_MyShellDlg.m_DlgTitleBar.MoveWindow ( rect.left, rect.top - rc.Height (), rc.Width (), rc.Height () ) ;
			}
		}
	}
}

void CBkWnd::OnMove(int x, int y)
{
	CWnd::OnMove(x, y);

	CDlgMindCompete* p = m_MyShellDlg.m_pDlgMindCompete ;
	if ( p && p->m_hWnd && p->IsActive () )
	{
		CRect rcA, rcB ;
		p->GetSponsorRect ( &rcA, &rcB ) ;
	}
}
