#include "stdafx.h"
#include "myshell.h"
#include "DlgMsgSend.h"

#include "Hero.h"
#include "GameMsg.h"
#include "Friend.h"
#include "3DRoleData.h"
#include "GameDataSetProvisional.h"
#include "ContactPerson.h"
#include "MyShellDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	SND_EMPTY_MSG			= 0x83 ;
const BYTE	SND_TYPE_WHISPER_NAME	= 1 ;
const BYTE	SND_TYPE_LEAVEWORD		= 2 ;
const BYTE	SND_TYPE_WHISPER_ALL	= 3 ;
const BYTE	SND_TYPE_LEAVEWORD_EX	= 4 ;
const BYTE	SND_TYPE_LEAVEWORD_NAME	= 5 ;
const BYTE	SND_TYPE_CONTACT		= 6 ;
const int	SND_ON_DLGEMOTION_OPEN	= 0xA9 ;

static void SndPlaySound(CWnd* pWnd, const char* pszIndex)
{
	const char* pszSound = g_objFontScale.GetString(pWnd, IDD_DIALOG_MSGSEND, pszIndex);
	if (pszSound && pszSound[0] != 0)
		RoleDataQuery()->PlaySound(pszSound, 0, 0, 0, 0, 100);
}

CDlgMsgSend::CDlgMsgSend(CWnd* pParent )
	: CMyDialog(CDlgMsgSend::IDD, pParent)
{
	m_FriendID = 0 ;
	m_dwSendTime = 0 ;
}


void CDlgMsgSend::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1289, m_ImgBk);
	DDX_Control(pDX, 1288, m_BtnEmotion);
	DDX_Control(pDX, 1287, m_StaNameTip);
	DDX_Control(pDX, 1117, m_BtnCancel);
	DDX_Control(pDX, 1286, m_StaTitle);
	DDX_Control(pDX, 1285, m_BtnHelp);
	DDX_Control(pDX, 1093, m_MsgSendData);
	DDX_Control(pDX, 1116, m_MsgSendSend);
	DDX_Control(pDX, 1284, m_MsgSendName);
	DDX_Control(pDX, 1283, m_MsgSendClose);
}

BEGIN_MESSAGE_MAP(CDlgMsgSend, CMyDialog)
	ON_BN_CLICKED(1283, OnMsgsendCloseb)
	ON_BN_CLICKED(1116, OnMsgsendSend)
	ON_BN_CLICKED(1285, OnBtnHelp)
	ON_BN_CLICKED(1117, OnBtnCancel)
	ON_BN_CLICKED(1288, OnBtnEmotion)
END_MESSAGE_MAP()

LRESULT CDlgMsgSend::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_ENABLE:
		if (wParam)
		{
			SndPlaySound ( this, "SoundOpen" ) ;
			m_MsgSendData.SetFocus () ;
		}
		else
			break ;
	case WM_COMMAND:
		if ( wParam == 1 )
		{
			return true ;
		}
		else if ( wParam == 2 )
		{
			CDlgMsgSend::OnMsgsendCloseb();
			return true ;
		}
		break ;
	}

	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgMsgSend::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CMyDialog::GetDlgRect ( rect ) ;
	CMyDialog::AddKeyDlg ( this ) ;

	m_MsgSendSend.Init ( rect.left, rect.top, "LeaveMessageSend", 0, 0, "NULL", 2 ) ;
	m_MsgSendClose.Init ( rect.left, rect.top, "PublicBtnClose" ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp" ) ;
	m_BtnCancel.Init ( rect.left, rect.top, "PublicCancel" ) ;
	m_BtnEmotion.Init ( rect.left, rect.top, "ChatEmote" ) ;

	m_MsgSendName.Init ( rect.left, rect.top, 3, NULL, "PublicSashName" ) ;
	m_MsgSendName.SetFontType ( 1 ) ;
	m_StaTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 61045 ) ) ;
	m_StaNameTip.Init ( rect.left, rect.top, 3 ) ;
	m_StaNameTip.SetFontType ( 1 ) ;
	m_StaNameTip.SetWindowText ( GameDataSetQuery()->GetStr ( 61046 ) ) ;

	m_MsgSendData.Init ( rect.left, rect.top ,true) ;
	m_MsgSendData.SetLimitText ( 255 ) ;
	m_MsgSendData.SetOffset ( CPoint ( 2, 3 ) ) ;

	m_ImgBk.Init ( rect.left, rect.top, "MessageBG", 2, -1, "NULL" ) ;

	m_strBg = "PublicBG03" ;

	return TRUE;
}

BOOL CDlgMsgSend::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
													  m_strBg.c_str (),
													  EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
		{
			ShowAni->Show ( 0,
							m_Pnt.x,
							m_Pnt.y ) ;
		}
		else
			return FALSE ;

		m_ImgBk.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_MsgSendData.Show ( m_Pnt.x, m_Pnt.y ) ;

		m_MsgSendSend.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_MsgSendClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnCancel.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnEmotion.Show ( m_Pnt.x, m_Pnt.y ) ;

		m_MsgSendName.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaNameTip.Show ( m_Pnt.x, m_Pnt.y ) ;

		m_MsgSendSend.EnableWindow ( m_MsgSendData.GetWindowTextLength () > 0 ) ;
	}
	return TRUE ;
}

void CDlgMsgSend::OnBtnHelp()
{
}

void CDlgMsgSend::OnMsgsendCloseb()
{
	CMyDialog::EnableWindow( false ) ;
}

void CDlgMsgSend::OnBtnCancel()
{
	SndPlaySound ( this, "SoundClose" ) ;
	CDlgMsgSend::OnMsgsendCloseb () ;
}

void CDlgMsgSend::OnMsgsendSend()
{
	if ( TimeGet () - m_dwSendTime < 60000 )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 143402 ), 0x7D5, 0xFF0000, 0, 0, 0 ) ;
		return ;
	}
	m_dwSendTime = TimeGet () ;
	char strText[256] = "" ;
	m_MsgSendData.GetWindowText ( strText, 256 ) ;
	if ( strlen( strText ) > 0 )
	{
		char szName[16] ;
		if ( m_btType == SND_TYPE_LEAVEWORD || m_btType == SND_TYPE_LEAVEWORD_EX )
		{
			CFriend* pFriend = g_objHero.GetFriend ( m_FriendID, 0 ) ;
			if ( !pFriend )
				pFriend = g_objHero.GetFriend ( m_FriendID, 1 ) ;
			if ( pFriend )
			{
				if ( pFriend->IsOnline () )
					g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 61136 ), 0x7D5, 0xFF0000, 0, 0, 0 ) ;
				else
					g_objHero.LeaveWords2Friend ( m_FriendID, strText, m_btType == SND_TYPE_LEAVEWORD_EX ) ;
			}
			else
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10775 ), 0x7D5, 0xFF0000, 0, 0, 0 ) ;
		}
		else if ( m_btType == SND_TYPE_WHISPER_NAME || m_btType == SND_TYPE_WHISPER_ALL )
		{
			m_MsgSendName.GetWindowText ( szName, 16 ) ;
			char* p = strText ;
			while ( ( p = strchr ( p, 0x0A ) ) != NULL )
				_strnset ( p, ' ', 1 ) ;
			g_objHero.Talk ( szName, strText, NULL, 0xFFFFFF, 0x7D1, 0 ) ;
		}
		else if ( m_btType == SND_TYPE_LEAVEWORD_NAME )
		{
			if ( g_objHero.GetLev () < 50 )
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 143401 ), 0x7D5, 0xFF0000, 0, 0, 0 ) ;
			else
			{
				m_MsgSendName.GetWindowText ( szName, 16 ) ;
				g_objHero.LeaveWords2Name ( szName, strText ) ;
			}
		}
		else if ( m_btType == SND_TYPE_CONTACT )
		{
			CFriend* pFriend = g_objHero.GetFriend ( m_FriendID, 0 ) ;
			if ( pFriend )
			{
				if ( pFriend->IsOnline () )
					g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 61136 ), 0x7D5, 0xFF0000, 0, 0, 0 ) ;
				else
					g_objHero.LeaveWords2Friend ( m_FriendID, strText, 0 ) ;
			}
			else
			{
				CContactPerson* pContact = g_objHero.GetContact ( m_FriendID ) ;
				if ( pContact )
				{
					if ( pContact->GetOnline () )
						g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 61136 ), 0x7D5, 0xFF0000, 0, 0, 0 ) ;
					else if ( g_objHero.GetLev () < 50 )
						g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 143401 ), 0x7D5, 0xFF0000, 0, 0, 0 ) ;
					else
					{
						m_MsgSendName.GetWindowText ( szName, 16 ) ;
						g_objHero.LeaveWords2Name ( szName, strText ) ;
					}
				}
			}
		}
		m_MsgSendData.SetWindowText ( NULL ) ;
		CMyDialog::EnableWindow( false ) ;
	}
	else
	{
		CDlgMsgSend::GetParent()->PostMessage( WM_MY_MESSAGE, SND_EMPTY_MSG ) ;
	}
}

void CDlgMsgSend::SetTargetFriend(const char* strName, BYTE btType)
{
	if ( strName == NULL )
		return ;
	if ( !m_bCreated )
		return ;
	m_btType = btType ;
	if ( btType == SND_TYPE_LEAVEWORD || btType == SND_TYPE_LEAVEWORD_EX )
	{
		CFriend* pFriend = g_objHero.GetFriendByName( strName, 0 ) ;
		if ( !pFriend )
			pFriend = g_objHero.GetFriendByName( strName, 1 ) ;
		if ( pFriend )
		{
			m_MsgSendName.SetWindowText ( pFriend->GetName () ) ;
			m_FriendID = pFriend->GetID () ;
		}
	}
	else if ( btType == SND_TYPE_WHISPER_NAME || btType == SND_TYPE_WHISPER_ALL || btType == SND_TYPE_LEAVEWORD_NAME )
		m_MsgSendName.SetWindowText ( strName ) ;
	else if ( btType == SND_TYPE_CONTACT )
	{
		CContactPerson* pContact = g_objHero.GetContactByName ( strName ) ;
		if ( pContact )
		{
			m_FriendID = pContact->GetID () ;
			m_MsgSendName.SetWindowText ( strName ) ;
		}
	}
}

void CDlgMsgSend::OnBtnEmotion()
{
	CRect rect ;
	m_BtnEmotion.GetWindowRect ( rect ) ;
	CDlgMsgSend::GetParent()->PostMessage( WM_MY_MESSAGE, SND_ON_DLGEMOTION_OPEN, MAKELONG ( rect.bottom, rect.left ) ) ;
}

void CDlgMsgSend::InsertEmotion(int nEmotion)
{
	if ( !m_bCreated )
		return ;
	if ( nEmotion >= 0 && nEmotion < RoleDataQuery()->GetEmotionAmount () )
	{
		char Char[256] = "" ;
		char szEmotion[16] = "" ;
		m_MsgSendData.GetWindowText ( Char, 256 ) ;
		if ( nEmotion < 10 )
			sprintf ( szEmotion, "#0%d", nEmotion ) ;
		else
			sprintf ( szEmotion, "#%d", nEmotion ) ;
		if ( strlen ( szEmotion ) + strlen ( Char ) < 256 )
		{
			strcat ( Char, szEmotion ) ;
			m_MsgSendData.SetWindowText ( Char ) ;
			m_MsgSendData.SetFocus () ;
			m_MsgSendData.GetWindowText ( Char, 256 ) ;
			::SendMessage ( m_MsgSendData.m_hWnd, EM_SETSEL, strlen ( Char ), strlen ( Char ) ) ;
			::SendMessage ( m_MsgSendData.m_hWnd, EM_SCROLLCARET, 0, 0 ) ;
		}
	}
}

BOOL CDlgMsgSend::IsCaptureKey()
{
	if ( m_bShow && CWnd::GetFocus () == &m_MsgSendData )
		return true ;
	return false ;
}

void CDlgMsgSend::SetMsgText(const char* pszText)
{
	m_MsgSendData.SetWindowText ( pszText ) ;
	::SendMessage ( m_MsgSendData.m_hWnd, EM_SETSEL, 0xFF, 0xFF ) ;
	::SendMessage ( m_MsgSendData.m_hWnd, EM_SCROLLCARET, 0, 0 ) ;
}

void CDlgMsgSend::AfterCreate()
{
	if ( g_pGameFont )
		m_MsgSendData.SetFont ( g_pGameFont ) ;
}

BOOL CDlgMsgSend::PreTranslateMessage(MSG* pMsg)
{
	return CMyDialog::PreTranslateMessage(pMsg);
}
