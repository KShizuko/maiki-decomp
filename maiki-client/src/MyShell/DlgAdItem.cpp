#include "stdafx.h"
#include "myshell.h"
#include "DlgAdItem.h"
#include "MyShellDlg.h"

#include "Hero.h"
#include "Item.h"
#include "ND_Bitmap.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CMyShellDlg* gpDlgShell ;

CDlgAdItem::CDlgAdItem(CWnd* pParent )
	: CMyDialog(CDlgAdItem::IDD, pParent)
{
	m_dwShowTime = 0 ;
}


void CDlgAdItem::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 3239, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgAdItem, CMyDialog)
	ON_BN_CLICKED(3239, OnBtnClose)
END_MESSAGE_MAP()

BOOL CDlgAdItem::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_BtnClose.Init(rect.left, rect.top, "ad_editcloses");
	CRect rcBtn ;
	::GetWindowRect ( m_BtnClose.m_hWnd, rcBtn ) ;
	m_nBtnWidth = rcBtn.right - rcBtn.left ;

	m_strBg = "m_strTitle";
	return TRUE;
}

BOOL CDlgAdItem::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return true ;
	if ( m_dwShowTime > 0 && ::TimeGet () - m_dwShowTime < ADITEM_SHOW_DELAY )
		return true ;
	if ( ::TimeGet () - m_dwShowTime > ADITEM_SHOW_DELAY )
		m_dwShowTime = 0 ;

	IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
		"DialogNorMsg",
		EXIGENCE_IMMEDIATE );
	if ( pShowAni != NULL )
	{
		CMyBitmap* pBmp = pShowAni->GetFrame ( 0 ) ;
		if ( pBmp != NULL )
		{
			int nHeight = pBmp->GetHeight () ;
			int nWidth = pBmp->GetWidth () ;
			CRect rcSrc ( 0, 0, nWidth, nHeight ) ;
			pShowAni->ShowEx ( 0, m_Pnt.x + m_nWidth - m_nBtnWidth, m_Pnt.y, &rcSrc, m_nBtnWidth, m_nHeight ) ;
		}
	}
	CItem* pItem = g_objHero.GetItem6714 () ;
	if ( pItem )
	{
		if ( m_nMode == 0 )
		{
			if ( pItem->TestStatus ( 1 ) )
				gpDlgShell->ShowMessage ( pItem, -1, true, false, m_Pnt.x - 30, m_Pnt.y - 30 ) ;
			else
				gpDlgShell->ShowMessage ( pItem, -1, true, false, m_Pnt.x + m_nWidth - m_nBtnWidth, m_Pnt.y ) ;
		}
		else if ( m_nMode == 1 )
			gpDlgShell->ShowMonsterMsg ( pItem, m_Pnt.x + m_nWidth - m_nBtnWidth, m_Pnt.y ) ;
	}
	m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	return true ;
}

LRESULT CDlgAdItem::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam )
		{
			CMyDialog::ArrangeTop () ;
			return CMyDialog::WindowProc ( message, wParam, lParam ) ;
		}
		m_dwShowTime = 0 ;
	}
	return CMyDialog::WindowProc ( message, wParam, lParam ) ;
}

void CDlgAdItem::Open( int nMode )
{
	m_nMode = nMode ;
	CItem* pItem = g_objHero.GetItem6714 () ;
	if ( pItem )
	{
		if ( m_nMode == 0 )
			gpDlgShell->ShowMessage ( pItem, -1, true, false, ADITEM_OFFSCREEN, ADITEM_OFFSCREEN ) ;
		else if ( m_nMode == 1 )
			gpDlgShell->ShowMonsterMsg ( pItem, ADITEM_OFFSCREEN, ADITEM_OFFSCREEN ) ;
		m_nWidth = gpDlgShell->m_dwData39607C + m_nBtnWidth ;
		m_nHeight = gpDlgShell->m_dwData396080 ;
	}
	CRect rect ;
	CMyDialog::GetDlgRect ( rect ) ;
	CPoint pt ( rect.left, rect.top ) ;
	::ScreenToClient ( CDlgAdItem::GetParent ()->GetSafeHwnd (), &pt ) ;
	this->MoveWindow ( pt.x, pt.y, m_nWidth, m_nHeight, TRUE ) ;
	CRect rcBtn ;
	::GetWindowRect ( m_BtnClose.m_hWnd, rcBtn ) ;
	this->ScreenToClient ( rcBtn ) ;
	m_BtnClose.CWnd::MoveWindow ( m_nWidth - m_nBtnWidth, 0, rcBtn.right - rcBtn.left, rcBtn.bottom - rcBtn.top, TRUE ) ;
	m_dwShowTime = ::TimeGet () ;
}

void CDlgAdItem::OnBtnClose()
{
	this->EnableWindow(false);
}
