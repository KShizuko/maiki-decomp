#include "stdafx.h"
#include "myshell.h"
#include "DlgCastleMapEnter.h"

#include "Hero.h"
#include "Nobility.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const DWORD	CASTLEMAPENTER_COLOR_TIP	= 0xC69608 ;

CDlgCastleMapEnter::CDlgCastleMapEnter(CWnd* pParent )
	: CMyDialog(CDlgCastleMapEnter::IDD, pParent)
{
}


void CDlgCastleMapEnter::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 2345, m_StaTip3);
	DDX_Control(pDX, 2344, m_StaTip2);
	DDX_Control(pDX, 2343, m_StaTip1);
	DDX_Control(pDX, 2608, m_BtnEnter);
	DDX_Control(pDX, 1258, m_BtnCancel);
	DDX_Control(pDX, 2511, m_BtnEnterMain);
	DDX_Control(pDX, 1182, m_BtnMap);
}


BEGIN_MESSAGE_MAP(CDlgCastleMapEnter, CMyDialog)
	ON_BN_CLICKED(1182, OnBtnMap)
	ON_BN_CLICKED(1258, OnBtnCancel)
	ON_BN_CLICKED(2511, OnBtnEnterMain)
	ON_BN_CLICKED(2608, OnBtnEnter)
END_MESSAGE_MAP()

void CDlgCastleMapEnter::OnBtnMap()
{
	g_objHero.QueryNobility ()->PostCastleMap () ;
	this->EnableWindow ( false ) ;
}

void CDlgCastleMapEnter::OnBtnEnterMain()
{
	g_objHero.QueryNobility ()->SendMsg1032Act11 () ;
	this->EnableWindow ( false ) ;
}

void CDlgCastleMapEnter::OnBtnEnter()
{
	g_objHero.QueryNobility ()->SendMsg1032Act12 () ;
	this->EnableWindow ( false ) ;
}

BOOL CDlgCastleMapEnter::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_StaTitle.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 121022 ) ) ;
	m_StaTip1.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_StaTip1.SetFontName ( 0 ) ;
	m_StaTip1.SetFontType ( 2 ) ;
	m_StaTip1.SetFontSize ( 8, 16 ) ;
	m_StaTip1.SetFontColor ( CASTLEMAPENTER_COLOR_TIP ) ;
	m_StaTip2.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_StaTip2.SetFontName ( 0 ) ;
	m_StaTip2.SetFontType ( 2 ) ;
	m_StaTip2.SetFontSize ( 8, 16 ) ;
	m_StaTip2.SetFontColor ( CASTLEMAPENTER_COLOR_TIP ) ;
	m_StaTip2.SetWindowText ( GameDataSetQuery()->GetStr ( 121002 ) ) ;
	m_StaTip3.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_StaTip3.SetFontName ( 0 ) ;
	m_StaTip3.SetFontType ( 2 ) ;
	m_StaTip3.SetFontSize ( 8, 16 ) ;
	m_StaTip3.SetFontColor ( CASTLEMAPENTER_COLOR_TIP ) ;
	m_BtnEnter.Init ( rect.left, rect.top, "alc_upc_jr", 0, 0, "NULL", 2 ) ;
	m_BtnCancel.Init ( rect.left, rect.top, "alc_but_qx", 0, 0, "NULL", 0 ) ;
	m_BtnEnterMain.Init ( rect.left, rect.top, "alc_but_swzcb", 0, 0, "NULL", 2 ) ;
	m_BtnMap.Init ( rect.left, rect.top, "alc_but_bg", 0, 0, "NULL", 2 ) ;
	m_strBg = "alc_jrcbdt" ;

	return TRUE;
}

BOOL CDlgCastleMapEnter::Show()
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
	if ( m_BtnEnter.IsWindowEnabled () )
		m_BtnEnter.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnCancel.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnEnterMain.IsWindowEnabled () )
		m_BtnEnterMain.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnMap.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	return true ;
}

void CDlgCastleMapEnter::DisableControls()
{
	m_StaTip3.EnableWindow ( false ) ;
	m_BtnEnter.EnableWindow ( false ) ;
	m_BtnEnterMain.EnableWindow ( false ) ;
}

void CDlgCastleMapEnter::SetCastleInfo()
{
	NobilityCastleInfo* pInfo = g_objHero.QueryNobility ()->GetCastleInfo () ;
	if ( pInfo == NULL )
		return ;
	this->EnableWindow ( true ) ;
	DisableControls () ;
	CMyDialog::ArrangeTop () ;
	if ( pInfo->dwData20 == g_objHero.GetID () && pInfo->dwData24 == 0 )
		m_BtnEnterMain.EnableWindow ( true ) ;
	if ( pInfo->dwData24 != 0 )
	{
		m_StaTip3.EnableWindow ( true ) ;
		m_BtnEnter.EnableWindow ( true ) ;
	}
	char szText[256] = "" ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( 121001 ), pInfo->strName.c_str () ) ;
	m_StaTip1.SetWindowText ( szText ) ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( 121003 ), pInfo->strText.c_str () ) ;
	m_StaTip3.SetWindowText ( szText ) ;
}

void CDlgCastleMapEnter::OnBtnCancel()
{
	this->EnableWindow ( false ) ;
}
