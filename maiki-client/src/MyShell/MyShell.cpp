#include "stdafx.h"
#include "MyShell.h"
#include "GameDataset.h"
#include "3droledata.h"
#include "BkWnd.h"
#include "BaseFunc.h"
#include "3DRoleDataEx.h"
#include "../TqPackage/TqPackage.h"
#include "../Chat/IChatInfoManager.h"
#include "MsgTalk.h"
#include "RoleEffect.h"
#include "MyGameDataImp.h"
#include "Counsellor.h"
#include "FeatureHub.h"
#include "StatusTips.h"
#include "FieldTips.h"
#include "CastleManager.h"
#include "CorpsWar.h"
#include <deque>
#include <string>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

BEGIN_MESSAGE_MAP(CMyShellApp, CWinApp)
	ON_COMMAND(ID_HELP, CWinApp::OnHelp)
END_MESSAGE_MAP()

char	g_strControlAni[32] ;
char	g_strMagicAni[32] ;
BOOL	g_bPickUp = false ;
BOOL	g_bMouseMoveIn ;
CBrush	g_StockBrush ;
DWORD	g_dwStartTime = 0 ;

std::deque<AppRecord>	g_setAppRecord ;
static DWORD	s_dwUnusedA	= 0 ;
static DWORD	s_dwUnusedB	= 0 ;
static HMODULE	s_hExitModule	= NULL ;

CMyShellApp::CMyShellApp()
{
	::TqFGetVersion () ;
	this->DumpMemory () ;
	s_dwUnusedA = 0 ;
	s_dwUnusedB = 0 ;
	m_dwData0D4 = 0 ;
	m_dwData0D8 = 0 ;
	strcpy ( g_strControlAni, "ani/Control.Ani" ) ;
	strcpy ( g_strMagicAni, "ani/Magic.Ani" ) ;
	g_bPickUp = false ;
	g_bMouseMoveIn = false ;
	m_bLogin = false ;

	int nOemId = 0 ;
	::IniDataGet ( "ini/oem.dat", "Oem", "Id", nOemId ) ;
	::RoleDataQueryEx ()->SetCompatibleData ( nOemId ) ;
}

void CSETranslator::Install ()
{
	m_pfnOld = ::_set_se_translator ( CSETranslator::Translate ) ;
}

void __cdecl CSETranslator::Translate ( unsigned int nCode, _EXCEPTION_POINTERS* pExp )
{
	throw *pExp ;
}

void CMyShellApp::DumpMemory ()
{
	int nAmount = 0 ;
	::IniDataGet ( "Dump.Dat", "DumpInfo", "Amount", nAmount ) ;
	for ( int i = 0; i < nAmount; i ++ )
	{
		char szFile[MAX_PATH] = { 0 } ;
		char szKey[64] = { 0 } ;
		int nBase = 0 ;
		int nLast = 0 ;
		sprintf ( szKey, "BaseAdd%d", i ) ;
		::IniDataGet ( "Dump.Dat", "DumpInfo", szKey, nBase ) ;
		sprintf ( szKey, "LastAdd%d", i ) ;
		::IniDataGet ( "Dump.Dat", "DumpInfo", szKey, nLast ) ;
		sprintf ( szKey, "DumpFile%d", i ) ;
		::IniStrGet ( "Dump.Dat", "DumpInfo", szKey, szFile ) ;
		if ( nBase != 0 && nLast != 0 && szFile[0] != 0 )
		{
			FILE* fp = fopen ( szFile, "w+" ) ;
			if ( fp )
			{
				for ( DWORD dwAddr = ( DWORD ) nBase; dwAddr < ( DWORD ) nLast; dwAddr += 0x400 )
				{
					char szBuf[1024] = { 0 } ;
					SIZE_T dwRead = 0 ;
					::ReadProcessMemory ( ( HANDLE ) -1, ( LPCVOID ) dwAddr, szBuf, 0x400, &dwRead ) ;
					fwrite ( szBuf, 1, dwRead, fp ) ;
				}
			}
			fclose ( fp ) ;
		}
	}
}

static void __cdecl InvalidParameterAsFault(const wchar_t*, const wchar_t*, const wchar_t*, unsigned int, uintptr_t)
{
	::RaiseException(EXCEPTION_ACCESS_VIOLATION, 0, 0, NULL);
}
static const _invalid_parameter_handler s_pfnOldInvalidParameter = ::_set_invalid_parameter_handler(InvalidParameterAsFault);

CMyShellApp theApp;

CBkWnd *g_pBkWnd = NULL ;

BOOL CMyShellApp::InitInstance()
{
	m_objTranslator.Install () ;
	try
	{
		GetFileVersionStr ( g_szFileVer ) ;

		char szPath[MAX_PATH] = { 0 } ;
		if ( ::GetModuleFileName ( NULL, szPath, MAX_PATH ) )
		{
			CFileStatus status ;
			if ( CFile::GetStatus ( szPath, status ) )
				strcpy ( g_szFileTime, status.m_mtime.Format ( "%Y-%m-%d %H:%M:%S" ) ) ;
		}

		AfxEnableControlContainer();

#ifdef _AFXDLL
		Enable3dControls();
#else
		Enable3dControlsStatic();
#endif

		char szTesterMate[64] = { 0 } ;
		::LoadString ( AfxGetInstanceHandle (), 102, szTesterMate, 64 ) ;
		g_objHero.m_dwData63A4 = atoi ( szTesterMate ) ;

		g_dwStartTime = ::TimeGet () ;

		GameDataSetQuery()->InitStrRes () ;

		char szCmd[64] = { 0 } ;
		char szCmdNext[256] = { 0 } ;
		sscanf ( this->m_lpCmdLine, "%s %s", szCmd, szCmdNext ) ;
		if (strcmp(szCmd, "blacknull") != 0)
		{
			::MessageBox ( NULL, GameDataSetQuery()->GetStr ( 10047 ),
								 GameDataSetQuery()->GetStr ( 10017 ),
								 MB_OK|MB_ICONERROR ) ;
			return false;
		}

		g_StockBrush.CreateStockObject( NULL_BRUSH );

		CDlgLogo dlgLogo ;
		dlgLogo.DoModal () ;

#pragma push_macro("new")
#undef new
		g_pBkWnd = ::new ( std::nothrow ) CBkWnd ;
#pragma pop_macro("new")
		m_pMainWnd = g_pBkWnd ;

		char szTitle[256] = "" ;
		strcpy ( szTitle, GameDataSetQuery()->GetStr ( 10375 ) ) ;

		if ( !g_pBkWnd->Create() )
			return FALSE ;

		g_pBkWnd->SetWindowText( szTitle ) ;
		g_pBkWnd->m_MyShellDlg.m_DlgTitleBar.ShowWindow( SW_HIDE ) ;
		g_pBkWnd->m_MyShellDlg.ShowWindow( SW_HIDE ) ;
		g_pBkWnd->ShowWindow( SW_HIDE ) ;
		::SetWindowPos(g_pBkWnd->m_hWnd, HWND_TOPMOST,0,0,0,0,SWP_NOMOVE | SWP_NOSIZE);
		::SetWindowPos(g_pBkWnd->m_hWnd, HWND_NOTOPMOST,0,0,0,0,SWP_NOMOVE | SWP_NOSIZE);
		g_pBkWnd->m_MyShellDlg.m_DlgTitleBar.ShowWindow( SW_SHOW ) ;
		g_pBkWnd->m_MyShellDlg.ShowWindow( SW_SHOW ) ;
		g_pBkWnd->ShowWindow( SW_SHOW ) ;
	}
	catch ( _EXCEPTION_POINTERS e )
	{
		::DumpError ( e.ExceptionRecord, e.ContextRecord, NULL ) ;
	}

	return TRUE;
}

const char* CMyShellApp::StringChange(const char *strText, BYTE btType)
{
	CString strTemp;
	strTemp = strText ;
	switch ( btType )
	{
	case 0:
		strTemp.Replace ( "\\t", "\t" ) ;
		strTemp.Replace ( "\\n", "\n" ) ;
		strTemp.Replace ( "\\r", "\r" ) ;
		strcpy( ( char* )strText, strTemp ) ;
		break ;
	case 1:
		if ( -1 == strTemp.Find ( "~" ) )
			return strText ;
		strTemp.Replace ( "~", " " ) ;
		strcpy ( ( char* ) strText, strTemp ) ;
		break ;
	case 2:
		{
			int nLen = strlen ( strText ) ;
			if ( nLen > 3 && nLen < 7 )
					strTemp.Insert ( nLen - 3, ',' ) ;
			else if ( nLen >= 7 )
			{
				strTemp.Insert ( nLen - 6, ',' ) ;
				strTemp.Insert ( nLen - 2, ',' ) ;
			}
			strcpy ( ( char* ) strText, strTemp ) ;
		}
		break ;
	}

	return strText ;
}

BOOL CMyShellApp::OnIdle(LONG lCount)
{
	static DWORD timeLoop	=0;
	DWORD timeNow	=::TimeGet();
	if (timeNow < timeLoop+30)
	{
		::Sleep( timeLoop + 30 - timeNow ) ;
	}
	else
	{
		timeLoop	=::TimeGet();
		g_pBkWnd->m_MyShellDlg.OnTimer( 1 ) ;
	}
	return TRUE ;
}

int CMyShellApp::ExitInstance()
{
	if(g_pBkWnd !=NULL)
	{
		g_pBkWnd->DestroyWindow();
		delete g_pBkWnd;
	}
	if ( ::TimeGet () - g_dwStartTime < 20 * 60 * 60 * 1000 )
	{
		int nType = 0 ;
		::IniDataGet ( "ini/oem.dat", "AccountSetup", "Type", nType ) ;
		if ( nType != 0 )
		{
			char szLink[256] = { 0 } ;
			if ( ::IniStrGet ( "ini/oem.dat", "ExitLink", "Address", szLink ) && szLink[0] != 0 && strcmp ( szLink, "null" ) != 0 )
				::ShellExecute ( NULL, NULL, szLink, NULL, NULL, SW_SHOW ) ;
		}
		else
		{
		int nTimes = this->GetGameTimes () ;
		if ( !m_bLogin )
		{
			if ( nTimes <= 2 )
			{
				char szUrl[256] = { 0 } ;
				memset ( szUrl, 0, sizeof ( szUrl ) ) ;
				strncpy ( szUrl, RoleDataQuery()->GetPlayTitle ( 6 ), 255 ) ;
				if ( _stricmp ( szUrl, "null" ) != 0 && strlen ( szUrl ) != 0 )
					::ShellExecute ( NULL, NULL, szUrl, NULL, NULL, SW_SHOW ) ;
			}
		}
		else
		{
			if ( nTimes <= 2 )
			{
				char szUrl[256] = { 0 } ;
				memset ( szUrl, 0, sizeof ( szUrl ) ) ;
				strncpy ( szUrl, RoleDataQuery()->GetPlayText ( m_nLastGroup, m_nLastServer ), 255 ) ;
				if ( _stricmp ( szUrl, "null" ) != 0 && strlen ( szUrl ) != 0 )
					::ShellExecute ( NULL, NULL, szUrl, NULL, NULL, SW_SHOW ) ;
				else
				{
					strncpy ( szUrl, RoleDataQuery()->GetPlayTitle ( 6 ), 255 ) ;
					if ( _stricmp ( szUrl, "null" ) != 0 && strlen ( szUrl ) != 0 )
						::ShellExecute ( NULL, NULL, szUrl, NULL, NULL, SW_SHOW ) ;
				}
			}
		}
		}
	}
	::RoleDataDestroy () ;
	::GameDataSetDestroy () ;
	::RoleDataDestroyEx () ;
	::MyGameDataImpRelease () ;
	::CounsellorDestroy () ;
	::FeatureHubDestroy () ;
	::HeroStatusTipsDestroy () ;
	::RealmStatusTipsDestroy () ;
	::CastleManagerDestroy () ;
	::CorpsWarDestroy () ;
	if ( g_pScreenEffect )
		g_pScreenEffect->Release () ;
	g_pScreenEffect = NULL ;
	if ( s_hExitModule )
		::FreeLibrary ( s_hExitModule ) ;

	FILE* fp = fopen ( "Out", "r+" ) ;
	if ( fp )
	{
		for ( int i = 0; i < ( int ) g_setAppRecord.size (); i ++ )
		{
			fprintf ( fp, g_setAppRecord[i].strText.c_str () ) ;
		}
		fclose ( fp ) ;
	}
	return CWinApp::ExitInstance();
}

bool CMyShellApp::GetFileVersionStr ( char* pszVersion )
{
	if ( !pszVersion )
		return false ;
	HRSRC hRes = ::FindResource ( AfxGetApp ()->m_hInstance, MAKEINTRESOURCE ( 1 ), RT_VERSION ) ;
	if ( !hRes )
		return false ;
	::SizeofResource ( AfxGetApp ()->m_hInstance, hRes ) ;
	HGLOBAL hData = ::LoadResource ( AfxGetApp ()->m_hInstance, hRes ) ;
	if ( !hData )
		return false ;
	BYTE* pData = ( BYTE* ) ::LockResource ( hData ) ;
	if ( !pData )
		return false ;
	DWORD dwMS = *( DWORD* ) ( pData + 0x30 ) ;
	DWORD dwLS = *( DWORD* ) ( pData + 0x34 ) ;
	sprintf ( pszVersion, "%d.%d.%d.%d", HIWORD ( dwMS ), LOWORD ( dwMS ), HIWORD ( dwLS ), LOWORD ( dwLS ) ) ;
	return true ;
}

int CMyShellApp::GetGameTimes ()
{
	char szIni[] = "ini/GameSetUp.ini" ;
	char szSection[] = "GameTimes" ;
	char szKey[] = "Counts" ;
	char szBuf[10] ;
	::GetPrivateProfileString ( szSection, szKey, "0", szBuf, 10, szIni ) ;
	return atoi ( szBuf ) ;
}

int CMyShellApp::Run()
{
	try
	{
		return CWinApp::Run();
	}
	catch ( _EXCEPTION_POINTERS e )
	{
		::DumpError ( e.ExceptionRecord, e.ContextRecord, NULL ) ;
	}
	return 0 ;
}

BOOL CMyShellApp::PreTranslateMessage(MSG* pMsg)
{
	if ( ChaterInfoMgrQuery ()->PreTranslateMessage ( pMsg ) )
		return TRUE ;
	return CWinApp::PreTranslateMessage(pMsg);
}
