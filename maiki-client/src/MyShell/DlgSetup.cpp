#include "stdafx.h"
#include "MyShell.h"
#include "DlgSetup.h"

#include "hero.h"
#include "NetMsg.h"
#include "Role.h"
#include "3DRoleData.h"
#include "GameDataSetProvisional.h"
#include "FeatureHub.h"
#include "CastleManager.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#ifdef _SOUND_DISABLE
	#define DXPlaySound
	#define DXSetSoundVolume
	#define DXSetMusicVolume
#endif

const int	STP_ON_EXIT			= 0 ;
const int	STP_ON_EXIT_LOGIN	= 1 ;
const int	STP_MSG_3			= 3 ;
const int	STP_MSG_BF			= 0xBF ;
const int	STP_MSG_C9			= 0xC9 ;
const int	STP_MSG_17F			= 0x17F ;

static void StpPlayLayoutSound(CWnd* pWnd, int nID, const char* pszKey)
{
	const char* pszSound = g_objFontScale.GetString ( pWnd, nID, pszKey ) ;
	if ( pszSound && pszSound[0] != 0 )
		RoleDataQuery()->PlaySound ( pszSound, 0, 0, 0, 0, 100 ) ;
}

CDlgSetup::CDlgSetup(CWnd* pParent )
	: CMyDialog(CDlgSetup::IDD, pParent)
{
	m_nScreenMode = 0 ;
	m_nInterface = 0 ;
}


void CDlgSetup::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1075, m_BtnCodeLogout);
	DDX_Control(pDX, 1073, m_BtnHelp);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, IDC_SETUP_BTN_RELOGIN, m_SetupBtnRelogin);
	DDX_Control(pDX, IDC_SETUP_BTN_OTHER, m_SetupBtnChat);
	DDX_Control(pDX, IDC_SETUP_BTN_MUSIC, m_SetupBtnMusic);
	DDX_Control(pDX, 1083, m_SetupBtnMonster);
	DDX_Control(pDX, 1071, m_SetupBtnReturn);
	DDX_Control(pDX, IDC_SETUP_BTN_GRAPH, m_SetupBtnGraph);
	DDX_Control(pDX, IDC_SETUP_BTN_HOTKEY, m_SetupBtnHotkey);
	DDX_Control(pDX, IDC_SETUP_BTN_EXIT, m_SetupBtnExit);
	DDX_Control(pDX, 1074, m_BtnClose);
	DDX_Control(pDX, 1134, m_SetupBtnDelete);
}

BEGIN_MESSAGE_MAP(CDlgSetup, CMyDialog)
	ON_BN_CLICKED(1075, OnBtnCodeLogout)
	ON_BN_CLICKED(IDC_SETUP_BTN_EXIT, OnSetupBtnExit)
	ON_BN_CLICKED(1134, OnSetupBtnDelete)
	ON_BN_CLICKED(IDC_SETUP_BTN_HOTKEY, OnSetupBtnHotkey)
	ON_BN_CLICKED(IDC_SETUP_BTN_OTHER, OnSetupBtnOther)
	ON_BN_CLICKED(IDC_SETUP_BTN_MUSIC, OnSetupBtnMusic)
	ON_BN_CLICKED(1083, OnSetupBtnMonster)
	ON_BN_CLICKED(1071, OnSetupBtnReturn)
	ON_BN_CLICKED(IDC_SETUP_BTN_GRAPH, OnSetupBtnGraph)
	ON_BN_CLICKED(IDC_SETUP_BTN_RELOGIN, OnSetupBtnRelogin)
	ON_BN_CLICKED(1073, OnBtnHelp)
	ON_BN_CLICKED(1074, OnBtnClose)
END_MESSAGE_MAP()

void CDlgSetup::ResetPages()
{
	m_DlgGraph.ResetChecks () ;
	m_DlgSChat.ResetData () ;
	m_DlgMonster.ResetAttach () ;
}

LRESULT CDlgSetup::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam == false )
		{
			m_DlgSChat.EnableWindow ( false ) ;
			m_DlgHotkey.EnableWindow ( false ) ;
			m_DlgGraph.EnableWindow ( false ) ;
			m_DlgMusic.EnableWindow ( false ) ;
			m_DlgMonster.EnableWindow ( false ) ;
			CDlgSetup::GetParent ()->PostMessage ( WM_MY_MESSAGE, STP_MSG_BF, STP_MSG_C9 ) ;
		}
		else
		{
			StpPlayLayoutSound ( this, CDlgSetup::IDD, "SoundOpen" ) ;
			ProcessCheck(0);
			m_SetupBtnGraph.SetCheckValue(1);
			SetScreenMode(m_nScreenMode);
		}
	}
	else if ( message == WM_COMMAND )
	{
		if ( wParam == 1 )
		{
			return true ;
		}
		else if ( wParam == 2 )
		{
			CDlgSetup::OnSetupBtnExit () ;
			return true ;
		}

	}

	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgSetup::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CDlgSetup::GetDlgRect ( rect ) ;

	m_DlgGraph.Register(IDD_DIALOG_SETUP_GRAPH,this,0,0);
	m_DlgGraph.ShowWindow(SW_SHOW);
	m_DlgGraph.EnableWindow(false);

	m_DlgMusic.Register(IDD_DIALOG_SETUP_MUSIC,this,0,0);
	m_DlgMusic.ShowWindow(SW_SHOW);
	m_DlgMusic.EnableWindow(false);

	m_DlgSChat.Register(IDD_DIALOG_SETUP_CHAT,this,0,0);
	m_DlgSChat.ShowWindow(SW_SHOW);
	m_DlgSChat.EnableWindow(false);

	m_DlgHotkey.Register(IDD_DIALOG_SETUP_HOTKEY,this,0,0);
	m_DlgHotkey.ShowWindow(SW_SHOW);
	m_DlgHotkey.EnableWindow(false);

	m_DlgMonster.Register(CDlgSetup_Monster::IDD,this,0,0);
	m_DlgMonster.ShowWindow(SW_SHOW);
	m_DlgMonster.EnableWindow(false);

	m_StaTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 61020 ) ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp" ) ;
	m_BtnHelp.SetEffectType ( 1 ) ;
	m_SetupBtnExit.Init ( rect.left, rect.top, "ExitGameBtn" );
	m_SetupBtnExit.SetEffectType ( 3 ) ;
	m_SetupBtnDelete.Init ( rect.left, rect.top, "DeleteRole" );
	m_SetupBtnDelete.SetEffectType ( 3 ) ;
	m_SetupBtnReturn.Init ( rect.left, rect.top, "PublicBtnClose" );
	m_SetupBtnReturn.SetEffectType ( 1 ) ;
	m_SetupBtnRelogin.Init( rect.left, rect.top, "ExitLoginBtn" );
	m_SetupBtnRelogin.SetEffectType ( 3 ) ;

	m_SetupBtnGraph.Init ( rect.left, rect.top, "DlgSetGraphBtn", 2 ) ;
	m_SetupBtnMusic.Init ( rect.left, rect.top, "DlgSetSoundBtn", 2 ) ;
	m_SetupBtnHotkey.Init ( rect.left, rect.top, "DlgSetHotkeysBtn", 2 );
	m_SetupBtnChat.Init ( rect.left, rect.top, "DlgSetChatBtn", 2 );
	m_SetupBtnMonster.Init ( rect.left, rect.top, "PetSetChatBtn", 2 );
	m_BtnCodeLogout.Init ( rect.left, rect.top, "code-logout", 2 ) ;
	m_BtnClose.Init ( rect.left, rect.top, "PublicClose" ) ;

	m_SetupBtnGraph.SetCheckValue(1);
	m_strBg = "DialogSetBG1" ;
	return TRUE;
}

BOOL CDlgSetup::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
													  m_strBg.c_str (),
													  EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
		{
			if (m_nScreenMode == 3)
			{
				ShowAni->Show ( 1,
					m_Pnt.x,
					m_Pnt.y ) ;
			}
			else
				ShowAni->Show ( 0,
					m_Pnt.x,
					m_Pnt.y ) ;
		}
		else
			return FALSE ;

		m_SetupBtnExit.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_SetupBtnDelete.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_SetupBtnReturn.Show ( m_Pnt.x, m_Pnt.y );
		m_SetupBtnRelogin.Show( m_Pnt.x,m_Pnt.y);
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_SetupBtnGraph.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_SetupBtnMusic.Show ( m_Pnt.x , m_Pnt.y ) ;
		m_SetupBtnHotkey.Show ( m_Pnt.x , m_Pnt.y ) ;
		m_SetupBtnChat.Show ( m_Pnt.x , m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_SetupBtnMonster.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnCodeLogout.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;

		switch(m_nScreenMode)
		{
		case 0:
			m_DlgGraph.Show(m_Pnt.x,m_Pnt.y);
			break;
		case 1:
			m_DlgMusic.Show(m_Pnt.x,m_Pnt.y);
			break;
		case 2:
			m_DlgHotkey.Show(m_Pnt.x,m_Pnt.y);
			break;
		case 3:
			m_DlgSChat.Show(m_Pnt.x,m_Pnt.y);
			break;
		case 4:
			m_DlgMonster.Show(m_Pnt.x,m_Pnt.y);
			break;
		}
	}
	return TRUE ;
}


void CDlgSetup::OnSetupBtnExit()
{
	FeatureHubQuery ()->SendDataArrayD9 () ;
	CastleManagerQuery ()->SendCmd29Zero () ;
	CastleManagerQuery ()->SetData24C ( STP_ON_EXIT ) ;
}


void CDlgSetup::OnSetupBtnDelete()
{
	if ( IDOK == this->MessageBox ( CMyShellApp::StringChange ( GameDataSetQuery()->GetStr ( 10042 ) ), GameDataSetQuery()->GetStr ( 10040 ) , MB_OKCANCEL|MB_ICONWARNING ) )
	{
		g_objHero.SendAction259C () ;
		if ( IDOK == this->MessageBox ( GameDataSetQuery()->GetStr ( 10043 ), GameDataSetQuery()->GetStr ( 10040 ), MB_OKCANCEL|MB_ICONWARNING ) )
		{
			char szFullFilePath[_MAX_PATH];
			sprintf(szFullFilePath, "LOG\\%s\\%s\\setup.ini", g_szServerName, g_objHero.GetName());
			::DeleteFile(szFullFilePath);
			sprintf(szFullFilePath, "LOG\\%s\\%s\\HotKey.ini", g_szServerName, g_objHero.GetName());
			::DeleteFile(szFullFilePath);
			CDlgSetup::GetParent ()->PostMessage ( WM_MY_MESSAGE, STP_MSG_3, 1 ) ;

			g_objHero.DeleteRole();
		}
		CDlgSetup::OnSetupBtnReturn ( ) ;
	}
}

void CDlgSetup::Exit()
{
	this->OnSetupBtnReturn () ;
}

void CDlgSetup::OnSetupBtnMusic()
{
	CDlgSetup::ProcessCheck ( 1 ) ;
	m_SetupBtnMusic.SetCheckValue ( 1 ) ;
	SetScreenMode(m_nScreenMode);
}

void CDlgSetup::OnSetupBtnHotkey()
{
	CDlgSetup::ProcessCheck ( 2 ) ;
	m_SetupBtnHotkey.SetCheckValue ( 1 ) ;
	SetScreenMode(m_nScreenMode);
}

void CDlgSetup::OnSetupBtnOther()
{
	CDlgSetup::ProcessCheck ( 3 ) ;
	m_SetupBtnChat.SetCheckValue ( 1 ) ;
	SetScreenMode(m_nScreenMode);
}

void CDlgSetup::ProcessCheck(int nCurMode)
{
	if ( nCurMode != m_nScreenMode )
	{
		switch ( m_nScreenMode )
		{
		case 0:
			m_SetupBtnGraph.SetCheckValue ( 0 ) ;
			m_DlgGraph.EnableWindow(false);
			break ;
		case 1:
			m_SetupBtnMusic.SetCheckValue ( 0 ) ;
			m_DlgMusic.EnableWindow(false);
			break ;
		case 2:
			m_SetupBtnHotkey.SetCheckValue ( 0 ) ;
			m_DlgHotkey.EnableWindow(false);
			break ;
		case 3:
			m_SetupBtnChat.SetCheckValue ( 0 ) ;
			m_DlgSChat.EnableWindow(false);
			break ;
		case 4:
			m_SetupBtnMonster.SetCheckValue ( 0 ) ;
			m_DlgMonster.EnableWindow(false);
			break ;
		}
	}

	m_nScreenMode = nCurMode ;
}

void CDlgSetup::OnSetupBtnReturn()
{
	CDlgSetup::EnableWindow(false);
}

void CDlgSetup::SetScreenMode(int mode)
{
	switch(mode)
	{
	case 0:
		m_DlgGraph.EnableWindow(true);
		break;
	case 1:
		m_DlgMusic.EnableWindow(true);
		break;
	case 2:
		m_DlgHotkey.EnableWindow(true);
		break;
	case 3:
		m_DlgSChat.EnableWindow(true);
		break;
	case 4:
		m_DlgMonster.EnableWindow(true);
		break;
	default:
		break;
	}
}

void CDlgSetup::OnResourceLose()
{
}

void CDlgSetup::OnSetupBtnGraph()
{
	ProcessCheck(0);
	m_SetupBtnGraph.SetCheckValue(1);
	SetScreenMode(m_nScreenMode);
}

void CDlgSetup::OnSetupBtnRelogin()
{
	FeatureHubQuery ()->SendDataArrayD9 () ;
	CastleManagerQuery ()->SendCmd29Zero () ;
	CastleManagerQuery ()->SetData24C ( STP_ON_EXIT_LOGIN ) ;
}

void CDlgSetup::OnSetupBtnMonster()
{
	ProcessCheck(4);
	m_SetupBtnMonster.SetCheckValue(1);
	SetScreenMode(m_nScreenMode);
}

void CDlgSetup::OnBtnHelp()
{
}

void CDlgSetup::OnBtnClose()
{
	StpPlayLayoutSound ( this, CDlgSetup::IDD, "SoundClose" ) ;
	CDlgSetup::OnSetupBtnReturn () ;
}

void CDlgSetup::OnBtnCodeLogout()
{
	CDlgSetup::GetParent ()->PostMessage ( WM_MY_MESSAGE, STP_MSG_17F, 0 ) ;
	this->EnableWindow ( false ) ;
}
