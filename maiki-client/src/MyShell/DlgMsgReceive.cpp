#include "stdafx.h"
#include "myshell.h"
#include "DlgMsgReceive.h"

#include "GameMsg.h"
#include "Hero.h"
#include "Friend.h"
#include "3DRoleData.h"
#include "GameDataSetProvisional.h"
#include "MyShellDlg.h"
#include "ChatNotifyBar.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	RCV_FRIEND_CHAT			= 0x46 ;
const int	RCV_MSGREC_REVERT		= 0x57 ;
const int	RCV_MSGREC_CLOSE		= 0x58 ;
const int	RCV_CMD_FLASHFRIENDLIST	= 0x3FA ;
const BYTE	RCV_TYPE_WHISPER_NAME	= 1 ;
const BYTE	RCV_TYPE_LEAVEWORD		= 2 ;
const BYTE	RCV_TYPE_WHISPER_ALL	= 3 ;
const BYTE	RCV_TYPE_LEAVEWORD_EX	= 4 ;
const BYTE	RCV_TYPE_LEAVEWORD_LIST1	= 5 ;
const BYTE	RCV_TYPE_LEAVEWORD_LIST2	= 6 ;

static void RcvPlaySound(CWnd* pWnd, const char* pszIndex)
{
	const char* pszSound = g_objFontScale.GetString(pWnd, IDD_DIALOG_MSGRECEIVE, pszIndex);
	if (pszSound && pszSound[0] != 0)
		RoleDataQuery()->PlaySound(pszSound, 0, 0, 0, 0, 100);
}

CDlgMsgReceive::CDlgMsgReceive(CWnd* pParent )
	: CMyDialog(CDlgMsgReceive::IDD, pParent)
{
	m_nCurIndex = 0 ;
	memset ( m_szReceiveName, 0, sizeof ( m_szReceiveName ) ) ;
}


void CDlgMsgReceive::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2503, m_EdtMsgReceive);
	DDX_Control(pDX, 1335, m_StaNameTip);
	DDX_Control(pDX, 1332, m_StaTitle);
	DDX_Control(pDX, 1330, m_BtnHelp);
	DDX_Control(pDX, 1334, m_MsgReceiveTime);
	DDX_Control(pDX, 1477, m_BtnUp);
	DDX_Control(pDX, 1478, m_BtnDown);
	DDX_Control(pDX, 1331, m_MsgReceiveName);
	DDX_Control(pDX, 1329, m_MsgReceiveClose);
	DDX_Control(pDX, 1333, m_MsgReceiveRevert);
}

BEGIN_MESSAGE_MAP(CDlgMsgReceive, CMyDialog)
	ON_BN_CLICKED(1329, OnMsgreceiveCloseb)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(1333, OnMsgreceiveRevert)
	ON_BN_CLICKED(1477, OnBtnUp)
	ON_BN_CLICKED(1478, OnBtnDown)
	ON_BN_CLICKED(1330, OnBtnHelp)
END_MESSAGE_MAP()

LRESULT CDlgMsgReceive::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_ENABLE:
		if ( wParam )
		{
			RcvPlaySound ( this, "SoundOpen" ) ;
			m_nCurIndex = 0;
			m_MsgReceiveName.SetWindowText ( m_szReceiveName ) ;
			CDlgMsgReceive::SetReceiveMsg() ;
		}
		else
		{
			if ( m_btType == RCV_TYPE_LEAVEWORD || m_btType == RCV_TYPE_LEAVEWORD_EX )
			{
				char strName[32] ;
				m_MsgReceiveName.GetWindowText ( strName, 32 ) ;
				for ( int i = 0; i < m_nCurIndex + 1; i++ )
					g_objGameMsg.DelLeaveWordByIndexName ( 0, strName, m_btType == RCV_TYPE_LEAVEWORD_LIST1 ) ;
			}
			else if ( m_btType == RCV_TYPE_WHISPER_NAME )
				g_objGameMsg.DelReadWhisper () ;
			else if ( m_btType == RCV_TYPE_LEAVEWORD_LIST2 )
			{
				char strName[32] ;
				m_MsgReceiveName.GetWindowText(strName,32);
				for(int i=0;i<m_nCurIndex+1;i++)
				{
					g_objGameMsg.DelLeaveWordByIndexName(0,strName,2);
				}
			}
		}
		break ;
	case WM_COMMAND:
		if ( wParam == 1 )
		{
			return true ;
		}
		else if ( wParam == 2 )
		{
			CDlgMsgReceive::OnMsgreceiveCloseb();
			return true ;
		}
		break ;

	}

	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgMsgReceive::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CMyDialog::GetDlgRect ( rect ) ;

	m_MsgReceiveClose.Init ( rect.left, rect.top, "PublicBtnClose" ) ;
	m_MsgReceiveRevert.Init ( rect.left, rect.top, "MessageReplay" ) ;
	m_BtnUp.Init ( rect.left, rect.top, "PublicBtnPageL" ) ;
	m_BtnDown.Init ( rect.left, rect.top, "PublicBtnPageR" ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp" ) ;

	m_MsgReceiveName.Init ( rect.left, rect.top, 3, NULL, "PublicSashName" ) ;
	m_MsgReceiveName.SetFontType ( 1 ) ;
	m_MsgReceiveTime.Init ( rect.left, rect.top ) ;
	m_StaTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 61043 ) ) ;
	m_StaNameTip.Init ( rect.left, rect.top, 3 ) ;
	m_StaNameTip.SetFontType ( 1 ) ;
	m_StaNameTip.SetWindowText ( GameDataSetQuery()->GetStr ( 61044 ) ) ;

	m_EdtMsgReceive.Init ( rect.left, rect.top, true ) ;
	m_EdtMsgReceive.SetLimitText ( 255 ) ;
	m_EdtMsgReceive.SetOffset ( CPoint ( 2, 3 ) ) ;

	m_strBg = "PublicBG03" ;
	return TRUE;
}

void CDlgMsgReceive::AfterCreate()
{
	if ( g_pGameFont )
		m_EdtMsgReceive.SetFont ( g_pGameFont ) ;
}

BOOL CDlgMsgReceive::Show()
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

		m_MsgReceiveClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_MsgReceiveRevert.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;

		m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_MsgReceiveName.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_MsgReceiveTime.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_EdtMsgReceive.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaNameTip.Show ( m_Pnt.x, m_Pnt.y ) ;

		if ( m_BtnUp.IsWindowEnabled () )
			m_BtnUp.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnDown.IsWindowEnabled () )
			m_BtnDown.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return TRUE ;
}


void CDlgMsgReceive::OnMsgreceiveCloseb()
{
	RcvPlaySound ( this, "SoundClose" ) ;
	CDlgMsgReceive::EnableWindow( false ) ;
}

void CDlgMsgReceive::OnBtnHelp()
{
}

void CDlgMsgReceive::OnMsgreceiveRevert()
{
	char *strName = new char[32] ;
	m_MsgReceiveName.GetWindowText( strName, 32 ) ;
	if ( m_btType == RCV_TYPE_WHISPER_NAME )
	{
		CDlgMsgReceive::GetParent ()->PostMessage ( WM_MY_MESSAGE, RCV_MSGREC_REVERT, ( LPARAM )strName ) ;
		return ;
	}
	CFriend *pFriend = g_objHero.GetFriendByName(strName, 0);
	if ( !pFriend )
		pFriend = g_objHero.GetFriendByName(strName, 1);
	if (pFriend )
	{
		if(!pFriend->IsOnline())
		{
			CDlgMsgReceive::GetParent ()->PostMessage ( WM_MY_MESSAGE, RCV_MSGREC_REVERT, ( LPARAM )strName ) ;
		}
		else
		{
			CDlgMsgReceive::GetParent()->PostMessage(WM_MY_MESSAGE, RCV_FRIEND_CHAT, (LPARAM)strName);
		}
	}
	else
	{
		CDlgMsgReceive::GetParent ()->PostMessage ( WM_MY_MESSAGE, RCV_MSGREC_REVERT, ( LPARAM )strName ) ;
	}
}

void CDlgMsgReceive::SetType(BYTE btType)
{
	m_btType = btType ;
}

void CDlgMsgReceive::SetReceiveMsg()
{
	char strTxt[1024]="" ;
	char strName[32]="" ;
	char strTime[32]="" ;
	m_MsgReceiveName.GetWindowText(strName,32);
	if ( m_btType == RCV_TYPE_LEAVEWORD || m_btType == RCV_TYPE_LEAVEWORD_EX || m_btType == RCV_TYPE_LEAVEWORD_LIST1 )
	{
		if (g_objGameMsg.GetLeaveWordByIndexName(m_nCurIndex,strName,strTxt,strTime, m_btType == RCV_TYPE_LEAVEWORD_LIST1))
		{
			g_objGameMsg.MarkLeaveWordRead ( m_nCurIndex, strName, 1, m_btType == RCV_TYPE_LEAVEWORD_LIST1 ) ;
			m_EdtMsgReceive.SetWindowText(strTxt);
			m_MsgReceiveTime.SetWindowText(strTime);

			if ( m_btType == RCV_TYPE_LEAVEWORD || m_btType == RCV_TYPE_LEAVEWORD_EX )
			{
				CDlgMsgReceive::GetParent()->PostMessage(WM_MY_MESSAGE,RCV_CMD_FLASHFRIENDLIST);
				if ( g_objGameMsg.GetLeaveWordAmountByName ( strName, 0 ) <= m_nCurIndex + 1 )
				{
					g_objChatNotifyBar.DelNotice ( strName, 0, 2 ) ;
					CHAT_NOTIFY_INFO objInfo ;
					memset ( &objInfo, 0, sizeof ( objInfo ) ) ;
					objInfo.nType = 0 ;
					strcpy ( objInfo.szName, strName ) ;
					objInfo.nState = 2 ;
					ChaterInfoMgrQuery ()->Notify ( 3, 0, ( DWORD )&objInfo ) ;
				}
			}
			if ( m_btType == RCV_TYPE_LEAVEWORD_LIST1 )
			{
				if ( g_objGameMsg.GetLeaveWordAmountByName ( strName, 1 ) <= m_nCurIndex + 1 )
				{
					g_objChatNotifyBar.DelNotice ( strName, 0, 1 ) ;
				}
			}
		}
	}
	else if ( m_btType == RCV_TYPE_LEAVEWORD_LIST2 )
	{
		if ( g_objGameMsg.GetLeaveWordByIndexName ( m_nCurIndex, strName, strTxt, strTime, 2 ) )
		{
			g_objGameMsg.MarkLeaveWordRead ( m_nCurIndex, strName, 1, 2 ) ;
			m_EdtMsgReceive.SetWindowText ( strTxt ) ;
			m_MsgReceiveTime.SetWindowText ( strTime ) ;
		}
	}
	else if ( m_btType == RCV_TYPE_WHISPER_NAME )
	{
		if ( g_objGameMsg.GetWhisperByIndexName ( m_nCurIndex, strName, strTxt, false ) )
		{
			m_EdtMsgReceive.SetWindowText ( strTxt ) ;
			m_MsgReceiveTime.SetWindowText ( "" ) ;
		}
	}
	else
	{
		if ( g_objGameMsg.GetWhisperByIndex ( m_nCurIndex, strName, strTxt, false ) )
		{
			m_MsgReceiveName.SetWindowText ( strName ) ;
			m_EdtMsgReceive.SetWindowText ( strTxt ) ;
			m_MsgReceiveTime.SetWindowText ( "" ) ;
		}
	}
}

void CDlgMsgReceive::OnBtnUp()
{
	if ( m_nCurIndex > 0 )
	{
		m_nCurIndex-- ;
		CDlgMsgReceive::SetReceiveMsg() ;
	}
}

void CDlgMsgReceive::OnBtnDown()
{
	char strName[32] ;
	m_MsgReceiveName.GetWindowText(strName,32);
	if ( m_btType == RCV_TYPE_LEAVEWORD || m_btType == RCV_TYPE_LEAVEWORD_EX )
	{
		if ( m_nCurIndex < g_objGameMsg.GetLeaveWordAmountByName(strName, 0) -1)
		{
			m_nCurIndex++ ;
			CDlgMsgReceive::SetReceiveMsg() ;
		}
	}
	else if ( m_btType == RCV_TYPE_WHISPER_NAME )
	{
		if ( m_nCurIndex < g_objGameMsg.GetWhisperAmountByName(strName) -1)
		{
			m_nCurIndex++ ;
			CDlgMsgReceive::SetReceiveMsg() ;
		}
	}
	else if ( m_btType == RCV_TYPE_LEAVEWORD_LIST2 )
	{
		if ( m_nCurIndex < g_objGameMsg.GetLeaveWordAmountByName(strName, 2) -1)
		{
			m_nCurIndex++ ;
			CDlgMsgReceive::SetReceiveMsg() ;
		}
	}
	else if ( m_btType == RCV_TYPE_LEAVEWORD_LIST1 )
	{
		if ( m_nCurIndex < g_objGameMsg.GetLeaveWordAmountByName ( strName, 1 ) - 1 )
		{
			m_nCurIndex++ ;
			CDlgMsgReceive::SetReceiveMsg () ;
		}
	}
	else
	{
		if ( m_nCurIndex < g_objGameMsg.GetWhisperAmount() -1)
		{
			m_nCurIndex++ ;
			CDlgMsgReceive::SetReceiveMsg() ;
		}
	}
}

void CDlgMsgReceive::SetMsgReceiveName(const char *strName)
{
	if ( strName )
	{
		strcpy ( m_szReceiveName, strName ) ;
	}
}
