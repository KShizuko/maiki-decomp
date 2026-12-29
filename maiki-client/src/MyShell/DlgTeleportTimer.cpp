#include "stdafx.h"
#include "myshell.h"
#include "DlgTeleportTimer.h"

#include "BaseFunc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgTeleportTimer::CDlgTeleportTimer(CWnd* pParent )
	: CMyDialog(CDlgTeleportTimer::IDD, pParent)
{
	m_dwEndTime = 0 ;
	m_bWarned = 0 ;
}


void CDlgTeleportTimer::DoDataExchange(CDataExchange* pDX)
{
	DDX_Control(pDX, 3058, m_StaBar);
	DDX_Control(pDX, 3059, m_PrgTime);
	DDX_Control(pDX, 1610, m_ImgCountdown);
	DDX_Control(pDX, 1609, m_BtnReturn);
}


BEGIN_MESSAGE_MAP(CDlgTeleportTimer, CMyDialog)
	ON_BN_CLICKED(1609, OnBtnReturn)
END_MESSAGE_MAP()

void CDlgTeleportTimer::OnBtnReturn()
{
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x257, 2 ) ;
}

BOOL CDlgTeleportTimer::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	CRect rect ;
	this->GetDlgRect ( rect ) ;
	m_ImgCountdown.Init ( rect.left, rect.top, "immcardaojshi", 2, -1, "NULL" ) ;
	m_StaBar.Init ( rect.left, rect.top, 1, "immcarinduk", "NULL", 0 ) ;
	m_PrgTime.Init ( rect.left, rect.top, "immcarjindut", 0, 100, 10, false, CPoint ( 0, 0 ) ) ;
	m_BtnReturn.Init ( rect.left, rect.top, "immcara", 0, 0, "NULL", 0 ) ;
	return TRUE ;
}

void CDlgTeleportTimer::Start(int nSeconds)
{
	m_bWarned = 0 ;
	m_dwEndTime = ::TimeGet () + nSeconds * 1000 ;
	EnableWindow ( true ) ;
	m_PrgTime.ResetValue ( 0, 180000 ) ;
}

BOOL CDlgTeleportTimer::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		m_ImgCountdown.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaBar.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnReturn.Show ( m_Pnt.x, m_Pnt.y ) ;
		int nLeft ;
		if ( m_dwEndTime - ::TimeGet () != 0 )
			nLeft = m_dwEndTime - ::TimeGet () ;
		else
			nLeft = 0 ;
		m_PrgTime.Show ( m_Pnt.x, m_Pnt.y, nLeft, nLeft, 255, false ) ;
		if ( !m_bWarned && nLeft <= 10000 )
		{
			m_bWarned = 1 ;
			::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x257, 3 ) ;
		}
		if ( nLeft <= 0 )
			EnableWindow ( false ) ;
	}
	return true ;
}

LRESULT CDlgTeleportTimer::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE && !wParam )
		::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x259, 0 ) ;
	return CMyDialog::WindowProc ( message, wParam, lParam ) ;
}
