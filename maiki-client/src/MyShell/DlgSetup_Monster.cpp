#include "stdafx.h"
#include "myshell.h"
#include "DlgSetup_Monster.h"

#include "Hero.h"
#include "GameMsg.h"
#include "NetMsg.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgSetup_Monster::CDlgSetup_Monster(CWnd* pParent )
	: CMyDialog(CDlgSetup_Monster::IDD, pParent)
{
}


void CDlgSetup_Monster::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2270, m_StaManual);
	DDX_Control(pDX, 2272, m_ChkManual);
	DDX_Control(pDX, 2271, m_ChkAuto);
	DDX_Control(pDX, 2269, m_StaAuto);
}

BEGIN_MESSAGE_MAP(CDlgSetup_Monster, CMyDialog)
	ON_BN_CLICKED(2271, OnChkAuto)
	ON_BN_CLICKED(2272, OnChkManual)
END_MESSAGE_MAP()

LRESULT CDlgSetup_Monster::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgSetup_Monster::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CDlgSetup_Monster::GetDlgRect ( rect ) ;
	m_ChkAuto.Init ( rect.left, rect.top, "PublicBtnChecked", 2, "SetupSash1" ) ;
	m_ChkManual.Init ( rect.left, rect.top, "PublicBtnChecked", 2, "SetupSash1" ) ;
	m_StaAuto.Init ( rect.left, rect.top ) ;
	m_StaManual.Init ( rect.left, rect.top ) ;
	m_StaAuto.SetWindowText ( GameDataSetQuery()->GetStr ( 141250 ) ) ;
	m_StaManual.SetWindowText ( GameDataSetQuery()->GetStr ( 141251 ) ) ;
	return TRUE;
}

void CDlgSetup_Monster::ResetAttach()
{
	char szFileName[] = "ini/Gamesetup.ini" ;
	char szTitle[] = "EudMonsterSet" ;
	char szSubTitle[] = "AutoAttach" ;
	char szData[10] = "" ;
	IniStrGet ( szFileName, szTitle, szSubTitle, szData ) ;
	if ( atoi ( szData ) )
	{
		m_ChkAuto.SetCheckValue ( 1 ) ;
		m_ChkManual.SetCheckValue ( 0 ) ;
		g_objHero.m_bData528C = 1 ;
		g_objHero.m_setPetOrder.clear () ;
	}
	else
	{
		m_ChkAuto.SetCheckValue ( 0 ) ;
		m_ChkManual.SetCheckValue ( 1 ) ;
		g_objHero.m_bData528C = 0 ;
		g_objHero.m_setPetOrder.clear () ;
	}
}

void CDlgSetup_Monster::SetAutoAttach ( BOOL bAuto )
{
	char szIniFile[255] = "" ;
	sprintf ( szIniFile, "Log/%s/%s/Setup.ini", g_szServerName, g_objHero.GetName () ) ;
	char szSection[32] ;
	sprintf ( szSection, "%sRecord", g_objHero.GetName () ) ;
	char* p = strchr ( szSection, '[' ) ;
	if ( p )
		*p = '(' ;
	p = strchr ( szSection, ']' ) ;
	if ( p )
		*p = ')' ;
	if ( bAuto )
	{
		m_ChkAuto.SetCheckValue ( 1 ) ;
		m_ChkManual.SetCheckValue ( 0 ) ;
		::WritePrivateProfileString ( szSection, "AutoAttach", "1", szIniFile ) ;
		g_objHero.m_bData528C = 1 ;
		g_objHero.m_setPetOrder.clear () ;
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 141252 ), _TXTATR_SYSTEM, 0xff0000, 0, false ) ;
	}
	else
	{
		m_ChkManual.SetCheckValue ( 1 ) ;
		m_ChkAuto.SetCheckValue ( 0 ) ;
		::WritePrivateProfileString ( szSection, "AutoAttach", "0", szIniFile ) ;
		g_objHero.m_bData528C = 0 ;
		g_objHero.m_setPetOrder.clear () ;
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 141253 ), _TXTATR_SYSTEM, 0xff0000, 0, false ) ;
	}
}

void CDlgSetup_Monster::OnChkAuto()
{
	if ( m_ChkAuto.GetCheckValue () == 1 )
		CDlgSetup_Monster::SetAutoAttach ( 1 ) ;
	else
		CDlgSetup_Monster::SetAutoAttach ( 0 ) ;
}

void CDlgSetup_Monster::OnChkManual()
{
	if ( m_ChkManual.GetCheckValue () == 1 )
		CDlgSetup_Monster::SetAutoAttach ( 0 ) ;
	else
		CDlgSetup_Monster::SetAutoAttach ( 1 ) ;
}

void CDlgSetup_Monster::Show(int x, int y)
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		m_StaManual.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		m_ChkManual.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		m_ChkAuto.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		m_StaAuto.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	}
}
