#include "stdafx.h"
#include "myshell.h"
#include "DlgCastleBuild.h"

#include "Hero.h"
#include "GameMsg.h"
#include "CastleManager.h"
#include "MyShellDlg.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const DWORD	CASTLEBUILD_LEVEL_MIN	= 70 ;

CDlgCastleBuild::CDlgCastleBuild(CWnd* pParent )
	: CMyDialog(CDlgCastleBuild::IDD, pParent)
{
	m_i64CostMoney = 0 ;
	m_dwCostEmoney = 0 ;
	m_dwCostData664C = 0 ;
}


void CDlgCastleBuild::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2564, m_StaCost);
	DDX_Control(pDX, 2570, m_StaCastleName);
	DDX_Control(pDX, 2568, m_ImgRes3);
	DDX_Control(pDX, 1116, m_ImgRes1);
	DDX_Control(pDX, 2566, m_ImgRes2);
	DDX_Control(pDX, 1258, m_BtnCancel);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 2562, m_StaRes3);
	DDX_Control(pDX, 2561, m_StaRes2);
	DDX_Control(pDX, 2560, m_StaRes1);
	DDX_Control(pDX, 1093, m_EditName);
	DDX_Control(pDX, 2563, m_BtnConfirm);
}


BEGIN_MESSAGE_MAP(CDlgCastleBuild, CMyDialog)
	ON_BN_CLICKED(2563, OnBtnConfirm)
	ON_BN_CLICKED(1258, OnBtnCancel)
END_MESSAGE_MAP()

BOOL CDlgCastleBuild::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return true ;
	IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
		m_strBg.c_str (),
		EXIGENCE_IMMEDIATE );
	if ( pShowAni == NULL )
		return false ;
	pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;

	m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaCost.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaCastleName.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_ImgRes1.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_ImgRes2.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_ImgRes3.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaRes1.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaRes2.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaRes3.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_EditName.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnConfirm.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnCancel.Show ( m_Pnt.x, m_Pnt.y ) ;
	return true ;
}

BOOL CDlgCastleBuild::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_StaTitle.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 160758 ) ) ;
	m_StaCost.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaCost.SetWindowText ( GameDataSetQuery()->GetStr ( 160762 ) ) ;
	m_StaCost.SetFontName ( 1 ) ;
	m_StaCastleName.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaCastleName.SetFontName ( 1 ) ;
	m_StaCastleName.SetWindowText ( GameDataSetQuery()->GetStr ( 160767 ) ) ;
	m_StaRes1.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaRes1.SetFontName ( 1 ) ;
	m_StaRes2.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaRes2.SetFontName ( 1 ) ;
	m_StaRes3.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaRes3.SetFontName ( 1 ) ;
	m_ImgRes1.Init ( rect.left, rect.top, NULL, 2, -1, "NULL" ) ;
	m_ImgRes1.InsertImage ( "PublicBtnMoney01", 0, 0, false, 0xFF ) ;
	m_ImgRes2.Init ( rect.left, rect.top, NULL, 2, -1, "NULL" ) ;
	m_ImgRes2.InsertImage ( "PublicBtnMoney04", 0, 0, false, 0xFF ) ;
	m_ImgRes3.Init ( rect.left, rect.top, NULL, 2, -1, "NULL" ) ;
	m_ImgRes3.InsertImage ( "alc_mt", 0, 0, false, 0xFF ) ;
	m_BtnConfirm.Init ( rect.left, rect.top, "CorpsConfirm", 0, 0, "NULL", 0 ) ;
	m_BtnCancel.Init ( rect.left, rect.top, "CorpsCancel", 0, 0, "NULL", 0 ) ;
	m_i64CostMoney = _atoi64 ( GameDataSetQuery()->GetStr ( 160759 ) ) ;
	m_dwCostEmoney = atoi ( GameDataSetQuery()->GetStr ( 160760 ) ) ;
	m_dwCostData664C = atoi ( GameDataSetQuery()->GetStr ( 160761 ) ) ;
	CMyDialog::AddKeyDlg ( this ) ;
	m_EditName.Init ( rect.left, rect.top, false, "nsrim3", 0, 0xFFFFFF ) ;
	m_EditName.SetEditBkID ( "CorpsBG02" ) ;
	m_EditName.SetFontColor ( 0xFFFFFF ) ;
	::SendMessage ( m_EditName.m_hWnd, EM_LIMITTEXT, 15, 0 ) ;
	m_strBg = "alc_jrcbdt" ;
	CDlgCastleBuild::ClearInfo () ;

	return TRUE;
}

void CDlgCastleBuild::ClearInfo()
{
	if ( m_bCreated )
	{
		m_EditName.SetWindowText ( NULL ) ;
		m_StaRes1.SetWindowText ( NULL ) ;
		m_StaRes2.SetWindowText ( NULL ) ;
		m_StaRes3.SetWindowText ( NULL ) ;
	}
}

void CDlgCastleBuild::Refresh()
{
	CDlgCastleBuild::ClearInfo () ;
	m_StaRes1.SetWindowText ( GameDataSetQuery()->GetStr ( 160759 ) ) ;
	m_StaRes2.SetWindowText ( GameDataSetQuery()->GetStr ( 160760 ) ) ;
	m_StaRes3.SetWindowText ( GameDataSetQuery()->GetStr ( 160761 ) ) ;
}

void CDlgCastleBuild::OnBtnConfirm()
{
	if ( CastleManagerQuery ()->GetData244 () )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 160874 ), 0x7D5, 0xFF0000, 0, false, false ) ;
		return ;
	}
	if ( g_objHero.GetLev () < CASTLEBUILD_LEVEL_MIN
		|| ( __int64 )g_objHero.GetMoney () < m_i64CostMoney
		|| g_objHero.GetEmoney () < m_dwCostEmoney
		|| ( DWORD )g_objHero.m_dataData664C.GetValue () < m_dwCostData664C )
	{
		::PostCmd ( CMD_NORMAL + 197, 160763 ) ;
		return ;
	}
	char szName[256] = "" ;
	m_EditName.GetWindowText ( szName, 256 ) ;
	if ( strlen ( szName ) == 0 )
	{
		::PostCmd ( CMD_NORMAL + 197, 160764 ) ;
		return ;
	}
	CastleManagerQuery ()->SendName146 ( szName ) ;
	this->EnableWindow ( false ) ;
}

void CDlgCastleBuild::OnBtnCancel()
{
	this->EnableWindow ( false ) ;
}

void CDlgCastleBuild::AfterCreate()
{
	if ( g_pGameFont )
		m_EditName.SetFont ( g_pGameFont ) ;
}

BOOL CDlgCastleBuild::IsCaptureKey()
{
	if ( m_bShow && CWnd::GetFocus () == &m_EditName )
		return true ;
	return false ;
}
