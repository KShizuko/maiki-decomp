#include "stdafx.h"
#include "myshell.h"
#include "DlgGmAppeal.h"

#include "BaseFunc.h"
#include "3DRoleDataEx.h"
#include "GameDataSetProvisional.h"
#include <stdio.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

static const char*	s_pszSetupFile = "./ini/GameSetUp.ini" ;

CDlgGmAppeal::CDlgGmAppeal(CWnd* pParent )
	: CMyDialog(CDlgGmAppeal::IDD, pParent)
{
}


void CDlgGmAppeal::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 3240, m_StaNotPop);
	DDX_Control(pDX, 3239, m_ChkNotPop);
	DDX_Control(pDX, 1457, m_StaText);
	DDX_Control(pDX, 3234, m_BtnRetakeCode);
	DDX_Control(pDX, 3237, m_BtnReport);
	DDX_Control(pDX, 3236, m_BtnFreeze);
	DDX_Control(pDX, 3238, m_BtnDelRole);
	DDX_Control(pDX, 3233, m_BtnCodeLose);
	DDX_Control(pDX, 3235, m_BtnEquipLose);
	DDX_Control(pDX, 3232, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgGmAppeal, CMyDialog)
	ON_BN_CLICKED(3232, OnBtnClose)
	ON_BN_CLICKED(3235, OnBtnEquipLose)
	ON_BN_CLICKED(3233, OnBtnCodeLose)
	ON_BN_CLICKED(3238, OnBtnDelRole)
	ON_BN_CLICKED(3236, OnBtnFreeze)
	ON_BN_CLICKED(3237, OnBtnReport)
	ON_BN_CLICKED(3234, OnBtnRetakeCode)
	ON_BN_CLICKED(3239, OnChkNotPop)
END_MESSAGE_MAP()

BOOL CDlgGmAppeal::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	this->GetDlgRect ( rect ) ;
	m_BtnCodeLose.Init ( rect.left, rect.top, "GMcodelose" ) ;
	m_BtnClose.Init ( rect.left, rect.top, "GMshut" ) ;
	m_BtnEquipLose.Init ( rect.left, rect.top, "GMequiplose" ) ;
	m_BtnFreeze.Init ( rect.left, rect.top, "GMdjrwhf" ) ;
	m_BtnDelRole.Init ( rect.left, rect.top, "GMrwschf" ) ;
	m_ChkNotPop.Init ( rect.left, rect.top, "GMgouxuan", 2 ) ;
	m_BtnReport.Init ( rect.left, rect.top, "GMwgjb" ) ;
	m_BtnRetakeCode.Init ( rect.left, rect.top, "GMretakecode" ) ;
	m_StaText.Init ( rect.left, rect.top, 2 ) ;
	m_StaText.SetFontColor ( 0xFFFFFF ) ;
	m_StaText.SetFontSize ( 10, 20 ) ;
	m_StaText.SetStaticPosType ( 0 ) ;
	m_StaText.SetWindowText ( NULL ) ;
	m_StaNotPop.Init ( rect.left, rect.top, 0 ) ;
	m_StaNotPop.SetFontColor ( 0xFFFFFF ) ;
	m_StaNotPop.SetFontSize ( 7, 14 ) ;
	m_StaNotPop.SetStaticPosType ( 0 ) ;

	m_strBg = "GMappealBG" ;
	m_dwErrorTimes = 0 ;
	this->LoadSetup () ;
	return TRUE;
}

void CDlgGmAppeal::SaveSetup()
{
	char szDay[4] = "" ;
	memset ( szDay, 0, sizeof ( szDay ) ) ;
	sprintf ( szDay, "%d", m_nDayOfMonth ) ;
	::WritePrivateProfileString ( "GmAppeal", "NotPopToday", m_bNotPopToday ? "1" : "0", s_pszSetupFile ) ;
	::WritePrivateProfileString ( "GmAppeal", "DayOfMonth", szDay, s_pszSetupFile ) ;
}

void CDlgGmAppeal::LoadSetup()
{
	m_bNotPopToday = ::GetPrivateProfileInt ( "GmAppeal", "NotPopToday", 0, s_pszSetupFile ) ;
	m_nDayOfMonth = ::GetPrivateProfileInt ( "GmAppeal", "DayOfMonth", 0, s_pszSetupFile ) ;
}

void CDlgGmAppeal::OpenPage( int nPage )
{
	if ( nPage == 1 && m_bNotPopToday )
	{
		SYSTEMTIME time ;
		::GetLocalTime ( &time ) ;
		if ( GmAppealIsShut ( nPage, m_bNotPopToday, m_nDayOfMonth, time.wDay ) )
			return ;
	}
	EnableWindow ( true ) ;
	m_nPage = nPage ;
	m_ChkNotPop.EnableWindow ( false ) ;
	m_BtnEquipLose.EnableWindow ( false ) ;
	m_BtnFreeze.EnableWindow ( false ) ;
	m_BtnDelRole.EnableWindow ( false ) ;
	m_BtnReport.EnableWindow ( false ) ;
	m_BtnRetakeCode.EnableWindow ( false ) ;
	m_BtnCodeLose.EnableWindow ( false ) ;
	m_StaText.EnableWindow ( false ) ;
	m_StaNotPop.EnableWindow ( false ) ;
	switch ( m_nPage )
	{
	case 0:
		m_StaText.EnableWindow ( true ) ;
		m_BtnCodeLose.EnableWindow ( true ) ;
		m_BtnClose.ChangeImage ( "GMshut" ) ;
		m_BtnCodeLose.ChangeImage ( "GMcodelose" ) ;
		m_StaText.SetWindowText ( GameDataSetQuery()->GetStr ( 170000 ) ) ;
		break ;
	case 1:
		m_BtnEquipLose.EnableWindow ( true ) ;
		m_BtnFreeze.EnableWindow ( true ) ;
		m_BtnDelRole.EnableWindow ( true ) ;
		m_BtnRetakeCode.EnableWindow ( true ) ;
		m_ChkNotPop.EnableWindow ( true ) ;
		m_StaNotPop.EnableWindow ( true ) ;
		m_BtnClose.ChangeImage ( "GMshut" ) ;
		m_BtnEquipLose.ChangeImage ( "GMequiplose" ) ;
		m_BtnFreeze.ChangeImage ( "GMdjrwhf" ) ;
		m_BtnDelRole.ChangeImage ( "GMrwschf" ) ;
		m_BtnReport.ChangeImage ( "GMwgjb" ) ;
		m_BtnRetakeCode.ChangeImage ( "GMretakecode" ) ;
		m_ChkNotPop.ChangeImage ( "GMgouxuan" ) ;
		m_StaNotPop.SetWindowText ( GameDataSetQuery()->GetStr ( 170010 ) ) ;
		break ;
	}
}

BOOL CDlgGmAppeal::AddErrorTimes()
{
	return GmAppealAddError ( m_dwErrorTimes ) ;
}

BOOL CDlgGmAppeal::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_IMMEDIATE );
		if ( pShowAni != NULL )
			pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnClose.IsWindowEnabled () )
			m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaText.IsWindowEnabled () )
			m_StaText.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnCodeLose.IsWindowEnabled () )
			m_BtnCodeLose.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnEquipLose.IsWindowEnabled () )
			m_BtnEquipLose.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnFreeze.IsWindowEnabled () )
			m_BtnFreeze.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnDelRole.IsWindowEnabled () )
			m_BtnDelRole.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnReport.IsWindowEnabled () )
			m_BtnReport.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnRetakeCode.IsWindowEnabled () )
			m_BtnRetakeCode.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_ChkNotPop.IsWindowEnabled () )
			m_ChkNotPop.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaNotPop.IsWindowEnabled () )
			m_StaNotPop.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

void CDlgGmAppeal::OnBtnClose()
{
	if ( m_nPage == 0 )
		CDlgGmAppeal::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x268, 0 ) ;
	EnableWindow ( false ) ;
	m_dwErrorTimes = 0 ;
}

void CDlgGmAppeal::OpenLink( const char* pszSection )
{
	char szUrl[256] = "" ;
	RoleDataQueryEx ()->GetCompatibleText ( pszSection, szUrl, 255 ) ;
	if ( szUrl[0] != 0 )
		::ShellExecute ( m_hWnd, NULL, szUrl, NULL, NULL, SW_SHOW ) ;
}

void CDlgGmAppeal::OnBtnEquipLose()
{
	this->OpenLink ( "20004" ) ;
}

void CDlgGmAppeal::OnBtnCodeLose()
{
	this->OpenLink ( "20005" ) ;
}

void CDlgGmAppeal::OnBtnDelRole()
{
	this->OpenLink ( "20006" ) ;
}

void CDlgGmAppeal::OnBtnFreeze()
{
	this->OpenLink ( "20007" ) ;
}

void CDlgGmAppeal::OnBtnReport()
{
	this->OpenLink ( "20008" ) ;
}

void CDlgGmAppeal::OnBtnRetakeCode()
{
	this->OpenLink ( "20009" ) ;
}

void CDlgGmAppeal::OnChkNotPop()
{
	if ( m_ChkNotPop.GetCheckValue () )
	{
		m_bNotPopToday = true ;
		SYSTEMTIME time ;
		::GetLocalTime ( &time ) ;
		m_nDayOfMonth = time.wDay ;
		this->SaveSetup () ;
	}
	else
	{
		m_bNotPopToday = false ;
		this->SaveSetup () ;
	}
}

LRESULT CDlgGmAppeal::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_KEYDOWN:
		if ( wParam == 1 )
			return 1 ;
		break ;
	case WM_COMMAND:
		if ( wParam == IDOK )
			return 1 ;
		if ( wParam == IDCANCEL )
		{
			if ( m_nPage != 0 )
				this->OnBtnClose () ;
			return 1 ;
		}
		break ;
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}
