#include "stdafx.h"
#include "myshell.h"
#include "DlgAdEdit.h"
#include "MyShellDlg.h"

#include "Hero.h"
#include "GameMsg.h"
#include "CharmRank.h"
#include "FeatureHub.h"
#include "DlgTalk.h"
#include "3DRoleData.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgAdEdit::CDlgAdEdit(CWnd* pParent )
	: CMyDialog(CDlgAdEdit::IDD, pParent)
{
	m_nNameCount = 0 ;
}


void CDlgAdEdit::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 3237, m_StaTip);
	DDX_Control(pDX, 3238, m_EditText);
	DDX_Control(pDX, 3236, m_BtnFace);
	DDX_Control(pDX, 3235, m_BtnEnemy);
	DDX_Control(pDX, 3234, m_BtnBoothNum);
	DDX_Control(pDX, 1114, m_BtnOk);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1180, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgAdEdit, CMyDialog)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(1114, OnBtnOk)
	ON_BN_CLICKED(3236, OnBtnFace)
	ON_BN_CLICKED(3235, OnBtnEnemy)
	ON_BN_CLICKED(3234, OnBtnBoothNum)
END_MESSAGE_MAP()

BOOL CDlgAdEdit::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);
	CMyDialog::AddKeyDlg(this);

	m_BtnClose.Init(rect.left, rect.top, "ad_editcloses");
	m_BtnHelp.Init(rect.left, rect.top, "ad_edithelp");
	m_BtnFace.Init(rect.left, rect.top, "ad_editface");
	m_BtnEnemy.Init(rect.left, rect.top, "ad_editpename");
	m_BtnBoothNum.Init(rect.left, rect.top, "ad_editboothnum");
	m_BtnOk.Init(rect.left, rect.top, "ad_editconfirm");
	m_StaTip.Init(rect.left, rect.top);
	m_StaTip.SetFontName(1);
	m_StaTip.SetFontColor(0xFF0000);
	m_StaTip.SetWindowText("");
	m_EditText.Init(rect.left, rect.top, 2, NULL, 0, 0xFFFFFF);
	m_EditText.SetFontColor(0xFFFFFF);
	::SendMessage(m_EditText.m_hWnd, EM_LIMITTEXT, ADEDIT_TEXT_MAX, 0);

	m_strBg = "ad_editbg";
	return TRUE;
}

BOOL CDlgAdEdit::Show()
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

		m_BtnBoothNum.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnFace.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnEnemy.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnOk.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTip.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_EditText.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

LRESULT CDlgAdEdit::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam )
		{
			m_EditText.SetFocus () ;
			m_EditText.SetWindowText ( "" ) ;
			m_EditText.SetWindowText ( GameDataSetQuery()->GetStr ( 127046 ) ) ;
			::SendMessage ( m_EditText.m_hWnd, EM_SETSEL, 0, -1 ) ;
			::SendMessage ( m_EditText.m_hWnd, EM_SCROLLCARET, 0, 0 ) ;
			m_EditText.SetClearOnInput ( 1 ) ;
			m_nNameCount = 0 ;
		}
		else
		{
			m_EditText.SetWindowText ( "" ) ;
			m_StaTip.SetWindowText ( "" ) ;
			m_nNameCount = 0 ;
		}
	}
	return CMyDialog::WindowProc ( message, wParam, lParam ) ;
}

BOOL CDlgAdEdit::PreTranslateMessage(MSG* pMsg)
{
	CPoint pt ;
	::GetCursorPos ( &pt ) ;
	if ( pMsg->message == WM_LBUTTONDOWN )
		CDlgAdEdit::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x13, 0xDA ) ;
	return CMyDialog::PreTranslateMessage ( pMsg ) ;
}

void CDlgAdEdit::AfterCreate()
{
	if ( g_pGameFont )
		m_EditText.SetFont ( g_pGameFont ) ;
}

BOOL CDlgAdEdit::IsCaptureKey()
{
	if ( m_bShow && CWnd::GetFocus () == &m_EditText )
		return true ;
	return false ;
}

void CDlgAdEdit::OnBtnOk()
{
	if ( FeatureHubQuery ()->GetRest368 () <= 0 && !g_objHero.TestEmoney ( 5, true ) )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 127043 ), 0x7D5, 0xFF0000, 0, false, false ) ;
		return ;
	}
	if ( m_EditText.GetWindowTextLength () == 0 )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 127044 ), 0x7D5, 0xFF0000, 0, false, false ) ;
		return ;
	}
	if ( m_EditText.GetWindowTextLength () > ADEDIT_TEXT_MAX )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 127045 ), 0x7D5, 0xFF0000, 0, false, false ) ;
		return ;
	}
	char szText[256] = "" ;
	memset ( szText, 0, sizeof ( szText ) ) ;
	m_EditText.GetWindowText ( szText, 256 ) ;
	FeatureHubQuery ()->MaskMutedWord ( szText ) ;
	if ( strlen ( szText ) == 0 )
		this->SetTip ( GameDataSetQuery()->GetStr ( 127625 ) ) ;
	CCharmRank* pRank = g_objHero.GetCharmRank () ;
	if ( pRank != NULL && pRank->IsInRank () )
	{
		if ( m_EditText.GetWindowTextLength () > ADEDIT_MARKED_MAX )
		{
			g_objGameMsg.AddMsg ( _TXTATR_NORMAL, GameDataSetQuery()->GetStr ( 129010 ) ) ;
			return ;
		}
		char szMarked[256] = { 0 } ;
		MarkChatWords ( szText, szMarked, 256 ) ;
		strcpy ( szText, szMarked ) ;
	}
	else
	{
		if ( IsChatEmotionLocked ( szText ) )
		{
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 129011 ), 0x7D5, 0xFF0000, 0, false, false ) ;
			return ;
		}
	}
	if ( strchr ( szText, '\n' ) )
	{
		char* pFeed ;
		while ( ( pFeed = strchr ( szText, '\n' ) ) != NULL )
			_strnset ( &szText[pFeed - szText], ' ', 1 ) ;
	}
	g_objHero.StripTalkMark ( szText, 256 ) ;
	m_strText = szText ;
	if ( this->CheckOneName ( szText ) )
		this->SendText ( szText ) ;
}

void CDlgAdEdit::SendText( const char* pszText )
{
	this->SetTip ( "" ) ;
	FEATUREHUB_ENTRY208* pEntry = FeatureHubQuery ()->GetEntry208 () ;
	if ( pEntry )
	{
		m_strSend = "" ;
		const char* pName = strstr ( pszText, pEntry->strKey.c_str () ) ;
		if ( pName )
		{
			char szBuf[256] = { 0 } ;
			strncpy ( szBuf, pszText, pName - pszText ) ;
			m_strSend.append ( szBuf, strlen ( szBuf ) ) ;
			szBuf[0] = 0 ;
			sprintf ( szBuf, "$[%d %d %d %s]$", pEntry->dwData0, pEntry->dwData4,
				FeatureHubQuery ()->FindColor21C ( pEntry->dwColor ), pEntry->strKey.c_str () ) ;
			m_strSend += szBuf ;
			m_strSend += pName + pEntry->strKey.length () ;
		}
		else
			m_strSend = pszText ;
	}
	else
		m_strSend = pszText ;
	CDlgAdEdit::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0xE7, 0 ) ;
	m_EditText.SetWindowText ( "" ) ;
}

const char* CDlgAdEdit::GetSendText()
{
	return m_strSend.c_str () ;
}

void CDlgAdEdit::InsertFace( int nFace )
{
	if ( !m_bCreated )
		return ;
	if ( nFace < 0 || nFace >= RoleDataQuery ()->GetEmotionAmount () )
		return ;
	char szText[256] = { 0 } ;
	char szFace[16] = { 0 } ;
	m_EditText.GetWindowText ( szText, 256 ) ;
	if ( nFace < 10 )
		sprintf ( szFace, "#0%d", nFace ) ;
	else
		sprintf ( szFace, "#%d", nFace ) ;
	if ( strlen ( szFace ) + strlen ( szText ) < ADEDIT_TEXT_MAX )
	{
		strcat ( szText, szFace ) ;
		m_EditText.SetWindowText ( szText ) ;
		m_EditText.SetFocus () ;
		m_EditText.GetWindowText ( szText, 256 ) ;
		::SendMessage ( m_EditText.m_hWnd, EM_SETSEL, strlen ( szText ), strlen ( szText ) ) ;
		::SendMessage ( m_EditText.m_hWnd, EM_SCROLLCARET, 0, 0 ) ;
	}
	else
		g_objGameMsg.AddMsg ( _TXTATR_NORMAL, GameDataSetQuery()->GetStr ( 129010 ) ) ;
}

void CDlgAdEdit::SetTip( const char* pszTip )
{
	if ( m_bCreated )
		m_StaTip.SetWindowText ( pszTip ) ;
}

bool CDlgAdEdit::CheckOneName( const char* pszText )
{
	FEATUREHUB_ENTRY208* pEntry = FeatureHubQuery ()->GetEntry208 () ;
	if ( pEntry )
	{
		const char* pName = strstr ( pszText, pEntry->strKey.c_str () ) ;
		if ( pName && strstr ( pName + pEntry->strKey.length (), pEntry->strKey.c_str () ) )
		{
			this->SetTip ( GameDataSetQuery()->GetStr ( 127624 ) ) ;
			return false ;
		}
	}
	return true ;
}

void CDlgAdEdit::OnBtnFace()
{
	CRect rc ;
	::GetWindowRect ( m_BtnFace.m_hWnd, rc ) ;
	CDlgAdEdit::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x298, ( ( rc.left & 0xFFFF ) << 16 ) | ( rc.bottom & 0xFFFF ) ) ;
}

void CDlgAdEdit::OnBtnEnemy()
{
	CDlgAdEdit::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x299, 0 ) ;
}

void CDlgAdEdit::OnBtnBoothNum()
{
	CDlgAdEdit::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x29A, 0 ) ;
}

bool CDlgAdEdit::AddName( const char* pszName )
{
	if ( !m_bCreated )
		return false ;
	if ( m_EditText.IsClearOnInput () )
	{
		m_EditText.SetWindowText ( "" ) ;
		m_EditText.SetClearOnInput ( 0 ) ;
	}
	char szText[256] = { 0 } ;
	m_EditText.GetWindowText ( szText, 256 ) ;
	if ( m_nNameCount > 0 )
	{
		FEATUREHUB_ENTRY208* pEntry = FeatureHubQuery ()->GetEntry208 () ;
		if ( pEntry == NULL || strstr ( szText, pEntry->strKey.c_str () ) != NULL )
		{
			this->SetTip ( GameDataSetQuery()->GetStr ( 127624 ) ) ;
			return false ;
		}
		m_nNameCount = 0 ;
		FeatureHubQuery ()->ClearEntry208 () ;
		this->SetTip ( "" ) ;
	}
	if ( strlen ( pszName ) + strlen ( szText ) >= ADEDIT_TEXT_MAX )
	{
		g_objGameMsg.AddMsg ( _TXTATR_NORMAL, GameDataSetQuery()->GetStr ( 129010 ) ) ;
		this->SetTip ( GameDataSetQuery()->GetStr ( 129010 ) ) ;
		return false ;
	}
	strcat ( szText, pszName ) ;
	m_EditText.SetWindowText ( szText ) ;
	m_EditText.SetFocus () ;
	m_EditText.GetWindowText ( szText, 256 ) ;
	::SendMessage ( m_EditText.m_hWnd, EM_SETSEL, strlen ( szText ), strlen ( szText ) ) ;
	::SendMessage ( m_EditText.m_hWnd, EM_SCROLLCARET, 0, 0 ) ;
	m_nNameCount++ ;
	return true ;
}

void CDlgAdEdit::OnBtnClose()
{
	this->EnableWindow(false);
}
