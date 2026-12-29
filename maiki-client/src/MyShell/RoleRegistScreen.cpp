#include "stdafx.h"
#include "MyShell.h"
#include "RoleRegistScreen.h"
#include "ND_Bitmap.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

static const char* s_pszSelectPlayIni = "ini\\SelectPlay.ini" ;
static const char* s_pszGuiIni = "ini\\GUI.ini" ;
static const char* s_pszFaceAni = "ani/PlayerFace.Ani" ;

static char s_szBtnCreate[] = "PublicConfirm" ;
static char s_szBtnReselect[] = "PublicCancel" ;
static char s_szBtnPageL[] = "PublicBtnPageL" ;
static char s_szBtnPageR[] = "PublicBtnPageR" ;
static char s_szBtnOk[] = "PublicConfirm" ;
static char s_szBtnCancel[] = "PublicCancel" ;
static char s_szEditBk[] = "PublicSashName" ;
static const char* s_pszPanelBk = "PublicBG01" ;
static const char* s_pszMainBk = "PublicBG02" ;
static const char* s_pszFaceBk = "PublicInfoBG03" ;
static const char* s_pszSexCheck = "Check30" ;

static const char* s_pszMovieAni = "ani/MaikiFlash.ani" ;

CRoleRegistScreen::CRoleRegistScreen ( CFlashStandIn* pStandIn )
{
	m_pStandIn = pStandIn ;
	m_nRoleType = 0 ;
	m_nItem = 0 ;
	m_nPanel = RRS_PANEL_NONE ;
	m_bExit = false ;
	m_bRegisterPending = false ;
	m_szError[0] = 0 ;
	m_szUserName[0] = 0 ;
	m_ptOrigin = CPoint ( 0, 0 ) ;
	m_bMovieArt = false ;
	for ( int i = 0; i < RRS_BUTTON_AMOUNT; i++ )
		m_bHover[i] = false ;
}

CRoleRegistScreen::~CRoleRegistScreen ()
{
}

BOOL CRoleRegistScreen::CreateButton ( CMyButton& btn, UINT nID, const RECT& rect, char* pszImage, BOOL bVisible )
{
	DWORD dwStyle = WS_CHILD | BS_PUSHBUTTON | BS_OWNERDRAW ;
	if ( bVisible )
		dwStyle |= WS_VISIBLE ;
	if ( !btn.Create ( "", dwStyle, rect, this, 0 ) )
		return false ;
	btn.Init ( m_ptOrigin.x, m_ptOrigin.y, pszImage ) ;
	btn.SetDlgCtrlID ( nID ) ;
	return true ;
}

BOOL CRoleRegistScreen::Create ( CWnd* pOwner, UINT nID, const RECT& rect )
{
	char szDir[MAX_PATH] = "" ;
	::GetCurrentDirectory ( sizeof ( szDir ), szDir ) ;
	char szFile[MAX_PATH * 2] = "" ;
	sprintf ( szFile, "%s\\%s", szDir, s_pszSelectPlayIni ) ;
	m_objIni.Load ( szFile ) ;
	sprintf ( szFile, "%s\\%s", szDir, s_pszGuiIni ) ;
	m_objLayout.Load ( szFile ) ;

	LPCTSTR pszClass = AfxRegisterWndClass ( 0, NULL, NULL, NULL ) ;
	if ( !CWnd::CreateEx ( 0, pszClass, "", WS_CHILD | WS_VISIBLE, rect, pOwner, nID ) )
		return false ;
	CRect rcWnd ;
	CWnd::GetWindowRect ( rcWnd ) ;
	m_ptOrigin = rcWnd.TopLeft () ;

	m_bMovieArt = ( GameDataSetQuery()->GetDataAni ( s_pszMovieAni, "RoleRegist28", EXIGENCE_IMMEDIATE ) != NULL ) ;

	RECT rc ;
	if ( CRoleRegistScreen::GetButtonRect ( RRS_BTN_CREATE, IDC_RRS_CREATE, rc ) )
		CreateButton ( m_btnCreate, IDC_RRS_CREATE, rc, s_szBtnCreate, true ) ;
	if ( CRoleRegistScreen::GetButtonRect ( RRS_BTN_RESELECT, IDC_RRS_RESELECT, rc ) )
		CreateButton ( m_btnReselect, IDC_RRS_RESELECT, rc, s_szBtnReselect, true ) ;
	if ( CRoleRegistScreen::GetButtonRect ( RRS_BTN_FACE_LEFT, IDC_RRS_FACE_LEFT, rc ) )
		CreateButton ( m_btnFaceLeft, IDC_RRS_FACE_LEFT, rc, s_szBtnPageL, true ) ;
	if ( CRoleRegistScreen::GetButtonRect ( RRS_BTN_FACE_RIGHT, IDC_RRS_FACE_RIGHT, rc ) )
		CreateButton ( m_btnFaceRight, IDC_RRS_FACE_RIGHT, rc, s_szBtnPageR, true ) ;
	CRoleRegistScreen::GetButtonRect ( RRS_BTN_READY_OK, IDC_RRS_READY_OK, rc ) ;
	CreateButton ( m_btnReadyOk, IDC_RRS_READY_OK, rc, s_szBtnOk, false ) ;
	CRoleRegistScreen::GetButtonRect ( RRS_BTN_READY_NO, IDC_RRS_READY_NO, rc ) ;
	CreateButton ( m_btnReadyNo, IDC_RRS_READY_NO, rc, s_szBtnCancel, false ) ;
	CRoleRegistScreen::GetButtonRect ( RRS_BTN_ERROR_OK, IDC_RRS_ERROR_OK, rc ) ;
	CreateButton ( m_btnErrorOk, IDC_RRS_ERROR_OK, rc, s_szBtnOk, false ) ;
	CRoleRegistScreen::GetButtonRect ( RRS_BTN_EXIT_OK, IDC_RRS_EXIT_OK, rc ) ;
	CreateButton ( m_btnExitOk, IDC_RRS_EXIT_OK, rc, s_szBtnOk, false ) ;
	CRoleRegistScreen::GetButtonRect ( RRS_BTN_EXIT_NO, IDC_RRS_EXIT_NO, rc ) ;
	CreateButton ( m_btnExitNo, IDC_RRS_EXIT_NO, rc, s_szBtnCancel, false ) ;

	BOOL bCentred = false ;
	BOOL bName = false ;
	if ( m_bMovieArt )
	{
		bName = ::GetRegistTextRect ( RRS_TEXT_NAME, rc, bCentred ) ;
		::InflateRect ( &rc, 2, 2 ) ;
	}
	else
		bName = m_objLayout.GetRect ( IDC_RRS_NAME, rc ) ;
	if ( bName && m_edtName.Create ( WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL, rc, this, 0 ) )
	{
		m_edtName.Init ( m_ptOrigin.x, m_ptOrigin.y, false, m_bMovieArt ? NULL : s_szEditBk, 0x000000, m_objIni.m_fontName.dwColor ) ;
		m_edtName.SetLimitText ( RRS_NAME_LIMIT ) ;
		m_edtName.SetOffset ( m_bMovieArt ? CPoint ( 2, 2 ) : CPoint ( 4, 6 ) ) ;
		m_edtName.SetDlgCtrlID ( IDC_RRS_NAME ) ;
	}
	return true ;
}

BOOL CRoleRegistScreen::GetButtonRect ( int nButton, UINT nID, RECT& rect )
{
	if ( m_bMovieArt )
		return ::GetRegistButtonRect ( nButton, rect ) ;
	switch ( nButton )
	{
	case RRS_BTN_READY_OK:	CRoleRegistLayout::GetPanelButtonRect ( RRS_PANEL_READY, 0, rect ) ;	return true ;
	case RRS_BTN_READY_NO:	CRoleRegistLayout::GetPanelButtonRect ( RRS_PANEL_READY, 1, rect ) ;	return true ;
	case RRS_BTN_ERROR_OK:	CRoleRegistLayout::GetPanelButtonRect ( RRS_PANEL_ERROR, 0, rect ) ;	return true ;
	case RRS_BTN_EXIT_OK:	CRoleRegistLayout::GetPanelButtonRect ( RRS_PANEL_EXIT, 0, rect ) ;	return true ;
	case RRS_BTN_EXIT_NO:	CRoleRegistLayout::GetPanelButtonRect ( RRS_PANEL_EXIT, 1, rect ) ;	return true ;
	default:				return m_objLayout.GetRect ( nID, rect ) ;
	}
}

void CRoleRegistScreen::Release ()
{
	if ( m_hWnd != NULL )
		CWnd::DestroyWindow () ;
	delete this ;
}

void CRoleRegistScreen::OnVariable ( const char* pszName, const char* pszValue )
{
	if ( pszName == NULL )
		return ;
	if ( pszValue == NULL )
		pszValue = "" ;
	if ( strcmp ( pszName, "SetRoleType" ) == 0 )
		CRoleRegistScreen::ResetRole ( atoi ( pszValue ) ) ;
	else if ( strcmp ( pszName, "SetLoginError" ) == 0 )
	{
		strncpy ( m_szError, pszValue, sizeof ( m_szError ) - 1 ) ;
		m_szError[sizeof ( m_szError ) - 1] = 0 ;
		m_bRegisterPending = false ;
		CRoleRegistScreen::SetPanel ( RRS_PANEL_ERROR ) ;
	}
	else if ( strcmp ( pszName, "SetExit" ) == 0 )
		CRoleRegistScreen::SetExitPanel ( true ) ;
}

void CRoleRegistScreen::Play ()
{
}

void CRoleRegistScreen::Stop ()
{
}

void CRoleRegistScreen::MoveScreen ( int x, int y, int nWidth, int nHeight )
{
	if ( m_hWnd != NULL )
		CWnd::MoveWindow ( x, y, nWidth, nHeight, false ) ;
}

void CRoleRegistScreen::ResetRole ( int nRoleType )
{
	m_nRoleType = nRoleType ;
	m_nItem = 0 ;
	::GetRegistPortraits ( m_objIni, nRoleType, m_setFile, m_setID ) ;
	m_nPanel = RRS_PANEL_NONE ;
	m_bRegisterPending = false ;
	m_szError[0] = 0 ;
	m_szUserName[0] = 0 ;
	if ( m_edtName.m_hWnd != NULL )
		m_edtName.SetWindowText ( "" ) ;
	CRoleRegistScreen::UpdateButtons () ;
	if ( ::GetRegistCharIndex ( nRoleType ) != 0 )
	{
		CRoleRegistScreen::PlayRegistSound ( CSelectPlayIni::SOUND_PROPERTYPL ) ;
		if ( m_edtName.m_hWnd != NULL && CWnd::IsWindowVisible () )
			m_edtName.SetFocus () ;
	}
}

void CRoleRegistScreen::SetPanel ( int nPanel )
{
	m_nPanel = nPanel ;
	switch ( nPanel )
	{
	case RRS_PANEL_READY:	CRoleRegistScreen::PlayRegistSound ( CSelectPlayIni::SOUND_READYPLUS ) ;	break ;
	case RRS_PANEL_AFFIRM:	CRoleRegistScreen::PlayRegistSound ( CSelectPlayIni::SOUND_PROPERTYRI ) ;	break ;
	case RRS_PANEL_ERROR:	CRoleRegistScreen::PlayRegistSound ( CSelectPlayIni::SOUND_ERRORPLUS ) ;	break ;
	default:				break ;
	}
	CRoleRegistScreen::UpdateButtons () ;
	CRoleRegistScreen::UpdateFocus () ;
}

void CRoleRegistScreen::SetExitPanel ( BOOL bShow )
{
	m_bExit = bShow ;
	if ( bShow )
		CRoleRegistScreen::PlayRegistSound ( CSelectPlayIni::SOUND_EXITPLUS ) ;
	CRoleRegistScreen::UpdateButtons () ;
	CRoleRegistScreen::UpdateFocus () ;
}

void CRoleRegistScreen::UpdateFocus ()
{
	if ( m_hWnd == NULL || !CWnd::IsWindowVisible () )
		return ;
	CWnd* pFocus = NULL ;
	if ( m_bExit )
		pFocus = &m_btnExitOk ;
	else if ( m_nPanel == RRS_PANEL_READY )
		pFocus = &m_btnReadyOk ;
	else if ( m_nPanel == RRS_PANEL_ERROR )
		pFocus = &m_btnErrorOk ;
	else if ( m_nPanel == RRS_PANEL_NONE && ::GetRegistCharIndex ( m_nRoleType ) != 0 )
		pFocus = &m_edtName ;
	if ( pFocus != NULL && pFocus->m_hWnd != NULL && pFocus->IsWindowVisible () )
		pFocus->SetFocus () ;
}

void CRoleRegistScreen::UpdateButtons ()
{
	struct { CMyButton* pBtn ; BOOL bShow ; } setBtn[] =
	{
		{ &m_btnReadyOk, m_nPanel == RRS_PANEL_READY },
		{ &m_btnReadyNo, m_nPanel == RRS_PANEL_READY },
		{ &m_btnErrorOk, m_nPanel == RRS_PANEL_ERROR },
		{ &m_btnExitOk, m_bExit },
		{ &m_btnExitNo, m_bExit },
	} ;
	for ( int i = 0; i < sizeof ( setBtn ) / sizeof ( setBtn[0] ); i++ )
	{
		if ( setBtn[i].pBtn->m_hWnd != NULL )
			setBtn[i].pBtn->ShowWindow ( setBtn[i].bShow ? SW_SHOW : SW_HIDE ) ;
	}
}

void CRoleRegistScreen::PlayRegistSound ( int nSound )
{
	if ( nSound < 0 || nSound >= CSelectPlayIni::SOUND_AMOUNT )
		return ;
	const char* pszFile = m_objIni.m_szSound[nSound] ;
	if ( pszFile[0] == 0 )
		return ;
	char szPath[MAX_PATH] = "" ;
	_snprintf ( szPath, sizeof ( szPath ) - 1, "sound/%s", pszFile ) ;
	::DXPlayMedia ( szPath, 0 ) ;
}

void CRoleRegistScreen::RaiseCommand ( const char* pszCommand, const char* pszArgs )
{
	if ( m_pStandIn != NULL )
		m_pStandIn->FSCommand ( pszCommand, pszArgs ) ;
}

void CRoleRegistScreen::OnCreateChr ()
{
	CRoleRegistScreen::PlayRegistSound ( CSelectPlayIni::SOUND_CRBNTPB ) ;
	CRoleRegistScreen::SetPanel ( RRS_PANEL_READY ) ;
	char szName[256] = "" ;
	if ( m_edtName.m_hWnd != NULL )
		m_edtName.GetWindowText ( szName, sizeof ( szName ) ) ;
	::ClipRegistName ( szName ) ;
	strcpy ( m_szUserName, szName ) ;
	CRoleRegistScreen::RaiseCommand ( "SetLook", ::GetRegistLook ( m_setID, m_nItem ) ) ;
	CRoleRegistScreen::RaiseCommand ( "SetName", m_szUserName ) ;
}

BOOL CRoleRegistScreen::OnCommand ( WPARAM wParam, LPARAM lParam )
{
	if ( HIWORD ( wParam ) != BN_CLICKED )
		return CWnd::OnCommand ( wParam, lParam ) ;
	UINT nID = LOWORD ( wParam ) ;
	BOOL bMain = !m_bExit && m_nPanel == RRS_PANEL_NONE && ::GetRegistCharIndex ( m_nRoleType ) != 0 ;
	switch ( nID )
	{
	case IDC_RRS_CREATE:
		if ( bMain )
			CRoleRegistScreen::OnCreateChr () ;
		break ;
	case IDC_RRS_RESELECT:
		if ( bMain )
		{
			m_nItem = 0 ;
			CRoleRegistScreen::PlayRegistSound ( CSelectPlayIni::SOUND_REBNTPB ) ;
			CRoleRegistScreen::RaiseCommand ( "RoleReturn", "1" ) ;
		}
		break ;
	case IDC_RRS_FACE_LEFT:
	case IDC_RRS_FACE_RIGHT:
		if ( bMain )
		{
			m_nItem = ::PageRegistPortrait ( m_nItem, ( int ) m_setFile.size (), nID == IDC_RRS_FACE_RIGHT ) ;
			CRoleRegistScreen::PlayRegistSound ( CSelectPlayIni::SOUND_LRBNTPB ) ;
		}
		break ;
	case IDC_RRS_READY_OK:
		if ( !m_bExit && m_nPanel == RRS_PANEL_READY )
		{
			CRoleRegistScreen::PlayRegistSound ( CSelectPlayIni::SOUND_READYOKR ) ;
			CRoleRegistScreen::PlayRegistSound ( CSelectPlayIni::SOUND_PROPERTYPL ) ;
			CRoleRegistScreen::SetPanel ( RRS_PANEL_AFFIRM ) ;
			m_bRegisterPending = true ;
		}
		break ;
	case IDC_RRS_READY_NO:
		if ( !m_bExit && m_nPanel == RRS_PANEL_READY )
		{
			CRoleRegistScreen::PlayRegistSound ( CSelectPlayIni::SOUND_READYNOR ) ;
			CRoleRegistScreen::SetPanel ( RRS_PANEL_NONE ) ;
		}
		break ;
	case IDC_RRS_ERROR_OK:
		if ( !m_bExit && m_nPanel == RRS_PANEL_ERROR )
		{
			CRoleRegistScreen::PlayRegistSound ( CSelectPlayIni::SOUND_PRESSBUT ) ;
			if ( m_edtName.m_hWnd != NULL )
				m_edtName.SetWindowText ( "" ) ;
			CRoleRegistScreen::SetPanel ( RRS_PANEL_NONE ) ;
		}
		break ;
	case IDC_RRS_EXIT_OK:
		if ( m_bExit )
		{
			CRoleRegistScreen::PlayRegistSound ( CSelectPlayIni::SOUND_EXOKBNTPB ) ;
			CRoleRegistScreen::RaiseCommand ( "ExitCOnfirm", "1" ) ;
		}
		break ;
	case IDC_RRS_EXIT_NO:
		if ( m_bExit )
		{
			CRoleRegistScreen::PlayRegistSound ( CSelectPlayIni::SOUND_EXNOBNTPB ) ;
			CRoleRegistScreen::SetExitPanel ( false ) ;
		}
		break ;
	default:
		return CWnd::OnCommand ( wParam, lParam ) ;
	}
	return true ;
}

LRESULT CRoleRegistScreen::WindowProc ( UINT message, WPARAM wParam, LPARAM lParam )
{
	if ( message == WM_RRS_REGISTER )
	{
		if ( m_nPanel == RRS_PANEL_AFFIRM && !m_bExit )
			CRoleRegistScreen::RaiseCommand ( "RoleRigister", "1" ) ;
		return 0 ;
	}
	if ( message == WM_ERASEBKGND )
		return true ;
	if ( message >= WM_CTLCOLORMSGBOX && message <= WM_CTLCOLORSTATIC )
	{
		::SetBkMode ( (HDC)wParam, TRANSPARENT ) ;
		return (LRESULT)(HBRUSH)g_StockBrush ;
	}
	return CWnd::WindowProc ( message, wParam, lParam ) ;
}

void CRoleRegistScreen::ShowAni ( const char* pszAniFile, const char* pszTitle, UINT uFrame, int x, int y )
{
	IAni* pAni = GameDataSetQuery()->GetDataAni ( pszAniFile, pszTitle, EXIGENCE_IMMEDIATE ) ;
	if ( pAni != NULL )
		pAni->Show ( uFrame, x, y ) ;
}

void CRoleRegistScreen::ShowAniStretched ( const char* pszAniFile, const char* pszTitle, UINT uFrame, const RECT& rect )
{
	IAni* pAni = GameDataSetQuery()->GetDataAni ( pszAniFile, pszTitle, EXIGENCE_IMMEDIATE ) ;
	if ( pAni == NULL )
		return ;
	CMyBitmap* pFrame = pAni->GetFrame ( uFrame ) ;
	if ( pFrame == NULL )
		return ;
	RECT rcSrc = { 0, 0, pFrame->GetWidth (), pFrame->GetHeight () } ;
	int nWidth = 0, nHeight = 0 ;
	if ( ::GetStretchArtExtent ( pszTitle, nWidth, nHeight ) )
		::SetRect ( &rcSrc, 0, 0, nWidth, nHeight ) ;
	pAni->ShowEx ( uFrame, rect.left, rect.top, &rcSrc, rect.right - rect.left, rect.bottom - rect.top ) ;
}

void CRoleRegistScreen::ShowText ( int x, int y, const char* pszText, const CRegistFont& font )
{
	if ( pszText == NULL || pszText[0] == 0 )
		return ;
	CMyBitmap::ShowString ( x, y, font.dwColor, pszText, font.szFont[0] != 0 ? font.szFont : NULL, font.nSize ) ;
}

void CRoleRegistScreen::ShowTextCentred ( const RECT& rect, const char* pszText, const CRegistFont& font )
{
	if ( pszText == NULL )
		return ;
	int nWidth = ( int ) strlen ( pszText ) * ( ( font.nSize + 1 ) / 2 ) ;
	int x = rect.left + ( rect.right - rect.left - nWidth ) / 2 ;
	int y = rect.top + ( rect.bottom - rect.top - font.nSize ) / 2 ;
	CRoleRegistScreen::ShowText ( x, y, pszText, font ) ;
}

void CRoleRegistScreen::ShowFace ( int nItem, const RECT& rect )
{
	if ( nItem < 0 || nItem >= ( int ) m_setFile.size () )
		return ;
	char szTitle[64] = "" ;
	if ( !::GetRegistFaceTitle ( m_setFile[nItem].c_str (), szTitle, sizeof ( szTitle ) ) )
		return ;
	CRoleRegistScreen::ShowAniStretched ( s_pszFaceAni, szTitle, 0, rect ) ;
}

void CRoleRegistScreen::Show ()
{
	if ( m_hWnd == NULL || !CWnd::IsWindowVisible () )
		return ;
	if ( m_bMovieArt )
		CRoleRegistScreen::ShowMovie () ;
	else
	{
		if ( ::GetRegistCharIndex ( m_nRoleType ) != 0 )
		{
			CRoleRegistScreen::ShowMain () ;
			CRoleRegistScreen::ShowPanel () ;
		}
		if ( m_bExit )
			CRoleRegistScreen::ShowExitPanel () ;
	}
	CRoleRegistScreen::ProcessHover () ;
	if ( m_bRegisterPending && m_nPanel == RRS_PANEL_AFFIRM )
	{
		m_bRegisterPending = false ;
		CWnd::PostMessage ( WM_RRS_REGISTER, 0, 0 ) ;
	}
}

void CRoleRegistScreen::ShowMain ()
{
	RECT rc ;
	static const int s_nRight[] = { 1610, 1611, 1612, 1613, 1609, 1685, 1686, 1128, 1115, 1113, 1114 } ;
	RECT rcRight = { 0, 0, 0, 0 } ;
	for ( int i = 0; i < sizeof ( s_nRight ) / sizeof ( s_nRight[0] ); i++ )
	{
		if ( m_objLayout.GetRect ( s_nRight[i], rc ) )
		{
			if ( ::IsRectEmpty ( &rcRight ) )
				rcRight = rc ;
			else
				::UnionRect ( &rcRight, &rcRight, &rc ) ;
		}
	}
	if ( !::IsRectEmpty ( &rcRight ) )
	{
		::InflateRect ( &rcRight, 16, 16 ) ;
		CRoleRegistScreen::ShowAniStretched ( g_strControlAni, s_pszMainBk, 0, rcRight ) ;
	}

	const char* pszPanel = ::GetRegistClassPanel ( m_nRoleType ) ;
	if ( pszPanel != NULL && m_objLayout.GetRect ( 1614, rc ) )
		CRoleRegistScreen::ShowAni ( g_strControlAni, pszPanel, 0, rc.left, rc.top ) ;
	if ( m_objLayout.GetRect ( 1116, rc ) )
	{
		const CRegistFont& font = m_objIni.m_fontIntro ;
		int nCell = ( font.nSize + 1 ) / 2 ;
		int nLineBytes = ( nCell > 0 ) ? ( rc.right - rc.left ) / nCell : 0 ;
		std::vector<std::string> setLine ;
		::WrapRegistText ( m_objIni.m_szMetierIntro[::GetRegistMetier ( m_nRoleType ) - 1], nLineBytes, setLine ) ;
		int y = rc.top ;
		for ( size_t i = 0; i < setLine.size (); i++ )
		{
			if ( y + font.nSize > rc.bottom )
				break ;
			CRoleRegistScreen::ShowText ( rc.left, y, setLine[i].c_str (), font ) ;
			y += font.nSize + font.nLeading ;
		}
	}

	if ( m_objLayout.GetRect ( 1611, rc ) )
	{
		RECT rcBk = rc ;
		::InflateRect ( &rcBk, 4, 4 ) ;
		CRoleRegistScreen::ShowAniStretched ( g_strControlAni, s_pszFaceBk, 0, rcBk ) ;
		CRoleRegistScreen::ShowFace ( m_nItem, rc ) ;
	}
	if ( m_objLayout.GetRect ( 1612, rc ) )
		CRoleRegistScreen::ShowTextCentred ( rc, "Avatar", m_objIni.m_fontInfo ) ;
	if ( m_objLayout.GetRect ( 1613, rc ) )
		CRoleRegistScreen::ShowTextCentred ( rc, ::GetRegistClassText ( m_nRoleType ), m_objIni.m_fontInfo ) ;
	if ( m_objLayout.GetRect ( 1685, rc ) )
		CRoleRegistScreen::ShowTextCentred ( rc, ::GetRegistSexText ( m_nRoleType ), m_objIni.m_fontInfo ) ;
	if ( m_objLayout.GetRect ( 1467, rc ) )
		CRoleRegistScreen::ShowAni ( g_strControlAni, s_pszSexCheck, ::GetRegistSex ( m_nRoleType ) == 1 ? 0 : 1, rc.left, rc.top ) ;

	if ( m_edtName.m_hWnd != NULL )
		m_edtName.Show ( 0, 0 ) ;
	if ( m_objLayout.GetRect ( IDC_RRS_NAME, rc ) )
	{
		static const char s_szNameLabel[] = "Name" ;
		const CRegistFont& font = m_objIni.m_fontInfo ;
		int nWidth = ( int ) strlen ( s_szNameLabel ) * ( ( font.nSize + 1 ) / 2 ) ;
		CRoleRegistScreen::ShowText ( rc.left - 8 - nWidth, rc.top + 6, s_szNameLabel, font ) ;
	}
	CMyButton* setBtn[] = { &m_btnFaceLeft, &m_btnFaceRight, &m_btnCreate, &m_btnReselect } ;
	for ( int i = 0; i < sizeof ( setBtn ) / sizeof ( setBtn[0] ); i++ )
	{
		if ( setBtn[i]->m_hWnd != NULL )
			setBtn[i]->Show ( 0, 0 ) ;
	}
}

void CRoleRegistScreen::ShowPanel ()
{
	if ( m_nPanel == RRS_PANEL_NONE )
		return ;
	RECT rc ;
	CRoleRegistLayout::GetPanelRect ( m_nPanel, rc ) ;
	CRoleRegistScreen::ShowAniStretched ( g_strControlAni, s_pszPanelBk, 0, rc ) ;
	switch ( m_nPanel )
	{
	case RRS_PANEL_READY:
		CRoleRegistScreen::ShowText ( 412, 328, m_objIni.m_szReadyText, m_objIni.m_fontReady ) ;
		if ( m_btnReadyOk.m_hWnd != NULL )
			m_btnReadyOk.Show ( 0, 0 ) ;
		if ( m_btnReadyNo.m_hWnd != NULL )
			m_btnReadyNo.Show ( 0, 0 ) ;
		break ;
	case RRS_PANEL_AFFIRM:
		{
			CRoleRegistScreen::ShowText ( 328, 248, m_objIni.m_szAffirmTitle, m_objIni.m_fontAffirm ) ;
			RECT rcFace = { 362, 286, 362 + 100, 286 + 100 } ;
			CRoleRegistScreen::ShowFace ( m_nItem, rcFace ) ;
			CRoleRegistScreen::ShowText ( 354, 405, m_szUserName, m_objIni.m_fontAffirmInfo ) ;
			CRoleRegistScreen::ShowText ( 362, 430, "Job:", m_objIni.m_fontAffirmInfo ) ;
			CRoleRegistScreen::ShowText ( 395, 430, ::GetRegistClassText ( m_nRoleType ), m_objIni.m_fontAffirmInfo ) ;
			CRoleRegistScreen::ShowText ( 362, 455, "Sex:", m_objIni.m_fontAffirmInfo ) ;
			CRoleRegistScreen::ShowText ( 395, 455, ::GetRegistSexText ( m_nRoleType ), m_objIni.m_fontAffirmInfo ) ;
		}
		break ;
	case RRS_PANEL_ERROR:
		{
			const CRegistFont& font = m_objIni.m_fontExit ;
			int nCell = ( font.nSize + 1 ) / 2 ;
			std::vector<std::string> setLine ;
			::WrapRegistText ( m_szError, nCell > 0 ? 178 / nCell : 0, setLine ) ;
			int y = 365 ;
			for ( size_t i = 0; i < setLine.size () && i < 3; i++ )
			{
				CRoleRegistScreen::ShowText ( 431, y, setLine[i].c_str (), font ) ;
				y += font.nSize + 2 ;
			}
			if ( m_btnErrorOk.m_hWnd != NULL )
				m_btnErrorOk.Show ( 0, 0 ) ;
		}
		break ;
	default:
		break ;
	}
}

void CRoleRegistScreen::ShowExitPanel ()
{
	RECT rc ;
	CRoleRegistLayout::GetPanelRect ( RRS_PANEL_EXIT, rc ) ;
	CRoleRegistScreen::ShowAniStretched ( g_strControlAni, s_pszPanelBk, 0, rc ) ;
	CRoleRegistScreen::ShowText ( 412, 338, m_objIni.m_szExitText, m_objIni.m_fontExit ) ;
	if ( m_btnExitOk.m_hWnd != NULL )
		m_btnExitOk.Show ( 0, 0 ) ;
	if ( m_btnExitNo.m_hWnd != NULL )
		m_btnExitNo.Show ( 0, 0 ) ;
}

void CRoleRegistScreen::ProcessHover ()
{
	BOOL bMain = !m_bExit && m_nPanel == RRS_PANEL_NONE && ::GetRegistCharIndex ( m_nRoleType ) != 0 ;
	struct { CMyButton* pBtn ; BOOL bActive ; int nSound ; } setBtn[RRS_BUTTON_AMOUNT] =
	{
		{ &m_btnCreate, bMain, CSelectPlayIni::SOUND_CRBNTRO },
		{ &m_btnReselect, bMain, CSelectPlayIni::SOUND_REBNTRO },
		{ &m_btnFaceLeft, bMain, CSelectPlayIni::SOUND_LRBNTRO },
		{ &m_btnFaceRight, bMain, CSelectPlayIni::SOUND_LRBNTRO },
		{ &m_btnReadyOk, !m_bExit && m_nPanel == RRS_PANEL_READY, CSelectPlayIni::SOUND_READYOKP },
		{ &m_btnReadyNo, !m_bExit && m_nPanel == RRS_PANEL_READY, CSelectPlayIni::SOUND_READYNOP },
		{ &m_btnErrorOk, !m_bExit && m_nPanel == RRS_PANEL_ERROR, CSelectPlayIni::SOUND_ROLLOVER },
		{ &m_btnExitOk, m_bExit, CSelectPlayIni::SOUND_EXOKBNTRO },
		{ &m_btnExitNo, m_bExit, CSelectPlayIni::SOUND_EXNOBNTRO },
	} ;
	for ( int i = 0; i < RRS_BUTTON_AMOUNT; i++ )
	{
		BOOL bOver = setBtn[i].bActive && setBtn[i].pBtn->m_hWnd != NULL && setBtn[i].pBtn->IsWindowVisible ()
						&& setBtn[i].pBtn->IsMouseFocus () ;
		if ( bOver && !m_bHover[i] )
			CRoleRegistScreen::PlayRegistSound ( setBtn[i].nSound ) ;
		m_bHover[i] = bOver ;
	}
}

static BOOL ShowRegistArt ( const CRegistArt& art )
{
	IAni* pAni = GameDataSetQuery()->GetDataAni ( s_pszMovieAni, art.szTitle, EXIGENCE_IMMEDIATE ) ;
	if ( pAni == NULL )
		return false ;
	RECT rcSrc = art.rcSrc ;
	return pAni->ShowEx ( 0, art.x, art.y, &rcSrc, rcSrc.right - rcSrc.left, rcSrc.bottom - rcSrc.top, 255 ) ;
}

void CRoleRegistScreen::ShowMovie ()
{
	if ( ::GetRegistCharIndex ( m_nRoleType ) != 0 )
	{
		CRegistArt art ;
		memset ( &art, 0, sizeof ( art ) ) ;
		sprintf ( art.szTitle, "RoleRegist%d", ::GetRegistStill ( m_nRoleType ) ) ;
		::SetRect ( &art.rcSrc, 0, 0, 1024, 768 ) ;
		ShowRegistArt ( art ) ;
		if ( m_nPanel != RRS_PANEL_AFFIRM && m_nPanel != RRS_PANEL_ERROR )
			CRoleRegistScreen::ShowMovieMain () ;
		CRoleRegistScreen::ShowMoviePanel () ;
	}
	if ( m_bExit )
		CRoleRegistScreen::ShowMovieExit () ;
}

void CRoleRegistScreen::ShowMovieMain ()
{
	CRegistArt art ;
	if ( ::GetRegistPanelArt ( RRS_ART_STATUS, art ) )
		ShowRegistArt ( art ) ;
	if ( ::GetRegistPanelArt ( RRS_ART_INTRO, art ) )
		ShowRegistArt ( art ) ;
	RECT rcFace, rcShown ;
	::GetRegistFaceRect ( false, rcFace, rcShown ) ;
	CRoleRegistScreen::ShowFaceShown ( m_nItem, rcFace, rcShown ) ;

	RECT rc ;
	BOOL bCentred = false ;
	if ( ::GetRegistTextRect ( RRS_TEXT_INTRO, rc, bCentred ) )
	{
		const CRegistFont& font = m_objIni.m_fontIntro ;
		int nCell = ( font.nSize + 1 ) / 2 ;
		std::vector<std::string> setLine ;
		::WrapRegistText ( m_objIni.m_szMetierIntro[::GetRegistMetier ( m_nRoleType ) - 1], nCell > 0 ? ( rc.right - rc.left ) / nCell : 0, setLine ) ;
		int y = rc.top ;
		for ( size_t i = 0; i < setLine.size (); i++ )
		{
			if ( y + font.nSize > rc.bottom )
				break ;
			CRoleRegistScreen::ShowText ( rc.left, y, setLine[i].c_str (), font ) ;
			y += font.nSize + font.nLeading ;
		}
	}
	CRoleRegistScreen::ShowMovieText ( RRS_TEXT_CLASS, ::GetRegistClassText ( m_nRoleType ), m_objIni.m_fontInfo ) ;
	CRoleRegistScreen::ShowMovieText ( RRS_TEXT_SEX, ::GetRegistSexText ( m_nRoleType ), m_objIni.m_fontInfo ) ;
	CRoleRegistScreen::ShowMovieText ( RRS_TEXT_AVATAR, "Avatar", m_objIni.m_fontInfo ) ;
	if ( m_edtName.m_hWnd != NULL )
		m_edtName.Show ( 0, 0 ) ;

	BOOL bMain = !m_bExit && m_nPanel == RRS_PANEL_NONE ;
	CRoleRegistScreen::ShowMovieButton ( m_btnCreate, RRS_BTN_CREATE, bMain ) ;
	CRoleRegistScreen::ShowMovieButton ( m_btnReselect, RRS_BTN_RESELECT, bMain ) ;
	CRoleRegistScreen::ShowMovieButton ( m_btnFaceRight, RRS_BTN_FACE_RIGHT, bMain ) ;
	CRoleRegistScreen::ShowMovieButton ( m_btnFaceLeft, RRS_BTN_FACE_LEFT, bMain ) ;
}

void CRoleRegistScreen::ShowMoviePanel ()
{
	CRegistArt art ;
	switch ( m_nPanel )
	{
	case RRS_PANEL_READY:
		CMyBitmap::ShowBlock ( 0, 0, 1024, 768, RRS_VEIL_COLOR ) ;
		if ( ::GetRegistPanelArt ( RRS_ART_READY, art ) )
			ShowRegistArt ( art ) ;
		CRoleRegistScreen::ShowMovieButton ( m_btnReadyOk, RRS_BTN_READY_OK, !m_bExit ) ;
		CRoleRegistScreen::ShowMovieButton ( m_btnReadyNo, RRS_BTN_READY_NO, !m_bExit ) ;
		CRoleRegistScreen::ShowMovieText ( RRS_TEXT_READY, m_objIni.m_szReadyText, m_objIni.m_fontReady ) ;
		break ;
	case RRS_PANEL_AFFIRM:
		{
			if ( ::GetRegistPanelArt ( RRS_ART_AFFIRM, art ) )
				ShowRegistArt ( art ) ;
			RECT rcFace, rcShown ;
			::GetRegistFaceRect ( true, rcFace, rcShown ) ;
			CRoleRegistScreen::ShowFaceShown ( m_nItem, rcFace, rcShown ) ;
			RECT rc ;
			BOOL bCentred = false ;
			if ( ::GetRegistTextRect ( RRS_TEXT_AFFIRM_TITLE, rc, bCentred ) )
			{
				const CRegistFont& font = m_objIni.m_fontAffirm ;
				int nCell = ( font.nSize + 1 ) / 2 ;
				std::vector<std::string> setLine ;
				::WrapRegistText ( m_objIni.m_szAffirmTitle, nCell > 0 ? ( rc.right - rc.left ) / nCell : 0, setLine ) ;
				int y = rc.top ;
				for ( size_t i = 0; i < setLine.size () && y + font.nSize <= rc.bottom; i++ )
				{
					CRoleRegistScreen::ShowText ( rc.left, y, setLine[i].c_str (), font ) ;
					y += font.nSize + font.nLeading ;
				}
			}
			const CRegistFont& font = m_objIni.m_fontAffirmInfo ;
			CRoleRegistScreen::ShowMovieText ( RRS_TEXT_AFFIRM_NAME, m_szUserName, font ) ;
			CRoleRegistScreen::ShowMovieText ( RRS_TEXT_AFFIRM_JOB, "Job:", font ) ;
			CRoleRegistScreen::ShowMovieText ( RRS_TEXT_AFFIRM_CLASS, ::GetRegistClassText ( m_nRoleType ), font ) ;
			CRoleRegistScreen::ShowMovieText ( RRS_TEXT_AFFIRM_SEXLABEL, "Sex:", font ) ;
			CRoleRegistScreen::ShowMovieText ( RRS_TEXT_AFFIRM_SEX, ::GetRegistSexText ( m_nRoleType ), font ) ;
		}
		break ;
	case RRS_PANEL_ERROR:
		if ( ::GetRegistPanelArt ( RRS_ART_ERROR, art ) )
			ShowRegistArt ( art ) ;
		CRoleRegistScreen::ShowMovieButton ( m_btnErrorOk, RRS_BTN_ERROR_OK, !m_bExit ) ;
		CRoleRegistScreen::ShowMovieText ( RRS_TEXT_ERROR, m_szError, m_objIni.m_fontExit ) ;
		break ;
	default:
		break ;
	}
}

void CRoleRegistScreen::ShowMovieExit ()
{
	CMyBitmap::ShowBlock ( 0, 0, 1024, 768, RRS_VEIL_COLOR ) ;
	CRegistArt art ;
	if ( ::GetRegistPanelArt ( RRS_ART_EXIT, art ) )
		ShowRegistArt ( art ) ;
	CRoleRegistScreen::ShowMovieButton ( m_btnExitOk, RRS_BTN_EXIT_OK, true ) ;
	CRoleRegistScreen::ShowMovieButton ( m_btnExitNo, RRS_BTN_EXIT_NO, true ) ;
	CRoleRegistScreen::ShowMovieText ( RRS_TEXT_EXIT, m_objIni.m_szExitText, m_objIni.m_fontExit ) ;
}

void CRoleRegistScreen::ShowMovieButton ( CMyButton& btn, int nButton, BOOL bActive )
{
	if ( btn.m_hWnd == NULL || !btn.IsWindowVisible () )
		return ;
	int nState = RRS_STATE_UP ;
	if ( bActive && btn.IsMouseFocus () )
		nState = ( btn.GetState () & BST_PUSHED ) != 0 ? RRS_STATE_DOWN : RRS_STATE_OVER ;
	CRegistArt art ;
	if ( ::GetRegistButtonArt ( nButton, nState, art ) )
		ShowRegistArt ( art ) ;
}

void CRoleRegistScreen::ShowMovieText ( int nText, const char* pszText, const CRegistFont& font )
{
	RECT rc ;
	BOOL bCentred = false ;
	if ( pszText == NULL || !::GetRegistTextRect ( nText, rc, bCentred ) )
		return ;
	int nCell = ( font.nSize + 1 ) / 2, nLineHeight = font.nSize + 2 ;
	if ( nCell <= 0 )
		return ;
	std::vector<std::string> setLine ;
	::SplitRegistField ( pszText, ( rc.right - rc.left ) / nCell, max ( 1, ( rc.bottom - rc.top ) / nLineHeight ), setLine ) ;
	for ( size_t i = 0; i < setLine.size (); i++ )
	{
		int x = rc.left ;
		if ( bCentred )
			x += max ( 0, ( rc.right - rc.left - ( int ) setLine[i].size () * nCell ) / 2 ) ;
		CRoleRegistScreen::ShowText ( x, rc.top + ( int ) i * nLineHeight, setLine[i].c_str (), font ) ;
	}
}

void CRoleRegistScreen::ShowFaceShown ( int nItem, const RECT& rcFace, const RECT& rcShown )
{
	if ( nItem < 0 || nItem >= ( int ) m_setFile.size () || ::IsRectEmpty ( &rcShown ) )
		return ;
	char szTitle[64] = "" ;
	if ( !::GetRegistFaceTitle ( m_setFile[nItem].c_str (), szTitle, sizeof ( szTitle ) ) )
		return ;
	IAni* pAni = GameDataSetQuery()->GetDataAni ( s_pszFaceAni, szTitle, EXIGENCE_IMMEDIATE ) ;
	if ( pAni == NULL )
		return ;
	CMyBitmap* pFrame = pAni->GetFrame ( 0 ) ;
	int nFaceW = rcFace.right - rcFace.left, nFaceH = rcFace.bottom - rcFace.top ;
	if ( pFrame == NULL || nFaceW <= 0 || nFaceH <= 0 )
		return ;
	int nW = pFrame->GetWidth (), nH = pFrame->GetHeight () ;
	RECT rcSrc = { ( rcShown.left - rcFace.left ) * nW / nFaceW, ( rcShown.top - rcFace.top ) * nH / nFaceH,
				   ( rcShown.right - rcFace.left ) * nW / nFaceW, ( rcShown.bottom - rcFace.top ) * nH / nFaceH } ;
	pAni->ShowEx ( 0, rcShown.left, rcShown.top, &rcSrc, rcShown.right - rcShown.left, rcShown.bottom - rcShown.top ) ;
}
