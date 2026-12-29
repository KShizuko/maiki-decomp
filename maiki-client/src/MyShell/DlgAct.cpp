#include "stdafx.h"
#include "MyShell.h"
#include "DlgAct.h"

#include "Hero.h"
#include "GameDataSetProvisional.h"
#include "3DRoleData.h"
#include "BaseFunc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	ACT_COLUMN		= 6 ;
const int	ACT_CELL_WIDTH	= 0x28 ;
const int	ACT_CELL_HEIGHT	= 0x19 ;

CDlgAct::CDlgAct(CWnd* pParent )
	: CMyDialog(CDlgAct::IDD, pParent)
{
	m_nDataE0 = 0 ;
	m_nCurSel = -1 ;
}

BEGIN_MESSAGE_MAP(CDlgAct, CMyDialog)
	ON_WM_LBUTTONDOWN()
END_MESSAGE_MAP()

BOOL CDlgAct::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return TRUE ;
	IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE ) ;
	if ( ShowAni == NULL )
		return FALSE ;
	CRect rect ;
	CMyDialog::GetDlgRect ( rect ) ;
	ShowAni->ShowEx ( 0, m_Pnt.x, m_Pnt.y, NULL, rect.right - rect.left, rect.bottom - rect.top, 0, 0 ) ;

	int nAmount = RoleDataQuery()->GetSocialityActionAmount () ;
	int nRow = GetRowAmount ( nAmount, ACT_COLUMN ) ;
	int nIndex = 0 ;
	m_nCurSel = -1 ;
	BOOL bEnglish = FALSE ;
	if ( strcmp ( GameDataSetQuery()->GetVersionInfo (), "English" ) == 0 )
		bEnglish = TRUE ;
	for ( int i = 0; i < nRow; i++ )
	{
		for ( int j = 0; j < ACT_COLUMN; j++ )
		{
			if ( nIndex == nAmount )
				break ;
			int x = m_Pnt.x + j * ACT_CELL_WIDTH + 10 ;
			if ( bEnglish )
				x = m_Pnt.x + j * 50 + 12 ;
			int y = m_Pnt.y + i * ACT_CELL_HEIGHT + 6 ;
			SocialityActionInfo* pInfo = RoleDataQuery()->GetSocialityAction ( RoleDataQuery()->GetSocialityActionId ( nIndex ) ) ;
			int nMouseX = 0 ;
			int nMouseY = 0 ;
			::MouseCheck ( nMouseX, nMouseY ) ;
			if ( pInfo != NULL )
			{
				if ( nMouseX > x - 2 && nMouseY > y - 2 && nMouseX < x + ACT_CELL_WIDTH && nMouseY < y + ACT_CELL_HEIGHT )
				{
					m_nCurSel = nIndex ;
					CMyBitmap::ShowString ( x, y + 1, 0xFFFF5050, pInfo->strName.c_str () ) ;
				}
				else
					CMyBitmap::ShowString ( x, y, 0xFFFF9090, pInfo->strName.c_str () ) ;
			}
			nIndex++ ;
		}
	}
	return TRUE ;
}

LRESULT CDlgAct::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE && wParam )
	{
		CMyDialog::ArrangeTop () ;
		m_nCurSel = -1 ;
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgAct::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	int nRow = GetRowAmount ( RoleDataQuery()->GetSocialityActionAmount (), ACT_COLUMN ) ;
	CRect rect ;
	CMyDialog::GetDlgRect ( rect ) ;
	int nHeight = nRow * ACT_CELL_HEIGHT ;
	CMyDialog::MoveWindow ( 603, 680 - nHeight, rect.right - rect.left + 20, nHeight, TRUE ) ;
	return TRUE;
}

void CDlgAct::OnLButtonDown(UINT nFlags, CPoint point)
{
	if ( m_nCurSel != -1 )
		g_objHero.Emotion ( RoleDataQuery()->GetSocialityActionId ( m_nCurSel ), NULL ) ;
	CWnd::OnLButtonDown(nFlags, point);
}
