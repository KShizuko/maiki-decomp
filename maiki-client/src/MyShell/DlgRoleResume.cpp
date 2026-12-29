#include "stdafx.h"
#include "myshell.h"
#include "DlgRoleResume.h"
#include "MyShellDlg.h"

#include "Hero.h"
#include "FeatureHub.h"
#include "GameLogin.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"
#include <stdio.h>
#include <string.h>
#include <string>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CMyShellDlg*	gpDlgShell ;

CDlgRoleResume::CDlgRoleResume(CWnd* pParent )
	: CMyDialog(CDlgRoleResume::IDD, pParent)
{
}


void CDlgRoleResume::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2345, m_StaTip3);
	DDX_Control(pDX, 2344, m_StaTip2);
	DDX_Control(pDX, 2302, m_StaTip1);
	DDX_Control(pDX, 3241, m_StaProText);
	DDX_Control(pDX, 3240, m_StaPro);
	DDX_Control(pDX, 2457, m_StaNameText);
	DDX_Control(pDX, 1389, m_StaName);
	DDX_Control(pDX, 1394, m_StaLevText);
	DDX_Control(pDX, 1390, m_StaLev);
	DDX_Control(pDX, 3243, m_BtnResume);
	DDX_Control(pDX, 3244, m_BtnLink);
	DDX_Control(pDX, 3242, m_BtnCreate);
}


BEGIN_MESSAGE_MAP(CDlgRoleResume, CMyDialog)
	ON_BN_CLICKED(3242, OnBtnCreate)
	ON_BN_CLICKED(3244, OnBtnLink)
	ON_BN_CLICKED(3243, OnBtnResume)
END_MESSAGE_MAP()

BOOL CDlgRoleResume::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_IMMEDIATE );
		if ( pShowAni == NULL )
			return false ;
		pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
		m_BtnCreate.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnResume.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnLink.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTip1.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTip2.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTip3.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaName.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaNameText.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaLev.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaLevText.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaPro.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaProText.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

BOOL CDlgRoleResume::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	this->GetDlgRect ( rect ) ;
	m_BtnCreate.Init ( rect.left, rect.top, "Main_CreNewRole", 0, 0, "NULL", 2 ) ;
	m_BtnResume.Init ( rect.left, rect.top, "Main_ResDelRole", 0, 0, "NULL", 2 ) ;
	m_BtnLink.Init ( rect.left, rect.top, "Main_OpenLink", 0, 0, "NULL", 2 ) ;

	m_StaTip1.Init ( rect.left, rect.top, 2 ) ;
	m_StaTip1.SetFontSize ( 7, 14 ) ;
	m_StaTip1.SetFontName ( 1 ) ;
	m_StaTip1.SetFontColor ( 0xC69608 ) ;
	char szText[512] = "" ;
	strncpy ( szText, GameDataSetQuery()->GetStr ( 161565 ), 511 ) ;
	CMyShellApp::StringChange ( szText, 0 ) ;
	m_StaTip1.SetWindowText ( szText ) ;

	m_StaTip2.Init ( rect.left, rect.top, 2 ) ;
	m_StaTip2.SetFontSize ( 7, 14 ) ;
	m_StaTip2.SetFontName ( 1 ) ;
	m_StaTip2.SetFontColor ( 0xC69608 ) ;
	memset ( szText, 0, sizeof ( szText ) ) ;
	strncpy ( szText, GameDataSetQuery()->GetStr ( 161569 ), 511 ) ;
	CMyShellApp::StringChange ( szText, 0 ) ;
	m_StaTip2.SetWindowText ( szText ) ;

	m_StaTip3.Init ( rect.left, rect.top, 2 ) ;
	m_StaTip3.SetFontSize ( 7, 14 ) ;
	m_StaTip3.SetFontName ( 1 ) ;
	m_StaTip3.SetFontColor ( 0xC69608 ) ;
	memset ( szText, 0, sizeof ( szText ) ) ;
	strncpy ( szText, GameDataSetQuery()->GetStr ( 161570 ), 511 ) ;
	CMyShellApp::StringChange ( szText, 0 ) ;
	m_StaTip3.SetWindowText ( szText ) ;

	m_StaName.Init ( rect.left, rect.top, 0 ) ;
	m_StaName.SetFontName ( 1 ) ;
	m_StaName.SetFontColor ( 0xC69608 ) ;
	m_StaName.SetWindowText ( GameDataSetQuery()->GetStr ( 161566 ) ) ;
	m_StaNameText.Init ( rect.left, rect.top, 0 ) ;
	m_StaNameText.SetFontName ( 1 ) ;
	m_StaLev.Init ( rect.left, rect.top, 0 ) ;
	m_StaLev.SetFontName ( 1 ) ;
	m_StaLev.SetFontColor ( 0xC69608 ) ;
	m_StaLev.SetWindowText ( GameDataSetQuery()->GetStr ( 161567 ) ) ;
	m_StaLevText.Init ( rect.left, rect.top, 0 ) ;
	m_StaLevText.SetFontName ( 1 ) ;
	m_StaPro.Init ( rect.left, rect.top, 0 ) ;
	m_StaPro.SetFontName ( 1 ) ;
	m_StaPro.SetFontColor ( 0xC69608 ) ;
	m_StaPro.SetWindowText ( GameDataSetQuery()->GetStr ( 161568 ) ) ;
	m_StaProText.Init ( rect.left, rect.top, 0 ) ;
	m_StaProText.SetFontName ( 1 ) ;

	m_strBg = "Main_RoleResBBG" ;
	return TRUE;
}

void CDlgRoleResume::SetInfo()
{
	std::string strName ;
	DWORD dwLev = 0 ;
	DWORD dwPro = 0 ;
	DWORD dwId = 0 ;
	FeatureHubQuery ()->GetInfo3A4 ( dwId, strName, dwLev, dwPro ) ;
	char szLev[256] = "" ;
	sprintf ( szLev, "%d", dwLev ) ;
	m_StaNameText.SetWindowText ( strName.c_str () ) ;
	m_StaLevText.SetWindowText ( szLev ) ;
	m_StaProText.SetWindowText ( g_objHero.GetProfessionalName ( dwPro ) ) ;
}

void CDlgRoleResume::OnBtnCreate()
{
	g_uStatus = _STATUS_NONE ;
	gpDlgShell->m_DlgLogin.m_bLogin = false ;
	gpDlgShell->m_DlgLogin.ShowWindow ( SW_HIDE ) ;
	CDlgRoleResume::GetParent ()->PostMessage ( WM_MY_MESSAGE, ON_LOGIN_NEW, 0 ) ;
	EnableWindow ( false ) ;
}

void CDlgRoleResume::OnBtnLink()
{
	CDlgRoleResume::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x2D9, 0 ) ;
}

void CDlgRoleResume::OnBtnResume()
{
	std::string strName ;
	DWORD dwId, dwLev, dwPro ;
	FeatureHubQuery ()->GetInfo3A4 ( dwId, strName, dwLev, dwPro ) ;
	FeatureHubQuery ()->SendMsg1053 ( dwId ) ;
	g_uStatus = _STATUS_NONE + 14 ;
	EnableWindow ( false ) ;
}
