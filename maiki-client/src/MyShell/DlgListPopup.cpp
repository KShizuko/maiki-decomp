#include "stdafx.h"
#include "myshell.h"
#include "DlgListPopup.h"

#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgListPopup::CDlgListPopup(CWnd* pParent )
	: CMyDialog(CDlgListPopup::IDD, pParent)
{
}


void CDlgListPopup::DoDataExchange(CDataExchange* pDX)
{
	DDX_Control(pDX, 1598, m_LstMsg);
}


BEGIN_MESSAGE_MAP(CDlgListPopup, CMyDialog)
END_MESSAGE_MAP()

LRESULT CDlgListPopup::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE && wParam )
	{
		this->ArrangeTop () ;
		m_LstMsg.SetFocus () ;
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgListPopup::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_LstMsg.Init ( rect.left, rect.top, NULL, 1, 0, 1, NULL, 0 ) ;
	m_LstMsg.SetFontColor ( 0xFFFF00 ) ;

	this->SetMode ( m_nMode ) ;

	m_strBg = "DialogNorMsg";
	return TRUE;
}

void CDlgListPopup::SetMode ( int nMode )
{
	m_nMode = nMode ;
	switch ( nMode )
	{
	case 0:
		if ( m_LstMsg.GetSafeHwnd () )
		{
			::SendMessage ( m_LstMsg.m_hWnd, LB_RESETCONTENT, 0, 0 ) ;
			::SendMessage ( m_LstMsg.m_hWnd, LB_ADDSTRING, 0, ( LPARAM )GameDataSetQuery()->GetStr ( 160342 ) ) ;
			::SendMessage ( m_LstMsg.m_hWnd, LB_ADDSTRING, 0, ( LPARAM )GameDataSetQuery()->GetStr ( 160343 ) ) ;
			::SendMessage ( m_LstMsg.m_hWnd, LB_ADDSTRING, 0, ( LPARAM )GameDataSetQuery()->GetStr ( 160344 ) ) ;
			::SendMessage ( m_LstMsg.m_hWnd, LB_ADDSTRING, 0, ( LPARAM )GameDataSetQuery()->GetStr ( 160345 ) ) ;
			::SendMessage ( m_LstMsg.m_hWnd, LB_ADDSTRING, 0, ( LPARAM )GameDataSetQuery()->GetStr ( 160346 ) ) ;
			::SendMessage ( m_LstMsg.m_hWnd, LB_ADDSTRING, 0, ( LPARAM )GameDataSetQuery()->GetStr ( 190000 ) ) ;
			::SendMessage ( m_LstMsg.m_hWnd, LB_ADDSTRING, 0, ( LPARAM )GameDataSetQuery()->GetStr ( 127223 ) ) ;
			::SendMessage ( m_LstMsg.m_hWnd, LB_ADDSTRING, 0, ( LPARAM )GameDataSetQuery()->GetStr ( 127224 ) ) ;
			this->ResizeList () ;
		}
		break ;
	case 1:
		if ( m_LstMsg.GetSafeHwnd () )
		{
			::SendMessage ( m_LstMsg.m_hWnd, LB_RESETCONTENT, 0, 0 ) ;
			::SendMessage ( m_LstMsg.m_hWnd, LB_ADDSTRING, 0, ( LPARAM )GameDataSetQuery()->GetStr ( 160342 ) ) ;
			::SendMessage ( m_LstMsg.m_hWnd, LB_ADDSTRING, 0, ( LPARAM )GameDataSetQuery()->GetStr ( 160343 ) ) ;
			::SendMessage ( m_LstMsg.m_hWnd, LB_ADDSTRING, 0, ( LPARAM )GameDataSetQuery()->GetStr ( 160344 ) ) ;
			::SendMessage ( m_LstMsg.m_hWnd, LB_ADDSTRING, 0, ( LPARAM )GameDataSetQuery()->GetStr ( 160345 ) ) ;
			::SendMessage ( m_LstMsg.m_hWnd, LB_ADDSTRING, 0, ( LPARAM )GameDataSetQuery()->GetStr ( 160346 ) ) ;
			::SendMessage ( m_LstMsg.m_hWnd, LB_ADDSTRING, 0, ( LPARAM )GameDataSetQuery()->GetStr ( 190000 ) ) ;
			this->ResizeList () ;
		}
		break ;
	case 2:
		if ( m_LstMsg.GetSafeHwnd () )
		{
			::SendMessage ( m_LstMsg.m_hWnd, LB_RESETCONTENT, 0, 0 ) ;
			::SendMessage ( m_LstMsg.m_hWnd, LB_ADDSTRING, 0, ( LPARAM )GameDataSetQuery()->GetStr ( 161135 ) ) ;
			::SendMessage ( m_LstMsg.m_hWnd, LB_ADDSTRING, 0, ( LPARAM )GameDataSetQuery()->GetStr ( 161136 ) ) ;
			::SendMessage ( m_LstMsg.m_hWnd, LB_ADDSTRING, 0, ( LPARAM )GameDataSetQuery()->GetStr ( 161137 ) ) ;
			this->ResizeList () ;
		}
		break ;
	case 3:
		if ( m_LstMsg.GetSafeHwnd () )
		{
			::SendMessage ( m_LstMsg.m_hWnd, LB_RESETCONTENT, 0, 0 ) ;
			::SendMessage ( m_LstMsg.m_hWnd, LB_ADDSTRING, 0, ( LPARAM )GameDataSetQuery()->GetStr ( 161145 ) ) ;
			::SendMessage ( m_LstMsg.m_hWnd, LB_ADDSTRING, 0, ( LPARAM )GameDataSetQuery()->GetStr ( 161146 ) ) ;
			::SendMessage ( m_LstMsg.m_hWnd, LB_ADDSTRING, 0, ( LPARAM )GameDataSetQuery()->GetStr ( 161147 ) ) ;
			this->ResizeList () ;
		}
		break ;
	case 4:
		if ( m_LstMsg.GetSafeHwnd () )
		{
			::SendMessage ( m_LstMsg.m_hWnd, LB_RESETCONTENT, 0, 0 ) ;
			::SendMessage ( m_LstMsg.m_hWnd, LB_ADDSTRING, 0, ( LPARAM )GameDataSetQuery()->GetStr ( 161145 ) ) ;
			::SendMessage ( m_LstMsg.m_hWnd, LB_ADDSTRING, 0, ( LPARAM )GameDataSetQuery()->GetStr ( 161147 ) ) ;
			this->ResizeList () ;
		}
		break ;
	case 5:
		if ( m_LstMsg.GetSafeHwnd () )
		{
			::SendMessage ( m_LstMsg.m_hWnd, LB_RESETCONTENT, 0, 0 ) ;
			::SendMessage ( m_LstMsg.m_hWnd, LB_ADDSTRING, 0, ( LPARAM )GameDataSetQuery()->GetStr ( 161291 ) ) ;
			::SendMessage ( m_LstMsg.m_hWnd, LB_ADDSTRING, 0, ( LPARAM )GameDataSetQuery()->GetStr ( 161292 ) ) ;
			::SendMessage ( m_LstMsg.m_hWnd, LB_ADDSTRING, 0, ( LPARAM )GameDataSetQuery()->GetStr ( 161293 ) ) ;
			::SendMessage ( m_LstMsg.m_hWnd, LB_ADDSTRING, 0, ( LPARAM )GameDataSetQuery()->GetStr ( 161294 ) ) ;
			this->ResizeList () ;
		}
		break ;
	}
}

void CDlgListPopup::Show ( int x, int y )
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return ;
	CRect rcDlg ;
	CMyDialog::GetDlgRect ( rcDlg ) ;
	m_Pnt.x += x ;
	m_Pnt.y += y ;
	IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
		m_strBg.c_str (),
		EXIGENCE_IMMEDIATE );
	if ( pShowAni )
	{
		CMyBitmap* pBmp = pShowAni->GetFrame ( 0 ) ;
		if ( pBmp )
		{
			int nHeight = pBmp->GetHeight () ;
			int nWidth = pBmp->GetWidth () ;
			RECT rcSrc = { 0, 0, nWidth, nHeight } ;
			pShowAni->ShowEx ( 0, m_Pnt.x - 2, m_Pnt.y - 2, &rcSrc, rcDlg.right - rcDlg.left, rcDlg.bottom - rcDlg.top, 0, 0 ) ;
		}
	}
	m_LstMsg.Show ( m_Pnt.x, m_Pnt.y ) ;
}

void CDlgListPopup::ResizeList ()
{
	CRect rcDlg ;
	CMyDialog::GetDlgRect ( rcDlg ) ;
	CRect rcList ;
	::GetWindowRect ( m_LstMsg.m_hWnd, rcList ) ;
	this->ScreenToClient ( rcList ) ;
	m_LstMsg.MoveWindow ( rcList.left, rcList.top, rcDlg.right - rcDlg.left, rcDlg.bottom - rcDlg.top, TRUE ) ;
	m_LstMsg.SetListSize ( 0, 0 ) ;
}
