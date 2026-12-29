#include "stdafx.h"
#include "MyShell.h"
#include "LoginScreen.h"
#include "RoleRegistData.h"
#include "ND_Bitmap.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern BOOL BeginShow () ;
extern void EndShow () ;

static const char* s_pszServerStateIni = "ini\\ServerState.ini" ;
static const char* s_pszVersionDat = "version.dat" ;

static const char* s_pszPanelBk = "PublicBG02" ;
static const char* s_pszMsgBk = "PublicBG01" ;
static const char* s_pszTipBk = "PublicInfoBG02" ;
static const char* s_pszMenuBk = "PublicInfoBG03" ;
static const char* s_pszFieldBk = "PublicSashName" ;
static const char* s_pszSlot = "PublicPushBtn" ;
static const char* s_pszPushBtn = "PublicPushBtn" ;
static const char* s_pszConfirm = "PublicConfirm" ;
static const char* s_pszCancel = "PublicCancel" ;
static const char* s_pszExitBtn = "ExitLoginBtn" ;
static const char* s_pszPageL = "PublicBtnPageL" ;
static const char* s_pszPageR = "PublicBtnPageR" ;
static const char* s_pszMenuBtn = "PublicBtnPageD" ;
static const char* s_pszDeleteBtn = "PublicBtnClose" ;
static const char* s_pszBarTrack = "Progress600" ;
static IAni*	GetMovieArt ( int nArt ) ;
static BOOL	ShowMovieArt ( int nArt, int x, int y, int nAlpha, BOOL bTurned ) ;
static BOOL	ShowMovieArtStretched ( int nArt, const RECT& rect ) ;
static BOOL	ShowMovieArtPart ( IAni* pAni, const CLoginArtPart& part, int nAlpha ) ;
static int		GetSlotIndex ( int nCtrl ) ;

static const DWORD s_dwSlotColor = 0xFBDB5C ;
static const DWORD s_dwTitleColor = 0xFFFFFF ;
static const DWORD s_dwAccountColor = 0xB1FD88 ;
static const DWORD s_dwPasswordColor = 0xB1FD88 ;
static const DWORD s_dwMenuColor = 0xB1FD88 ;
static const DWORD s_dwPageColor = 0xFF9900 ;
static const DWORD s_dwMsgColor = 0xFF9900 ;
static const DWORD s_dwPop2Color = 0x8AFBD3 ;

CLoginScreen::CLoginScreen ( CFlashStandIn* pStandIn )
{
	m_pStandIn = pStandIn ;
	m_bVersion = false ;
	m_bStatus = false ;
	m_bBars = false ;
	for ( int i = 0; i < LGN_SERVER_SLOTS; i++ )
	{
		m_infoBar[i].bEnabled = false ;
		m_infoBar[i].bFill = false ;
		m_infoBar[i].dwColor = 0 ;
		m_infoBar[i].dWidth = 100 ;
		m_bServerOpen[i] = false ;
	}
	m_bStarted = false ;
	m_nPanel = LGN_PANEL_NONE ;
	m_nMsg = LGN_MSG_NONE ;
	m_nAreaID = 0 ;
	m_nSevID = 0 ;
	m_nLastGroup = -1 ;
	m_nLastServer = -1 ;
	m_nPage = 1 ;
	m_nWindowPop = 2 ;
	m_bMenuOpen = false ;
	m_nFlashFocus = 0 ;
	m_nVarFocus = 0 ;
	m_nSelectStart = 0 ;
	m_nSelBegin = 0 ;
	m_nSelEnd = 0 ;
	m_bMusic = false ;
	m_nPressed = LGN_CTRL_NONE ;
	m_bDragging = false ;
	m_nDragAnchor = 0 ;
	m_nHover = LGN_CTRL_NONE ;
	m_nSpriteRest = LGN_CTRL_NONE ;
	m_dwHoverTime = 0 ;
	m_ptMouse = CPoint ( -1, -1 ) ;
	m_nDepth = 0 ;
	m_bDead = false ;
	m_bMovieArt = false ;
	m_nSaveFocus = 0 ;
	m_dVersionData = 0 ;
	m_nKbHover = LGN_KB_NONE ;
	m_nKbPressed = LGN_KB_NONE ;
	m_bKbOut = false ;
	for ( int i = 0; i < LGN_GROUP_SLOTS + LGN_SERVER_SLOTS; i++ )
	{
		m_bSlotOver[i] = false ;
		m_dwSlotTime[i] = 0 ;
	}
}

CLoginScreen::~CLoginScreen ()
{
}

BOOL CLoginScreen::Create ( CWnd* pOwner, UINT nID, const RECT& rect )
{
	char szDir[MAX_PATH] = "" ;
	::GetCurrentDirectory ( sizeof ( szDir ), szDir ) ;
	char szFile[MAX_PATH * 2] = "" ;
	CLoginIni iniState ;
	sprintf ( szFile, "%s\\%s", szDir, s_pszServerStateIni ) ;
	if ( iniState.Load ( szFile ) )
	{
		m_objState.Load ( iniState ) ;
		sprintf ( szFile, "%s\\%s", szDir, s_pszVersionDat ) ;
		std::string strText ;
		BOOL bRead = false ;
		FILE* fp = fopen ( szFile, "rb" ) ;
		if ( fp != NULL )
		{
			char szBuf[1024] ;
			size_t nRead = 0 ;
			while ( ( nRead = fread ( szBuf, 1, sizeof ( szBuf ), fp ) ) > 0 )
				strText.append ( szBuf, nRead ) ;
			fclose ( fp ) ;
			bRead = true ;
		}
		char szVersion[1024] = "" ;
		::FormatLoginVersion ( bRead ? strText.c_str () : NULL, szVersion, sizeof ( szVersion ) ) ;
		m_strVersion = szVersion ;
		m_bVersion = true ;
	}

	LPCTSTR pszClass = AfxRegisterWndClass ( 0, NULL, NULL, NULL ) ;
	if ( !CWnd::CreateEx ( 0, pszClass, "", WS_CHILD | WS_VISIBLE, rect, pOwner, nID ) )
		return false ;
	CLoginScreen::SetMovieVariable ( "VAR_ISWINDOWPOP", m_nWindowPop ) ;
	CLoginScreen::SetMovieVariable ( "VAR_FOCUS", m_nVarFocus ) ;
	CLoginScreen::SetMovieVariable ( "VAR_STARTTOVC", 0 ) ;
	CLoginScreen::SetMovieVariable ( "VAR_ENDTOVC", 0 ) ;
	m_bMovieArt = ( GetMovieArt ( LGN_ART_BACKGROUND ) != NULL ) ;
	CWnd::SetTimer ( LGN_TIMER_FRAME, LGN_FRAME_TIME, NULL ) ;
	return true ;
}

void CLoginScreen::Release ()
{
	m_pStandIn = NULL ;
	CLoginScreen::SetMusic ( false ) ;
	if ( m_hWnd != NULL )
	{
		CWnd::KillTimer ( LGN_TIMER_FRAME ) ;
		if ( ::GetCapture () == m_hWnd )
			::ReleaseCapture () ;
		CWnd::DestroyWindow () ;
	}
	if ( m_nDepth > 0 )
	{
		m_bDead = true ;
		return ;
	}
	delete this ;
}

void CLoginScreen::SetMovieVariable ( const char* pszName, int nValue )
{
	char szValue[32] = "" ;
	sprintf ( szValue, "%d", nValue ) ;
	if ( m_pStandIn != NULL )
		m_pStandIn->SetMovieVariable ( pszName, szValue ) ;
}

void CLoginScreen::SetVarFocus ( int nFocus )
{
	m_nVarFocus = nFocus ;
	CLoginScreen::SetMovieVariable ( "VAR_FOCUS", nFocus ) ;
}

void CLoginScreen::SetWindowPop ( int nPop )
{
	m_nWindowPop = nPop ;
	CLoginScreen::SetMovieVariable ( "VAR_ISWINDOWPOP", nPop ) ;
}

const std::string& CLoginScreen::GetFieldText ( int nField ) const
{
	return ( nField == 2 ) ? m_strPassword : m_strAccount ;
}

void CLoginScreen::ClampSelection ()
{
	int nLen = ( int ) CLoginScreen::GetFieldText ( m_nFlashFocus ).size () ;
	if ( m_nSelBegin < 0 )
		m_nSelBegin = 0 ;
	if ( m_nSelEnd < 0 )
		m_nSelEnd = 0 ;
	if ( m_nSelBegin > nLen )
		m_nSelBegin = nLen ;
	if ( m_nSelEnd > nLen )
		m_nSelEnd = nLen ;
}

void CLoginScreen::SetFlashFocus ( int nField, BOOL bSelectAll )
{
	BOOL bChange = ( nField != m_nFlashFocus ) ;
	m_nFlashFocus = nField ;
	if ( bSelectAll )
	{
		m_nSelBegin = 0 ;
		m_nSelEnd = ( int ) CLoginScreen::GetFieldText ( nField ).size () ;
	}
	if ( bChange && ( nField == 1 || nField == 2 ) )
	{
		CLoginScreen::SetVarFocus ( nField ) ;
		m_nSaveFocus = nField ;
	}
}

void CLoginScreen::OnVariable ( const char* pszName, const char* pszValue )
{
	m_nDepth ++ ;
	CLoginScreen::OnGameVariable ( pszName, pszValue ) ;
	CLoginScreen::EndNesting () ;
}

void CLoginScreen::EndNesting ()
{
	m_nDepth -- ;
	if ( m_bDead && m_nDepth == 0 )
		delete this ;
}

void CLoginScreen::OnGameVariable ( const char* pszName, const char* pszValue )
{
	if ( pszName == NULL )
		return ;
	if ( pszValue == NULL )
		pszValue = "" ;
	if ( strcmp ( pszName, "VAR_SETKEYDOWN" ) == 0 )
		CLoginScreen::OnKeyDown ( pszValue ) ;
	else if ( strcmp ( pszName, "VAR_LASTLOGIN" ) == 0 )
	{
		const char* pszBar = strchr ( pszValue, '_' ) ;
		double dGroup = 0, dServer = 0 ;
		::ParseLoginNumber ( std::string ( pszValue, pszBar != NULL ? pszBar - pszValue : strlen ( pszValue ) ).c_str (), dGroup ) ;
		if ( pszBar != NULL )
		{
			const char* pszNext = strchr ( pszBar + 1, '_' ) ;
			::ParseLoginNumber ( std::string ( pszBar + 1, pszNext != NULL ? pszNext - pszBar - 1 : strlen ( pszBar + 1 ) ).c_str (), dServer ) ;
		}
		m_nLastGroup = _isnan ( dGroup ) ? 0 : ( int ) dGroup ;
		m_nLastServer = ( pszBar == NULL || _isnan ( dServer ) ) ? 0 : ( int ) dServer ;
	}
	else if ( strcmp ( pszName, "VAR_MUSICSWITCH" ) == 0 )
	{
	}
	else if ( strcmp ( pszName, "VAR_SETRECACCOUNT" ) == 0 )
		CLoginScreen::SetRecAccount ( pszValue ) ;
	else if ( strcmp ( pszName, "VAR_LOGINUSER" ) == 0 )
	{
		m_strAccount = pszValue ;
		m_strUser = pszValue ;
		m_strSaveName = pszValue ;
		CLoginScreen::ClampSelection () ;
	}
	else if ( strcmp ( pszName, "VAR_LOGINPASS" ) == 0 )
	{
		m_strPassword = pszValue ;
		CLoginScreen::ClampSelection () ;
	}
	else if ( strcmp ( pszName, "VAR_STARTTOFLASH" ) == 0 )
	{
		if ( m_pStandIn != NULL )
			m_pStandIn->SetMovieVariable ( "VAR_STARTTOVC", pszValue ) ;
		m_nSelectStart = atoi ( pszValue ) ;
	}
	else if ( strcmp ( pszName, "VAR_ENDTOFLASH" ) == 0 )
	{
		if ( m_pStandIn != NULL )
			m_pStandIn->SetMovieVariable ( "VAR_ENDTOVC", pszValue ) ;
		if ( m_nFlashFocus != 0 )
		{
			m_nSelBegin = m_nSelectStart ;
			m_nSelEnd = atoi ( pszValue ) ;
			CLoginScreen::ClampSelection () ;
		}
	}
	else if ( strcmp ( pszName, "VAR_FOCUSTOFLASH" ) == 0 )
	{
		double dFocus = 0 ;
		m_nSaveFocus = ::ParseLoginNumber ( pszValue, dFocus ) ? ( int ) dFocus : 0 ;
		if ( strcmp ( pszValue, "1" ) == 0 )
			CLoginScreen::SetFlashFocus ( 1, true ) ;
		else if ( strcmp ( pszValue, "2" ) == 0 )
			CLoginScreen::SetFlashFocus ( 2, true ) ;
	}
	else if ( strcmp ( pszName, "VAR_SERVERSTATUS" ) == 0 )
	{
		std::vector<CLoginServerStatus> setStatus ;
		int nGroup = ::ParseLoginStatus ( pszValue, setStatus ) ;
		if ( nGroup > 0 )
		{
			if ( nGroup > ( int ) m_setStatus.size () )
				m_setStatus.resize ( nGroup ) ;
			m_setStatus[nGroup - 1] = setStatus ;
			m_bStatus = true ;
		}
	}
	else if ( strcmp ( pszName, "VAR_SERVER_AREA" ) == 0 )
		m_objServer.SetArea ( pszValue ) ;
	else if ( strcmp ( pszName, "VAR_SERVER_NAME" ) == 0 )
	{
		m_objServer.AddServers ( pszValue ) ;
	}
	else if ( strcmp ( pszName, "VAR_VERSION" ) == 0 )
	{
		m_dVersionData = 0 ;
		::ParseLoginNumber ( pszValue, m_dVersionData ) ;
	}
}

void CLoginScreen::Play ()
{
}

void CLoginScreen::Stop ()
{
}

void CLoginScreen::MoveScreen ( int x, int y, int nWidth, int nHeight )
{
	if ( m_hWnd != NULL )
		CWnd::MoveWindow ( x, y, nWidth, nHeight, false ) ;
}

void CLoginScreen::SetRecAccount ( const char* pszRecord )
{
	m_strSaveAllName = ( pszRecord != NULL ) ? pszRecord : "" ;
	::SplitLoginAccounts ( m_strSaveAllName.c_str (), m_setMenu ) ;
	m_bMenuOpen = false ;
	m_strAccount = m_setMenu[0] ;
	CLoginScreen::ClampSelection () ;
}

void CLoginScreen::InitAccountMenu ()
{
	m_setMenu.clear () ;
	m_bMenuOpen = false ;
}

void CLoginScreen::SetMusic ( BOOL bOn )
{
	if ( bOn )
	{
		if ( m_bMusic )
			return ;
		char szFile[MAX_PATH] = "" ;
		if ( !m_objState.GetSoundFile ( CServerStateIni::SOUND_BACKGROUND, szFile, sizeof ( szFile ) ) )
			return ;
		::DXPlayMedia ( szFile, -1 ) ;
		m_bMusic = true ;
	}
	else
	{
		if ( !m_bMusic )
			return ;
		::DXCloseAllMedia () ;
		m_bMusic = false ;
	}
}

void CLoginScreen::PlayLoginSound ( int nSound )
{
	char szFile[MAX_PATH] = "" ;
	if ( nSound < 0 || !m_objState.GetSoundFile ( nSound, szFile, sizeof ( szFile ) ) )
		return ;
	::DXPlayMedia ( szFile, 0 ) ;
}

void CLoginScreen::RaiseCommand ( const char* pszCommand, const char* pszArgs )
{
	if ( m_pStandIn != NULL && !m_bDead )
		m_pStandIn->FSCommand ( pszCommand, pszArgs ) ;
}

void CLoginScreen::RaiseCommand ( const char* pszCommand, int nArgs )
{
	char szArgs[32] = "" ;
	sprintf ( szArgs, "%d", nArgs ) ;
	CLoginScreen::RaiseCommand ( pszCommand, szArgs ) ;
}

void CLoginScreen::Start ()
{
	m_bStarted = true ;
	CLoginScreen::CreateSoftKeyboard () ;
	if ( m_nLastServer != -1 && m_nLastGroup != -1 )
	{
		m_nAreaID = m_nLastGroup ;
		m_nSevID = m_nLastServer ;
		CLoginScreen::EnterAccountPanel () ;
	}
	else
		CLoginScreen::EnterGroupPanel () ;
	CLoginScreen::PlayLoginSound ( CServerStateIni::SOUND_SERVERPOP ) ;
	CLoginScreen::SetMusic ( true ) ;
}

void CLoginScreen::EnterGroupPanel ()
{
	m_nPanel = LGN_PANEL_GROUP ;
	m_nPage = 1 ;
	m_bMenuOpen = false ;
}

void CLoginScreen::EnterServerPanel ()
{
	m_nPanel = LGN_PANEL_SERVER ;
	m_bMenuOpen = false ;
	m_bBars = m_bStatus ;
	for ( int i = 0; i < LGN_SERVER_SLOTS; i++ )
	{
		m_bServerOpen[i] = ::IsLoginNameOpen ( m_objServer.GetServerName ( m_nAreaID, i + 1 ) ) ;
		const CLoginServerStatus* pStatus = NULL ;
		if ( m_nAreaID >= 1 && m_nAreaID <= ( int ) m_setStatus.size () && i < ( int ) m_setStatus[m_nAreaID - 1].size () )
			pStatus = &m_setStatus[m_nAreaID - 1][i] ;
		::GetLoginServerState ( m_objState, m_bServerOpen[i], pStatus, m_infoBar[i] ) ;
	}
}

void CLoginScreen::EnterAccountPanel ()
{
	m_nPanel = LGN_PANEL_ACCOUNT ;
	m_bMenuOpen = false ;
	CLoginScreen::SetWindowPop ( 0 ) ;
	m_strAccount = m_strSaveName ;
	CLoginScreen::SetFlashFocus ( 1, false ) ;
	m_nSelBegin = ( int ) m_strAccount.size () ;
	m_nSelEnd = m_nSelBegin ;
	CLoginScreen::SetMovieVariable ( "VAR_STARTTOVC", m_nSelBegin ) ;
	CLoginScreen::SetMovieVariable ( "VAR_ENDTOVC", m_nSelEnd ) ;
	CLoginScreen::SetVarFocus ( 1 ) ;
	CLoginScreen::RaiseCommand ( "CMD_TEXTSELECT", m_nVarFocus ) ;
}

void CLoginScreen::OnKeyDown ( const char* pszValue )
{
	if ( !m_bStarted )
		return ;
	if ( strcmp ( pszValue, "1" ) == 0 )
	{
		if ( m_nPanel == LGN_PANEL_ACCOUNT && m_nWindowPop != 1 )
			CLoginScreen::OnEnterGame () ;
	}
	else if ( strcmp ( pszValue, "0" ) == 0 )
	{
		if ( m_nWindowPop == 1 || m_nMsg != LGN_MSG_NONE )
			return ;
		if ( m_nPanel == LGN_PANEL_GROUP )
			CLoginScreen::OnRelease ( LGN_CTRL_GROUP_EXIT ) ;
		else if ( m_nPanel == LGN_PANEL_SERVER )
			CLoginScreen::OnRelease ( LGN_CTRL_SERVER_EXIT ) ;
		else if ( m_nPanel == LGN_PANEL_ACCOUNT )
			CLoginScreen::OnRelease ( LGN_CTRL_EXIT ) ;
	}
}

void CLoginScreen::ShowLoginError ( const char* pszError )
{
	CLoginScreen::PlayLoginSound ( CServerStateIni::SOUND_SERVERERROR ) ;
	m_strError = ( pszError != NULL ) ? pszError : "" ;
	m_nMsg = LGN_MSG_ERROR ;
	m_bMenuOpen = false ;
	CLoginScreen::SetWindowPop ( 1 ) ;
}

void CLoginScreen::OnEnterGame ()
{
	if ( !m_strAccount.empty () && !m_strPassword.empty () )
	{
		CLoginScreen::SetVarFocus ( 0 ) ;
		CLoginScreen::SetWindowPop ( 0 ) ;
		CLoginScreen::PlayLoginSound ( CServerStateIni::SOUND_ENTERENTERRELEASE ) ;
		m_strUser = m_strAccount ;
		m_strSaveNameMsg = m_strAccount ;
		CLoginScreen::RaiseCommand ( "CMD_ENTERGAME", 1 ) ;
		if ( !m_bDead )
			CLoginScreen::CreateSoftKeyboard () ;
	}
	else
	{
		CLoginScreen::SetVarFocus ( 0 ) ;
		CLoginScreen::ShowLoginError ( "Error, invalid account or password." ) ;
		CLoginScreen::ReleaseKeyboardDrag () ;
	}
}

static double LoginMathRandom ()
{
	static DWORD s_dwSeed = 0 ;
	static BOOL s_bSeeded = false ;
	if ( !s_bSeeded )
	{
		s_dwSeed = ::TimeGet () ;
		s_bSeeded = true ;
	}
	s_dwSeed = s_dwSeed * 1664525 + 1013904223 ;
	return ( double ) ( s_dwSeed >> 8 ) / 16777216.0 ;
}

void CLoginScreen::CreateSoftKeyboard ()
{
	m_objKeyboard.Create () ;
	m_nKbHover = LGN_KB_NONE ;
	m_nKbPressed = LGN_KB_NONE ;
	m_bKbOut = false ;
	m_objKeyboard.SetInitPos ( 310, -156 ) ;
}

void CLoginScreen::SetPasswordFocus ()
{
	if ( m_nSaveFocus == 1 )
	{
		CLoginScreen::SetVarFocus ( 1 ) ;
		CLoginScreen::SetFlashFocus ( 2, false ) ;
		double dStart = 0, dEnd = 0 ;
		::ParseLoginNumber ( m_pStandIn != NULL ? ( LPCTSTR ) m_pStandIn->GetVariable ( "VAR_STARTTOVC" ) : NULL, dStart ) ;
		::ParseLoginNumber ( m_pStandIn != NULL ? ( LPCTSTR ) m_pStandIn->GetVariable ( "VAR_ENDTOVC" ) : NULL, dEnd ) ;
		m_nSelBegin = _isnan ( dStart ) ? 0 : ( int ) dStart ;
		m_nSelEnd = _isnan ( dEnd ) ? 0 : ( int ) dEnd ;
		CLoginScreen::ClampSelection () ;
	}
}

void CLoginScreen::ReleaseKeyboardDrag ()
{
	m_objKeyboard.ReleaseDrag () ;
}

void CLoginScreen::OnSoftKeyClick ( const std::string& strKey )
{
	CLoginScreen::SetPasswordFocus () ;
	if ( strKey == "enter" )
		CLoginScreen::OnEnterGame () ;
	else if ( strKey == "backspace" )
		CLoginScreen::RaiseCommand ( "CMD_KEYDOWN", "backspace" ) ;
	else
	{
		double dStart = 0 ;
		::ParseLoginNumber ( m_pStandIn != NULL ? ( LPCTSTR ) m_pStandIn->GetVariable ( "VAR_STARTTOVC" ) : NULL, dStart ) ;
		std::string strSend = ::GetLoginKeyboardString ( strKey.c_str (), m_nVarFocus, m_strAccount.c_str (), dStart ) ;
		CLoginScreen::RaiseCommand ( "CMD_KEYDOWN", strSend.c_str () ) ;
	}
}

void CLoginScreen::OnSoftKeyRelease ( int nPart )
{
	std::string strKey ;
	switch ( m_objKeyboard.Release ( nPart, strKey ) )
	{
	case LGN_KB_DO_CLICK:
		CLoginScreen::OnSoftKeyClick ( strKey ) ;
		break ;
	case LGN_KB_DO_CLOSE:
		CLoginScreen::SetPasswordFocus () ;
		break ;
	case LGN_KB_DO_DRAG_OVER:
		CLoginScreen::SetPasswordFocus () ;
		break ;
	default:
		break ;
	}
}

void CLoginScreen::OnKeyboardShowButton ()
{
	CLoginScreen::SetPasswordFocus () ;
	m_objKeyboard.Show ( LoginMathRandom ) ;
}

void CLoginScreen::ProcessKeyboardHover ()
{
	BOOL bShown = m_objKeyboard.IsVisible () && m_nPanel == LGN_PANEL_ACCOUNT && m_nMsg == LGN_MSG_NONE ;
	int nPart = bShown ? m_objKeyboard.HitTest ( m_ptMouse ) : LGN_KB_NONE ;
	if ( m_nKbPressed != LGN_KB_NONE )
	{
		if ( !m_bKbOut && nPart != m_nKbPressed )
		{
			m_bKbOut = true ;
			m_objKeyboard.DragOut ( m_nKbPressed ) ;
		}
		return ;
	}
	if ( m_nPressed != LGN_CTRL_NONE || nPart == m_nKbHover )
		return ;
	if ( m_nKbHover != LGN_KB_NONE )
		m_objKeyboard.RollOut ( m_nKbHover ) ;
	if ( nPart != LGN_KB_NONE )
		m_objKeyboard.RollOver ( nPart ) ;
	m_nKbHover = nPart ;
}

int CLoginScreen::GetPageAmount () const
{
	return ::GetLoginPageAmount ( m_objServer.GetGroupAmount () ) ;
}

BOOL CLoginScreen::IsCtrlEnabled ( int nCtrl ) const
{
	if ( nCtrl >= LGN_CTRL_GROUP && nCtrl < LGN_CTRL_GROUP + LGN_GROUP_SLOTS )
		return ::IsLoginNameOpen ( m_objServer.GetGroupName ( ( m_nPage - 1 ) * LGN_GROUP_SLOTS + nCtrl - LGN_CTRL_GROUP + 1 ) ) ;
	if ( nCtrl >= LGN_CTRL_SERVER && nCtrl < LGN_CTRL_SERVER + LGN_SERVER_SLOTS )
		return m_bServerOpen[nCtrl - LGN_CTRL_SERVER] ;
	if ( nCtrl >= LGN_CTRL_BAR && nCtrl < LGN_CTRL_BAR + LGN_SERVER_SLOTS )
		return m_bBars && m_infoBar[nCtrl - LGN_CTRL_BAR].bEnabled ;
	if ( nCtrl >= LGN_CTRL_MENU_ITEM && nCtrl < LGN_CTRL_MENU_ITEM + LGN_MENU_LINES )
		return m_bMenuOpen && nCtrl - LGN_CTRL_MENU_ITEM < ::GetLoginMenuLines ( ( int ) m_setMenu.size () ) ;
	switch ( nCtrl )
	{
	case LGN_CTRL_PAGE_LEFT:	return m_nPage > 1 ;
	case LGN_CTRL_PAGE_RIGHT:	return m_nPage < CLoginScreen::GetPageAmount () ;
	case LGN_CTRL_NONE:
	case LGN_CTRL_MSG_MASK:		return false ;
	default:					return true ;
	}
}

int CLoginScreen::GetCtrlSound ( int nCtrl, int nEvent ) const
{
	if ( nCtrl >= LGN_CTRL_GROUP && nCtrl < LGN_CTRL_GROUP + LGN_GROUP_SLOTS )
		return nEvent == 0 ? CServerStateIni::SOUND_SERVERROLLOVER : CServerStateIni::SOUND_SERVERPRESS ;
	if ( nCtrl >= LGN_CTRL_SERVER && nCtrl < LGN_CTRL_SERVER + LGN_SERVER_SLOTS )
		return nEvent == 0 ? CServerStateIni::SOUND_AREAROLLOVER : CServerStateIni::SOUND_AREAPRESS ;
	switch ( nCtrl )
	{
	case LGN_CTRL_PAGE_LEFT:
	case LGN_CTRL_PAGE_RIGHT:	return nEvent == 0 ? CServerStateIni::SOUND_SERVERPAGEROLLOVER : -1 ;
	case LGN_CTRL_GROUP_RETURN:	return nEvent == 0 ? CServerStateIni::SOUND_SERVERRETURNROLLOVER : CServerStateIni::SOUND_SERVERRETURNPRESS ;
	case LGN_CTRL_GROUP_EXIT:	return nEvent == 0 ? CServerStateIni::SOUND_SERVEREXITROLLOVER : CServerStateIni::SOUND_SERVEREXITPRESS ;
	case LGN_CTRL_SERVER_RETURN:	return nEvent == 0 ? CServerStateIni::SOUND_AREARETURNROLLOVER : CServerStateIni::SOUND_AREARETURNPRESS ;
	case LGN_CTRL_SERVER_EXIT:	return nEvent == 0 ? CServerStateIni::SOUND_AREAEXITROLLOVER : CServerStateIni::SOUND_AREAEXITPRESS ;
	case LGN_CTRL_MENU:			return nEvent == 0 ? CServerStateIni::SOUND_ENTERPOPMENUROLLOVER : CServerStateIni::SOUND_ENTERPOPMENUPRESS ;
	case LGN_CTRL_DELETE:		return nEvent == 0 ? CServerStateIni::SOUND_ENTERDELETEROLLOVER : CServerStateIni::SOUND_ENTERDELETEPRESS ;
	case LGN_CTRL_SAVE:			return nEvent == 0 ? CServerStateIni::SOUND_ENTERSAVEROLLOVER : CServerStateIni::SOUND_ENTERSAVEPRESS ;
	case LGN_CTRL_ENTER:		return nEvent == 0 ? CServerStateIni::SOUND_ENTERENTERROLLOVER : CServerStateIni::SOUND_ENTERENTERPRESS ;
	case LGN_CTRL_RETURN:		return nEvent == 0 ? CServerStateIni::SOUND_ENTERRETURNROLLOVER : CServerStateIni::SOUND_ENTERRETURNPRESS ;
	case LGN_CTRL_EXIT:			return nEvent == 0 ? CServerStateIni::SOUND_ENTEREXITROLLOVER : CServerStateIni::SOUND_ENTEREXITPRESS ;
	case LGN_CTRL_MSG_OK:		return nEvent == 0 ? CServerStateIni::SOUND_MSGOKROLLOVER : CServerStateIni::SOUND_MSGOKPRESS ;
	case LGN_CTRL_MSG_CANCEL:	return nEvent == 0 ? CServerStateIni::SOUND_MSGCANCELROLLOVER : CServerStateIni::SOUND_MSGCANCELPRESS ;
	default:					return -1 ;
	}
}

int CLoginScreen::GetFieldIndex ( int nField, int x ) const
{
	RECT rect ;
	CLoginLayout::GetTextRect ( nField == 2 ? LGN_CTRL_PASSWORD : LGN_CTRL_ACCOUNT, rect ) ;
	int nCell = ( int ) CMyBitmap::GetFontSize () / 2 ;
	if ( nCell <= 0 )
		nCell = 6 ;
	int nIndex = ( x - ( rect.left + 2 ) + nCell / 2 ) / nCell ;
	int nLen = ( int ) CLoginScreen::GetFieldText ( nField ).size () ;
	if ( nIndex < 0 )
		nIndex = 0 ;
	if ( nIndex > nLen )
		nIndex = nLen ;
	return nIndex ;
}

void CLoginScreen::OnPress ( int nCtrl )
{
	if ( nCtrl == LGN_CTRL_ACCOUNT || nCtrl == LGN_CTRL_PASSWORD )
		return ;
	CLoginScreen::PlayLoginSound ( CLoginScreen::GetCtrlSound ( nCtrl, 1 ) ) ;
}

void CLoginScreen::OnRelease ( int nCtrl )
{
	if ( nCtrl == LGN_CTRL_MSG_OK || nCtrl == LGN_CTRL_MSG_CANCEL )
	{
		CLoginScreen::OnMsgButton ( nCtrl == LGN_CTRL_MSG_OK ) ;
		return ;
	}
	if ( nCtrl >= LGN_CTRL_GROUP && nCtrl < LGN_CTRL_GROUP + LGN_GROUP_SLOTS )
	{
		int nGroup = ( m_nPage - 1 ) * LGN_GROUP_SLOTS + nCtrl - LGN_CTRL_GROUP + 1 ;
		CLoginScreen::PlayLoginSound ( CServerStateIni::SOUND_SERVERRELEASE ) ;
		m_nAreaID = nGroup ;
		CLoginScreen::RaiseCommand ( "CMD_SELECTGROUP", nGroup ) ;
		if ( !m_bDead )
			CLoginScreen::EnterServerPanel () ;
		return ;
	}
	if ( nCtrl >= LGN_CTRL_SERVER && nCtrl < LGN_CTRL_SERVER + LGN_SERVER_SLOTS )
	{
		int nServer = nCtrl - LGN_CTRL_SERVER + 1 ;
		CLoginScreen::PlayLoginSound ( CServerStateIni::SOUND_AREARELEASE ) ;
		m_nSevID = nServer ;
		CLoginScreen::RaiseCommand ( "CMD_SELECTSERVER", nServer ) ;
		if ( !m_bDead )
			CLoginScreen::EnterAccountPanel () ;
		return ;
	}
	if ( nCtrl >= LGN_CTRL_MENU_ITEM && nCtrl < LGN_CTRL_MENU_ITEM + LGN_MENU_LINES )
	{
		std::string strName = m_setMenu[nCtrl - LGN_CTRL_MENU_ITEM] ;
		m_bMenuOpen = false ;
		m_strAccount = strName ;
		CLoginScreen::ClampSelection () ;
		CLoginScreen::RaiseCommand ( "CMD_SELECTACCOUNT", strName.c_str () ) ;
		return ;
	}
	switch ( nCtrl )
	{
	case LGN_CTRL_PAGE_LEFT:
	case LGN_CTRL_PAGE_RIGHT:
		CLoginScreen::PlayLoginSound ( CServerStateIni::SOUND_SERVERPAGEPRESS ) ;
		if ( nCtrl == LGN_CTRL_PAGE_LEFT && m_nPage > 1 )
			m_nPage -- ;
		else if ( nCtrl == LGN_CTRL_PAGE_RIGHT && m_nPage < CLoginScreen::GetPageAmount () )
			m_nPage ++ ;
		break ;
	case LGN_CTRL_GROUP_RETURN:
		{
			CLoginScreen::PlayLoginSound ( CServerStateIni::SOUND_SERVERRETURNRELEASE ) ;
			CLoginScreen::InitAccountMenu () ;
			std::string strRecord = m_strSaveNameMsg ;
			CLoginScreen::SetRecAccount ( strRecord.c_str () ) ;
			CLoginScreen::RaiseCommand ( "CMD_RETURN", 1 ) ;
		}
		break ;
	case LGN_CTRL_GROUP_EXIT:
		CLoginScreen::PlayLoginSound ( CServerStateIni::SOUND_SERVEREXITRELEASE ) ;
		m_nMsg = LGN_MSG_EXIT ;
		CLoginScreen::SetWindowPop ( 1 ) ;
		break ;
	case LGN_CTRL_SERVER_RETURN:
		{
			CLoginScreen::PlayLoginSound ( CServerStateIni::SOUND_AREARETURNRELEASE ) ;
			CLoginScreen::EnterGroupPanel () ;
			CLoginScreen::InitAccountMenu () ;
			std::string strRecord = m_strSaveAllName ;
			CLoginScreen::SetRecAccount ( strRecord.c_str () ) ;
		}
		break ;
	case LGN_CTRL_SERVER_EXIT:
		CLoginScreen::PlayLoginSound ( CServerStateIni::SOUND_AREAEXITRELEASE ) ;
		m_nMsg = LGN_MSG_EXIT ;
		CLoginScreen::SetWindowPop ( 1 ) ;
		break ;
	case LGN_CTRL_MENU:
		m_bMenuOpen = !m_bMenuOpen ;
		CLoginScreen::PlayLoginSound ( CServerStateIni::SOUND_ENTERPOPMENURELEASE ) ;
		break ;
	case LGN_CTRL_DELETE:
		CLoginScreen::SetVarFocus ( 0 ) ;
		if ( m_strAccount.empty () )
		{
			CLoginScreen::SetFlashFocus ( 1, true ) ;
			CLoginScreen::SetVarFocus ( 1 ) ;
			return ;
		}
		CLoginScreen::SetWindowPop ( 1 ) ;
		m_nMsg = LGN_MSG_DELETE ;
		m_bMenuOpen = false ;
		CLoginScreen::PlayLoginSound ( CServerStateIni::SOUND_ENTERDELETERELEASE ) ;
		break ;
	case LGN_CTRL_SAVE:
		if ( m_strAccount.empty () )
		{
			CLoginScreen::SetFlashFocus ( 1, true ) ;
			CLoginScreen::SetVarFocus ( 1 ) ;
			return ;
		}
		CLoginScreen::SetVarFocus ( 0 ) ;
		CLoginScreen::SetWindowPop ( 1 ) ;
		CLoginScreen::PlayLoginSound ( CServerStateIni::SOUND_ENTERSAVERELEASE ) ;
		m_nMsg = LGN_MSG_SAVE ;
		m_bMenuOpen = false ;
		break ;
	case LGN_CTRL_ENTER:
		CLoginScreen::OnEnterGame () ;
		break ;
	case LGN_CTRL_RETURN:
		{
			CLoginScreen::PlayLoginSound ( CServerStateIni::SOUND_ENTERRETURNRELEASE ) ;
			CLoginScreen::InitAccountMenu () ;
			std::string strRecord = m_strSaveAllName ;
			CLoginScreen::SetRecAccount ( strRecord.c_str () ) ;
			CLoginScreen::EnterServerPanel () ;
			CLoginScreen::SetWindowPop ( 2 ) ;
			CLoginScreen::CreateSoftKeyboard () ;
		}
		break ;
	case LGN_CTRL_EXIT:
		CLoginScreen::PlayLoginSound ( CServerStateIni::SOUND_ENTEREXITRELEASE ) ;
		m_nMsg = LGN_MSG_EXIT ;
		m_bMenuOpen = false ;
		CLoginScreen::SetWindowPop ( 1 ) ;
		CLoginScreen::ReleaseKeyboardDrag () ;
		break ;
	default:
		break ;
	}
}

void CLoginScreen::OnMsgButton ( BOOL bOk )
{
	int nMsg = m_nMsg ;
	CLoginScreen::PlayLoginSound ( bOk ? CServerStateIni::SOUND_MSGOKRELEASE : CServerStateIni::SOUND_MSGCANCELRELEASE ) ;
	m_nMsg = LGN_MSG_NONE ;
	switch ( nMsg )
	{
	case LGN_MSG_DELETE:
		CLoginScreen::SetWindowPop ( 0 ) ;
		if ( bOk )
		{
			std::string strID = m_strAccount ;
			CLoginScreen::RaiseCommand ( "VAR_LOGINUSER", strID.c_str () ) ;
			CLoginScreen::RaiseCommand ( "CMD_CLEARACCOUNT", strID.c_str () ) ;
		}
		break ;
	case LGN_MSG_SAVE:
		CLoginScreen::SetWindowPop ( 0 ) ;
		if ( bOk )
		{
			CLoginScreen::PlayLoginSound ( CServerStateIni::SOUND_ENTERSAVEPRESS ) ;
			m_strUser = m_strAccount ;
			std::string strID = m_strAccount ;
			CLoginScreen::RaiseCommand ( "VAR_LOGINUSER", strID.c_str () ) ;
			CLoginScreen::RaiseCommand ( "CMD_RECORDACCOUNT", 1 ) ;
		}
		break ;
	case LGN_MSG_EXIT:
		CLoginScreen::SetWindowPop ( 2 ) ;
		if ( bOk )
			CLoginScreen::RaiseCommand ( "CMD_EXITOK", 1 ) ;
		break ;
	case LGN_MSG_ERROR:
		CLoginScreen::SetWindowPop ( 0 ) ;
		break ;
	default:
		break ;
	}
}

LRESULT CLoginScreen::WindowProc ( UINT message, WPARAM wParam, LPARAM lParam )
{
	m_nDepth ++ ;
	LRESULT lResult = 0 ;
	BOOL bHandled = true ;
	switch ( message )
	{
	case WM_ERASEBKGND:
		lResult = true ;
		break ;
	case WM_TIMER:
		if ( wParam == LGN_TIMER_FRAME )
		{
			if ( m_hWnd != NULL && CWnd::IsWindowVisible () && ::BeginShow () )
			{
				CMyBitmap::ClearBuffer ( false, true, 0xff000000 ) ;
				if ( m_bMovieArt )
					ShowMovieArt ( LGN_ART_BACKGROUND, 0, 0, 255, false ) ;
				CLoginScreen::Show () ;
				::DXProcessSound ( 0, 0 ) ;
				::EndShow () ;
			}
		}
		else
			bHandled = false ;
		break ;
	case WM_LBUTTONDOWN:
		if ( m_bStarted )
		{
			CPoint pt ( ( short ) LOWORD ( lParam ), ( short ) HIWORD ( lParam ) ) ;
			int nCtrl = CLoginLayout::HitTest ( m_nPanel, m_nMsg, m_bMenuOpen ? ::GetLoginMenuLines ( ( int ) m_setMenu.size () ) : 0,
												CLoginScreen::GetPageAmount () > 0, pt, m_bBars ) ;
			int nPart = ( m_objKeyboard.IsVisible () && m_nPanel == LGN_PANEL_ACCOUNT && m_nMsg == LGN_MSG_NONE ) ? m_objKeyboard.HitTest ( pt ) : LGN_KB_NONE ;
			if ( nPart != LGN_KB_NONE )
			{
				m_nFlashFocus = 0 ;
				m_nKbPressed = nPart ;
				m_bKbOut = false ;
				CWnd::SetCapture () ;
				m_objKeyboard.Press ( nPart, pt.x, pt.y ) ;
			}
			else if ( m_nPanel == LGN_PANEL_ACCOUNT && m_nMsg == LGN_MSG_NONE && ( nCtrl == LGN_CTRL_ACCOUNT || nCtrl == LGN_CTRL_PASSWORD ) )
			{
				int nField = ( nCtrl == LGN_CTRL_ACCOUNT ) ? 1 : 2 ;
				CLoginScreen::SetFlashFocus ( nField, false ) ;
				m_nDragAnchor = CLoginScreen::GetFieldIndex ( nField, pt.x ) ;
				m_nSelBegin = m_nDragAnchor ;
				m_nSelEnd = m_nDragAnchor ;
				m_bDragging = true ;
				m_nPressed = nCtrl ;
				CWnd::SetCapture () ;
			}
			else
			{
				m_nFlashFocus = 0 ;
				m_nPressed = CLoginScreen::IsCtrlEnabled ( nCtrl ) ? nCtrl : LGN_CTRL_NONE ;
				if ( m_nPressed != LGN_CTRL_NONE )
				{
					CWnd::SetCapture () ;
					CLoginScreen::OnPress ( m_nPressed ) ;
				}
			}
		}
		break ;
	case WM_MOUSEMOVE:
		if ( m_objKeyboard.IsDragging () )
			m_objKeyboard.Drag ( ( short ) LOWORD ( lParam ), ( short ) HIWORD ( lParam ) ) ;
		if ( m_bDragging && m_nFlashFocus != 0 )
		{
			int nIndex = CLoginScreen::GetFieldIndex ( m_nFlashFocus, ( short ) LOWORD ( lParam ) ) ;
			m_nSelBegin = min ( m_nDragAnchor, nIndex ) ;
			m_nSelEnd = max ( m_nDragAnchor, nIndex ) ;
		}
		break ;
	case WM_LBUTTONUP:
		{
			CPoint pt ( ( short ) LOWORD ( lParam ), ( short ) HIWORD ( lParam ) ) ;
			int nPressed = m_nPressed ;
			m_nPressed = LGN_CTRL_NONE ;
			int nKbPressed = m_nKbPressed ;
			m_nKbPressed = LGN_KB_NONE ;
			m_bDragging = false ;
			if ( ::GetCapture () == m_hWnd )
				::ReleaseCapture () ;
			if ( !m_bStarted )
				break ;
			if ( m_nPanel == LGN_PANEL_ACCOUNT && m_nFlashFocus != 0 )
			{
				CLoginScreen::SetMovieVariable ( "VAR_STARTTOVC", min ( m_nSelBegin, m_nSelEnd ) ) ;
				CLoginScreen::SetMovieVariable ( "VAR_ENDTOVC", max ( m_nSelBegin, m_nSelEnd ) ) ;
				CLoginScreen::RaiseCommand ( "CMD_TEXTSELECT", m_nVarFocus ) ;
				if ( m_bDead )
					break ;
			}
			if ( nKbPressed != LGN_KB_NONE )
			{
				if ( m_objKeyboard.HitTest ( pt ) == nKbPressed )
					CLoginScreen::OnSoftKeyRelease ( nKbPressed ) ;
				break ;
			}
			if ( nPressed == LGN_CTRL_NONE || nPressed == LGN_CTRL_ACCOUNT || nPressed == LGN_CTRL_PASSWORD )
				break ;
			int nCtrl = CLoginLayout::HitTest ( m_nPanel, m_nMsg, m_bMenuOpen ? ::GetLoginMenuLines ( ( int ) m_setMenu.size () ) : 0,
												CLoginScreen::GetPageAmount () > 0, pt, m_bBars ) ;
			if ( nCtrl == nPressed && ( nCtrl == LGN_CTRL_PAGE_LEFT || nCtrl == LGN_CTRL_PAGE_RIGHT ) )
				m_nSpriteRest = nCtrl ;
			if ( nCtrl == nPressed && CLoginScreen::IsCtrlEnabled ( nCtrl ) )
				CLoginScreen::OnRelease ( nCtrl ) ;
		}
		break ;
	case WM_CAPTURECHANGED:
		if ( ( HWND ) lParam != m_hWnd )
		{
			m_nPressed = LGN_CTRL_NONE ;
			m_nKbPressed = LGN_KB_NONE ;
			m_bDragging = false ;
		}
		bHandled = false ;
		break ;
	default:
		bHandled = false ;
		break ;
	}
	if ( !bHandled && !m_bDead )
		lResult = CWnd::WindowProc ( message, wParam, lParam ) ;
	CLoginScreen::EndNesting () ;
	return lResult ;
}

void CLoginScreen::ShowAni ( const char* pszTitle, UINT uFrame, int x, int y )
{
	IAni* pAni = GameDataSetQuery()->GetDataAni ( g_strControlAni, pszTitle, EXIGENCE_IMMEDIATE ) ;
	if ( pAni != NULL )
		pAni->Show ( uFrame, x, y ) ;
}

void CLoginScreen::ShowAniStretched ( const char* pszTitle, UINT uFrame, const RECT& rect )
{
	IAni* pAni = GameDataSetQuery()->GetDataAni ( g_strControlAni, pszTitle, EXIGENCE_IMMEDIATE ) ;
	if ( pAni == NULL )
		return ;
	if ( uFrame >= ( UINT ) pAni->GetFrameAmount () )
		uFrame = 0 ;
	CMyBitmap* pFrame = pAni->GetFrame ( uFrame ) ;
	if ( pFrame == NULL )
		return ;
	RECT rcSrc = { 0, 0, pFrame->GetWidth (), pFrame->GetHeight () } ;
	int nWidth = 0, nHeight = 0 ;
	if ( ::GetStretchArtExtent ( pszTitle, nWidth, nHeight ) )
		::SetRect ( &rcSrc, 0, 0, nWidth, nHeight ) ;
	pAni->ShowEx ( uFrame, rect.left, rect.top, &rcSrc, rect.right - rect.left, rect.bottom - rect.top ) ;
}

static const char* s_pszMovieAni = "ani/MaikiFlash.ani" ;

static IAni* GetMovieArtTitled ( const char* pszTitle )
{
	IAni* pAni = GameDataSetQuery()->GetDataAni ( s_pszMovieAni, pszTitle, EXIGENCE_IMMEDIATE ) ;
	return ( pAni != NULL && pAni->GetFrame ( 0 ) != NULL ) ? pAni : NULL ;
}

static IAni* GetMovieArt ( int nArt )
{
	if ( nArt <= 0 )
		return NULL ;
	char szTitle[32] = "" ;
	sprintf ( szTitle, "Login%d", nArt ) ;
	return GetMovieArtTitled ( szTitle ) ;
}

static BOOL ShowMovieArt ( int nArt, int x, int y, int nAlpha, BOOL bTurned )
{
	IAni* pAni = GetMovieArt ( nArt ) ;
	if ( pAni == NULL )
		return false ;
	int nWidth = 0, nHeight = 0 ;
	if ( bTurned && ::GetLoginArtSize ( nArt, nWidth, nHeight ) )
	{
		RECT rcSrc = { 0, 0, nWidth, nHeight } ;
		pAni->GetFrame ( 0 )->ShowEx ( x, y, &rcSrc, nWidth, nHeight, nAlpha, _SHOWWAY_NORMAL, 180 ) ;
	}
	else
		pAni->Show ( 0, x, y, nAlpha ) ;
	return true ;
}

static BOOL ShowMovieArtStretched ( int nArt, const RECT& rect )
{
	IAni* pAni = GetMovieArt ( nArt ) ;
	int nWidth = 0, nHeight = 0 ;
	if ( pAni == NULL || !::GetLoginArtSize ( nArt, nWidth, nHeight ) )
		return false ;
	RECT rcSrc = { 0, 0, nWidth, nHeight } ;
	pAni->ShowEx ( 0, rect.left, rect.top, &rcSrc, rect.right - rect.left, rect.bottom - rect.top, 255 ) ;
	return true ;
}

static BOOL ShowMovieArtPart ( IAni* pAni, const CLoginArtPart& part, int nAlpha )
{
	if ( pAni == NULL )
		return false ;
	if ( ::IsRectEmpty ( &part.rcSrc ) )
		pAni->Show ( 0, part.pt.x, part.pt.y, nAlpha ) ;
	else
	{
		RECT rcSrc = part.rcSrc ;
		pAni->ShowEx ( 0, part.pt.x, part.pt.y, &rcSrc, rcSrc.right - rcSrc.left, rcSrc.bottom - rcSrc.top, nAlpha ) ;
	}
	return true ;
}

static int GetSlotIndex ( int nCtrl )
{
	if ( nCtrl >= LGN_CTRL_GROUP && nCtrl < LGN_CTRL_GROUP + LGN_GROUP_SLOTS )
		return nCtrl - LGN_CTRL_GROUP ;
	if ( nCtrl >= LGN_CTRL_SERVER && nCtrl < LGN_CTRL_SERVER + LGN_SERVER_SLOTS )
		return LGN_GROUP_SLOTS + nCtrl - LGN_CTRL_SERVER ;
	return -1 ;
}

void CLoginScreen::ShowSlot ( int nCtrl )
{
	int nSlot = GetSlotIndex ( nCtrl ) ;
	RECT rc ;
	if ( !m_bMovieArt || nSlot < 0 || !CLoginLayout::GetArtRect ( nCtrl, rc ) )
	{
		CLoginScreen::ShowButton ( nCtrl, s_pszSlot, NULL ) ;
		return ;
	}
	int nFrame = CLoginScreen::GetSlotFrame ( nCtrl ), nAlpha = 0 ;
	int nArt = ::GetLoginArt ( nCtrl, LGN_ART_UP ) ;
	CLoginArtPart setPart[2] ;
	int nPart = ::GetLoginSlotParts ( nCtrl, setPart, 2 ) ;
	IAni* pAni = NULL ;
	switch ( ::GetLoginSlotPlate ( nFrame, nAlpha ) )
	{
	case LGN_SLOT_COMPUTED:
		{
			char szTitle[32] = "" ;
			sprintf ( szTitle, "Login%d_%df%d", nArt, ::GetLoginSlotSprite ( nCtrl ), nFrame ) ;
			pAni = GetMovieArtTitled ( szTitle ) ;
		}
		break ;
	case LGN_SLOT_ALPHA:
		pAni = GetMovieArt ( nArt ) ;
		break ;
	default:
		break ;
	}
	for ( int i = 0; pAni != NULL && i < nPart; i++ )
		ShowMovieArtPart ( pAni, setPart[i], nAlpha ) ;
}

int CLoginScreen::GetSlotFrame ( int nCtrl )
{
	int nSlot = GetSlotIndex ( nCtrl ) ;
	if ( nSlot < 0 )
		return 25 ;
	return ::GetLoginSlotFrame ( m_bSlotOver[nSlot], ::TimeGet () - m_dwSlotTime[nSlot] ) ;
}

void CLoginScreen::ShowText ( int x, int y, const char* pszText, DWORD dwColor, const char* pszFont, int nSize )
{
	if ( pszText == NULL || pszText[0] == 0 )
		return ;
	if ( pszFont != NULL && pszFont[0] != 0 && nSize > 0 )
		CMyBitmap::ShowString ( x, y, dwColor, pszText, pszFont, nSize ) ;
	else
		CMyBitmap::ShowString ( x, y, dwColor, pszText ) ;
}

void CLoginScreen::ShowTextCentred ( const RECT& rect, const char* pszText, DWORD dwColor, const char* pszFont, int nSize )
{
	if ( pszText == NULL )
		return ;
	int nCell = ( nSize > 0 && pszFont != NULL && pszFont[0] != 0 ) ? ( nSize + 1 ) / 2 : ( int ) CMyBitmap::GetFontSize () / 2 ;
	int nHeight = ( nSize > 0 && pszFont != NULL && pszFont[0] != 0 ) ? nSize : ( int ) CMyBitmap::GetFontSize () ;
	int nWidth = ( int ) strlen ( pszText ) * nCell ;
	CLoginScreen::ShowText ( rect.left + ( rect.right - rect.left - nWidth ) / 2, rect.top + ( rect.bottom - rect.top - nHeight ) / 2,
							 pszText, dwColor, pszFont, nSize ) ;
}

void CLoginScreen::ShowTextWrapped ( const RECT& rect, const char* pszText, DWORD dwColor, const char* pszFont, int nSize, BOOL bCentred )
{
	if ( pszText == NULL )
		return ;
	int nCell = ( nSize + 1 ) / 2 ;
	if ( nCell <= 0 )
		nCell = 6 ;
	std::vector<std::string> setLine ;
	::WrapRegistText ( pszText, ( rect.right - rect.left ) / nCell, setLine ) ;
	int nLineHeight = nSize + 2 ;
	int y = rect.top + ( bCentred ? max ( 0, ( int ) ( ( rect.bottom - rect.top ) - ( int ) setLine.size () * nLineHeight ) / 2 ) : 0 ) ;
	for ( size_t i = 0; i < setLine.size (); i++ )
	{
		RECT rcLine = { rect.left, y, rect.right, y + nLineHeight } ;
		if ( bCentred )
			CLoginScreen::ShowTextCentred ( rcLine, setLine[i].c_str (), dwColor, pszFont, nSize ) ;
		else
			CLoginScreen::ShowText ( rect.left, y, setLine[i].c_str (), dwColor, pszFont, nSize ) ;
		y += nLineHeight ;
	}
}

void CLoginScreen::ShowButton ( int nCtrl, const char* pszArt, const char* pszLabel )
{
	if ( m_bMovieArt )
	{
		BOOL bSprite = nCtrl == LGN_CTRL_PAGE_LEFT || nCtrl == LGN_CTRL_PAGE_RIGHT || nCtrl == LGN_CTRL_MENU || nCtrl == LGN_CTRL_DELETE ;
		int nState = !CLoginScreen::IsCtrlEnabled ( nCtrl ) ? LGN_ART_DISABLED
				   : ( m_nPressed == nCtrl && ( bSprite || m_nHover == nCtrl ) ) ? LGN_ART_DOWN
				   : ( m_nHover == nCtrl && m_nSpriteRest != nCtrl ) ? LGN_ART_OVER : LGN_ART_UP ;
		RECT rc ;
		int nArt = ::GetLoginArt ( nCtrl, nState ), nWidth = 0, nHeight = 0 ;
		IAni* pAni = GetMovieArt ( nArt ) ;
		if ( pAni != NULL && CLoginLayout::GetArtRect ( nCtrl, rc ) )
		{
			if ( ::GetLoginArtSize ( nArt, nWidth, nHeight ) )
			{
				RECT rcSrc = { 0, 0, nWidth, nHeight } ;
				pAni->GetFrame ( 0 )->ShowEx ( rc.left, rc.top, &rcSrc, rc.right - rc.left, rc.bottom - rc.top, 255, _SHOWWAY_NORMAL,
											   ::IsLoginArtTurned ( nCtrl ) ? 180 : 0 ) ;
			}
			else
				pAni->Show ( 0, rc.left, rc.top + ::GetLoginArtTop ( nArt ), 255 ) ;
			return ;
		}
	}
	RECT rect ;
	if ( !CLoginLayout::GetArtRect ( nCtrl, rect ) )
		return ;
	UINT uFrame = ( m_nPressed == nCtrl && m_nHover == nCtrl ) ? 1 : 0 ;
	CLoginScreen::ShowAniStretched ( pszArt, uFrame, rect ) ;
	if ( pszLabel != NULL )
		CLoginScreen::ShowTextCentred ( rect, pszLabel, 0xFFFFFF, GameDataSetQuery()->GetStr ( 50000 ), 12 ) ;
}

void CLoginScreen::ShowField ( int nField )
{
	RECT rect ;
	CLoginLayout::GetTextRect ( nField == 2 ? LGN_CTRL_PASSWORD : LGN_CTRL_ACCOUNT, rect ) ;
	if ( !m_bMovieArt )
		CLoginScreen::ShowAniStretched ( s_pszFieldBk, 0, rect ) ;
	const std::string& strText = CLoginScreen::GetFieldText ( nField ) ;
	int nCell = ( int ) CMyBitmap::GetFontSize () / 2 ;
	int nHeight = ( int ) CMyBitmap::GetFontSize () ;
	int x = rect.left + 2 ;
	int y = rect.top + ( rect.bottom - rect.top - nHeight ) / 2 ;
	if ( m_nFlashFocus == nField )
	{
		int nBegin = min ( m_nSelBegin, m_nSelEnd ) ;
		int nEnd = max ( m_nSelBegin, m_nSelEnd ) ;
		if ( nBegin != nEnd )
			CMyBitmap::ShowBlock ( x + nBegin * nCell, y, x + nEnd * nCell, y + nHeight, 0xFF3A5A8A ) ;
		else if ( ( ::TimeGet () / 500 ) % 2 == 0 )
			CMyBitmap::ShowLine ( x + nBegin * nCell, y, x + nBegin * nCell, y + nHeight, 0xFFFFFFFF ) ;
	}
	CLoginScreen::ShowText ( x, y, strText.c_str (), nField == 2 ? s_dwPasswordColor : s_dwAccountColor, NULL, 0 ) ;
}

void CLoginScreen::ShowGroupPanel ()
{
	DWORD dwClosed = s_dwSlotColor ;
	::ParseLoginColor ( m_objState.m_strServerColor[3].c_str (), dwClosed ) ;
	const char* pszFont = GameDataSetQuery()->GetStr ( 50000 ) ;
	for ( int i = 0; i < LGN_GROUP_SLOTS; i++ )
	{
		int nCtrl = LGN_CTRL_GROUP + i ;
		BOOL bOpen = CLoginScreen::IsCtrlEnabled ( nCtrl ) ;
		CLoginScreen::ShowSlot ( nCtrl ) ;
		RECT rect ;
		CLoginLayout::GetTextRect ( nCtrl, rect ) ;
		const char* pszName = m_objServer.GetGroupName ( ( m_nPage - 1 ) * LGN_GROUP_SLOTS + i + 1 ) ;
		DWORD dwName = ::GetLoginSlotNameColor ( CLoginScreen::GetSlotFrame ( nCtrl ), s_dwSlotColor ) ;
		CLoginScreen::ShowTextCentred ( rect, bOpen ? pszName : "Not open yet", bOpen ? dwName : dwClosed, pszFont, 14 ) ;
	}
	if ( CLoginScreen::GetPageAmount () > 0 )
	{
		CLoginScreen::ShowButton ( LGN_CTRL_PAGE_LEFT, s_pszPageL, NULL ) ;
		CLoginScreen::ShowButton ( LGN_CTRL_PAGE_RIGHT, s_pszPageR, NULL ) ;
		RECT rect ;
		CLoginLayout::GetPageTextRect ( rect ) ;
		char szPage[32] = "" ;
		sprintf ( szPage, "%d/%d", m_nPage, CLoginScreen::GetPageAmount () ) ;
		CLoginScreen::ShowTextCentred ( rect, szPage, s_dwPageColor, pszFont, 20 ) ;
	}
	CLoginScreen::ShowButton ( LGN_CTRL_GROUP_RETURN, s_pszPushBtn, "Return" ) ;
	CLoginScreen::ShowButton ( LGN_CTRL_GROUP_EXIT, s_pszExitBtn, NULL ) ;
}

void CLoginScreen::ShowServerPanel ()
{
	DWORD dwClosed = s_dwSlotColor ;
	::ParseLoginColor ( m_objState.m_strServerColor[3].c_str (), dwClosed ) ;
	const char* pszFont = GameDataSetQuery()->GetStr ( 50000 ) ;
	RECT rect ;
	CLoginLayout::GetTitleRect ( LGN_PANEL_SERVER, rect ) ;
	const char* pszGroup = m_objServer.GetGroupName ( m_nAreaID ) ;
	CLoginScreen::ShowText ( rect.left, rect.top, pszGroup != NULL ? pszGroup : "undefined", s_dwTitleColor, pszFont, 14 ) ;
	for ( int i = 0; i < LGN_SERVER_SLOTS; i++ )
	{
		int nCtrl = LGN_CTRL_SERVER + i ;
		CLoginScreen::ShowSlot ( nCtrl ) ;
		CLoginLayout::GetTextRect ( nCtrl, rect ) ;
		CLoginScreen::ShowTextCentred ( rect, m_bServerOpen[i] ? m_objServer.GetServerName ( m_nAreaID, i + 1 ) : "Not open yet",
										m_bServerOpen[i] ? ::GetLoginSlotNameColor ( CLoginScreen::GetSlotFrame ( nCtrl ), s_dwSlotColor ) : dwClosed, pszFont, 14 ) ;
		if ( !m_bBars )
			continue ;
		CLoginLayout::GetBarRect ( i, rect ) ;
		IAni* pTrack = m_bMovieArt ? GetMovieArt ( LGN_ART_BAR ) : NULL ;
		if ( pTrack == NULL )
			CLoginScreen::ShowAniStretched ( s_pszBarTrack, 0, rect ) ;
		const CLoginServerState& info = m_infoBar[i] ;
		if ( info.bFill )
		{
			double dWidth = 330 * info.dWidth / 100 ;
			if ( !( dWidth > 0 ) )
				dWidth = 0 ;
			if ( dWidth > 1024 )
				dWidth = 1024 ;
			int nTop = rect.top + 1 ;
			CMyBitmap::ShowBlock ( rect.left, nTop, rect.left + ( int ) dWidth, nTop + 4, 0xFF000000 | info.dwColor ) ;
		}
		RECT rcDest, rcSrc ;
		for ( int nPart = 0; pTrack != NULL && ::GetLoginBarTrackPart ( nPart, rcDest, rcSrc ); nPart++ )
			pTrack->ShowEx ( 0, rect.left + rcDest.left, rect.top + rcDest.top, &rcSrc, rcDest.right - rcDest.left, rcDest.bottom - rcDest.top, 255 ) ;
		if ( pTrack != NULL )
			CMyBitmap::ShowBlock ( rect.left + 2, rect.top + 2, rect.left + 326, rect.top + 4, 0x80FFFFFF ) ;
	}
	CLoginScreen::ShowButton ( LGN_CTRL_SERVER_RETURN, s_pszPushBtn, "Return" ) ;
	CLoginScreen::ShowButton ( LGN_CTRL_SERVER_EXIT, s_pszExitBtn, NULL ) ;
}

void CLoginScreen::ShowAccountPanel ()
{
	const char* pszFont = GameDataSetQuery()->GetStr ( 50000 ) ;
	RECT rect ;
	CLoginLayout::GetTitleRect ( LGN_PANEL_ACCOUNT, rect ) ;
	const char* pszGroup = m_objServer.GetGroupName ( m_nAreaID ) ;
	const char* pszServer = m_objServer.GetServerName ( m_nAreaID, m_nSevID ) ;
	std::string strTitle = std::string ( pszGroup != NULL ? pszGroup : "undefined" ) + " -> " + ( pszServer != NULL ? pszServer : "undefined" ) ;
	CLoginScreen::ShowText ( rect.left, rect.top, strTitle.c_str (), s_dwTitleColor, pszFont, 13 ) ;

	RECT rcField ;
	CLoginLayout::GetRect ( LGN_CTRL_ACCOUNT, rcField ) ;
	if ( !m_bMovieArt )
		CLoginScreen::ShowText ( rect.left + 2, rcField.top + 3, "Account", s_dwTitleColor, pszFont, 13 ) ;
	CLoginLayout::GetRect ( LGN_CTRL_PASSWORD, rcField ) ;
	if ( !m_bMovieArt )
		CLoginScreen::ShowText ( rect.left + 2, rcField.top + 3, "Password", s_dwTitleColor, pszFont, 13 ) ;

	CLoginScreen::ShowButton ( LGN_CTRL_ENTER, s_pszConfirm, NULL ) ;
	CLoginScreen::ShowButton ( LGN_CTRL_SAVE, s_pszPushBtn, "Remember" ) ;
	CLoginScreen::ShowField ( 2 ) ;
	CLoginScreen::ShowButton ( LGN_CTRL_EXIT, s_pszExitBtn, NULL ) ;
	CLoginScreen::ShowButton ( LGN_CTRL_RETURN, s_pszPushBtn, "Back" ) ;
	CLoginScreen::ShowField ( 1 ) ;
	CLoginScreen::ShowButton ( LGN_CTRL_MENU, s_pszMenuBtn, NULL ) ;
	if ( m_bMenuOpen )
	{
		int nLines = ::GetLoginMenuLines ( ( int ) m_setMenu.size () ) ;
		if ( nLines > 0 )
		{
			RECT rcFirst, rcLast, rcMenu ;
			CLoginLayout::GetRect ( LGN_CTRL_MENU_ITEM, rcFirst ) ;
			CLoginLayout::GetRect ( LGN_CTRL_MENU_ITEM + nLines - 1, rcLast ) ;
			::UnionRect ( &rcMenu, &rcFirst, &rcLast ) ;
			rcMenu.right = rcMenu.left + ( rcMenu.right - rcMenu.left ) - 13 ;
			if ( !m_bMovieArt || !ShowMovieArtStretched ( LGN_ART_MENU, rcMenu ) )
				CLoginScreen::ShowAniStretched ( s_pszMenuBk, 0, rcMenu ) ;
			for ( int i = 0; i < nLines; i++ )
			{
				CLoginLayout::GetTextRect ( LGN_CTRL_MENU_ITEM + i, rect ) ;
				CLoginScreen::ShowText ( rect.left, rect.top, m_setMenu[i].c_str (), s_dwMenuColor, pszFont, 14 ) ;
			}
		}
	}
	CLoginScreen::ShowButton ( LGN_CTRL_DELETE, s_pszDeleteBtn, NULL ) ;
	CLoginScreen::ShowSoftKeyboard () ;
}

void CLoginScreen::ShowSoftKeyboard ()
{
	if ( !m_objKeyboard.IsVisible () )
		return ;
	const char* pszFont = GameDataSetQuery()->GetStr ( 50000 ) ;
	const DWORD dwVeil = 0xB3000000 ;
	RECT rc ;
	m_objKeyboard.GetBorder ( rc ) ;
	CMyBitmap::ShowRect ( rc.left, rc.top, rc.right, rc.bottom, 0xB3000000 ) ;
	m_objKeyboard.GetPartRect ( LGN_KB_LETTER_BG, rc ) ;
	CMyBitmap::ShowBlock ( rc.left, rc.top, rc.right, rc.bottom, dwVeil ) ;
	m_objKeyboard.GetPartRect ( LGN_KB_OTHER_BG, rc ) ;
	CMyBitmap::ShowBlock ( rc.left, rc.top, rc.right, rc.bottom, dwVeil ) ;
	m_objKeyboard.GetPartRect ( LGN_KB_TOP_BG, rc ) ;
	CMyBitmap::ShowBlock ( rc.left, rc.top, rc.right, rc.bottom, dwVeil ) ;
	m_objKeyboard.GetTextRect ( LGN_KB_TOP_BG, rc ) ;
	CLoginScreen::ShowTextCentred ( rc, "软键盘", 0xB6C29C, pszFont, 14 ) ;
	m_objKeyboard.GetPartRect ( LGN_KB_EXIT, rc ) ;
	ShowMovieArt ( m_objKeyboard.GetArt ( LGN_KB_EXIT ), rc.left, rc.top, 255, false ) ;
	m_objKeyboard.GetTextRect ( LGN_KB_LOCK, rc ) ;
	CLoginScreen::ShowText ( rc.left, rc.top + 2, m_objKeyboard.GetCaseText (), 0xB6C29C, pszFont, 14 ) ;
	int setOrder[LGN_KB_LETTERS + LGN_KB_OTHERS + 3] ;
	int n = 0 ;
	for ( int i = 0; i < LGN_KB_LETTERS; i++ )
		setOrder[n++] = LGN_KB_LETTER + i ;
	setOrder[n++] = LGN_KB_LOCK ;
	for ( int i = 0; i < LGN_KB_OTHERS; i++ )
		setOrder[n++] = LGN_KB_OTHER + i ;
	setOrder[n++] = LGN_KB_BACKSPACE ;
	setOrder[n++] = LGN_KB_ENTER ;
	for ( int i = 0; i < n; i++ )
	{
		int nPart = setOrder[i] ;
		m_objKeyboard.GetPartRect ( nPart, rc ) ;
		if ( nPart == LGN_KB_BACKSPACE )
		{
			ShowMovieArtStretched ( m_objKeyboard.GetArt ( nPart ), rc ) ;
			DWORD dwArrow = 0xFF000000 | m_objKeyboard.GetArrowColor () ;
			int nLeft = rc.left + 13, nRight = rc.left + 37, nTop = rc.top + 10, nBottom = rc.top + 24, nMid = ( nTop + nBottom ) / 2 ;
			CMyBitmap::ShowLine ( nLeft, nMid, nRight, nMid, dwArrow ) ;
			CMyBitmap::ShowLine ( nLeft, nMid, nLeft + 7, nTop, dwArrow ) ;
			CMyBitmap::ShowLine ( nLeft, nMid, nLeft + 7, nBottom, dwArrow ) ;
			continue ;
		}
		ShowMovieArt ( m_objKeyboard.GetArt ( nPart ), rc.left, rc.top, 255, false ) ;
		std::string strText = m_objKeyboard.GetKeyText ( nPart ) ;
		if ( !strText.empty () && m_objKeyboard.GetTextRect ( nPart, rc ) )
			CLoginScreen::ShowTextCentred ( rc, strText.c_str (), m_objKeyboard.GetKeyColor ( nPart ), pszFont, 20 ) ;
	}
}

void CLoginScreen::ShowMsg ()
{
	if ( m_nMsg == LGN_MSG_NONE )
		return ;
	RECT rect ;
	CLoginLayout::GetMsgRect ( m_nMsg, rect ) ;
	if ( m_bMovieArt )
		CMyBitmap::ShowBlock ( 0, 0, 1024, 768, 0xB2000000 ) ;
	if ( !m_bMovieArt || !ShowMovieArt ( LGN_ART_MSG, rect.left, rect.top, 204, false ) )
		CLoginScreen::ShowAniStretched ( s_pszMsgBk, 0, rect ) ;
	CLoginLayout::GetMsgTextRect ( m_nMsg, rect ) ;
	if ( m_nMsg == LGN_MSG_ERROR )
		CLoginScreen::ShowTextWrapped ( rect, m_strError.c_str (), s_dwMsgColor, GameDataSetQuery()->GetStr ( 50000 ), 16, true ) ;
	else
	{
		for ( int i = 0; ::GetLoginMsgLine ( m_nMsg, i ) != NULL; i++ )
			CLoginScreen::ShowText ( rect.left, rect.top + i * 20, ::GetLoginMsgLine ( m_nMsg, i ), s_dwMsgColor, GameDataSetQuery()->GetStr ( 50000 ), 18 ) ;
	}
	if ( CLoginLayout::GetMsgButtonRect ( m_nMsg, LGN_CTRL_MSG_OK, rect ) )
	{
		int nState = ( m_nPressed == LGN_CTRL_MSG_OK && m_nHover == LGN_CTRL_MSG_OK ) ? LGN_ART_DOWN : ( m_nHover == LGN_CTRL_MSG_OK ) ? LGN_ART_OVER : LGN_ART_UP ;
		if ( !m_bMovieArt || !ShowMovieArt ( ::GetLoginArt ( LGN_CTRL_MSG_OK, nState ), rect.left, rect.top, 255, false ) )
			CLoginScreen::ShowAniStretched ( s_pszConfirm, nState == LGN_ART_DOWN ? 1 : 0, rect ) ;
	}
	if ( CLoginLayout::GetMsgButtonRect ( m_nMsg, LGN_CTRL_MSG_CANCEL, rect ) )
	{
		int nState = ( m_nPressed == LGN_CTRL_MSG_CANCEL && m_nHover == LGN_CTRL_MSG_CANCEL ) ? LGN_ART_DOWN : ( m_nHover == LGN_CTRL_MSG_CANCEL ) ? LGN_ART_OVER : LGN_ART_UP ;
		if ( !m_bMovieArt || !ShowMovieArt ( ::GetLoginArt ( LGN_CTRL_MSG_CANCEL, nState ), rect.left, rect.top, 255, false ) )
			CLoginScreen::ShowAniStretched ( s_pszCancel, nState == LGN_ART_DOWN ? 1 : 0, rect ) ;
	}
}

void CLoginScreen::ShowTips ()
{
	if ( m_nMsg != LGN_MSG_NONE || m_nHover == LGN_CTRL_NONE || !CLoginScreen::IsCtrlEnabled ( m_nHover ) )
		return ;
	if ( m_nPanel == LGN_PANEL_SERVER && m_nHover >= LGN_CTRL_BAR && m_nHover < LGN_CTRL_BAR + LGN_SERVER_SLOTS )
	{
		DWORD dwColor = 0xFFFFFF ;
		::ParseLoginColor ( m_objState.m_strFontColor.c_str (), dwColor ) ;
		double dSize = 12 ;
		::ParseLoginNumber ( m_objState.m_strFontSize.c_str (), dSize ) ;
		RECT rcBox = { m_ptMouse.x - 50, m_ptMouse.y + 1, m_ptMouse.x + 125, m_ptMouse.y + 27 } ;
		if ( m_bMovieArt )
			CMyBitmap::ShowBlock ( rcBox.left, rcBox.top, rcBox.right, rcBox.bottom, 0x7F000000 ) ;
		else
			CLoginScreen::ShowAniStretched ( s_pszTipBk, 0, rcBox ) ;
		RECT rcText = { m_ptMouse.x - 49, m_ptMouse.y + 8, m_ptMouse.x + 124, m_ptMouse.y + 24 } ;
		CLoginScreen::ShowTextCentred ( rcText, m_infoBar[m_nHover - LGN_CTRL_BAR].strTip.c_str (), dwColor,
										m_objState.m_strFontFont.c_str (), _isnan ( dSize ) ? 12 : ( int ) dSize ) ;
		return ;
	}
	if ( m_nPanel != LGN_PANEL_ACCOUNT || ( m_nHover != LGN_CTRL_DELETE && m_nHover != LGN_CTRL_MENU ) || !m_objState.IsLoaded () )
		return ;
	if ( ::TimeGet () - m_dwHoverTime <= 5 * 1000 / 24 )
		return ;
	const std::string& strTip = ( m_nHover == LGN_CTRL_DELETE ) ? m_objState.m_strDelRecordTip : m_objState.m_strRecordMenuTip ;
	RECT rcBox = { m_ptMouse.x - 40, m_ptMouse.y - 83, m_ptMouse.x + 97, m_ptMouse.y } ;
	if ( m_bMovieArt )
		CMyBitmap::ShowBlock ( rcBox.left, rcBox.top, rcBox.right, rcBox.bottom, 0x7F000000 ) ;
	else
		CLoginScreen::ShowAniStretched ( s_pszTipBk, 0, rcBox ) ;
	RECT rcText = { m_ptMouse.x - 34, m_ptMouse.y - 80, m_ptMouse.x + 92, m_ptMouse.y - 8 } ;
	CLoginScreen::ShowTextWrapped ( rcText, strTip.c_str (), m_bMovieArt ? s_dwPop2Color : 0xFFFFFF, GameDataSetQuery()->GetStr ( 50000 ), 12, false ) ;
}

void CLoginScreen::ProcessHover ()
{
	POINT pt ;
	::GetCursorPos ( &pt ) ;
	CWnd::ScreenToClient ( &pt ) ;
	m_ptMouse = pt ;
	RECT rcClient ;
	CWnd::GetClientRect ( &rcClient ) ;
	int nCtrl = LGN_CTRL_NONE ;
	if ( ::PtInRect ( &rcClient, pt ) )
		nCtrl = CLoginLayout::HitTest ( m_nPanel, m_nMsg, m_bMenuOpen ? ::GetLoginMenuLines ( ( int ) m_setMenu.size () ) : 0,
										CLoginScreen::GetPageAmount () > 0, pt, m_bBars ) ;
	CLoginScreen::ProcessKeyboardHover () ;
	if ( m_objKeyboard.IsVisible () && m_nPanel == LGN_PANEL_ACCOUNT && m_nMsg == LGN_MSG_NONE && m_objKeyboard.HitTest ( pt ) != LGN_KB_NONE )
		nCtrl = LGN_CTRL_NONE ;
	if ( nCtrl != m_nHover )
	{
		int nOld = GetSlotIndex ( m_nHover ), nNew = GetSlotIndex ( nCtrl ) ;
		if ( nOld >= 0 && m_bSlotOver[nOld] )
		{
			m_bSlotOver[nOld] = false ;
			m_dwSlotTime[nOld] = ::TimeGet () ;
		}
		if ( nNew >= 0 && CLoginScreen::IsCtrlEnabled ( nCtrl ) )
		{
			m_bSlotOver[nNew] = true ;
			m_dwSlotTime[nNew] = ::TimeGet () ;
		}
		m_nHover = nCtrl ;
		m_nSpriteRest = LGN_CTRL_NONE ;
		m_dwHoverTime = ::TimeGet () ;
		if ( CLoginScreen::IsCtrlEnabled ( nCtrl ) && m_nPressed == LGN_CTRL_NONE )
			CLoginScreen::PlayLoginSound ( CLoginScreen::GetCtrlSound ( nCtrl, 0 ) ) ;
	}
}

void CLoginScreen::Show ()
{
	m_nDepth ++ ;
	CLoginScreen::ShowFrame () ;
	CLoginScreen::EndNesting () ;
}

void CLoginScreen::ShowFrame ()
{
	if ( m_hWnd == NULL || m_bDead || !CWnd::IsWindowVisible () )
		return ;
	if ( !m_bStarted )
	{
		if ( !m_objState.IsLoaded () )
			return ;
		CLoginScreen::Start () ;
		if ( m_bDead )
			return ;
	}
	CLoginScreen::ProcessHover () ;
	RECT rect ;
	CLoginLayout::GetPanelRect ( m_nPanel, rect ) ;
	{
		CLoginArtPart setPart[2] ;
		int nPart = ::GetLoginPanelArt ( m_nPanel, setPart, 2 ) ;
		BOOL bShown = m_bMovieArt && nPart > 0 ;
		for ( int i = 0; bShown && i < nPart; i++ )
			bShown = ShowMovieArtPart ( GetMovieArt ( setPart[i].nArt ), setPart[i], 255 ) ;
		if ( !bShown )
			CLoginScreen::ShowAniStretched ( s_pszPanelBk, 0, rect ) ;
	}
	switch ( m_nPanel )
	{
	case LGN_PANEL_GROUP:	CLoginScreen::ShowGroupPanel () ;	break ;
	case LGN_PANEL_SERVER:	CLoginScreen::ShowServerPanel () ;	break ;
	case LGN_PANEL_ACCOUNT:	CLoginScreen::ShowAccountPanel () ;	break ;
	default:				break ;
	}
	if ( m_bVersion )
	{
		double dX = 4, dY = 4, dSize = 0 ;
		DWORD dwColor = 0xFFFF00 ;
		::ParseLoginNumber ( m_objState.m_strVersionX.c_str (), dX ) ;
		::ParseLoginNumber ( m_objState.m_strVersionY.c_str (), dY ) ;
		::ParseLoginNumber ( m_objState.m_strVersionSize.c_str (), dSize ) ;
		::ParseLoginColor ( m_objState.m_strVersionColor.c_str (), dwColor ) ;
		CLoginScreen::ShowText ( _isnan ( dX ) ? 4 : ( int ) dX, _isnan ( dY ) ? 4 : ( int ) dY, m_strVersion.c_str (), dwColor,
								 m_objState.m_strVersionFont.c_str (), _isnan ( dSize ) ? 15 : ( int ) dSize ) ;
	}
	CLoginScreen::ShowMsg () ;
	CLoginScreen::ShowTips () ;
}
