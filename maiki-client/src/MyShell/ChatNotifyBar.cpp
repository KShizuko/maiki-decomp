#include "stdafx.h"
#include "myshell.h"
#include "ChatNotifyBar.h"
#include "MyButton.h"
#include "MyShellDlg.h"
#include "Hero.h"
#include "Friend.h"
#include "ContactPerson.h"
#include "Player.h"
#include "MsgPlayer.h"
#include "GamePlayerSet.h"
#include "GameMsg.h"
#include "3DRoleData.h"
#include "MyGameDataImp.h"
#include "GameDataSetProvisional.h"
#include <stdio.h>
#include <string.h>
#include <new>

extern CMyShellDlg* gpDlgShell ;
extern HWND	g_hMyWnd ;
extern char	g_strControlAni[32] ;

CChatNotifyBar	g_objChatNotifyBar ;

CChatNotifyBar::CChatNotifyBar ()
	: m_bShow ( TRUE ), m_pBtnConceal ( NULL ), m_pBtnMore ( NULL ), m_nMaxShow ( 5 ), m_bShowFrame ( FALSE )
{
	m_pBtnConceal = new CMyButton ;
	m_pBtnMore = new CMyButton ;
	ChaterInfoMgrQuery ()->AddNotify ( this ) ;
}

CChatNotifyBar::~CChatNotifyBar ()
{
	if ( m_pBtnConceal )
		delete m_pBtnConceal ;
	m_pBtnConceal = NULL ;
	if ( m_pBtnMore )
		delete m_pBtnMore ;
	m_pBtnMore = NULL ;
	this->ClearNotices () ;
	ChaterInfoMgrQuery ()->RemoveNotify ( this ) ;
}

BOOL CChatNotifyBar::ProcessClick ()
{
	if ( !m_bShow )
		return FALSE ;
	if ( ChaterInfoMgrQuery ()->GetMuteWords () == NULL )
	{
		VECTOR_SILENTWORD* pWord = MyGameDataImpQuery ()->GetSilentWord () ;
		if ( pWord )
			ChaterInfoMgrQuery ()->SetMuteWords ( pWord ) ;
	}
	for ( std::list<CChatNotice*>::iterator it = m_setNotice.begin () ; it != m_setNotice.end () ; it++ )
	{
		if ( ( *it )->IsMouseIn () )
		{
			( *it )->OnClick () ;
			return TRUE ;
		}
	}
	return FALSE ;
}

void CChatNotifyBar::ShowFrame ()
{
	if ( !m_bShowFrame )
		return ;
	RECT rect = m_rcFrame ;
	CMyBitmap::ShowRect ( rect.left, rect.top, rect.right, rect.bottom, 0xFFFFFFFF ) ;
	::OffsetRect ( &rect, -1, -1 ) ;
	CMyBitmap::ShowRect ( rect.left, rect.top, rect.right, rect.bottom, 0xFFFFFFFF ) ;
	::OffsetRect ( &rect, 1, 1 ) ;
	CMyBitmap::ShowRect ( rect.left, rect.top, rect.right, rect.bottom, 0xFFFFFFFF ) ;
}

void CChatNotifyBar::Show ()
{
	this->ShowButtons () ;
	this->ShowNotices () ;
}

void CChatNotifyBar::OnChatNotify ( int nType, DWORD dwData, DWORD dwParam )
{
	CHAT_NOTIFY_INFO* pInfo = ( CHAT_NOTIFY_INFO* ) dwParam ;
	switch ( nType )
	{
	case 0xC8:
		::SetRect ( &m_rcFrame, 0, 0, 0, 0 ) ;
		m_bShowFrame = TRUE ;
		break ;
	case 0xC9:
		m_rcFrame = *( RECT* ) dwData ;
		gpDlgShell->ScreenToClient ( &m_rcFrame ) ;
		break ;
	case 0xCA:
		m_bShowFrame = FALSE ;
		::SetRect ( &m_rcFrame, 0, 0, 0, 0 ) ;
		gpDlgShell->Process () ;
		break ;
	case 0xCB:
		{
			if ( pInfo->nType == 0 )
			{
				g_objHero.Talk ( pInfo->szName, pInfo->szMsg, NULL, 0xFFFFFF, _TXTATR_PRIVATE, _TXT_NORMAL ) ;
				break ;
			}
			char szName[32] = "" ;
			gpDlgShell->m_DlgMain.m_DlgTalk.m_TalkNameEdt.GetWindowText ( szName, 32 ) ;
			if ( strlen ( szName ) != 0 )
				g_objHero.Talk ( szName, pInfo->szMsg, NULL, 0xFFFFFF, _TXTATR_TEAM, _TXT_NORMAL ) ;
			else
				g_objHero.Talk ( ( CPlayer* ) NULL, pInfo->szMsg, NULL, 0xFFFFFF, _TXTATR_TEAM, _TXT_NORMAL ) ;
		}
		break ;
	case 0xCC:
		{
			int nChannel = 0 ;
			if ( pInfo->nType == 0 )
				nChannel = _TXTATR_PRIVATE ;
			else if ( pInfo->nType == 1 )
				nChannel = _TXTATR_TEAM ;
			::PostMessage ( gpDlgShell->m_hWnd, WM_MY_MESSAGE, 0x25, nChannel ) ;
		}
		break ;
	case 0xCD:
		if ( dwData > 0 )
		{
			m_strBlackName = pInfo->szName ;
			::PostMessage ( gpDlgShell->m_hWnd, WM_MY_MESSAGE, 0x125, 0 ) ;
		}
		else
			g_objGameMsg.AddMsg ( GameDataSetQuery ()->GetStr ( 142402 ), 0x7D5, 0xFF0000, 0, false, false ) ;
		break ;
	case 0xCE:
		this->DelNotice ( pInfo->szName, pInfo->nType, 0 ) ;
		break ;
	case 0xCF:
		{
			CChatNotice* pNotice = this->FindNotice ( pInfo->szName, pInfo->nType, 0 ) ;
			if ( pNotice )
			{
				pNotice->SetBlink ( FALSE ) ;
				OpenChatSession ( pInfo->szName, pInfo->dwLook, pInfo->nType ) ;
			}
		}
		break ;
	case 0xD1:
		if ( pInfo )
		{
			char szName[255] = "" ;
			strcpy ( szName, pInfo->szName ) ;
			g_objHero.SendName30 ( szName ) ;
		}
		break ;
	case 0xD2:
		g_idViewPlayer = dwData ;
		if ( g_pViewPlayer )
		{
			delete g_pViewPlayer ;
			g_pViewPlayer = NULL ;
		}
		if ( !g_objHero.m_objPlayerDummy.LockDummy ( dwData, 0, 0 ) )
			g_objHero.SendAction266D ( dwData ) ;
		break ;
	case 0xD3:
		if ( g_objPlayerSet.GetPlayer ( dwData, false ) )
			::PostMessage ( gpDlgShell->m_hWnd, WM_MY_MESSAGE, 0x1D1, dwData ) ;
		else if ( pInfo )
		{
			char szMsg[256] = { 0 } ;
			sprintf ( szMsg, GameDataSetQuery ()->GetStr ( 160459 ), pInfo->szName ) ;
			g_objGameMsg.AddMsg ( szMsg, 0x7D5, 0xFF0000, 0, false, false ) ;
		}
		break ;
	case 0xD4:
		::PostMessage ( gpDlgShell->m_hWnd, WM_MY_MESSAGE, 0x203, 0 ) ;
		break ;
	case 0xD5:
		g_objHero.ApplyContact ( pInfo->szName ) ;
		break ;
	case 0xD6:
		{
			std::string strSession = ChaterInfoMgrQuery ()->GetSessionName ( pInfo->szName, pInfo->nType ) ;
			g_objChatNotifyBar.SetTalkName ( strSession.c_str () ) ;
			::SendMessage ( gpDlgShell->m_hWnd, WM_MY_MESSAGE, 0x56, 0x1B58 ) ;
		}
		break ;
	default:
		break ;
	}
}

const char* CChatNotifyBar::GetBlackName ()
{
	return m_strBlackName.c_str () ;
}

void CChatNotifyBar::ShowNotices ()
{
	if ( !m_bShow )
		return ;
	int i = 0 ;
	for ( std::list<CChatNotice*>::iterator it = m_setNotice.begin () ; it != m_setNotice.end () && i < m_nMaxShow ; it++, i++ )
		( *it )->Show () ;
}

CChatNotice* CChatNotifyBar::FindNotice ( const char* pszSession, int nChannel, int nKind )
{
	for ( std::list<CChatNotice*>::iterator it = m_setNotice.begin () ; it != m_setNotice.end () ; it++ )
	{
		CChatNotice* pNotice = *it ;
		if ( _stricmp ( pszSession, pNotice->GetSessionName () ) == 0
				&& pNotice->GetChannel () == nChannel
				&& pNotice->GetKind () == nKind )
			return pNotice ;
	}
	return NULL ;
}

const char* CChatNotifyBar::GetTalkName ()
{
	return m_strTalkName.c_str () ;
}

void CChatNotifyBar::SetTalkName ( const char* pszName )
{
	m_strTalkName = pszName ;
}

void CChatNotifyBar::AddNotice ( const char* pszName, DWORD dwLook, int nChannel, int nKind )
{
	const char* pszSession = ChaterInfoMgrQuery ()->GetSessionName ( pszName, nChannel ) ;
	CChatNotice* pNotice = this->FindNotice ( pszSession, nChannel, nKind ) ;
	if ( pNotice )
	{
		BOOL bVisible = ChaterInfoMgrQuery ()->IsSessionVisible ( pszSession, nChannel ) ;
		if ( !bVisible )
			pNotice->SetBlink ( TRUE ) ;
		return ;
	}
	pNotice = new ( std::nothrow ) CChatNotice ( pszName, dwLook, nChannel, nKind ) ;
	BOOL bVisible = ChaterInfoMgrQuery ()->IsSessionVisible ( pszSession, nChannel ) ;
	pNotice->SetBlink ( bVisible == 0 ) ;
	m_setNotice.push_front ( pNotice ) ;
	this->ArrangeNotices () ;
}

void CChatNotifyBar::DelNotice ( const char* pszName, int nChannel, int nKind )
{
	for ( std::list<CChatNotice*>::iterator it = m_setNotice.begin () ; it != m_setNotice.end () ; it++ )
	{
		CChatNotice* pNotice = *it ;
		if ( _stricmp ( pszName, pNotice->GetSessionName () ) == 0
				&& pNotice->GetChannel () == nChannel
				&& pNotice->GetKind () == nKind )
		{
			delete pNotice ;
			m_setNotice.erase ( it ) ;
			this->ArrangeNotices () ;
			return ;
		}
	}
}

void CChatNotifyBar::ArrangeNotices ()
{
	if ( m_pBtnConceal == NULL || gpDlgShell == NULL )
		return ;
	RECT rect ;
	::GetWindowRect ( m_pBtnConceal->m_hWnd, &rect ) ;
	gpDlgShell->ScreenToClient ( &rect ) ;
	RECT rcNotice ;
	rcNotice.left = rect.right + 3 ;
	rcNotice.top = rect.top ;
	rcNotice.right = rect.right + 0x20 ;
	rcNotice.bottom = rect.top + 0x20 ;
	int i = 0 ;
	for ( std::list<CChatNotice*>::iterator it = m_setNotice.begin () ; it != m_setNotice.end () && i < m_nMaxShow ; it++, i++ )
	{
		( *it )->SetRect ( &rcNotice ) ;
		::OffsetRect ( &rcNotice, 0x20, 0 ) ;
	}
}

void CChatNotifyBar::ClearNotices ()
{
	for ( std::list<CChatNotice*>::iterator it = m_setNotice.begin () ; it != m_setNotice.end () ; it++ )
		delete *it ;
	m_setNotice.clear () ;
}

void CChatNotifyBar::ShowButtons ()
{
	if ( m_pBtnConceal == NULL || m_pBtnMore == NULL )
		return ;
	RECT rcShell ;
	::GetWindowRect ( gpDlgShell->m_hWnd, &rcShell ) ;
	if ( m_pBtnConceal == NULL || m_pBtnConceal->m_hWnd == NULL )
	{
		CRect rect ( 300, 400, 320, 420 ) ;
		m_pBtnConceal->Create ( "CSConceal", 0x5000800B, rect, gpDlgShell, 2 ) ;
		m_pBtnConceal->ShowWindow ( SW_SHOW ) ;
		m_pBtnConceal->EnableWindow ( TRUE ) ;
		m_pBtnConceal->Init ( rcShell.left, rcShell.top, "CSConceal", 0, 0, "NULL", 0 ) ;
		::SetWindowPos ( m_pBtnConceal->m_hWnd, HWND_TOPMOST, rcShell.left, rcShell.top, 0, 0, SWP_NOSIZE ) ;
		m_pfnConcealProc = ( WNDPROC ) ::SetWindowLong ( m_pBtnConceal->m_hWnd, GWL_WNDPROC, ( LONG ) ConcealProc ) ;
	}
	else
	{
		BOOL bHide = ChaterInfoMgrQuery ()->IsHide () ;
		if ( bHide )
		{
			RECT rect ;
			::GetWindowRect ( m_pBtnConceal->m_hWnd, &rect ) ;
			gpDlgShell->ScreenToClient ( &rect ) ;
			IAni* pAni = GameDataSetQuery ()->GetDataAni ( g_strControlAni, "CSConceal", 2, 30000 ) ;
			if ( pAni )
			{
				int nAmount = pAni->GetFrameAmount () ;
				pAni->ShowEx ( ( UINT ) ( TimeGet () / 100 ) % ( UINT ) nAmount, rect.left, rect.top, NULL, 0x20, 0x20, 0, 0 ) ;
			}
		}
		else
			m_pBtnConceal->Show ( 0, 0 ) ;
	}

	if ( m_pBtnMore == NULL || m_pBtnMore->m_hWnd == NULL )
	{
		CRect rect ( 500, 400, 520, 420 ) ;
		m_pBtnMore->Create ( "CSMore", 0x5000800B, rect, gpDlgShell, 3 ) ;
		m_pBtnMore->ShowWindow ( SW_SHOW ) ;
		m_pBtnMore->EnableWindow ( TRUE ) ;
		m_pBtnMore->Init ( rcShell.left, rcShell.top, "CSMore", 0, 0, "NULL", 0 ) ;
		::SetWindowPos ( m_pBtnMore->m_hWnd, HWND_TOPMOST, rcShell.left, rcShell.top, 0, 0, SWP_NOSIZE ) ;
		m_pfnMoreProc = ( WNDPROC ) ::SetWindowLong ( m_pBtnMore->m_hWnd, GWL_WNDPROC, ( LONG ) MoreProc ) ;
		return ;
	}
	if ( m_setNotice.size () > ( UINT ) m_nMaxShow )
	{
		if ( !m_pBtnMore->IsWindowEnabled () )
			m_pBtnMore->EnableWindow ( TRUE ) ;
		else
			m_pBtnMore->Show ( 0, 0 ) ;
	}
	else if ( m_pBtnMore->IsWindowEnabled () )
		m_pBtnMore->EnableWindow ( FALSE ) ;
}

LRESULT CALLBACK CChatNotifyBar::ConcealProc ( HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam )
{
	if ( uMsg == WM_DESTROY )
		::SetWindowLong ( hWnd, GWL_WNDPROC, ( LONG ) g_objChatNotifyBar.m_pfnConcealProc ) ;
	else if ( uMsg == WM_LBUTTONDOWN )
	{
		ChaterInfoMgrQuery ()->ToggleShow () ;
	}
	return ::CallWindowProc ( g_objChatNotifyBar.m_pfnConcealProc, hWnd, uMsg, wParam, lParam ) ;
}

LRESULT CALLBACK CChatNotifyBar::MoreProc ( HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam )
{
	if ( uMsg == WM_DESTROY )
		::SetWindowLong ( hWnd, GWL_WNDPROC, ( LONG ) g_objChatNotifyBar.m_pfnMoreProc ) ;
	else if ( uMsg == WM_LBUTTONDOWN )
	{
		POINT pt ;
		pt.x = CMyBitmap::GetScreenWidth () - 0xB4 ;
		pt.y = 0x87 ;
		::ClientToScreen ( gpDlgShell->m_hWnd, &pt ) ;
		ChaterInfoMgrQuery ()->ToggleList ( pt.x, pt.y ) ;
	}
	return ::CallWindowProc ( g_objChatNotifyBar.m_pfnMoreProc, hWnd, uMsg, wParam, lParam ) ;
}

CChatNotice::CChatNotice ( const char* pszName, DWORD dwLook, int nChannel, int nKind )
	: m_bBlink ( TRUE ), m_bMoveLeft ( FALSE ), m_nClick ( 0 ), m_dwClickTime ( 0 ), m_bFlip ( TRUE ), m_dwLook ( dwLook ),
	  m_strName ( pszName ), m_nChannel ( nChannel ), m_nKind ( nKind )
{
	m_rect.left = 0 ;
	m_rect.top = 0 ;
	m_rect.right = 0 ;
	m_rect.bottom = 0 ;
	m_strSession = ChaterInfoMgrQuery ()->GetSessionName ( pszName, nChannel ) ;
}

CChatNotice::~CChatNotice ()
{
}

const char* CChatNotice::GetSessionName ()
{
	return m_strSession.c_str () ;
}

void CChatNotice::SetRect ( const RECT* pRect )
{
	m_rect = *pRect ;
}

void CChatNotice::SetBlink ( BOOL bBlink )
{
	m_bBlink = bBlink ;
}

int CChatNotice::GetChannel ()
{
	return m_nChannel ;
}

int CChatNotice::GetKind ()
{
	return m_nKind ;
}

void CChatNotice::Show ()
{
	RECT rect = m_rect ;
	if ( m_bBlink && m_rect.left != m_rect.right )
	{
		if ( ( TimeGet () / 300 ) & 1 )
			m_bFlip = TRUE ;
		else
		{
			if ( m_bFlip )
			{
				m_bMoveLeft = ( m_bMoveLeft == 0 ) ;
				m_bFlip = FALSE ;
			}
			if ( m_bMoveLeft )
				::OffsetRect ( &rect, -1, 1 ) ;
			else
				::OffsetRect ( &rect, 1, 1 ) ;
		}
	}

	IAni* pAni = NULL ;
	if ( m_nChannel == 0 )
	{
		if ( m_nKind == 2 )
			pAni = GameDataSetQuery ()->GetDataAni ( g_strControlAni, "MessageB", 2, 30000 ) ;
		else
			pAni = RoleDataQuery ()->GetPlayerFaceIcon ( m_dwLook / 10000, m_dwLook % 10000, 0 ) ;
	}
	else if ( m_nChannel == 1 )
		pAni = GameDataSetQuery ()->GetDataAni ( g_strControlAni, "Seminar", 2, 30000 ) ;
	else
		return ;
	if ( !pAni )
		return ;
	pAni->ShowEx ( 0, rect.left, rect.top, NULL, 0x20, 0x20, 0, 0 ) ;
	if ( m_bBlink && !( ( TimeGet () / 300 ) & 1 ) )
	{
		IAni* pGloom = GameDataSetQuery ()->GetDataAni ( g_strControlAni, "CSSashGloom", 2, 30000 ) ;
		if ( pGloom )
			pGloom->ShowEx ( 0, rect.left, rect.top, NULL, 0x20, 0x20, 0, 0 ) ;
	}
}

BOOL CChatNotice::OnClick ()
{
	if ( TimeGet () - m_dwClickTime >= 1000 )
	{
		m_dwClickTime = TimeGet () ;
		m_nClick = 0 ;
		return TRUE ;
	}
	if ( ++m_nClick == 1 )
	{
		if ( m_nKind == 0 )
		{
			m_bBlink = FALSE ;
			g_objChatNotifyBar.SetTalkName ( m_strSession.c_str () ) ;
			OpenChatSession ( m_strSession.c_str (), m_dwLook, m_nChannel ) ;
			return TRUE ;
		}
		else if ( m_nKind == 1 )
		{
			g_objChatNotifyBar.SetTalkName ( m_strSession.c_str () ) ;
			::PostMessage ( gpDlgShell->m_hWnd, WM_MY_MESSAGE, 0x56, 0x1388 ) ;
			return TRUE ;
		}
		else if ( m_nKind == 2 )
		{
			g_objChatNotifyBar.SetTalkName ( m_strSession.c_str () ) ;
			::SendMessage ( gpDlgShell->m_hWnd, WM_MY_MESSAGE, 0x56, 0x1B58 ) ;
			return TRUE ;
		}
	}
	return TRUE ;
}

BOOL CChatNotice::IsMouseIn ()
{
	POINT pt ;
	::GetCursorPos ( &pt ) ;
	::ScreenToClient ( g_hMyWnd, &pt ) ;
	return ::PtInRect ( &m_rect, pt ) != 0 ;
}

void OpenChatSession ( const char* pszName, DWORD dwLook, int nChannel )
{
	if ( !pszName )
		return ;
	POINT pt ;
	pt.x = 0x1FE ;
	pt.y = 0x96 ;
	::ClientToScreen ( gpDlgShell->m_hWnd, &pt ) ;
	if ( g_objHero.GetFriendByName ( pszName, 0 ) || g_objHero.GetFriendByName ( pszName, 1 ) || g_objHero.GetContactByName ( pszName ) )
	{
		ChaterInfoMgrQuery ()->SetFlag ( false ) ;
	}
	else
	{
		ChaterInfoMgrQuery ()->SetFlag ( true ) ;
	}
	ChaterInfoMgrQuery ()->OpenSession ( pszName, dwLook, nChannel, pt.x, pt.y ) ;
}
