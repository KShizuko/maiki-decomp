#include "stdafx.h"
#include "myshell.h"
#include "DlgCastleMapBuy.h"

#include "Hero.h"
#include "Nobility.h"
#include "GameMsg.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const DWORD	CASTLEMAPBUY_COLOR_TIP	= 0xC69608 ;

CDlgCastleMapBuy::CDlgCastleMapBuy(CWnd* pParent )
	: CMyDialog(CDlgCastleMapBuy::IDD, pParent)
{
}


void CDlgCastleMapBuy::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 2345, m_StaTip3);
	DDX_Control(pDX, 2344, m_StaTip2);
	DDX_Control(pDX, 2343, m_StaTip1);
	DDX_Control(pDX, 2514, m_BtnInvest);
	DDX_Control(pDX, 1258, m_BtnCancel);
	DDX_Control(pDX, 1182, m_BtnEnterMain);
	DDX_Control(pDX, 2509, m_BtnGiveUp);
}


BEGIN_MESSAGE_MAP(CDlgCastleMapBuy, CMyDialog)
	ON_BN_CLICKED(2509, OnBtnGiveUp)
	ON_BN_CLICKED(1182, OnBtnEnterMain)
	ON_BN_CLICKED(1258, OnBtnCancel)
	ON_BN_CLICKED(2514, OnBtnInvest)
END_MESSAGE_MAP()

BOOL CDlgCastleMapBuy::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_StaTitle.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 121023 ) ) ;
	m_StaTip1.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_StaTip1.SetFontName ( 0 ) ;
	m_StaTip1.SetFontType ( 2 ) ;
	m_StaTip1.SetFontSize ( 8, 16 ) ;
	m_StaTip1.SetFontColor ( CASTLEMAPBUY_COLOR_TIP ) ;
	m_StaTip2.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_StaTip2.SetFontName ( 0 ) ;
	m_StaTip2.SetFontType ( 2 ) ;
	m_StaTip2.SetFontSize ( 8, 16 ) ;
	m_StaTip2.SetFontColor ( CASTLEMAPBUY_COLOR_TIP ) ;
	m_StaTip2.SetWindowText ( GameDataSetQuery()->GetStr ( 121006 ) ) ;
	m_StaTip3.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_StaTip3.SetFontName ( 0 ) ;
	m_StaTip3.SetFontType ( 2 ) ;
	m_StaTip3.SetFontSize ( 8, 16 ) ;
	m_StaTip3.SetFontColor ( CASTLEMAPBUY_COLOR_TIP ) ;
	m_StaTip3.SetWindowText ( GameDataSetQuery()->GetStr ( 121007 ) ) ;
	m_BtnGiveUp.Init ( rect.left, rect.top, "alc_but_fqzc", 0, 0, "NULL", 2 ) ;
	m_BtnCancel.Init ( rect.left, rect.top, "alc_but_gbc", 0, 0, "NULL", 2 ) ;
	m_BtnInvest.Init ( rect.left, rect.top, "alc_but_tzgl", 0, 0, "NULL", 2 ) ;
	m_BtnEnterMain.Init ( rect.left, rect.top, "alc_but_bg", 0, 0, "NULL", 2 ) ;
	m_strBg = "alc_jrcbdt" ;

	return TRUE;
}

BOOL CDlgCastleMapBuy::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return true ;
	IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
		m_strBg.c_str (),
		EXIGENCE_IMMEDIATE );
	if ( pShowAni != NULL )
		pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaTip3.IsWindowEnabled () )
		m_StaTip3.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTip2.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTip1.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnGiveUp.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnEnterMain.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnCancel.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnInvest.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	return true ;
}

void CDlgCastleMapBuy::DisableControls()
{
}

void CDlgCastleMapBuy::SetCastleMapInfo()
{
	NobilityCastleMapInfo* pInfo = g_objHero.QueryNobility ()->GetCastleMapInfo () ;
	if ( pInfo == NULL )
		return ;
	this->EnableWindow ( true ) ;
	DisableControls () ;
	CMyDialog::ArrangeTop () ;
	char szText[256] = "" ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( 121005 ), pInfo->strName.c_str (),
		pInfo->dwData18, pInfo->dwData1C, pInfo->dwData20, pInfo->dwData24, pInfo->dwData28, pInfo->dwData2C ) ;
	m_StaTip1.SetWindowText ( szText ) ;
}

void CDlgCastleMapBuy::OnBtnGiveUp()
{
	NobilityCastleMapInfo* pInfo = g_objHero.QueryNobility ()->GetCastleMapInfo () ;
	if ( pInfo == NULL )
		return ;
	if ( g_objHero.GetID () != pInfo->dwData10 )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 141805 ), 0x7D5, 0xFF0000, 0, false, false ) ;
		return ;
	}
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 570, 0 ) ;
	this->EnableWindow ( false ) ;
}

void CDlgCastleMapBuy::OnBtnEnterMain()
{
	if ( g_objHero.QueryNobility ()->GetCastleMapInfo () == NULL )
		return ;
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 569, 0 ) ;
	this->EnableWindow ( false ) ;
}

void CDlgCastleMapBuy::OnBtnInvest()
{
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 571, 0 ) ;
	this->EnableWindow ( false ) ;
}

void CDlgCastleMapBuy::OnBtnCancel()
{
	this->EnableWindow ( false ) ;
}
