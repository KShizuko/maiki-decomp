#include "stdafx.h"
#include "myshell.h"
#include "DlgDragHandle.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgDragHandle::CDlgDragHandle(CWnd* pParent )
	: CMyDialog(CDlgDragHandle::IDD, pParent)
{
	m_nMouseX = 0 ;
	m_nMouseY = 0 ;
	m_bLButtonDown = 0 ;
}


BEGIN_MESSAGE_MAP(CDlgDragHandle, CMyDialog)
	ON_WM_MOUSEMOVE()
END_MESSAGE_MAP()

BOOL CDlgDragHandle::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	return TRUE;
}

LRESULT CDlgDragHandle::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_LBUTTONDOWN:
		m_bLButtonDown = 1 ;
		break ;
	case WM_LBUTTONUP:
		if ( m_bLButtonDown )
			::PostMessage ( m_hNotifyWnd, 0x7E8, wParam, lParam ) ;
		m_bLButtonDown = 0 ;
		break ;
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

void CDlgDragHandle::OnMouseMove(UINT nFlags, CPoint point)
{
	m_nMouseX = point.x ;
	m_nMouseY = point.y ;
	CMyDialog::OnMouseMove(nFlags, point);
}
