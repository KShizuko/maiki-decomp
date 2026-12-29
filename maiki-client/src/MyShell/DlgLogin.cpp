#include "stdafx.h"
#include "MyShell.h"
#include "DlgLogin.h"
#include "FlashStandIn.h"

#include "NetMsg.h"
#include <new>
#include "GameLogin.h"
#include "Msg1091.h"
#include "Rc5_321216.h"
#include "3DRoleDataEx.h"
#include "Entrance.h"
#include "EncryptData.h"
#include "HttpDownload.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#ifdef _SOUND_DISABLE
	#define DXPlaySound
#endif

const char*	g_pszServerDat	= ".\\server.dat" ;
const char*	g_pszServerWeb	= ".\\serverweb.dat" ;

const int	LGN_ON_RETURN	= 4 ;

static const char	s_szOnlineStatusEnglish[]	= "http://localhost:8088/OnlineStatus.txt" ;
static const char	s_szOnlineStatus[]			= "http://localhost:9527/OnlineStatus.txt" ;

static BOOL				s_bLoginTimer			= FALSE ;
const char*	g_pszPasswordMask	= "****************" ;
BOOL		g_bCmdServer		= TRUE ;

CDlgLogin::CDlgLogin(CWnd* pParent )
	: CMyDialog(CDlgLogin::IDD, pParent)
{
	m_bShow = false ;
	m_nCurGroup = 0 ;
	m_nCurServer = 0 ;
	memset ( m_szServerIp, 0, sizeof ( m_szServerIp ) ) ;
	memset ( m_szServerName, 0, sizeof ( m_szServerName ) ) ;
	memset ( m_szGroupName, 0, sizeof ( m_szGroupName ) ) ;
	::ResetEncryptRc5 () ;
	srand ( ::TimeGet () ) ;
	DWORD dwKey[16] ;
	for ( int i = 0 ; i < 16 ; i++ )
	{
		int nKey = rand () % 256 ;
		nKey = ( nKey << 8 ) + rand () % 256 ;
		nKey = ( nKey << 8 ) + rand () % 256 ;
		nKey = ( nKey << 8 ) + rand () % 256 ;
		dwKey[i] = nKey ;
	}
	m_strAccount.SetKey ( dwKey, 16 ) ;
	m_strPassword.SetKey ( dwKey, 16 ) ;
	m_strLastAccount.SetKey ( dwKey, 16 ) ;
	m_strPassword.Random ( 100, true ) ;
	m_strAccount.SetString ( "" ) ;
	m_strPassword.SetString ( "" ) ;
	m_dwLoginTime = ::TimeGet () ;
	m_bLogin = false ;
	m_nCurrentFocus = 1 ;
	m_nOnlineAmount = 0 ;
	m_nSelBegin = 0 ;
	m_nSelEnd = 0 ;
	m_strLastAccount.SetString ( "" ) ;
	m_pFlash = NULL ;
	m_bGivenAccount = 0 ;
	m_strGivenAccount = "" ;
	m_strGivenPassword = "" ;
	m_strServerFile = "" ;
	m_strStatusUrl = "" ;
	m_nOpenAssist = 0 ;
	m_bEncode = true ;
	m_nRandKey = 0 ;
	m_nRandKeyNext = 5 ;
	m_dwPassVarKey = 0 ;
	m_bFullTip = 0 ;
	m_nInputResult = 0 ;
	m_dwData11E8 = 0 ;
	m_dwData11EC = 0 ;
	m_nCompatible10005 = 0 ;
	m_pBuf11F0 = new BYTE[0x19000] ;
	memset ( m_pBuf11F0, 0, 0x19000 ) ;
	int nId = 0 ;
	IniDataGet ( "ini/oem.dat", "Oem", "Id", nId, false ) ;
	if ( nId == 1009 )
		m_bData1288 = 0 ;
	else
		m_bData1288 = 1 ;
}


void CDlgLogin::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CDlgLogin, CMyDialog)
	ON_WM_DESTROY()
	ON_WM_TIMER()
END_MESSAGE_MAP()

BEGIN_EVENTSINK_MAP(CDlgLogin, CMyDialog)
	ON_EVENT(CDlgLogin, 1869 , 150 , OnFSCommand, VTS_BSTR VTS_BSTR)
END_EVENTSINK_MAP()

void CDlgLogin::OnFSCommand(LPCTSTR command, LPCTSTR args)
{
	char szAccount[256] = "" ;
	m_strAccount.GetString ( szAccount, 256 ) ;
	if ( strstr ( command, "CMD_SELECTGROUP" ) )
	{
		m_nCurGroup = atoi ( args ) ;
	}
	else if ( strstr ( command, "CMD_SELECTSERVER" ) )
	{
		this->SelectServer ( args ) ;
	}
	else if ( strcmp ( command, "CMD_SELECTACCOUNT" ) == 0 )
	{
		m_strAccount.SetString ( args ) ;
	}
	else if ( strcmp ( command, "CMD_EXITOK" ) == 0 )
	{
		::PostMessage ( CDlgLogin::GetParent ()->m_hWnd, WM_MY_MESSAGE, 0, 1 ) ;
	}
	else if ( strcmp ( command, "CMD_ENTERGAME" ) == 0 )
	{
		this->TickRandKey () ;
		this->EnterGame () ;
	}
	else if ( strcmp ( command, "CMD_RETURN" ) == 0 )
	{
		::PostMessage ( CDlgLogin::GetParent ()->m_hWnd, WM_MY_MESSAGE, 4, 0 ) ;
	}
	else if ( strcmp ( command, "CMD_RECORDACCOUNT" ) == 0 )
	{
		this->RecordAccountCmd ( szAccount ) ;
	}
	else if ( strcmp ( command, "CMD_CLEARACCOUNT" ) == 0 )
	{
		this->ClearAccountCmd ( szAccount ) ;
	}
	else if ( strcmp ( command, "CMD_TEXTSELECT" ) == 0 )
	{
		this->TickRandKey () ;
		this->TextSelect () ;
	}
	else if ( strcmp ( command, "CMD_KEYDOWN" ) == 0 )
	{
		BOOL bPassword = atoi ( m_pFlash->GetVariable ( "VAR_FOCUS" ) ) == 2 ;
		if ( bPassword && args )
			strcpy ( m_GameInputStr.m_objGameInput.m_szCmd, args ) ;
	}

	if ( m_dwData11E8 != m_dwData11EC )
	{
		int i = 0 ;
		for ( ; i < ( int ) g_setAppRecord.size () ; i++ )
		{
			if ( g_setAppRecord[i].nType == 1 )
				break ;
		}
		if ( i != ( int ) g_setAppRecord.size () )
			m_nRandKeyNext = m_strPassword.Random ( 200, false ) + 6 ;
	}
}

BOOL CDlgLogin::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	g_objFontScale.Adjust ( this, CDlgLogin::IDD ) ;
	CMyDialog::AddKeyDlg ( this ) ;

	int nType = 0 ;
	IniDataGet ( "ini/oem.dat", "AccountSetup", "Type", nType, false ) ;
	if ( nType != 0 )
	{
		this->LoadServer ( "./ini/oem.dat" ) ;
		char szLink[256] = "" ;
		if ( IniStrGet ( "./ini/oem.dat", "ServerStatus", "Link", szLink, false ) )
			m_strStatusUrl = szLink ;
		m_bEncode = false ;
	}
	else
	{
		if ( this->DownloadServer () )
		{
			CString strPath ;
			char szPath[512] ;
			if ( ::GetModuleFileName ( NULL, szPath, 512 ) )
			{
				strPath = szPath ;
				strPath = strPath.Left ( strPath.ReverseFind ( '\\' ) + 1 ) ;
				CString strDat = strPath + ( g_pszServerDat + 2 ) ;
				CString strWeb = strPath + ( g_pszServerWeb + 2 ) ;
				::CopyFile ( strWeb, strDat, FALSE ) ;
			}
		}
		this->LoadServerEx ( g_pszServerDat ) ;
		if ( ::GetPrivateProfileInt ( "AccountServer", "91U", 1, "ini/GameSetup.Ini" ) == 0 )
			m_bEncode = false ;
		if ( strcmp ( GameDataSetQuery()->GetVersionInfo (), "English" ) == 0 )
			m_strStatusUrl = s_szOnlineStatusEnglish ;
		else
			m_strStatusUrl = s_szOnlineStatus ;
	}

	RoleDataQueryEx()->GetCompatible ( "10005", &m_nCompatible10005 ) ;
	int nState = 0 ;
	IniDataGet ( "ini/common.ini", "OpenAssist", "State", nState, false ) ;
	m_nOpenAssist = nState ;

	return TRUE;
}

BOOL CDlgLogin::GetServerUrl ( std::vector<std::string>& setUrl )
{
	char szFile[] = "ini/GameSetUp.ini" ;
	char szSection[] = "Serverdata" ;
	char szValue[512] = "" ;
	char szKey[512] = "" ;
	strcpy ( szKey, "Fromweb" ) ;
	if ( !IniStrGet ( szFile, szSection, szKey, szValue, false ) )
		return FALSE ;
	if ( atoi ( szValue ) == 0 )
		return FALSE ;
	strcpy ( szKey, "UrlNum" ) ;
	if ( !IniStrGet ( szFile, szSection, szKey, szValue, false ) )
		return FALSE ;
	int nAmount = atoi ( szValue ) ;
	for ( int i = 0 ; i < nAmount ; i++ )
	{
		sprintf ( szKey, "Url%d", i + 1 ) ;
		if ( !IniStrGet ( szFile, szSection, szKey, szValue, false ) )
			break ;
		std::string strUrl ( szValue ) ;
		setUrl.push_back ( strUrl ) ;
	}
	return TRUE ;
}

BOOL CDlgLogin::DownloadServer ()
{
	CHttpDownload objDownload ;
	m_nOnlineAmount = 0 ;
	std::vector<std::string> setUrl ;
	if ( !this->GetServerUrl ( setUrl ) )
		return FALSE ;
	if ( setUrl.size () == 0 )
		return FALSE ;
	WSADATA wsaData ;
	if ( ::WSAStartup ( 0x101, &wsaData ) )
		return FALSE ;
	int bDownload = objDownload.Download ( setUrl ) ;
	if ( !bDownload )
	{
		::WSACleanup () ;
		return FALSE ;
	}
	::WSACleanup () ;
	if ( objDownload.m_pBuf && objDownload.m_nSize )
	{
		CStdioFile file ( g_pszServerWeb, 0x5001 ) ;
		file.Write ( objDownload.m_pBuf, objDownload.m_nSize ) ;
		file.Close () ;
		return TRUE ;
	}
	return FALSE ;
}

BOOL CDlgLogin::LoginGame()
{
	this->TickRandKey () ;
	CMsg1091 msg ;
	char szRes[32] = "" ;
	msg.Create ( 5, "", szRes, "", "" ) ;
	this->TickRandKey () ;
	if ( m_bLogin == TRUE )
		return TRUE ;

	this->TickRandKey () ;
	if ( this->IsWindowVisible () )
		this->ShowWindow ( SW_HIDE ) ;
	this->TickRandKey () ;
	this->TickRandKey () ;
	DWORD dwNow = ::TimeGet () ;
	this->SetRandKey ( this->GetRandKey () ) ;
	if ( m_dwLoginDelay + m_dwLoginTime > dwNow )
	{
		g_uStatus = _STATUS_LOGIN ;
		m_nRandKey = 0 ;
		this->ShowWindow ( SW_HIDE ) ;
		return FALSE ;
	}
	m_nRandKey = 0 ;
	m_dwLoginTime = ::TimeGet () ;
	this->SetRandKey ( this->GetRandKey () ) ;
	m_bLogin = true ;
	m_nRandKey = 0 ;
	CEncryptString strPsw ;
	strPsw.SetString ( "" ) ;
	this->SetRandKey ( this->GetRandKey () ) ;
	char szPsw[32] = "" ;
	m_nRandKey = 0 ;
#pragma push_macro("new")
#undef new
	CRc5_321216* pRc5 = new (std::nothrow) CRc5_321216 ;
#pragma pop_macro("new")
	if ( pRc5 )
	{
		this->TickRandKey () ;
		this->SetRandKey ( this->GetRandKey () ) ;
		pRc5->Rc5InitKey ( RC5PASSWORD_KEY ) ;
		strPsw.GetRc5String ( pRc5, szPsw, 32 ) ;
		m_nRandKey = 0 ;
		delete pRc5 ;
	}
	this->TickRandKey () ;
	CGameLogin objLogin ;
	int nRet = objLogin.ConnectServer ( m_szServerIp ) ;
	this->TickRandKey () ;
	if ( nRet == 0 )
		g_uStatus = _STATUS_ACCOUNT ;
	return FALSE ;
}

BOOL CDlgLogin::SendLogin ()
{
	this->TickRandKey () ;
	this->SetRandKey ( this->GetRandKey () ) ;
	int n91U = ::GetPrivateProfileInt ( "AccountServer", "91U", 1, "ini/GameSetup.Ini" ) ;
	char szAccount[256] = "" ;
	m_nRandKey = 0 ;
	this->SetRandKey ( this->GetRandKey () ) ;
	m_strAccount.GetString ( szAccount, 256 ) ;
	m_nRandKey = 0 ;
	this->SetRandKey ( this->GetRandKey () ) ;
	CString strAccount ( szAccount ) ;
	m_nRandKey = 0 ;
	this->SetRandKey ( this->GetRandKey () ) ;
	int nOemFunc = 0 ;
	IniDataGet ( "ini/oem.dat", "OemFunc", "Type", nOemFunc, false ) ;
	if ( ( BYTE ) nOemFunc & 1 )
		strAccount.MakeLower () ;
	m_nRandKey = 0 ;
	this->SetRandKey ( this->GetRandKey () ) ;
	m_strAccount.SetString ( strAccount.GetBuffer ( 0 ) ) ;
	m_nRandKey = 0 ;
	CGameLogin objLogin ;
	this->TickRandKey () ;
	if ( n91U )
		objLogin.GameLoginServerEx ( 5, &m_strAccount, &m_strPassword, m_szServerName ) ;
	else
		objLogin.GameLoginServer ( &m_strAccount, &m_strPassword, m_szServerName ) ;
	this->SetRandKey ( this->GetRandKey () ) ;

	extern CHAR g_szServerName[256];
	strcpy ( g_szServerName, m_szServerName ) ;
	m_nRandKey = 0 ;
	this->SetRandKey ( this->GetRandKey () ) ;
	((CMyShellApp*) AfxGetApp ())->m_nLastGroup = m_nCurGroup ;
	m_nRandKey = 0 ;
	this->SetRandKey ( this->GetRandKey () ) ;
	((CMyShellApp*) AfxGetApp ())->m_nLastServer = m_nCurServer ;
	m_nRandKey = 0 ;
	this->SetRandKey ( this->GetRandKey () ) ;
	m_strLastAccount.SetString ( szAccount ) ;
	m_nRandKey = 0 ;
	return TRUE ;
}

LRESULT CDlgLogin::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_SHOWWINDOW )
	{
		m_bShow = wParam ;
		if ( wParam )
		{
			int nType = 0 ;
			int nLength = 15 ;
			this->SetRandKey ( this->GetRandKey () ) ;
			m_bFullTip = 0 ;
			m_dwPassVarKey = 0 ;
			IniDataGet ( "ini/oem.dat", "AccountSetup", "Type", nType, false ) ;
			if ( nType != 0 )
				nLength = 31 ;
			m_nRandKey = 0 ;
			m_GameInputStr.Init ( AfxGetInstanceHandle (), AfxGetMainWnd ()->m_hWnd, nLength ) ;
			m_GameInputStr.m_bEncode = m_bEncode ;
			if ( m_pFlash == NULL )
				this->ResetLogin () ;
			this->SetRandKey ( this->GetRandKey () ) ;
			char szAccount[256] = "" ;
			const char* pszAccount = m_strAccount.GetString ( szAccount, 256 ) ;
			if ( pszAccount )
				strcpy ( m_GameInputStr.m_szStr, pszAccount ) ;
			if ( m_pFlash )
				m_pFlash->SetVariable ( "VAR_MUSICSWITCH", "1" ) ;
			::SetTimer ( m_hWnd, 100, 20, NULL ) ;
			CDlgLogin::SetFocus () ;
			m_nRandKey = 0 ;
		}
		else
		{
			m_GameInputStr.Destroy () ;
			if ( m_pFlash )
				m_pFlash->SetVariable ( "VAR_MUSICSWITCH", "0" ) ;
			::KillTimer ( m_hWnd, 100 ) ;
		}
	}

	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgLogin::GetOnlineStatus()
{
	if ( m_strStatusUrl.GetLength () == 0 )
		return false ;
	m_setOnlineStatus.clear () ;
	CHttpDownload objDownload ;
	m_nOnlineAmount = 0 ;
	std::vector<std::string> setUrl ;
	setUrl.push_back ( std::string ( ( LPCTSTR ) m_strStatusUrl ) ) ;
	WSADATA wsaData ;
	if ( ::WSAStartup ( 0x101, &wsaData ) )
		return false ;
	int bFetched = objDownload.Download ( setUrl ) ;
	if ( !bFetched )
	{
		::WSACleanup () ;
		return false ;
	}
	::WSACleanup () ;
	const char* pData = objDownload.m_pBuf ;
	int nSize = objDownload.m_nSize ;
	if ( pData && nSize )
	{
		struct ONLINESTATUSFRAME
		{
			ONLINESTATUSINFO	info ;
			CDlgLogin*			pThis ;
		} frame ;
		frame.pThis = this ;
		char szLine[1024] ;
		int n = 0 ;
		for ( int i = 0 ; i < nSize ; i++ )
		{
			char c = pData[i] ;
			if ( c == 0 || c == '\n' )
			{
				szLine[n] = 0 ;
				if ( 4 == sscanf ( szLine, "%s %s %s %s", frame.info.szServerName, frame.info.szOnline, frame.info.szData50, frame.info.szData60 ) )
				{
					frame.pThis->m_nOnlineAmount += atoi ( frame.info.szOnline ) ;
					frame.pThis->m_setOnlineStatus.push_back ( frame.info ) ;
				}
				n = 0 ;
			}
			else if ( c == '\r' )
				;
			else if ( c == '_' )
				szLine[n++] = ' ' ;
			else
				szLine[n++] = c ;
		}
	}
	return true ;
}

void CDlgLogin::ProcessInput()
{
	if ( m_pFlash == NULL )
		return ;
	if ( !m_bShow )
		return ;
	if ( CWnd::FromHandle ( ::GetFocus () ) == NULL )
		return ;

	if ( atoi ( m_pFlash->GetVariable ( "VAR_FOCUS" ) ) == 1 )
	{
		char szOld[256] = "" ;
		this->GetPassVarName ( szOld ) ;
		memset ( szOld, 0, sizeof ( szOld ) ) ;
		m_strAccount.GetString ( szOld, 256 ) ;
		m_GameInputStr.SetStr ( m_strAccount, NULL ) ;
		int nLength = m_strAccount.GetLength () ;
		CDlgLogin::ClampSelect ( m_nSelBegin, nLength ) ;
		CDlgLogin::ClampSelect ( m_nSelEnd, nLength ) ;
		m_nInputResult = m_GameInputStr.Process ( m_nSelBegin, m_nSelEnd, 0 ) ;
		if ( m_bGivenAccount == 0 && m_nInputResult == 1 )
		{
			m_strAccount.Copy ( m_GameInputStr.GetText () ) ;
			char szNew[256] = "" ;
			m_strAccount.GetString ( szNew, 256 ) ;
			if ( strcmp ( szOld, szNew ) != 0 )
			{
				m_strPassword.SetString ( "" ) ;
				char szName[256] = "" ;
				const char* pszName = this->GetPassVarName ( szName ) ;
				this->SetVariable ( pszName, "" ) ;
			}
			this->SetVariable ( "VAR_LOGINUSER", szNew ) ;
			nLength = strlen ( szNew ) ;
			CDlgLogin::ClampSelect ( m_nSelBegin, nLength ) ;
			CDlgLogin::ClampSelect ( m_nSelEnd, nLength ) ;
			char szBegin[32] ;
			sprintf ( szBegin, "%d", m_nSelBegin ) ;
			this->SetVariable ( "VAR_STARTTOFLASH", szBegin ) ;
			char szEnd[32] ;
			sprintf ( szEnd, "%d", m_nSelEnd ) ;
			this->SetVariable ( "VAR_ENDTOFLASH", szEnd ) ;
		}
		if ( m_GameInputStr.m_objGameInput.TestKey ( GI_ENTER ) || m_GameInputStr.m_objGameInput.TestKey ( GI_NUMENTER ) )
			this->SetVariable ( "VAR_SETKEYDOWN", "1" ) ;
		else if ( m_GameInputStr.m_objGameInput.TestKey ( GI_ESCAPE ) )
			this->SetVariable ( "VAR_SETKEYDOWN", "0" ) ;
		else if ( m_GameInputStr.m_objGameInput.TestKey ( GI_TABLE ) )
		{
			m_nSelBegin = 0 ;
			m_nSelEnd = m_strPassword.GetLength () ;
			this->SetVariable ( "VAR_FOCUSTOFLASH", "2" ) ;
		}
		return ;
	}
	else if ( atoi ( m_pFlash->GetVariable ( "VAR_FOCUS" ) ) == 2 )
	{
		this->TickRandKey () ;
		this->ProcessPassword () ;
		return ;
	}
	else
	{
		char szBuf[256] = "" ;
		this->GetPassVarName ( szBuf ) ;
		memset ( szBuf, 0, sizeof ( szBuf ) ) ;
		int nSelBegin = 0, nSelEnd = 0 ;
		m_GameInputStr.Process ( nSelBegin, nSelEnd, 0 ) ;
		if ( m_GameInputStr.m_objGameInput.TestKey ( GI_ENTER ) || m_GameInputStr.m_objGameInput.TestKey ( GI_NUMENTER ) )
			this->SetVariable ( "VAR_SETKEYDOWN", "1" ) ;
		if ( m_GameInputStr.m_objGameInput.TestKey ( GI_ESCAPE ) )
			this->SetVariable ( "VAR_SETKEYDOWN", "0" ) ;
	}
}

void CDlgLogin::LoadServer(const char* pszFile)
{
	if ( pszFile == NULL )
		return ;
	this->ClearServer () ;
	m_strServerFile = pszFile ;

	char szFile[260] = "" ;
	strcpy ( szFile, pszFile ) ;

	int nGroupAmount = ::GetPrivateProfileInt ( "Header", "GroupAmount", 0, szFile ) ;
	if ( nGroupAmount <= 0 )
	{
		this->MessageBox ( GameDataSetQuery()->GetStr ( 10012 ),
						   GameDataSetQuery()->GetStr ( 10017 ),
						   MB_OK|MB_ICONERROR ) ;
		return ;
	}
	for ( int i = 1 ; i - 1 < nGroupAmount ; i++ )
	{
		LOGINGROUPINFO infoGroup ;
		infoGroup.nIndex = i ;
		char szGroup[64] ;
		sprintf ( szGroup, "Group%d", i ) ;
		::GetPrivateProfileString ( "Header", szGroup, "", infoGroup.szName, 64, szFile ) ;
		int nServerAmount = ::GetPrivateProfileInt ( szGroup, "ServerAmount", 0, szFile ) ;
		for ( int j = 1 ; j - 1 < nServerAmount ; j++ )
		{
			LOGINSERVERINFO infoServer ;
			infoServer.nIndex = j ;
			char szKey[64] ;
			sprintf ( szKey, "Server%d", j ) ;
			::GetPrivateProfileString ( szGroup, szKey, "", infoServer.szName, 64, szFile ) ;
			sprintf ( szKey, "Ip%d", j ) ;
			::GetPrivateProfileString ( szGroup, szKey, "", infoServer.szIp, 32, szFile ) ;
			sprintf ( szKey, "ServerName%d", j ) ;
			::GetPrivateProfileString ( szGroup, szKey, "", infoServer.szServerName, 64, szFile ) ;
			infoGroup.setServer.push_back ( infoServer ) ;
		}
		m_setGroup.push_back ( infoGroup ) ;
	}
}

void CDlgLogin::LoadServerEx ( const char* pszFile )
{
	if ( pszFile == NULL )
		return ;
	this->ClearServer () ;
	m_strServerFile = pszFile ;
	FILE* fp = fopen ( pszFile, "rb" ) ;
	IF_NOT ( fp )
		return ;
	int nGroupAmount = 0 ;
	fread ( &nGroupAmount, 4, 1, fp ) ;
	char szKey[256] = "■吃汉堡减肥■" ;
	int nLength = 0 ;
	for ( int i = 1 ; i <= nGroupAmount ; i++ )
	{
		LOGINGROUPINFO infoGroup ;
		fread ( &infoGroup.nIndex, 4, 1, fp ) ;
		fread ( &nLength, 4, 1, fp ) ;
		fread ( infoGroup.szName, 1, nLength, fp ) ;
		CDlgLogin::XorText ( infoGroup.szName, nLength, szKey ) ;
		infoGroup.szName[nLength] = 0 ;
		int nServerAmount = 0 ;
		fread ( &nServerAmount, 4, 1, fp ) ;
		for ( int j = 1 ; j <= nServerAmount ; j++ )
		{
			LOGINSERVERINFO infoServer ;
			fread ( &infoServer.nIndex, 4, 1, fp ) ;
			fread ( &nLength, 4, 1, fp ) ;
			fread ( infoServer.szName, 1, nLength, fp ) ;
			CDlgLogin::XorText ( infoServer.szName, nLength, szKey ) ;
			infoServer.szName[nLength] = 0 ;
			fread ( &nLength, 4, 1, fp ) ;
			fread ( infoServer.szServerName, 1, nLength, fp ) ;
			CDlgLogin::XorText ( infoServer.szServerName, nLength, szKey ) ;
			infoServer.szServerName[nLength] = 0 ;
			fread ( &nLength, 4, 1, fp ) ;
			fread ( infoServer.szIp, 1, nLength, fp ) ;
			CDlgLogin::XorText ( infoServer.szIp, nLength, szKey ) ;
			infoServer.szIp[nLength] = 0 ;
			infoGroup.setServer.push_back ( infoServer ) ;
		}
		m_setGroup.push_back ( infoGroup ) ;
	}
	fclose ( fp ) ;
}

bool CDlgLogin::GetGroupName ( int nGroup, char* pszName )
{
	int nAmount = m_setGroup.size () ;
	for ( int i = 0 ; i < nAmount ; i++ )
	{
		if ( m_setGroup[i].nIndex != nGroup )
			continue ;
		int nLength = strlen ( m_setGroup[i].szName ) ;
		if ( ( DWORD ) nLength < 64 )
		{
			strncpy ( pszName, m_setGroup[i].szName, nLength ) ;
			pszName[nLength] = 0 ;
			return true ;
		}
	}
	return false ;
}

bool CDlgLogin::GetServerName ( int nGroup, int nServer, char* pszName )
{
	int nAmount = m_setGroup.size () ;
	for ( int i = 0 ; i < nAmount ; i++ )
	{
		if ( m_setGroup[i].nIndex != nGroup )
			continue ;
		int nServerAmount = m_setGroup[i].setServer.size () ;
		for ( int j = 0 ; j < nServerAmount ; j++ )
		{
			if ( m_setGroup[i].setServer[j].nIndex != nServer )
				continue ;
			int nLength = strlen ( m_setGroup[i].setServer[j].szName ) ;
			if ( ( DWORD ) nLength < 64 )
			{
				strncpy ( pszName, m_setGroup[i].setServer[j].szName, nLength ) ;
				pszName[nLength] = 0 ;
				return true ;
			}
		}
	}
	return false ;
}

bool CDlgLogin::GetServerLoginName ( int nGroup, int nServer, char* pszName )
{
	int nAmount = m_setGroup.size () ;
	for ( int i = 0 ; i < nAmount ; i++ )
	{
		if ( m_setGroup[i].nIndex != nGroup )
			continue ;
		int nServerAmount = m_setGroup[i].setServer.size () ;
		for ( int j = 0 ; j < nServerAmount ; j++ )
		{
			if ( m_setGroup[i].setServer[j].nIndex != nServer )
				continue ;
			int nLength = strlen ( m_setGroup[i].setServer[j].szServerName ) ;
			if ( ( DWORD ) nLength < 64 )
			{
				strncpy ( pszName, m_setGroup[i].setServer[j].szServerName, nLength ) ;
				pszName[nLength] = 0 ;
				return true ;
			}
		}
	}
	return false ;
}

bool CDlgLogin::GetServerIp ( int nGroup, int nServer, char* pszIp )
{
	int nAmount = m_setGroup.size () ;
	for ( int i = 0 ; i < nAmount ; i++ )
	{
		if ( m_setGroup[i].nIndex != nGroup )
			continue ;
		int nServerAmount = m_setGroup[i].setServer.size () ;
		for ( int j = 0 ; j < nServerAmount ; j++ )
		{
			if ( m_setGroup[i].setServer[j].nIndex != nServer )
				continue ;
			int nLength = strlen ( m_setGroup[i].setServer[j].szIp ) ;
			if ( ( DWORD ) nLength < 64 )
			{
				strncpy ( pszIp, m_setGroup[i].setServer[j].szIp, nLength ) ;
				pszIp[nLength] = 0 ;
				return true ;
			}
		}
	}
	return false ;
}

void CDlgLogin::ClearServer()
{
	int nAmount = m_setGroup.size () ;
	for ( int i = 0 ; i < nAmount ; i++ )
		m_setGroup[i].setServer.clear () ;
	m_setGroup.clear () ;
}

void CDlgLogin::OnDestroy()
{
	if ( m_pFlash )
		delete m_pFlash ;
	m_pFlash = NULL ;
	CDialog::OnDestroy();

	m_setOnlineStatus.clear () ;
	this->ClearServer () ;
	if ( m_pBuf11F0 )
		delete [] m_pBuf11F0 ;
	m_pBuf11F0 = NULL ;
	if ( g_pEncryptRc5 )
		delete g_pEncryptRc5 ;
	g_pEncryptRc5 = NULL ;
}

void CDlgLogin::SetServerStatus()
{
	m_setOnlineStatus.clear () ;
	this->GetOnlineStatus () ;

	int nGroupAmount = m_setGroup.size () ;
	for ( int i = 0 ; i < nGroupAmount ; i++ )
	{
		LOGINGROUPINFO infoGroup = m_setGroup[i] ;
		char szStatus[1024] = "" ;
		CDlgLogin::FormatServerStatus ( szStatus, i + 1, infoGroup, m_setOnlineStatus ) ;
		this->SetVariable ( "VAR_SERVERSTATUS", szStatus ) ;
	}
}

void CDlgLogin::InitLogin()
{
	if ( m_pFlash )
		return ;

	this->MoveWindow ( 0, 0, 1024, 768, TRUE ) ;
#pragma push_macro("new")
#undef new
	m_pFlash = new (std::nothrow) CFlashStandIn ;
#pragma pop_macro("new")
	CRect rect ;
	this->GetDlgRect ( rect ) ;
	m_pFlash->Create ( this, 1869, rect ) ;
	m_pFlash->MoveWindow ( 0, 0, 1024, 768, TRUE ) ;
	char szDir[256] = "" ;
	::GetCurrentDirectory ( 256, szDir ) ;
	char szMovie[MAX_PATH] ;
	sprintf ( szMovie, "%s%s", szDir, "/data/main/login.dat" ) ;
	m_pFlash->SetMovie ( szMovie ) ;
	m_pFlash->Play () ;
	CString strDir ( szDir ) ;
	strDir.Replace ( "\\", "/" ) ;
	this->SetVariable ( "VAR_MAINPATH", strDir ) ;

	m_dwLoginDelay = ::GetPrivateProfileInt ( "LoginServer", "LoginDelay", 10000, "ini/GameSetup.Ini" ) ;

	char* pszRecord = new char[0x800] ;
	memset ( pszRecord, 0, 0x800 ) ;
	if ( m_bGivenAccount == 0 && ::GetPrivateProfileString ( "Account", "AccountRecord", "", pszRecord, 0x800, "ini/GameSetup.Ini" ) )
	{
		BOOL bPlain = FALSE ;
		if ( strchr ( pszRecord, '|' ) )
			bPlain = TRUE ;
		else
		{
			CDlgLogin::CipherAccount ( pszRecord, 0x800, FALSE ) ;
			int nLength = strlen ( pszRecord ) ;
			if ( nLength > 0 )
			{
				int nCheck = strlen ( pszRecord ) > 32 ? 32 : strlen ( pszRecord ) ;
				BOOL bBar = FALSE ;
				int i ;
				for ( i = 0 ; i < nCheck ; i++ )
				{
					if ( pszRecord[i] == '|' )
						bBar = TRUE ;
					if ( ( BYTE ) pszRecord[i] >= 0x80 )
						break ;
				}
				if ( i != nCheck || !bBar || pszRecord[nLength - 1] != '|' )
				{
					pszRecord[0] = 0 ;
					::WritePrivateProfileString ( "Account", "AccountRecord", pszRecord, "ini/GameSetup.Ini" ) ;
				}
			}
		}
		int nLength = strlen ( pszRecord ) ;
		if ( nLength > 0 && pszRecord[nLength - 1] == '|' )
			pszRecord[nLength - 1] = 0 ;
		this->SetVariable ( "VAR_SETRECACCOUNT", pszRecord ) ;
		if ( bPlain )
		{
			char* pszCipher = new char[0x800] ;
			memset ( pszCipher, 0, 0x800 ) ;
			strcpy ( pszCipher, pszRecord ) ;
			strcat ( pszCipher, "|" ) ;
			CDlgLogin::CipherAccount ( pszCipher, 0x800, TRUE ) ;
			::WritePrivateProfileString ( "Account", "AccountRecord", pszCipher, "ini/GameSetup.Ini" ) ;
			delete [] pszCipher ;
		}
		m_setAccount.clear () ;
		char* pszHead = pszRecord ;
		char* pszFind = strchr ( pszHead, '|' ) ;
		while ( pszFind )
		{
			*pszFind = 0 ;
			std::string strAccount ( pszHead ) ;
			m_setAccount.push_back ( strAccount ) ;
			pszHead = pszFind + 1 ;
			pszFind = strchr ( pszHead, '|' ) ;
		}
		if ( pszHead && *pszHead )
		{
			std::string strAccount ( pszHead ) ;
			m_setAccount.push_back ( strAccount ) ;
		}
		if ( ( int ) m_setAccount.size () > 0 )
			m_strAccount.SetString ( m_setAccount[m_setAccount.size () - 1].c_str () ) ;
		else
			m_strAccount.SetString ( "" ) ;
		char szText[256] = "" ;
		this->SetVariable ( "VAR_LOGINUSER", m_strAccount.GetString ( szText, 256 ) ) ;
		this->SetVariable ( this->GetPassVarName ( szText ), "" ) ;
	}
	else
	{
		this->SetVariable ( "VAR_LOGINUSER", "" ) ;
		char szText[256] = "" ;
		this->SetVariable ( this->GetPassVarName ( szText ), "" ) ;
	}
	delete [] pszRecord ;
	this->SetVersion () ;
	if ( m_setGroup.size () > 0 )
		this->SetServerList () ;
}

void CDlgLogin::SetVersion ()
{
	char szVersion[256] = "" ;
	FILE* fp = fopen ( "version.dat", "r" ) ;
	if ( fp )
	{
		fread ( szVersion, 1, 256, fp ) ;
		fclose ( fp ) ;
	}
	this->SetVariable ( "VAR_VERSION", szVersion ) ;
}

void CDlgLogin::SetServerList ()
{
	CString strArea ( "" ) ;
	int nGroupAmount = m_setGroup.size () ;
	strArea.Format ( "%d#", nGroupAmount ) ;
	int i ;
	for ( i = 0 ; i < nGroupAmount ; i++ )
	{
		char szName[64] = "" ;
		this->GetGroupName ( m_setGroup[i].nIndex, szName ) ;
		strArea += szName ;
		strArea += "|" ;
	}
	this->SetVariable ( "VAR_SERVER_AREA", strArea.GetBuffer ( strArea.GetLength () - 1 ) ) ;
	CString strServer ( "" ) ;
	for ( i = 0 ; i < nGroupAmount ; i++ )
	{
		strServer = "" ;
		int nServerAmount = m_setGroup[i].setServer.size () ;
		strServer.Format ( "%d#", nServerAmount ) ;
		for ( int j = 0 ; j < nServerAmount ; j++ )
		{
			char szName[64] = "" ;
			this->GetServerLoginName ( m_setGroup[i].nIndex, m_setGroup[i].setServer[j].nIndex, szName ) ;
			strServer += szName ;
			strServer += "|" ;
		}
		this->SetVariable ( "VAR_SERVER_NAME", strServer.GetBuffer ( strServer.GetLength () - 1 ) ) ;
	}
}

void CDlgLogin::DestroyFlash()
{
	if ( m_pFlash )
		m_setAccount.clear () ;
	if ( m_pFlash )
		delete m_pFlash ;
	m_pFlash = NULL ;
}

BOOL CDlgLogin::PreTranslateMessage(MSG* pMsg)
{
	if ( pMsg->message == WM_RBUTTONDOWN )
		return true ;
	if ( pMsg->message == WM_CHAR )
		return true ;

	return CMyDialog::PreTranslateMessage(pMsg);
}

BOOL CDlgLogin::ResetLogin()
{
	if ( m_pFlash )
	{
		delete m_pFlash ;
		m_pFlash = NULL ;
	}
	char szAccount[64] = "" ;
	char szPassword[256] = "" ;
	char szServer[64] = "" ;
	char szCmd[64] ;
	int nAmount = sscanf ( AfxGetApp ()->m_lpCmdLine, "%s %s %s %s", szCmd, szAccount, szPassword, szServer ) ;
	if ( nAmount >= 3 )
		m_bGivenAccount = 1 ;
	this->InitLogin () ;
	this->SetServerStatus () ;

	if ( nAmount >= 3 )
	{
		int nType = 0 ;
		IniDataGet ( "ini/oem.dat", "AccountSetup", "Type", nType, false ) ;
		if ( nType == 0 )
		{
			for ( DWORD i = 0 ; i < strlen ( szPassword ) ; i++ )
			{
				unsigned char ucKey = m_GameInputStr.Char2Key ( szPassword[i] ) ;
				m_GameInputStr.ResetKey ( szAccount ) ;
				szPassword[i] = m_GameInputStr.Key2CharT<0> ( szAccount, ucKey, 0 ) ;
			}
		}
		m_strGivenAccount = szAccount ;
		m_strGivenPassword = szPassword ;
		m_strAccount.SetString ( szAccount ) ;
		m_strPassword.SetString ( szPassword ) ;
		if ( nAmount == 4 )
		{
			strcpy ( m_szServerName, szServer ) ;
			BOOL bFound = FALSE ;
			if ( g_bCmdServer )
			{
				for ( DWORD i = 0 ; i < m_setGroup.size () ; i++ )
				{
					DWORD j = 0 ;
					for ( ; j < m_setGroup[i].setServer.size () ; j++ )
					{
						if ( strcmp ( m_szServerName, m_setGroup[i].setServer[j].szName ) == 0 )
						{
							m_nCurGroup = i + 1 ;
							m_nCurServer = j + 1 ;
							bFound = TRUE ;
							break ;
						}
					}
					if ( j < m_setGroup[i].setServer.size () )
						break ;
				}
				if ( bFound )
				{
					this->GetGroupName ( m_nCurGroup, m_szGroupName ) ;
					this->GetServerIp ( m_nCurGroup, m_nCurServer, m_szServerIp ) ;
					char szText[256] = "" ;
					sprintf ( szText, "%d_%d", m_nCurGroup, m_nCurServer ) ;
					this->SetVariable ( "VAR_LASTLOGIN", szText ) ;
					this->SetVariable ( "VAR_LOGINUSER", m_strAccount.GetString ( szText, 256 ) ) ;
					this->SetVariable ( this->GetPassVarName ( szText ), g_pszPasswordMask ) ;
					::SetTimer ( m_hWnd, 101, 2000, NULL ) ;
					g_bCmdServer = FALSE ;
					return TRUE ;
				}
			}
		}
	}

	if ( m_nCurGroup && m_nCurServer )
	{
		char szText[256] = "" ;
		sprintf ( szText, "%d_%d", m_nCurGroup, m_nCurServer ) ;
		this->SetVariable ( "VAR_LASTLOGIN", szText ) ;
		if ( m_bGivenAccount )
		{
			m_strAccount.SetString ( m_strGivenAccount ) ;
			int nId = 0 ;
			IniDataGet ( "ini/oem.dat", "Oem", "Id", nId, false ) ;
			if ( nId == 1009 )
				this->SetVariable ( "VAR_LOGINUSER", g_pszPasswordMask ) ;
			else
				this->SetVariable ( "VAR_LOGINUSER", m_strAccount.GetString ( szText, 256 ) ) ;
			m_strPassword.SetString ( m_strGivenPassword ) ;
			this->SetVariable ( this->GetPassVarName ( szText ), g_pszPasswordMask ) ;
		}
		else
		{
			m_strAccount.SetString ( m_strLastAccount.GetString ( szText, 256 ) ) ;
			this->SetVariable ( "VAR_LOGINUSER", m_strAccount.GetString ( szText, 256 ) ) ;
			m_strPassword.SetString ( "" ) ;
			this->SetVariable ( this->GetPassVarName ( szText ), "" ) ;
		}
	}
	return true ;
}

void CDlgLogin::EnterGame ()
{
	this->TickRandKey () ;
	if ( g_uStatus == _STATUS_NONE )
	{
		this->TickRandKey () ;
		if ( ( int ) m_strAccount.GetLength () <= 0 )
		{
			this->MessageBox ( GameDataSetQuery()->GetStr ( 10013 ),
							   GameDataSetQuery()->GetStr ( 10017 ),
							   MB_OK|MB_ICONERROR ) ;
			return ;
		}
		this->TickRandKey () ;
		if ( ( int ) m_strPassword.GetLength () <= 0 )
		{
			this->MessageBox ( GameDataSetQuery()->GetStr ( 10014 ),
							   GameDataSetQuery()->GetStr ( 10017 ),
							   MB_OK|MB_ICONERROR ) ;
			return ;
		}
		this->SetRandKey ( this->GetRandKey () ) ;
		if ( m_dwLoginTime + m_dwLoginDelay < ::TimeGet () )
			m_dwLoginTime = ::TimeGet () + ( 1000 - m_dwLoginDelay ) ;
		m_nRandKey = 0 ;
		g_objEntrance.ClearMsg () ;
		g_uStatus = _STATUS_LOGIN ;
		this->ShowWindow ( SW_HIDE ) ;
		this->TickRandKey () ;
	}
}

char* CDlgLogin::GetPassVarName ( char* pszName )
{
	if ( pszName == NULL )
		return NULL ;
	BYTE k = ( BYTE ) ( ( m_dwPassVarKey + 0x7D8 ) * m_dwPassVarKey ) ;
	pszName[13] = 0 ;
	pszName[2] = ( char ) ( k + 'R' ) ;
	pszName[0] = ( char ) ( k + 'V' ) ;
	pszName[3] = ( char ) ( k + '_' ) ;
	pszName[4] = ( char ) ( k + 'L' ) ;
	pszName[5] = ( char ) ( k + 'O' ) ;
	pszName[1] = ( char ) ( k + 'A' ) ;
	pszName[6] = ( char ) ( k + 'G' ) ;
	pszName[10] = ( char ) ( k + 'A' ) ;
	pszName[7] = ( char ) ( k + 'I' ) ;
	pszName[8] = ( char ) ( k + 'N' ) ;
	pszName[9] = ( char ) ( k + 'P' ) ;
	pszName[11] = ( char ) ( k + 'S' ) ;
	pszName[12] = ( char ) ( k + 'S' ) ;
	return pszName ;
}

void CDlgLogin::RecordAccountCmd ( char* pszAccount )
{
	if ( strcmp ( pszAccount, "" ) == 0 )
		return ;
	CDlgLogin::RecordAccount ( m_setAccount, pszAccount ) ;
	char* pszRecord = new char[0x800] ;
	memset ( pszRecord, 0, 0x800 ) ;
	int nAmount = CDlgLogin::JoinAccount ( m_setAccount, pszRecord ) ;
	this->SetVariable ( "VAR_SETRECACCOUNT", pszRecord ) ;
	this->SetVariable ( "VAR_LOGINUSER", m_setAccount[nAmount - 1].c_str () ) ;
	strcat ( pszRecord, "|" ) ;
	CDlgLogin::CipherAccount ( pszRecord, 0x800, TRUE ) ;
	::WritePrivateProfileString ( "Account", "AccountRecord", pszRecord, "ini/GameSetup.Ini" ) ;
	delete [] pszRecord ;
}

void CDlgLogin::ClearAccountCmd ( char* pszAccount )
{
	if ( strcmp ( pszAccount, "" ) == 0 )
		return ;
	if ( !CDlgLogin::RemoveAccount ( m_setAccount, pszAccount ) )
		return ;
	char* pszRecord = new char[0x800] ;
	memset ( pszRecord, 0, 0x800 ) ;
	int nAmount = CDlgLogin::JoinAccount ( m_setAccount, pszRecord ) ;
	this->SetVariable ( "VAR_SETRECACCOUNT", pszRecord ) ;
	if ( nAmount > 0 )
		m_strAccount.SetString ( m_setAccount[nAmount - 1].c_str () ) ;
	else
		m_strAccount.SetString ( "" ) ;
	this->SetVariable ( "VAR_LOGINUSER", pszAccount ) ;
	strcat ( pszRecord, "|" ) ;
	CDlgLogin::CipherAccount ( pszRecord, 0x800, TRUE ) ;
	::WritePrivateProfileString ( "Account", "AccountRecord", pszRecord, "ini/GameSetup.Ini" ) ;
	delete [] pszRecord ;
}

void CDlgLogin::TextSelect ()
{
	if ( m_pFlash )
	{
		this->TickRandKey () ;
		m_nSelBegin = atoi ( m_pFlash->GetVariable ( "VAR_STARTTOVC" ) ) ;
		this->SetRandKey ( this->GetRandKey () ) ;
		this->SetRandKey ( this->GetRandKey () ) ;
		m_nSelEnd = atoi ( m_pFlash->GetVariable ( "VAR_ENDTOVC" ) ) ;
		m_nRandKey = 0 ;
	}
}

void CDlgLogin::SelectServer ( LPCTSTR args )
{
	this->TickRandKey () ;
	m_nCurServer = atoi ( args ) ;
	this->GetGroupName ( m_nCurGroup, m_szGroupName ) ;
	this->GetServerIp ( m_nCurGroup, m_nCurServer, m_szServerIp ) ;
	this->GetServerName ( m_nCurGroup, m_nCurServer, m_szServerName ) ;
	this->SetRandKey ( this->GetRandKey () ) ;
	char szAccount[256] ;
	m_strAccount.GetString ( szAccount, 256 ) ;
	m_nRandKey = 0 ;
	if ( m_bGivenAccount )
	{
		m_strAccount.SetString ( m_strGivenAccount ) ;
		int nId = 0 ;
		IniDataGet ( "ini/oem.dat", "Oem", "Id", nId, false ) ;
		if ( nId == 1009 )
			this->SetVariable ( "VAR_LOGINUSER", g_pszPasswordMask ) ;
		else
			this->SetVariable ( "VAR_LOGINUSER", szAccount ) ;
		m_strPassword.SetString ( m_strGivenPassword ) ;
		this->SetVariable ( this->GetPassVarName ( szAccount ), g_pszPasswordMask ) ;
	}
	else
	{
		this->SetVariable ( "VAR_LOGINUSER", szAccount ) ;
		this->SetVariable ( this->GetPassVarName ( szAccount ), "" ) ;
		m_strPassword.SetString ( "" ) ;
	}
	m_bFullTip = 1 ;
}

void CDlgLogin::ProcessPassword ()
{
	char szAccount[256] = "" ;
	this->SetRandKey ( this->GetRandKey () ) ;
	this->GetPassVarName ( szAccount ) ;
	memset ( szAccount, 0, sizeof ( szAccount ) ) ;
	m_strAccount.GetString ( szAccount, 256 ) ;
	if ( m_bGivenAccount == 0 && m_GameInputStr.SetStr ( m_strPassword, szAccount ) == 0 )
	{
		m_strPassword.SetString ( "" ) ;
		char szName[256] = "" ;
		this->SetVariable ( this->GetPassVarName ( szName ), "" ) ;
	}
	int nLength = m_strPassword.GetLength () ;
	CDlgLogin::ClampSelect ( m_nSelBegin, nLength ) ;
	CDlgLogin::ClampSelect ( m_nSelEnd, nLength ) ;
	m_nRandKey = 0 ;
	m_nInputResult = m_GameInputStr.Process ( m_nSelBegin, m_nSelEnd, 0 ) ;
	if ( m_bGivenAccount == 0 && m_nInputResult == 1 )
	{
		this->SetRandKey ( this->GetRandKey () ) ;
		m_strPassword.Copy ( m_GameInputStr.GetText () ) ;
		CEncryptString strPassword ;
		strPassword.Copy ( m_strPassword ) ;
		m_strPassword.SetString ( "" ) ;
		m_nRandKey = 0 ;
		this->SetPassStars ( strPassword.GetLength () ) ;
		m_strPassword.Copy ( strPassword ) ;
		this->SetPassStars ( m_strPassword.GetLength () ) ;
		nLength = m_strPassword.GetLength () ;
		CDlgLogin::ClampSelect ( m_nSelBegin, nLength ) ;
		CDlgLogin::ClampSelect ( m_nSelEnd, nLength ) ;
		char szBegin[32] ;
		sprintf ( szBegin, "%d", m_nSelBegin ) ;
		this->SetVariable ( "VAR_STARTTOFLASH", szBegin ) ;
		char szEnd[32] ;
		sprintf ( szEnd, "%d", m_nSelEnd ) ;
		this->SetVariable ( "VAR_ENDTOFLASH", szEnd ) ;
	}
	if ( m_GameInputStr.m_objGameInput.TestKey ( GI_ENTER ) || m_GameInputStr.m_objGameInput.TestKey ( GI_NUMENTER ) )
		this->SetVariable ( "VAR_SETKEYDOWN", "1" ) ;
	else if ( m_GameInputStr.m_objGameInput.TestKey ( GI_ESCAPE ) )
		this->SetVariable ( "VAR_SETKEYDOWN", "0" ) ;
	else if ( m_GameInputStr.m_objGameInput.TestKey ( GI_TABLE ) )
	{
		m_nSelBegin = 0 ;
		m_nSelEnd = m_strAccount.GetLength () ;
		this->SetVariable ( "VAR_FOCUSTOFLASH", "1" ) ;
	}
}

void CDlgLogin::OnTimer(UINT nIDEvent)
{
	if ( nIDEvent == 101 )
	{
		g_uStatus = _STATUS_LOGIN ;
		this->ShowWindow ( SW_HIDE ) ;
		::KillTimer ( m_hWnd, 101 ) ;
	}
	if ( s_bLoginTimer == TRUE )
	{
		CDialog::OnTimer(nIDEvent);
		return ;
	}
	s_bLoginTimer = TRUE ;
	if ( m_bShow )
	{
		this->SetRandKey ( this->GetRandKey () ) ;
		if ( m_dwPassVarKey > 0 )
			m_nRandKeyNext = m_strPassword.Random ( 200, false ) + 6 ;
		char szName[256] = "" ;
		m_nRandKey = 0 ;
		this->GetPassVarName ( szName ) ;
		memset ( szName, 0, sizeof ( szName ) ) ;
		m_GameInputStr.m_bRandKey = m_nRandKey ;
		this->ProcessInput () ;
		if ( m_bGivenAccount == 0 )
		{
			CEncryptString strPassword ;
			strPassword.Copy ( m_strPassword ) ;
			m_strPassword.SetString ( "" ) ;
			this->SetPassStars ( strPassword.GetLength () ) ;
			this->SetRandKey ( this->GetRandKey () ) ;
			m_strPassword.Copy ( strPassword ) ;
			m_nRandKey = 0 ;
			m_GameInputStr.m_bRandKey = 0 ;
		}
	}
	if ( m_bFullTip && m_nInputResult == 0x9999 )
	{
		char szMsg[256] = "" ;
		m_bFullTip = 0 ;
		m_nInputResult = 0 ;
		strcpy ( szMsg, GameDataSetQuery()->GetStr ( 110112 ) ) ;
		CMyShellApp::StringChange ( szMsg, 0 ) ;
		this->MessageBox ( szMsg, GameDataSetQuery()->GetStr ( 110100 ), MB_OK|MB_ICONWARNING ) ;
	}
	s_bLoginTimer = FALSE ;
	CDialog::OnTimer(nIDEvent);
}

void CDlgLogin::SetPassStars ( int nLength )
{
	if ( m_bGivenAccount )
		return ;
	char szStars[32] = "" ;
	char szName[256] = "" ;
	memset ( szStars, '*', nLength ) ;
	this->SetVariable ( this->GetPassVarName ( szName ), szStars ) ;
}

void CDlgLogin::SetVariable(LPCTSTR pszName, LPCTSTR pszValue)
{
	if ( m_pFlash )
		m_pFlash->SetVariable ( pszName, pszValue ) ;
}
