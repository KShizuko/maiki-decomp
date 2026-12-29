#include "stdafx.h"
#include "myshell.h"
#include "DlgTalkTarget.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgTalkTarget::CDlgTalkTarget(CWnd* pParent )
	: CMyDialog(CDlgTalkTarget::IDD, pParent)
{
	m_bLoad = false;
}


void CDlgTalkTarget::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_TALKTARGET, m_ListBox);
}


BEGIN_MESSAGE_MAP(CDlgTalkTarget, CMyDialog)
END_MESSAGE_MAP()

LRESULT CDlgTalkTarget::WindowProc(UINT message, WPARAM wParam, LPARAM lParam) 
{
	if ( message == WM_ENABLE && wParam )
	{
		m_ListBox.SetFocus () ;
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgTalkTarget::OnInitDialog() 
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CDlgTalkTarget::GetDlgRect ( rect ) ;
	if ( ! ( m_ListBox.Init ( rect.left, rect.top, NULL, 1 ) ) )
		return false ;
	m_ListBox.SetFontColor ( 0xffff00 ) ;
	m_bLoad = true ;
	return TRUE;
}

BOOL CDlgTalkTarget::Show()
{
	CMyDialog::Show () ;
	if ( m_bLoad && m_bShow )
	{
		CRect rect;
		CDlgTalkTarget::GetDlgRect(rect);
		CMyBitmap::ShowBlock(m_Pnt.x-2,m_Pnt.y-2,
			m_Pnt.x + rect.Width(),m_Pnt.y + rect.Height(),0x4c000000);
		m_ListBox.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}
