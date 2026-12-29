#include "stdafx.h"
#include "myshell.h"
#include "DlgDiceList.h"
#include "ND_Bitmap.h"

#include "Hero.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgDiceList::CDlgDiceList(CWnd* pParent )
	: CMyDialog(CDlgDiceList::IDD, pParent)
{
}


void CDlgDiceList::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1113, m_DiceListBtnHelp);
	DDX_Control(pDX, 1180, m_DiceListBtnClose);
	DDX_Control(pDX, IDC_DICELIST_LIST, m_DiceListList);
}

BEGIN_MESSAGE_MAP(CDlgDiceList, CMyDialog)
	ON_BN_CLICKED(1113, OnDiceListBtnHelp)
	ON_BN_CLICKED(1180, OnDiceListBtnClose)
END_MESSAGE_MAP()

LRESULT CDlgDiceList::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgDiceList::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CMyDialog::GetDlgRect ( rect ) ;

	m_DiceListList.Init ( rect.left, rect.top, NULL, SIMPLE_LIST ) ;
	m_DiceListList.SetFontColor ( 0xffff00 ) ;

	m_DiceListBtnClose.Init ( rect.left, rect.top, "PublicBtnClose" ) ;
	m_DiceListBtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp" ) ;

	m_strBg = "ItemInfoS1" ;
	return TRUE;
}

BOOL CDlgDiceList::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
													  m_strBg.c_str (),
													  EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
			ShowAni->Show ( 0,
							m_Pnt.x,
							m_Pnt.y ) ;
		else
			return FALSE ;

		CMyBitmap* pBmp = ShowAni->GetFrame ( 1 ) ;
		if ( pBmp == NULL )
			return FALSE ;
		int nHeight = pBmp->GetHeight () ;
		int nWidth = pBmp->GetWidth () ;
		CRect rcSrc ( 0, 0, nWidth, nHeight ) ;
		ShowAni->ShowEx ( 2, m_Pnt.x, m_Pnt.y + 60, &rcSrc, pBmp->GetWidth (), 260 ) ;
		ShowAni->Show ( 1, m_Pnt.x, m_Pnt.y + 320 ) ;

		m_DiceListList.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_DiceListBtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_DiceListBtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return TRUE ;
}

void CDlgDiceList::SetDiceList()
{
	if ( !m_bCreated )
		return ;
	m_DiceListList.ResetContent () ;
	int nAmount = g_objHero.m_objDiceManager.GetPlayerListAmount () ;
	for ( int i = 0; i < nAmount; i++ )
	{
		DicePlayer* pDicePlayer = g_objHero.m_objDiceManager.GetPlayerListByIndex ( i ) ;
		if ( pDicePlayer )
		{
			char strText[32] ;
			sprintf ( strText, "%s  %d", pDicePlayer->szName, pDicePlayer->dwBonus ) ;
			m_DiceListList.AddString ( strText ) ;
		}
	}
}

void CDlgDiceList::OnDiceListBtnHelp()
{
}

void CDlgDiceList::OnDiceListBtnClose()
{
	EnableWindow ( false ) ;
}
