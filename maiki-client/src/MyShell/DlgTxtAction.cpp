#include "stdafx.h"
#include "myshell.h"
#include "DlgTxtAction.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgTxtAction::CDlgTxtAction(CWnd* pParent )
	: CMyDialog(CDlgTxtAction::IDD, pParent)
{
	m_bLoad = false ;
}


void CDlgTxtAction::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_TXTACTION, m_ListTxtAction);
}


BEGIN_MESSAGE_MAP(CDlgTxtAction, CMyDialog)
END_MESSAGE_MAP()

LRESULT CDlgTxtAction::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE)
	{
		if ( wParam == false )
		{
			m_bShow = false ;
		}
		else
		{
			m_bShow = true ;
			m_ListTxtAction.SetFocus () ;
		}
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgTxtAction::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CMyDialog::GetDlgRect ( rect ) ;

	int nHeight = 10* (CMyBitmap::GetFontSize () + 4);
	CRect BRect;
	m_ListTxtAction.GetWindowRect(BRect);
	m_ListTxtAction.MoveWindow(0,0,BRect.Width(),nHeight);
	if ( ! ( m_ListTxtAction.Init ( rect.left, rect.top, NULL, 1 ) ) )
		return false ;
	m_ListTxtAction.SetFontColor ( 0xffff00 ) ;

	m_bLoad = true ;

	return TRUE;
}

BOOL CDlgTxtAction::Show()
{
	CMyDialog::Show () ;
	if ( m_bLoad && m_bShow )
	{
		CRect rect;
		CMyDialog::GetDlgRect(rect);
		CMyBitmap::ShowBlock(m_Pnt.x-2,m_Pnt.y-2,
			m_Pnt.x + rect.Width(),m_Pnt.y + rect.Height() + 55,0x4c000000);
		m_ListTxtAction.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return TRUE ;
}
