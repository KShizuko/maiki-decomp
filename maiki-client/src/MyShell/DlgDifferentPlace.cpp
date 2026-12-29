#include "stdafx.h"
#include "myshell.h"
#include "DlgDifferentPlace.h"

#include "FeatureHub.h"
#include "ShellExecuteThread.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgDifferentPlace::CDlgDifferentPlace(CWnd* pParent )
	: CMyDialog(CDlgDifferentPlace::IDD, pParent)
{
}


void CDlgDifferentPlace::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 1198, m_BtnUnchain);
	DDX_Control(pDX, 1199, m_BtnConfirm2);
	DDX_Control(pDX, 1197, m_BtnBlockage);
	DDX_Control(pDX, 1196, m_BtnConfirm);
	DDX_Control(pDX, 1195, m_BtnChgcode);
	DDX_Control(pDX, 3232, m_StaText);
}


BEGIN_MESSAGE_MAP(CDlgDifferentPlace, CMyDialog)
	ON_BN_CLICKED(1195, OnBtnChgcode)
	ON_BN_CLICKED(1196, OnBtnConfirm)
	ON_BN_CLICKED(1197, OnBtnBlockage)
	ON_BN_CLICKED(1198, OnBtnUnchain)
	ON_BN_CLICKED(1199, OnBtnConfirm2)
END_MESSAGE_MAP()

void CDlgDifferentPlace::OnBtnChgcode()
{
	if ( m_nMode < 0 || m_nMode > 1 )
		return ;
	const char* pszUrl = GameDataSetQuery()->GetStr ( 146067 ) ;
	if ( pszUrl == NULL )
		return ;
	if ( _stricmp ( pszUrl, "null" ) == 0 )
		return ;
	CShellExecuteThread objThread ;
	objThread.Execute ( NULL, NULL, pszUrl, NULL, NULL, SW_SHOW ) ;
}

void CDlgDifferentPlace::OnBtnConfirm()
{
	if ( m_nMode < 0 || m_nMode > 1 )
		return ;
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x268, 0 ) ;
	EnableWindow ( false ) ;
}

void CDlgDifferentPlace::OnBtnBlockage()
{
	if ( m_nMode < 0 || m_nMode > 1 )
		return ;
	const char* pszUrl = GameDataSetQuery()->GetStr ( 146068 ) ;
	if ( pszUrl == NULL )
		return ;
	if ( _stricmp ( pszUrl, "null" ) == 0 )
		return ;
	CShellExecuteThread objThread ;
	objThread.Execute ( NULL, NULL, pszUrl, NULL, NULL, SW_SHOW ) ;
}

void CDlgDifferentPlace::OnBtnUnchain()
{
	if ( m_nMode != 2 )
		return ;
	const char* pszUrl = GameDataSetQuery()->GetStr ( 146069 ) ;
	if ( pszUrl == NULL )
		return ;
	if ( _stricmp ( pszUrl, "null" ) == 0 )
		return ;
	CShellExecuteThread objThread ;
	objThread.Execute ( NULL, NULL, pszUrl, NULL, NULL, SW_SHOW ) ;
}

void CDlgDifferentPlace::OnBtnConfirm2()
{
	if ( m_nMode != 2 )
		return ;
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x268, 0 ) ;
	EnableWindow ( false ) ;
}

BOOL CDlgDifferentPlace::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	CRect rect ;
	this->GetDlgRect ( rect ) ;
	m_StaText.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_StaText.SetFontColor ( 0xFFFFFF ) ;
	m_StaText.SetFontSize ( 7, 14 ) ;
	m_StaText.SetStaticPosType ( 0 ) ;
	m_StaText.SetWindowText ( NULL ) ;
	m_StaTitle.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaTitle.SetFontColor ( 0xFFE400 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaTitle.SetFontName ( 0 ) ;
	m_StaTitle.SetStaticPosType ( 1 ) ;
	m_StaTitle.SetWindowText ( NULL ) ;
	m_BtnChgcode.Init ( rect.left, rect.top, NULL, 0, 0, "NULL", 0 ) ;
	m_BtnConfirm.Init ( rect.left, rect.top, NULL, 0, 0, "NULL", 0 ) ;
	m_BtnBlockage.Init ( rect.left, rect.top, NULL, 0, 0, "NULL", 0 ) ;
	m_BtnUnchain.Init ( rect.left, rect.top, NULL, 0, 0, "NULL", 0 ) ;
	m_BtnConfirm2.Init ( rect.left, rect.top, NULL, 0, 0, "NULL", 0 ) ;
	m_strBg = "DifferentplaceBG" ;
	return TRUE;
}

BOOL CDlgDifferentPlace::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return false ;
	IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
		m_strBg.c_str (),
		EXIGENCE_IMMEDIATE );
	if ( pShowAni == NULL )
		return false ;
	pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnChgcode.IsWindowEnabled () )
		m_BtnChgcode.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnConfirm.IsWindowEnabled () )
		m_BtnConfirm.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnBlockage.IsWindowEnabled () )
		m_BtnBlockage.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnUnchain.IsWindowEnabled () )
		m_BtnUnchain.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnConfirm2.IsWindowEnabled () )
		m_BtnConfirm2.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaText.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	return true ;
}

void CDlgDifferentPlace::SetLoginIp()
{
	if ( !m_bCreated )
		return ;
	IFeatureHub* pHub = FeatureHubQuery () ;
	IGameDataSet* pDataSet = GameDataSetQuery () ;
	const char* pszIp = pHub->GetStr104 () ;
	const char* pszFmt = pDataSet->GetStr ( 146066 ) ;
	char szText[256] ;
	sprintf ( szText, pszFmt, pszIp ) ;
	m_StaText.SetWindowText ( szText ) ;
}

void CDlgDifferentPlace::SetMode( int nMode )
{
	EnableWindow ( true ) ;
	m_BtnChgcode.EnableWindow ( false ) ;
	m_BtnConfirm.EnableWindow ( false ) ;
	m_BtnBlockage.EnableWindow ( false ) ;
	m_BtnUnchain.EnableWindow ( false ) ;
	m_BtnConfirm2.EnableWindow ( false ) ;
	m_StaText.SetWindowText ( NULL ) ;
	m_nMode = nMode ;
	switch ( nMode )
	{
	case 0:
		m_BtnChgcode.EnableWindow ( true ) ;
		m_BtnConfirm.EnableWindow ( true ) ;
		m_BtnBlockage.EnableWindow ( true ) ;
		m_BtnChgcode.ChangeImage ( "Dif_Chgcode" ) ;
		m_BtnConfirm.ChangeImage ( "Dif_Confirm" ) ;
		m_BtnBlockage.ChangeImage ( "Dif_Blockage" ) ;
		m_StaText.SetWindowText ( GameDataSetQuery()->GetStr ( 146064 ) ) ;
		m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 146070 ) ) ;
		break ;
	case 1:
		m_BtnChgcode.EnableWindow ( true ) ;
		m_BtnConfirm.EnableWindow ( true ) ;
		m_BtnBlockage.EnableWindow ( true ) ;
		m_BtnChgcode.ChangeImage ( "Dif_Chgcode" ) ;
		m_BtnConfirm.ChangeImage ( "Dif_Confirm" ) ;
		m_BtnBlockage.ChangeImage ( "Dif_Blockage" ) ;
		m_StaText.SetWindowText ( GameDataSetQuery()->GetStr ( 146065 ) ) ;
		m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 146071 ) ) ;
		break ;
	case 2:
		m_BtnUnchain.EnableWindow ( true ) ;
		m_BtnConfirm2.EnableWindow ( true ) ;
		m_StaText.SetWindowText ( GameDataSetQuery()->GetStr ( 146063 ) ) ;
		m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 146072 ) ) ;
		m_BtnUnchain.ChangeImage ( "Dif_Unchain" ) ;
		m_BtnConfirm2.ChangeImage ( "Dif_Confirm" ) ;
		break ;
	}
}
