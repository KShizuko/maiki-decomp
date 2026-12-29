#include "stdafx.h"
#include "myshell.h"
#include "DlgMsg.h"

#include "GameMsg.h"
#include "Hero.h"
#include "Player.h"
#include "GamePlayerSet.h"
#include "3DRoleData.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	MSG_ROW_CHAT		= 0x47 ;
const int	MSG_ROW_WHISPER		= 0x56 ;
const int	MSG_ROW_MENU		= 0xB3 ;
const int	MSG_ROW_BASE		= 1000 ;
const int	MSG_ROW_AMOUNT		= 7 ;
const int	MSG_CHATFRIEND_MAX	= 50 ;
const DWORD	MSG_COLOR_NORMAL	= 0xC69608 ;
const int	MSG_CONTACTS		= 0x25F ;

static void MsgPlaySound(CWnd* pWnd, const char* pszIndex)
{
	const char* pszSound = g_objFontScale.GetString(pWnd, IDD_DIALOG_MSG, pszIndex);
	if (pszSound && pszSound[0] != 0)
		RoleDataQuery()->PlaySound(pszSound, 0, 0, 0, 0, 100);
}

CDlgMsg::CDlgMsg(CWnd* pParent )
	: CMyDialog(CDlgMsg::IDD, pParent)
{
	m_btCurChannel = 0 ;
	m_nHeight = 0 ;
	m_nWidth = 0 ;
	m_btCurShowLine = 0 ;
	m_bLBtnDown = false ;
}


void CDlgMsg::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 3029, m_BtnAddContact);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 1952, m_StaName7);
	DDX_Control(pDX, 1951, m_StaName6);
	DDX_Control(pDX, 1950, m_StaName5);
	DDX_Control(pDX, 1949, m_StaName4);
	DDX_Control(pDX, 1948, m_StaName3);
	DDX_Control(pDX, 1947, m_StaName2);
	DDX_Control(pDX, 1946, m_StaName1);
	DDX_Control(pDX, 1188, m_ChkCur);
	DDX_Control(pDX, 1187, m_ChkFriend);
	DDX_Control(pDX, 1954, m_ChkNear);
	DDX_Control(pDX, 1477, m_BtnUp);
	DDX_Control(pDX, 1953, m_BtnName7);
	DDX_Control(pDX, 1186, m_BtnName6);
	DDX_Control(pDX, 1185, m_BtnName5);
	DDX_Control(pDX, 1184, m_BtnName4);
	DDX_Control(pDX, 1183, m_BtnName3);
	DDX_Control(pDX, 1182, m_BtnName2);
	DDX_Control(pDX, 1181, m_BtnName1);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1478, m_BtnDown);
	DDX_Control(pDX, 1612, m_BtnDel);
	DDX_Control(pDX, 1180, m_BtnClose);
	DDX_Control(pDX, 1636, m_BtnAdd);
	DDX_Control(pDX, 1955, m_BtnContacts);
}

BEGIN_MESSAGE_MAP(CDlgMsg, CMyDialog)
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_RBUTTONDOWN()
	ON_WM_RBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(1636, OnBtnAdd)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(1612, OnBtnDel)
	ON_BN_CLICKED(1478, OnBtnDown)
	ON_BN_CLICKED(1181, OnBtnName1)
	ON_BN_CLICKED(1182, OnBtnName2)
	ON_BN_CLICKED(1183, OnBtnName3)
	ON_BN_CLICKED(1184, OnBtnName4)
	ON_BN_CLICKED(1185, OnBtnName5)
	ON_BN_CLICKED(1186, OnBtnName6)
	ON_BN_CLICKED(1953, OnBtnName7)
	ON_BN_CLICKED(1477, OnBtnUp)
	ON_BN_CLICKED(1954, OnChkNear)
	ON_BN_CLICKED(1187, OnChkFriend)
	ON_BN_CLICKED(1188, OnChkCur)
	ON_BN_CLICKED(1955, OnBtnContacts)
	ON_BN_CLICKED(3029, OnBtnAddContact)
END_MESSAGE_MAP()

LRESULT CDlgMsg::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		g_objHero.m_bHoldWhisper = ( m_bShow != 0 ) ;
		if ( wParam )
		{
			MsgPlaySound ( this, "SoundOpen" ) ;
			m_btCurRow = 0 ;
			m_BtnAdd.EnableWindow ( false ) ;
			m_BtnDel.EnableWindow ( false ) ;
			m_BtnAddContact.EnableWindow ( false ) ;
			m_ChkCur.SetCheckValue ( 1 ) ;
			CDlgMsg::PopupCurCheck ( 2 ) ;
		}
		else
			g_objGameMsg.DestroyWhisper () ;
	}
	else if ( message == WM_LBUTTONDBLCLK )
	{
		if ( m_btCurRow )
		{
			if ( g_objGameMsg.GetWhisperAmountByName ( m_szCurName ) )
				CDlgMsg::GetParent ()->PostMessage ( WM_MY_MESSAGE, MSG_ROW_WHISPER, MSG_ROW_BASE + m_btCurRow ) ;
			else
				CDlgMsg::GetParent ()->PostMessage ( WM_MY_MESSAGE, MSG_ROW_CHAT, MSG_ROW_BASE + m_btCurRow ) ;
		}
	}

	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgMsg::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	m_nSlideFrom = 2 ;
	CRect rect ;
	CMyDialog::GetDlgRect ( rect ) ;
	m_nHeight = rect.Height() ;
	m_nWidth = rect.Width() ;

	m_StaTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaName7.Init ( rect.left, rect.top, 3, NULL, "PublicSashName" ) ;
	m_StaName7.SetFontType ( 1 ) ;
	m_StaName6.Init ( rect.left, rect.top, 3, NULL, "PublicSashName" ) ;
	m_StaName6.SetFontType ( 1 ) ;
	m_StaName5.Init ( rect.left, rect.top, 3, NULL, "PublicSashName" ) ;
	m_StaName5.SetFontType ( 1 ) ;
	m_StaName4.Init ( rect.left, rect.top, 3, NULL, "PublicSashName" ) ;
	m_StaName4.SetFontType ( 1 ) ;
	m_StaName3.Init ( rect.left, rect.top, 3, NULL, "PublicSashName" ) ;
	m_StaName3.SetFontType ( 1 ) ;
	m_StaName2.Init ( rect.left, rect.top, 3, NULL, "PublicSashName" ) ;
	m_StaName7.SetFontType ( 1 ) ;
	m_StaName1.Init ( rect.left, rect.top, 3, NULL, "PublicSashName" ) ;
	m_StaName1.SetFontType ( 1 ) ;

	m_ChkCur.Init ( rect.left, rect.top, "LatelyLinkman", 2 ) ;
	m_ChkFriend.Init ( rect.left, rect.top, "Chatfriend", 2 ) ;
	m_ChkNear.Init ( rect.left, rect.top, "AroundPlayer", 2 ) ;

	m_BtnUp.Init ( rect.left, rect.top, "PublicBtnPageU" ) ;
	m_BtnName7.Init ( rect.left, rect.top, "Message" ) ;
	m_BtnName6.Init ( rect.left, rect.top, "Message" ) ;
	m_BtnName5.Init ( rect.left, rect.top, "Message" ) ;
	m_BtnName4.Init ( rect.left, rect.top, "Message" ) ;
	m_BtnName3.Init ( rect.left, rect.top, "Message" ) ;
	m_BtnName2.Init ( rect.left, rect.top, "Message" ) ;
	m_BtnName1.Init ( rect.left, rect.top, "Message" ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp" ) ;
	m_BtnDown.Init ( rect.left, rect.top, "PublicBtnPageD" ) ;
	m_BtnDel.Init ( rect.left, rect.top, "DelEnemyBtn" ) ;
	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose" ) ;
	m_BtnAdd.Init ( rect.left, rect.top, "DlgSetChatAddBtn" ) ;
	m_BtnContacts.Init ( rect.left, rect.top, "Teac_txl" ) ;
	m_BtnAddContact.Init ( rect.left, rect.top, "Addr_jrtxl" ) ;

	m_strBg = "Addr_BG" ;

	return TRUE;
}

BOOL CDlgMsg::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
													  m_strBg.c_str (),
													  EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
		{
			ShowAni->Show ( 0, m_Pnt.x, m_Pnt.y );
		}
		else
			return FALSE ;

		CDlgMsg::FlashRows () ;

		m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaName7.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaName6.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaName5.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaName4.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaName3.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaName2.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaName1.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ChkCur.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ChkFriend.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ChkNear.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnUp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnName7.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnName6.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnName5.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnName4.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnName3.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnName2.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnName1.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnDown.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_btCurRow )
		{
			if ( m_BtnDel.IsWindowEnabled () )
				m_BtnDel.Show ( m_Pnt.x, m_Pnt.y ) ;
			if ( m_btCurRow && m_BtnAdd.IsWindowEnabled () )
				m_BtnAdd.Show ( m_Pnt.x, m_Pnt.y ) ;
		}
		m_BtnContacts.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnAddContact.IsWindowEnabled () )
			m_BtnAddContact.Show ( m_Pnt.x, m_Pnt.y ) ;
		CDlgMsg::ShowSelect () ;
	}
	return TRUE ;
}

void CDlgMsg::FlashRows()
{
	if ( m_btCurChannel != 1 )
		return ;
	if ( g_objGameMsg.HasNewWhisper ( "" ) && TimeGet () - m_dwFlashTime >= 1000 )
	{
		m_dwFlashTime = TimeGet () ;
		memset ( m_bNewWhisper, 0, sizeof ( m_bNewWhisper ) ) ;
		char szName[16] ;
		CMyStatic* pSta[MSG_ROW_AMOUNT] = { &m_StaName1, &m_StaName2, &m_StaName3, &m_StaName4, &m_StaName5, &m_StaName6, &m_StaName7 } ;
		int i ;
		for ( i = 0; i < MSG_ROW_AMOUNT; i++ )
		{
			pSta[i]->GetWindowText ( szName, 16 ) ;
			if ( pSta[i]->GetWindowTextLength () && g_objGameMsg.HasNewWhisper ( szName ) )
				m_bNewWhisper[i] = 1 ;
			else
				pSta[i]->SetFontColor ( MSG_COLOR_NORMAL ) ;
		}
		CMyButton* pBtn[MSG_ROW_AMOUNT] = { &m_BtnName1, &m_BtnName2, &m_BtnName3, &m_BtnName4, &m_BtnName5, &m_BtnName6, &m_BtnName7 } ;
		for ( i = 0; i < MSG_ROW_AMOUNT; i++ )
		{
			if ( m_bNewWhisper[i] )
			{
				if ( RandGet ( 2 ) )
				{
					pSta[i]->SetFontColor ( MSG_COLOR_NORMAL ) ;
					pBtn[i]->SetCurFrame ( 0 ) ;
				}
				else
				{
					pSta[i]->SetFontColor ( 0xFFFFFF ) ;
					pBtn[i]->SetCurFrame ( 1 ) ;
				}
			}
		}
	}
	else if ( m_dwFlashTime != 0 )
		m_dwFlashTime = 0 ;
}

void CDlgMsg::ShowSelect()
{
	if ( m_btCurRow > 0 )
	{
		IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
												   "HotkeySetSelect",
												   EXIGENCE_IMMEDIATE ) ;
		if ( pAni == NULL )
			return ;
		CRect rect ;
		CMyDialog::GetDlgRect ( rect ) ;
		CRect rcRow ;
		switch ( m_btCurRow - 1 )
		{
		case 0:
			::GetWindowRect ( m_StaName1.m_hWnd, rcRow ) ;
			break ;
		case 1:
			::GetWindowRect ( m_StaName2.m_hWnd, rcRow ) ;
			break ;
		case 2:
			::GetWindowRect ( m_StaName3.m_hWnd, rcRow ) ;
			break ;
		case 3:
			::GetWindowRect ( m_StaName4.m_hWnd, rcRow ) ;
			break ;
		case 4:
			::GetWindowRect ( m_StaName5.m_hWnd, rcRow ) ;
			break ;
		case 5:
			::GetWindowRect ( m_StaName6.m_hWnd, rcRow ) ;
			break ;
		case 6:
			::GetWindowRect ( m_StaName7.m_hWnd, rcRow ) ;
			break ;
		}
		pAni->Show ( 0, m_Pnt.x - rect.left + rcRow.left, m_Pnt.y - rect.top + rcRow.top ) ;
	}
}

void CDlgMsg::SetRowName(const char* pszName, int nRow)
{
	switch ( nRow )
	{
	case 0:
		m_StaName1.SetWindowText ( pszName ) ;
		break ;
	case 1:
		m_StaName2.SetWindowText ( pszName ) ;
		break ;
	case 2:
		m_StaName3.SetWindowText ( pszName ) ;
		break ;
	case 3:
		m_StaName4.SetWindowText ( pszName ) ;
		break ;
	case 4:
		m_StaName5.SetWindowText ( pszName ) ;
		break ;
	case 5:
		m_StaName6.SetWindowText ( pszName ) ;
		break ;
	case 6:
		m_StaName7.SetWindowText ( pszName ) ;
		break ;
	}
}

void CDlgMsg::UpdateList()
{
	CDlgMsg::ClearRows () ;
	int nRow = 0 ;
	int i ;
	switch ( m_btCurChannel )
	{
	case 1:
		for ( i = m_btCurPage * MSG_ROW_AMOUNT - MSG_ROW_AMOUNT; i < m_btCurPage * MSG_ROW_AMOUNT && i < g_objHero.GetChatFriendAmount (); i++ )
		{
			char* pszName = g_objHero.GetChatFriendByIndex ( i ) ;
			if ( pszName )
				CDlgMsg::SetRowName ( pszName, nRow++ ) ;
		}
		break ;
	case 2:
		for ( i = m_btCurPage * MSG_ROW_AMOUNT - MSG_ROW_AMOUNT; i < m_btCurPage * MSG_ROW_AMOUNT && i < g_objHero.GetChatCurAmount (); i++ )
		{
			char* pszName = g_objHero.GetChatCurByIndex ( i ) ;
			if ( pszName )
				CDlgMsg::SetRowName ( pszName, nRow++ ) ;
		}
		break ;
	case 3:
		for ( i = m_btCurPage * MSG_ROW_AMOUNT - MSG_ROW_AMOUNT; i < m_btCurPage * MSG_ROW_AMOUNT && i < g_objHero.GetChatNearAmount (); i++ )
		{
			char* pszName = g_objHero.GetChatNearByIndex ( i ) ;
			if ( pszName )
				CDlgMsg::SetRowName ( pszName, nRow++ ) ;
		}
		break ;
	default:
		break ;
	}
}

void CDlgMsg::PopupCurCheck(BYTE btCurChannel)
{
	m_btCurChannel = btCurChannel ;
	m_btCurPage = 1 ;
	if ( m_BtnAdd.IsWindowEnabled () )
		m_BtnAdd.EnableWindow ( false ) ;
	if ( m_BtnDel.IsWindowEnabled () )
		m_BtnDel.EnableWindow ( false ) ;
	switch ( btCurChannel )
	{
	case 1:
		m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 61081 ) ) ;
		m_ChkCur.SetCheckValue ( 0 ) ;
		m_ChkNear.SetCheckValue ( 0 ) ;
		CDlgMsg::UpdateList () ;
		break ;
	case 2:
		m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 61082 ) ) ;
		m_ChkNear.SetCheckValue ( 0 ) ;
		m_ChkFriend.SetCheckValue ( 0 ) ;
		CDlgMsg::UpdateList () ;
		break ;
	case 3:
		m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 61083 ) ) ;
		m_ChkFriend.SetCheckValue ( 0 ) ;
		m_ChkCur.SetCheckValue ( 0 ) ;
		CDlgMsg::UpdateList () ;
		break ;
	default:
		break ;
	}
}

void CDlgMsg::OnBtnAdd()
{
	if ( g_objHero.GetChatFriendAmount () >= MSG_CHATFRIEND_MAX )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 61084 ), 0x7D5, 0xFF0000, 0, 0, false ) ;
		m_BtnAdd.EnableWindow ( false ) ;
		return ;
	}
	g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 61135 ), 0x7D5, 0xFF0000, 0, 0, false ) ;
	g_objHero.m_strChatFriendLast = "" ;
	g_objHero.AddChatFriend ( m_szCurName, false ) ;
	m_BtnAdd.EnableWindow ( false ) ;
}

void CDlgMsg::OnBtnClose()
{
	MsgPlaySound ( this, "SoundClose" ) ;
	CMyDialog::EnableWindow ( false ) ;
}

void CDlgMsg::OnBtnDel()
{
	if ( m_btCurChannel == 1 )
	{
		g_objHero.DelChatFriend ( m_szCurName ) ;
		m_BtnDel.EnableWindow ( false ) ;
		CDlgMsg::UpdateList () ;
	}
}

void CDlgMsg::OnBtnName1()
{
	m_StaName1.GetWindowText ( m_szCurName, 16 ) ;
	if ( strcmp ( m_szCurName, "" ) != 0 )
		CDlgMsg::GetParent ()->PostMessage ( WM_MY_MESSAGE, MSG_ROW_CHAT, MSG_ROW_BASE + 1 ) ;
}

void CDlgMsg::OnBtnName2()
{
	m_StaName2.GetWindowText ( m_szCurName, 16 ) ;
	if ( strcmp ( m_szCurName, "" ) != 0 )
		CDlgMsg::GetParent ()->PostMessage ( WM_MY_MESSAGE, MSG_ROW_CHAT, MSG_ROW_BASE + 2 ) ;
}

void CDlgMsg::OnBtnName3()
{
	m_StaName3.GetWindowText ( m_szCurName, 16 ) ;
	if ( strcmp ( m_szCurName, "" ) != 0 )
		CDlgMsg::GetParent ()->PostMessage ( WM_MY_MESSAGE, MSG_ROW_CHAT, MSG_ROW_BASE + 3 ) ;
}

void CDlgMsg::OnBtnName4()
{
	m_StaName4.GetWindowText ( m_szCurName, 16 ) ;
	if ( strcmp ( m_szCurName, "" ) != 0 )
		CDlgMsg::GetParent ()->PostMessage ( WM_MY_MESSAGE, MSG_ROW_CHAT, MSG_ROW_BASE + 4 ) ;
}

void CDlgMsg::OnBtnName5()
{
	m_StaName5.GetWindowText ( m_szCurName, 16 ) ;
	if ( strcmp ( m_szCurName, "" ) != 0 )
		CDlgMsg::GetParent ()->PostMessage ( WM_MY_MESSAGE, MSG_ROW_CHAT, MSG_ROW_BASE + 5 ) ;
}

void CDlgMsg::OnBtnName6()
{
	m_StaName6.GetWindowText ( m_szCurName, 16 ) ;
	if ( strcmp ( m_szCurName, "" ) != 0 )
		CDlgMsg::GetParent ()->PostMessage ( WM_MY_MESSAGE, MSG_ROW_CHAT, MSG_ROW_BASE + 6 ) ;
}

void CDlgMsg::OnBtnName7()
{
	m_StaName7.GetWindowText ( m_szCurName, 16 ) ;
	if ( strcmp ( m_szCurName, "" ) != 0 )
		CDlgMsg::GetParent ()->PostMessage ( WM_MY_MESSAGE, MSG_ROW_CHAT, MSG_ROW_BASE + 7 ) ;
}

void CDlgMsg::OnBtnUp()
{
	if ( m_btCurPage > 1 )
	{
		m_btCurPage-- ;
		CDlgMsg::UpdateList () ;
	}
}

void CDlgMsg::ClearRows()
{
	m_StaName7.SetWindowText ( "" ) ;
	m_StaName6.SetWindowText ( "" ) ;
	m_StaName5.SetWindowText ( "" ) ;
	m_StaName4.SetWindowText ( "" ) ;
	m_StaName3.SetWindowText ( "" ) ;
	m_StaName2.SetWindowText ( "" ) ;
	m_StaName1.SetWindowText ( "" ) ;
}

void CDlgMsg::OnBtnDown()
{
	switch ( m_btCurChannel )
	{
	case 1:
		if ( m_btCurPage * MSG_ROW_AMOUNT < g_objHero.GetChatFriendAmount () )
		{
			m_btCurPage++ ;
			CDlgMsg::UpdateList () ;
		}
		break ;
	case 2:
		if ( m_btCurPage * MSG_ROW_AMOUNT < g_objHero.GetChatCurAmount () )
		{
			m_btCurPage++ ;
			CDlgMsg::UpdateList () ;
		}
		break ;
	case 3:
		if ( m_btCurPage * MSG_ROW_AMOUNT < g_objHero.GetChatNearAmount () )
		{
			m_btCurPage++ ;
			CDlgMsg::UpdateList () ;
		}
		break ;
	default:
		break ;
	}
}

void CDlgMsg::OnChkNear()
{
	if ( m_btCurChannel == 3 )
	{
		m_ChkNear.SetCheckValue ( 1 ) ;
		return ;
	}
	g_objHero.ClearChatNear () ;
	for ( int i = 0; i < g_objPlayerSet.GetPlayerAmount (); i++ )
	{
		CPlayer* pPlayer = g_objPlayerSet.GetPlayerByIndex ( i ) ;
		if ( pPlayer && pPlayer->IsPlayer () )
			g_objHero.AddChatNear ( pPlayer->GetName () ) ;
	}
	CDlgMsg::PopupCurCheck ( 3 ) ;
}

void CDlgMsg::OnChkFriend()
{
	if ( m_btCurChannel == 1 )
		m_ChkFriend.SetCheckValue ( 1 ) ;
	else
		CDlgMsg::PopupCurCheck ( 1 ) ;
}

void CDlgMsg::OnChkCur()
{
	if ( m_btCurChannel == 2 )
		m_ChkCur.SetCheckValue ( 1 ) ;
	else
		CDlgMsg::PopupCurCheck ( 2 ) ;
}

BOOL CDlgMsg::PreTranslateMessage(MSG* pMsg)
{
	switch ( pMsg->message )
	{
	case WM_RBUTTONUP:
		CDlgMsg::SelectRow () ;
		if ( m_btCurRow )
		{
			CDlgMsg::GetParent ()->PostMessage ( WM_MY_MESSAGE, MSG_ROW_MENU, 0 ) ;
		}
		else
		{
			if ( m_BtnDel.IsWindowEnabled () )
				m_BtnDel.EnableWindow ( false ) ;
			if ( m_BtnAdd.IsWindowEnabled () )
				m_BtnAdd.EnableWindow ( false ) ;
		}
		break ;
	case WM_LBUTTONUP:
		CDlgMsg::SelectRow () ;
		if ( m_btCurRow )
		{
			g_objFontScale.GetString ( this, IDD_DIALOG_MSG, "SoundSelPlayer" ) ;
			m_BtnAddContact.EnableWindow ( !g_objHero.GetFriendByName ( m_szCurName, 0 )
				&& !g_objHero.GetFriendByName ( m_szCurName, 1 )
				&& !g_objHero.GetContactByName ( m_szCurName ) ) ;
			if ( m_btCurChannel != 1 )
			{
				if ( !g_objHero.FindChatFriend ( m_szCurName ) )
					m_BtnAdd.EnableWindow ( true ) ;
			}
			else if ( !m_BtnDel.IsWindowEnabled () )
				m_BtnDel.EnableWindow ( true ) ;
		}
		else
		{
			if ( m_BtnDel.IsWindowEnabled () )
				m_BtnDel.EnableWindow ( false ) ;
			if ( m_BtnAdd.IsWindowEnabled () )
				m_BtnAdd.EnableWindow ( false ) ;
		}
		break ;
	default:
		break ;
	}
	return CMyDialog::PreTranslateMessage ( pMsg ) ;
}

void CDlgMsg::SelectRow()
{
	CPoint pt ;
	::GetCursorPos ( &pt ) ;
	CRect rect ;
	::GetWindowRect ( m_BtnAdd.m_hWnd, rect ) ;
	if ( !rect.PtInRect ( pt ) )
	{
		::GetWindowRect ( m_BtnDel.m_hWnd, rect ) ;
		if ( !rect.PtInRect ( pt ) )
			m_btCurRow = 0 ;
	}
	CMyStatic* pSta[MSG_ROW_AMOUNT] = { &m_StaName1, &m_StaName2, &m_StaName3, &m_StaName4, &m_StaName5, &m_StaName6, &m_StaName7 } ;
	for ( int i = 0; i < MSG_ROW_AMOUNT; i++ )
	{
		::GetWindowRect ( pSta[i]->m_hWnd, rect ) ;
		if ( rect.PtInRect ( pt ) && pSta[i]->GetWindowTextLength () )
		{
			m_btCurRow = ( BYTE ) ( i + 1 ) ;
			pSta[i]->GetWindowText ( m_szCurName, 16 ) ;
			return ;
		}
	}
	::GetWindowRect ( m_BtnAddContact.m_hWnd, rect ) ;
	if ( m_btCurRow == 0 && !rect.PtInRect ( pt ) )
		m_BtnAddContact.EnableWindow ( false ) ;
}

void CDlgMsg::OnLButtonDown(UINT nFlags, CPoint point)
{
	CDialog::OnLButtonDown(nFlags, point);
}

void CDlgMsg::OnLButtonUp(UINT nFlags, CPoint point)
{
	CDialog::OnLButtonUp(nFlags, point);
}

void CDlgMsg::OnRButtonDown(UINT nFlags, CPoint point)
{
	CDialog::OnRButtonDown(nFlags, point);
}

void CDlgMsg::OnRButtonUp(UINT nFlags, CPoint point)
{
	CDialog::OnRButtonUp(nFlags, point);
}

void CDlgMsg::OnMouseMove(UINT nFlags, CPoint point)
{
	CMyDialog::OnMouseMove(nFlags, point);
}

void CDlgMsg::OnBtnHelp()
{
}

void CDlgMsg::OnBtnContacts()
{
	CDlgMsg::GetParent ()->PostMessage ( WM_MY_MESSAGE, MSG_CONTACTS, 0 ) ;
}

void CDlgMsg::OnBtnAddContact()
{
	g_objHero.ApplyContact ( m_szCurName ) ;
}
