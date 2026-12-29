#include "stdafx.h"
#include "myshell.h"
#include "DlgInduct.h"
#include "Hero.h"
#include "SynPrompt.h"
#include "Item.h"
#include "GameMsg.h"

#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgInduct::CDlgInduct(CWnd* pParent )
	: CMyDialog(CDlgInduct::IDD, pParent)
{
	m_nNeed = 0 ;
	m_nState = 0 ;
	m_nBuy = 0 ;
	memset ( m_nBand, 0, sizeof ( m_nBand ) ) ;
}


void CDlgInduct::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1114, m_BtnBuyHelp);
	DDX_Control(pDX, 1181, m_BtnBuyClose);
	DDX_Control(pDX, 2511, m_BtnBuy);
	DDX_Control(pDX, 1183, m_BtnBuyLater);
	DDX_Control(pDX, 2347, m_StaTip6);
	DDX_Control(pDX, 2352, m_StaTip5);
	DDX_Control(pDX, 2346, m_StaTip4);
	DDX_Control(pDX, 2345, m_StaTip3);
	DDX_Control(pDX, 2344, m_StaTip2);
	DDX_Control(pDX, 2343, m_StaTip1);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1182, m_BtnLater);
	DDX_Control(pDX, 2510, m_BtnUpLev);
	DDX_Control(pDX, 1180, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgInduct, CMyDialog)
	ON_BN_CLICKED(1180, OnBtnLater)
	ON_BN_CLICKED(2510, OnBtnUpLev)
	ON_BN_CLICKED(1182, OnBtnLater)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(2511, OnBtnBuy)
	ON_BN_CLICKED(1183, OnBtnBuyLater)
	ON_BN_CLICKED(1114, OnBtnHelp)
	ON_BN_CLICKED(1181, OnBtnBuyLater)
END_MESSAGE_MAP()

LRESULT CDlgInduct::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	return CMyDialog::WindowProc(message, wParam, lParam);
}

void CDlgInduct::OnBtnLater()
{
	if ( m_nState == 0 )
	{
		GetParent ()->PostMessage ( WM_MY_MESSAGE, 492, 0 ) ;
		EnableWindow ( false ) ;
	}
}

void CDlgInduct::OnBtnUpLev()
{
	if ( m_nState == 0 )
	{
		GetParent ()->PostMessage ( WM_MY_MESSAGE, 490, 0 ) ;
		EnableWindow ( false ) ;
	}
}

void CDlgInduct::OnBtnHelp()
{
}

BOOL CDlgInduct::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		if ( m_nState == 0 )
			m_strBg = "InductUpLevBG" ;
		else if ( m_nState == 1 )
			m_strBg = "InductBuyBG" ;
		IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_IMMEDIATE );
		if ( pShowAni == NULL )
			return false ;
		pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;

		if ( m_BtnClose.IsWindowEnabled () )
			m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnHelp.IsWindowEnabled () )
			m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnBuyClose.IsWindowEnabled () )
			m_BtnBuyClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnBuyHelp.IsWindowEnabled () )
			m_BtnBuyHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnUpLev.IsWindowEnabled () )
			m_BtnUpLev.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnLater.IsWindowEnabled () )
			m_BtnLater.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnBuy.IsWindowEnabled () )
			m_BtnBuy.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnBuyLater.IsWindowEnabled () )
			m_BtnBuyLater.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTip1.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTip2.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTip3.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTip4.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTip5.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTip6.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

BOOL CDlgInduct::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_BtnClose.Init(rect.left, rect.top, "InductClose", 0, 0, "NULL", 2);
	m_BtnHelp.Init(rect.left, rect.top, "InductHelp", 0, 0, "NULL", 2);
	m_BtnBuyClose.Init(rect.left, rect.top, "InductClose", 0, 0, "NULL", 2);
	m_BtnBuyHelp.Init(rect.left, rect.top, "InductHelp", 0, 0, "NULL", 2);
	m_BtnUpLev.Init(rect.left, rect.top, "InductUpLev", 0, 0, "NULL", 2);
	m_BtnLater.Init(rect.left, rect.top, "InductLater", 0, 0, "NULL", 2);
	m_BtnBuy.Init(rect.left, rect.top, "InductBuy", 0, 0, "NULL", 2);
	m_BtnBuyLater.Init(rect.left, rect.top, "InductLater", 0, 0, "NULL", 2);

	m_StaTip1.Init(rect.left, rect.top, 3);
	m_StaTip1.SetFontColor(0xFF0000);
	m_StaTip1.SetFontType(2);
	m_StaTip2.Init(rect.left, rect.top, 3);
	m_StaTip2.SetFontColor(0xFF0000);
	m_StaTip2.SetFontType(2);
	m_StaTip3.Init(rect.left, rect.top, 3);
	m_StaTip3.SetFontColor(0xFF0000);
	m_StaTip3.SetFontType(2);
	m_StaTip4.Init(rect.left, rect.top, 3);
	m_StaTip4.SetFontColor(0xFF0000);
	m_StaTip4.SetFontType(2);
	m_StaTip5.Init(rect.left, rect.top, 3);
	m_StaTip5.SetFontColor(0xFF0000);
	m_StaTip5.SetFontType(2);
	m_StaTip6.Init(rect.left, rect.top, 3);
	m_StaTip6.SetFontColor(0xFF0000);
	m_StaTip6.SetFontType(2);

	m_nBand[0][0] = 2 ;		m_nBand[0][1] = 30 ;
	m_nBand[1][0] = 3 ;		m_nBand[1][1] = 30 ;
	m_nBand[2][0] = 5 ;		m_nBand[2][1] = 30 ;
	m_nBand[3][0] = 8 ;		m_nBand[3][1] = 30 ;
	m_nBand[4][0] = 8 ;		m_nBand[4][1] = 16 ;
	m_nBand[5][0] = 2 ;		m_nBand[5][1] = 5 ;
	m_nBand[6][0] = 2 ;		m_nBand[6][1] = 3 ;
	m_nBand[7][0] = 2 ;		m_nBand[7][1] = 2 ;
	m_nBand[8][0] = 2 ;		m_nBand[8][1] = 2 ;
	this->Reset () ;
	return TRUE;
}

void CDlgInduct::Reset ()
{
	if ( !m_bCreated )
		return ;
	m_StaTip1.SetWindowText ( "" ) ;
	m_StaTip2.SetWindowText ( "" ) ;
	m_StaTip3.SetWindowText ( "" ) ;
	m_StaTip4.SetWindowText ( "" ) ;
	m_StaTip5.SetWindowText ( "" ) ;
	m_StaTip6.SetWindowText ( "" ) ;
	m_BtnUpLev.EnableWindow ( false ) ;
	m_BtnLater.EnableWindow ( false ) ;
	m_BtnBuy.EnableWindow ( false ) ;
	m_BtnBuyLater.EnableWindow ( false ) ;
	m_BtnClose.EnableWindow ( false ) ;
	m_BtnHelp.EnableWindow ( false ) ;
	m_BtnBuyClose.EnableWindow ( false ) ;
	m_BtnBuyHelp.EnableWindow ( false ) ;
}

void CDlgInduct::SetState ( int nState )
{
	this->Reset () ;
	m_nState = nState ;
	if ( nState == 0 )
	{
		int nLev = g_objHero.GetLev () ;
		int nBand ;
		if ( nLev >= 90 && nLev <= 110 )
			nBand = 1 ;
		else if ( nLev >= 111 && nLev <= 120 )
			nBand = 2 ;
		else if ( nLev >= 121 && nLev <= 122 )
			nBand = 3 ;
		else if ( nLev >= 123 && nLev <= 124 )
			nBand = 4 ;
		else if ( nLev >= 125 && nLev <= 126 )
			nBand = 5 ;
		else if ( nLev == 127 )
			nBand = 6 ;
		else if ( nLev >= 128 && nLev <= 130 )
			nBand = 7 ;
		else if ( nLev >= 131 && nLev <= 134 )
			nBand = 8 ;
		else if ( nLev >= 135 && nLev <= 136 )
			nBand = 9 ;
		else
			return ;

		m_BtnUpLev.EnableWindow ( true ) ;
		m_BtnLater.EnableWindow ( true ) ;
		m_BtnClose.EnableWindow ( true ) ;
		m_BtnHelp.EnableWindow ( true ) ;

		int nRate = m_nBand[nBand - 1][1] ;
		int nNeed = m_nBand[nBand - 1][0] ;
		char szText[256] = "" ;
		_itoa ( nNeed, szText, 10 ) ;
		m_nNeed = nNeed ;
		m_StaTip1.SetWindowText ( szText ) ;

		memset ( szText, 0, sizeof ( szText ) ) ;
		if ( g_objHero.QueryAntiAddiction ()->GetState () == 1 )
			nRate = nRate / 2 ;
		if ( g_objHero.QueryAntiAddiction ()->GetState () == 2 )
			nRate = 0 ;
		sprintf ( szText, GameDataSetQuery()->GetStr ( 160530 ), nRate ) ;
		m_StaTip2.SetWindowText ( szText ) ;

		memset ( szText, 0, sizeof ( szText ) ) ;
		_itoa ( g_objHero.m_dwData63A0, szText, 10 ) ;
		m_StaTip3.SetWindowText ( szText ) ;

		double dData = g_objHero.m_dData6398 ;
		memset ( szText, 0, sizeof ( szText ) ) ;
		sprintf ( szText, GameDataSetQuery()->GetStr ( 160531 ), dData ) ;
		m_StaTip4.SetWindowText ( szText ) ;
	}
	else if ( nState == 1 )
	{
		m_BtnBuy.EnableWindow ( true ) ;
		m_BtnBuyLater.EnableWindow ( true ) ;
		m_BtnBuyClose.EnableWindow ( true ) ;
		m_BtnBuyHelp.EnableWindow ( true ) ;
		char szBuy[128] = "" ;
		_itoa ( m_nBuy, szBuy, 10 ) ;
		m_StaTip5.SetWindowText ( szBuy ) ;
		m_StaTip6.SetWindowText ( szBuy ) ;
	}
}

bool CDlgInduct::TestDragonBall ( DWORD* pdwShort )
{
	int nAmount = 0 ;
	for ( int i = 0; i < g_objHero.GetItemAmount ( PACKAGE_BAG ); i++ )
	{
		CItem* pItem = g_objHero.GetItemByIndex ( i, PACKAGE_BAG ) ;
		if ( pItem && pItem->IsDragonBall () )
			nAmount++ ;
	}
	*pdwShort = m_nNeed - nAmount ;
	return nAmount >= m_nNeed ;
}

void CDlgInduct::OnBtnBuy()
{
	if ( m_nState != 1 )
		return ;
	int nLimit = g_objHero.GetPackageLimit ( PACKAGE_BAG ) ;
	int nFree = nLimit - g_objHero.GetItemAmount ( PACKAGE_BAG ) ;
	if ( nFree < m_nBuy )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 160532 ), 0x7D5, 0xFF0000, 0, false, false ) ;
		return ;
	}
	if ( !g_objHero.TestEmoney ( m_nBuy * 100, true ) )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 160533 ), 0x7D5, 0xFF0000, 0, false, false ) ;
		return ;
	}
	g_objHero.SendItemAction70 ( m_nBuy ) ;
	EnableWindow ( false ) ;
}

void CDlgInduct::OnBtnBuyLater()
{
	if ( m_nState == 1 )
	{
		GetParent ()->PostMessage ( WM_MY_MESSAGE, 492, 0 ) ;
		EnableWindow ( false ) ;
	}
}
