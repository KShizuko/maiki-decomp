#include "stdafx.h"
#include "MyShell.h"
#include "DlgTalk.h"

#include "3DRoleData.h"

#include "GameMsg.h"
#include "Hero.h"
#include "GamePlayerSet.h"
#include "GameDataSetProvisional.h"
#include "FontScale.h"
#include "Nobility.h"
#include "FeatureHub.h"
#include "CharmRank.h"
#include <mbstring.h>
#include "MyShellDlg.h"
#include "MsgTaskDialog.h"
#include "../Chat/IChatInfoManager.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	_FLASH_SPEED = 300;

const int	TLK_AD_CLICK		= MENU_TALK_CLICK + 6 ;
const int	TLK_DEL_LISTITEM	= 0x9C ;
const UINT	TLK_WM_SETRGN		= WM_MY_MESSAGE + 10 ;
const int	TLK_ON_TALK_CLOSE	= 0x0A ;
const int	TLK_ON_MSGDLG_HIDE	= 0x0C ;
const int	TLK_ON_MSGDLG_STATIC	= 0x0E ;
const int	TLK_ON_TALK_LOG		= 0x25 ;
const int	TLK_ON_TALK_OTHER	= 0xB4 ;
const int	TLK_ON_INSHELP_SHOW	= 0x7D ;
const int	TLK_ON_CLICK_CHATSET	= 0x8C ;
const int	TLK_ON_MAIN_NPCEQUIP	= 0x6D ;
const int	TLK_ON_DLGEMOTION_OPEN	= 0xA9 ;
const int	TLK_ON_MAIN_EXPDOWN	= 0x73 ;
const int	TLK_ON_TALK_AD		= 0xE7 ;
const __int64	TLK_STATUS_SILENCE	= 0x800 ;
const DWORD	TLK_AD_EMONEY		= 5 ;
const int	TLK_AD_MAXLEN		= 80 ;
const int	TLK_VIP_LEVEL		= 40 ;
const int	TLK_MSG_CARDCONFIG	= 0x785 ;

class CMyShellDlg ;
extern CMyShellDlg* gpDlgShell ;
extern CFont*	g_pGameFont ;

static std::vector<const char*>	s_setChatEmotion ;
static BOOL						s_bLoadChatEmotion = false ;
static void TlkPlaySoundEvent(int nEvent)
{
	IRoleData* pRoleData = RoleDataQuery();
	IRoleData* pRoleData2 = RoleDataQuery();
	pRoleData2->PlaySound(pRoleData->GetSoundEvent(nEvent), 0, 0, 0, 0, 100);
}

CDlgTalk::CDlgTalk(CWnd* pParent )
	: CMyDialog(CDlgTalk::IDD, pParent)
{
	m_bFocusNameEdt = false;
	m_dwLastTime = 0 ;
	m_nListAmount = 0;
	m_nListIndex = 0 ;
	m_uTalkMode = G_CLICK ;
	m_uAddBtnMode = 0 ;
	m_uDelIndex = 0 ;
	m_nTargetAmount = 0 ;
	m_nCurTargetIndex = 0 ;
	m_bMouseMove = false ;
	m_bGameMsgEx = false;
	m_dwFlashTime = 0;
	m_nTextActionIndex = 0;
	m_bEnter = false;
	m_bData1E7C = false ;
	m_bTestReply = TRUE ;
	for(int i=0;i<10;i++)
	{
		m_uTargetTalkMode[i] = G_CLICK;
		strcpy(m_strTargetName[i],"");
	}
}


void CDlgTalk::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1102, m_TargetListBtn);
	DDX_Control(pDX, 1103, m_EmotionListBtn);
	DDX_Control(pDX, 1101, m_ViewEquipBtn);
	DDX_Control(pDX, 1095, m_TalkActBtn);
	DDX_Control(pDX, 1100, m_BtnVip);
	DDX_Control(pDX, 1096, m_TalkClearBtn);
	DDX_Control(pDX, 1664, m_HideGoodBox);
	DDX_Control(pDX, 1089, m_TalkDataCob);
	DDX_Control(pDX, 1093, m_TalkNameEdt);
	DDX_Control(pDX, 1094, m_TalkModeImg);
	DDX_Control(pDX, 1091, m_TalkSendBtn);
	DDX_Control(pDX, 1098, m_TalkHelpBtn);
	DDX_Control(pDX, 1092, m_TalkPkChk);
}

BEGIN_MESSAGE_MAP(CDlgTalk, CMyDialog)
	ON_BN_CLICKED(1091, OnTalkBtnSend)
	ON_BN_CLICKED(1094, OnTalkImgMode)
	ON_WM_LBUTTONDOWN()
	ON_EN_UPDATE(1093, OnUpdateTalkEdtName)
	ON_WM_MOUSEMOVE()
	ON_BN_CLICKED(1092, OnTalkChkPk)
	ON_BN_CLICKED(1095, OnTalkChkRun)
	ON_BN_CLICKED(1097, OnTalkBtnMipmap)
	ON_BN_CLICKED(1098, OnTalkBtnHelp)
	ON_BN_CLICKED(1664, OnBtnHidegoods)
	ON_BN_CLICKED(1096, OnTalkClearbtn)
	ON_BN_CLICKED(1099, OnTalkMychat)
	ON_BN_CLICKED(1101, OnTalkBtnViewequip)
	ON_BN_CLICKED(1102, OnTalkBtnTargetlist)
	ON_BN_CLICKED(1103, OnTalkBtnEmotionlist)
	ON_BN_CLICKED(1100, OnBtnVip)
	ON_EN_SETFOCUS(1089, OnSetfocusTalkEdtData)
	ON_EN_KILLFOCUS(1089, OnKillfocusTalkEdtData)
	ON_EN_CHANGE(1089, OnChangeTalkData)
END_MESSAGE_MAP()

LRESULT CDlgTalk::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_ENABLE:
		if ( wParam == false )
		{
			if ( m_MenuTalk.m_bShow )
				m_MenuTalk.EnableWindow( false ) ;
		}
		else
		{
			SetTalkDlgRgn();
			m_TalkDataCob.SetFocus () ;
		}
		break ;
	case WM_COMMAND:
		if ( wParam == 2 )
		{
			return true ;
		}
		else if ( wParam == 1 )
		{
			if (this->GetFocus()->GetSafeHwnd() == m_TalkDataCob.GetSafeHwnd())
			{
				CDlgTalk::OnTalkBtnSend ( ) ;
			}
			return true ;
		}
		break ;
	case WM_VSCROLL:
		{
			BYTE btKeyState[256] ;
			::GetKeyboardState ( btKeyState ) ;
			if ( btKeyState[VK_CONTROL] & 0x80 )
				break ;
		}
		if ( wParam == SB_LINEUP )
		{
			if ( m_nListIndex > 0 )
			{
				m_nListIndex-- ;
				char strChar[1024] ;
				m_ListBox.GetText ( m_nListIndex, strChar ) ;
				m_TalkDataCob.SetWindowText ( strChar ) ;
				return true ;
			}
		}
		else if ( wParam == SB_LINEDOWN )
		{
			if ( m_nListIndex <= m_nListAmount - 1 )
			{
				char strChar[1024] ;
				m_ListBox.GetText ( m_nListIndex, strChar ) ;

				if ( 0 == m_nListIndex )
				{
					char strTemp[1024] ;
					m_TalkDataCob.GetWindowText ( strTemp, 1024 ) ;
					if ( !strcmp ( strTemp, strChar ) )
					{
						m_nListIndex++ ;
						m_ListBox.GetText ( m_nListIndex, strChar ) ;
					}
				}

				m_TalkDataCob.SetWindowText ( strChar ) ;
				if ( m_nListIndex < m_nListAmount - 1  )
					m_nListIndex++ ;
				return true ;
			}
		}
		break ;
	case WM_MY_MESSAGE:
		if ( wParam == MENU_TALK_CLICK )
		{
			CDlgTalk::SetTalkMode ( lParam ) ;
		}
		else if (wParam == TLK_DEL_LISTITEM)
		{
			m_uDelIndex = lParam;
			CDlgTalk::DeleteTalkTarget();
		}
		break ;
	case TLK_WM_SETRGN:
		{
			CRect rectHelp, rectVip, rectOther ;
			::GetWindowRect ( m_TalkHelpBtn.m_hWnd, rectHelp ) ;
			::GetWindowRect ( m_TalkActBtn.m_hWnd, rectOther ) ;
			::GetWindowRect ( m_BtnVip.m_hWnd, rectVip ) ;
			rectHelp.right = rectOther.right ;
			CDlgTalk::ScreenToClient ( rectHelp ) ;
			CDlgTalk::ScreenToClient ( rectVip ) ;
			CRgn rgn, rgnVip ;
			rgn.CreateRectRgnIndirect ( rectHelp ) ;
			rgnVip.CreateRectRgnIndirect ( rectVip ) ;
			rgn.CombineRgn ( &rgn, &rgnVip, RGN_OR ) ;
			CDlgTalk::SetWindowRgn ( rgn, true ) ;
		}
		break ;
	case CB_GETITEMDATA:
		{
			if ( gpDlgShell )
				TlkPlaySoundEvent ( 10030 ) ;
			if ( wParam )
			{
				char strTemp[16] ;
				if (m_DlgListBox.m_bShow)
				{
					m_DlgListBox.m_ListBox.GetText ( lParam, strTemp ) ;
					m_TalkNameEdt.SetWindowText ( strTemp ) ;
					m_DlgListBox.EnableWindow(false) ;
				}
				return true ;
			}
			else
			{
				char strTemp[16] ;
				if (m_DlgListBox.m_bShow)
				{
					m_DlgListBox.m_ListBox.GetText ( lParam, strTemp ) ;
					m_TalkNameEdt.SetWindowText ( strTemp ) ;
					m_DlgListBox.EnableWindow(false) ;
				}
				return true ;
			}
		}
		break ;
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgTalk::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CDlgTalk::GetDlgRect ( rect ) ;
	CMyDialog::AddKeyDlg ( this ) ;
	m_ListBox.Create ( WS_CHILD|WS_HSCROLL, CRect ( 0, 0, 0, 0 ), this, 0 ) ;

	m_TalkDataCob.Init ( rect.left, rect.top, NULL ) ;
	m_TalkDataCob.SetLimitText ( 256 ) ;

	m_TalkNameEdt.Init ( rect.left, rect.top,false,"PublicSashName", 0x000000, 0xffffff );
	m_TalkNameEdt.SetLimitText ( 15 ) ;
	m_TalkNameEdt.SetOffset ( CPoint ( 5, 6 ) ) ;

	m_TalkModeImg.Init ( rect.left, rect.top, "ChatChannel01", 10 );
	m_TalkModeImg.SetEffectType ( 1 ) ;

	m_TalkHelpBtn.Init( rect.left, rect.top, "MainHelpBtn" );
	m_TalkPkChk.Init( rect.left, rect.top, "ChatLog" );
	m_TalkPkChk.SetEffectType ( 1 ) ;
	m_TalkActBtn.Init( rect.left, rect.top, "ChatOther");
	m_TalkActBtn.SetEffectType ( 1 ) ;

	m_TalkSendBtn.Init ( rect.left, rect.top, "ChatEnter" );
	m_TalkSendBtn.SetEffectType ( 1 ) ;
	m_TalkClearBtn.Init ( rect.left, rect.top ,"ChatClear" );
	m_TalkClearBtn.SetEffectType ( 1 ) ;
	m_HideGoodBox.Init(rect.left,rect.top,"ChatListAdd");
	m_HideGoodBox.SetEffectType ( 1 ) ;
	m_ViewEquipBtn.Init( rect.left ,rect.top, "ChatView");
	m_ViewEquipBtn.SetEffectType ( 1 ) ;
	m_TargetListBtn.Init(rect.left, rect.top, "ChatListUp");
	m_TargetListBtn.SetEffectType ( 1 ) ;
	m_EmotionListBtn.Init(rect.left,rect.top,"ChatEmote");
	m_EmotionListBtn.SetEffectType ( 1 ) ;
	m_BtnVip.Init ( rect.left, rect.top, "Vip" ) ;
	m_BtnVip.SetEffectType ( 1 ) ;

	m_MenuTalk.Register ( IDD_MENU_TALK, this->GetParent (), 0, 0 ) ;
	m_MenuTalk.SetParentWnd ( this ) ;

	m_DlgListBox.Register(IDD_DIALOG_TALKTARGET,this->GetParent(),0,0);
	m_DlgListBox.ShowWindow(SW_SHOW);
	m_DlgListBox.EnableWindow(false);
	m_DlgListBox.m_ListBox.SetParentCob(this);

	CRect prgRect ;
	m_TalkSendBtn.GetWindowRect( prgRect ) ;
	m_PrgRect[0] = CRect ( prgRect.left - rect.left,
		prgRect.top - rect.top,
		prgRect.right - rect.left,
		prgRect.bottom - rect.top + 10) ;
	m_TalkSendBtn.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 61029 ), 0xFFFFFF ) ;

	m_EmotionListBtn.GetWindowRect( prgRect ) ;
	m_PrgRect[1] = CRect ( prgRect.left - rect.left,
		prgRect.top - rect.top,
		prgRect.right - rect.left,
		prgRect.bottom - rect.top ) ;
	m_EmotionListBtn.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 10732 ), 0xFFFFFF ) ;

	m_TalkClearBtn.GetWindowRect( prgRect ) ;
	m_PrgRect[2] = CRect ( prgRect.left - rect.left,
		prgRect.top - rect.top,
		prgRect.right - rect.left,
		prgRect.bottom - rect.top ) ;
	m_TalkClearBtn.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 61030 ), 0xFFFFFF ) ;

	m_ViewEquipBtn.GetWindowRect( prgRect ) ;
	m_PrgRect[3] = CRect ( prgRect.left - rect.left,
		prgRect.top - rect.top,
		prgRect.right - rect.left,
		prgRect.bottom - rect.top ) ;
	m_ViewEquipBtn.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 10734 ), 0xFFFFFF ) ;

	m_TalkPkChk.GetWindowRect( prgRect ) ;
	m_PrgRect[4] = CRect ( prgRect.left - rect.left,
		prgRect.top - rect.top,
		prgRect.right - rect.left,
		prgRect.bottom - rect.top ) ;
	m_TalkPkChk.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 61028 ), 0xFFFFFF ) ;

	m_TalkActBtn.GetWindowRect( prgRect ) ;
	m_PrgRect[5] = CRect ( prgRect.left - rect.left,
		prgRect.top - rect.top,
		prgRect.right - rect.left,
		prgRect.bottom - rect.top ) ;
	m_TalkActBtn.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 61037 ), 0xFFFFFF ) ;

	m_HideGoodBox.GetWindowRect( prgRect ) ;
	m_PrgRect[6] = CRect ( prgRect.left - rect.left,
		prgRect.top - rect.top,
		prgRect.right - rect.left,
		prgRect.bottom - rect.top ) ;
	m_HideGoodBox.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 61036 ), 0xFFFFFF ) ;

	m_BtnVip.GetWindowRect( prgRect ) ;
	m_nBarPosX = 40 ;
	m_nBarPosY = 10 ;
	m_PrgRect[7] = CRect ( prgRect.left - rect.left,
		prgRect.top - rect.top,
		prgRect.right - rect.left,
		prgRect.bottom - rect.top ) ;
	sscanf ( GameDataSetQuery()->GetStr ( 127907 ), "%d %d", &m_nBarPosX, &m_nBarPosY ) ;

	CDlgTalk::PostMessage ( TLK_WM_SETRGN ) ;

	m_strBg = "ChatBar" ;
	return TRUE;
}

void CDlgTalk::UpdateVipBtn()
{
	if ( g_objHero.GetLev () < ( DWORD )TLK_VIP_LEVEL
			&& strcmp ( GameDataSetQuery()->GetVersionInfo (), "English" ) == 0 )
		m_BtnVip.EnableWindow ( false ) ;
	else
		m_BtnVip.EnableWindow ( true ) ;
}

BOOL CDlgTalk::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
													   m_strBg.c_str (),
													   EXIGENCE_IMMEDIATE ) ;
		if ( pShowAni == NULL )
			return false ;
		pShowAni->Show( 0, m_Pnt.x + m_nBarPosX, m_Pnt.y + m_nBarPosY );
		pShowAni->Show( 1, m_Pnt.x + m_nBarPosX + 0x200, m_Pnt.y + m_nBarPosY );
		m_TalkNameEdt.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_HideGoodBox.Show(m_Pnt.x, m_Pnt.y);
		m_TalkModeImg.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_TalkPkChk.Show( m_Pnt.x,m_Pnt.y);
		m_TalkActBtn.Show( m_Pnt.x,m_Pnt.y);
		m_TalkHelpBtn.Show( m_Pnt.x,m_Pnt.y - 8);
		CDlgTalk::ShowHelpFlash () ;
		m_TalkDataCob.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_TalkSendBtn.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_TalkClearBtn.Show( m_Pnt.x, m_Pnt.y);
		m_ViewEquipBtn.Show(m_Pnt.x, m_Pnt.y);
		m_TargetListBtn.Show(m_Pnt.x, m_Pnt.y);
		m_EmotionListBtn.Show(m_Pnt.x, m_Pnt.y);
		m_MenuTalk.Show () ;
		CheckTalkTargetRect ();
		m_DlgListBox.Show();
		if ( m_BtnVip.IsWindowEnabled () )
			m_BtnVip.Show ( m_Pnt.x, m_Pnt.y ) ;

		if ( m_uTalkMode == TLK_AD_CLICK )
		{
			POINT pt ;
			::GetCursorPos ( &pt ) ;
			RECT rectMode ;
			::GetWindowRect ( m_TalkModeImg.m_hWnd, &rectMode ) ;
			if ( ::PtInRect ( &rectMode, pt ) )
			{
				CMySize sizeFont ;
				CMyBitmap::GetFontSize ( sizeFont ) ;
				const char* pszTip = GameDataSetQuery()->GetStr ( 127072 ) ;
				int nPosX = m_Pnt.x + 20 ;
				int nPosY = m_Pnt.y - 20 ;
				IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE ) ;
				if ( pAni )
				{
					CMyBitmap* pBmp = pAni->GetFrame ( 0 ) ;
					if ( pBmp )
					{
						int nHeight = pBmp->GetHeight () ;
						int nWidth = pBmp->GetWidth () ;
						CRect rcSrc ( 0, 0, nWidth, nHeight ) ;
						pAni->ShowEx ( 0, nPosX - 2, nPosY - 2, &rcSrc, strlen ( pszTip ) * sizeFont.iWidth + 5, sizeFont.iHeight + 5 ) ;
					}
				}
				CMyBitmap::ShowString ( nPosX, nPosY, 0xffffffff, pszTip ) ;
			}
		}
	}
	return true ;
}

void CDlgTalk::ShowHelpFlash()
{
	static int s_nLastFrame = 0 ;
	if (g_objHero.IsFlyHelpShow())
	{
		IAni* HelpFlash = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
												   "MainHelpBtn",
												   EXIGENCE_IMMEDIATE ) ;
		if (0 == m_dwFlashTime)
		{
			m_dwFlashTime = ::TimeGet();
		}
		if ( HelpFlash != NULL )
		{
			int nFrame = (::TimeGet() - m_dwFlashTime)/_FLASH_SPEED;
			nFrame = nFrame%2;
			HelpFlash->Show(nFrame,m_Pnt.x + m_TalkHelpBtn.m_IntPnt.x -1,
				m_Pnt.y + m_TalkHelpBtn.m_IntPnt.y -9);
			if ( s_nLastFrame != nFrame )
			{
				if ( nFrame == 1 && gpDlgShell )
					TlkPlaySoundEvent ( 10031 ) ;
				s_nLastFrame = nFrame ;
			}
		}
	}
	else
	{
		if (m_dwFlashTime != 0)
			m_dwFlashTime = 0;
	}
}

void CDlgTalk::CheckTalkTargetRect ()
{
	if (m_DlgListBox.m_bShow)
	{
		CRect rect;
		m_DlgListBox.GetDlgRect (rect);
		rect.bottom = rect.bottom + 100;
		CPoint pointMouse;
		GetCursorPos(&pointMouse);

		if(!rect.PtInRect (pointMouse) )
		m_DlgListBox.EnableWindow (false);
	}
}

bool IsChatEmotionLocked ( const char* pszText )
{
	if ( !s_bLoadChatEmotion )
	{
		s_bLoadChatEmotion = true ;
		for ( int i = 0 ; i < RoleDataQuery()->GetDynaRankAmount () ; i++ )
		{
			DynaRankInfo* pInfo = RoleDataQuery()->GetDynaRankInfoByIndex ( i ) ;
			if ( pInfo == NULL )
				continue ;
			if ( strncmp ( pInfo->setStr[4].c_str (), "chat", 4 ) == 0 )
				s_setChatEmotion.push_back ( pInfo->setStr[4].c_str () + 4 ) ;
		}
	}
	bool bLocked = false ;
	int nPos = 0 ;
	while ( true )
	{
		const char* pFind = strchr ( &pszText[nPos], '#' ) ;
		if ( pFind == NULL )
			break ;
		nPos = pFind - pszText + 1 ;
		if ( ( UINT )nPos > strlen ( pszText ) - 2 )
			continue ;
		if ( pszText[nPos + 1] < '0' || pszText[nPos + 1] > '9' )
			continue ;
		if ( pszText[nPos] < '0' || pszText[nPos] > '9' )
			continue ;
		for ( UINT i = 0 ; i < s_setChatEmotion.size () ; i++ )
		{
			if ( strncmp ( &pszText[nPos], s_setChatEmotion[i], 2 ) == 0 )
			{
				bLocked = true ;
				return bLocked ;
			}
		}
	}
	return bLocked ;
}

int MarkChatWords ( const char* pszText, char* pszBuf, int nBufSize )
{
	int nLen = strlen ( pszText ) ;
	strncpy ( pszBuf, pszText, nBufSize ) ;
	pszBuf[nLen < nBufSize ? nLen : nBufSize] = 0 ;
	if ( nLen >= nBufSize )
		return 0 ;
	if ( nLen + 3 > nBufSize )
		return 0 ;

	CCharmRank* pRank = g_objHero.GetCharmRank () ;
	if ( pRank == NULL || !pRank->IsInRank () )
	{
		if ( IsChatEmotionLocked ( pszText ) )
		{
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 129011 ) ) ;
			return -1 ;
		}
		return 0 ;
	}
	DynaRankInfo* pInfo = RoleDataQuery()->GetDynaRankInfo ( pRank->GetDynaRank (), 4 ) ;
	if ( pInfo == NULL )
		return 0 ;

	char szPrefix[64] = "" ;
	strcpy ( szPrefix, pInfo->setStr[4].c_str () + 4 ) ;
	sprintf ( szPrefix, "#%d", atoi ( szPrefix ) ) ;
	int nPrefix = strlen ( szPrefix ) ;
	char szTemp[1024] = "" ;
	if ( nLen < nPrefix || strncmp ( pszText, szPrefix, nPrefix ) != 0 )
		strcpy ( szTemp, szPrefix ) ;
	strcat ( szTemp, pszText ) ;
	memset ( pszBuf, 0, nBufSize ) ;
	if ( nLen >= nPrefix && strncmp ( pszText + nLen - nPrefix, szPrefix, nPrefix ) == 0 )
		strncpy ( pszBuf, szTemp, nBufSize ) ;
	else
	{
		strcat ( szTemp, szPrefix ) ;
		strncpy ( pszBuf, szTemp, nBufSize ) ;
	}
	if ( strlen ( pszBuf ) < ( UINT )nBufSize )
		pszBuf[strlen ( pszBuf )] = 0 ;
	else
		pszBuf[nBufSize] = 0 ;
	return 1 ;
}

int CopyChatWords ( const char* pszText, char* pszBuf, int nBufSize )
{
	int nLen = strlen ( pszText ) ;
	strncpy ( pszBuf, pszText, nBufSize ) ;
	pszBuf[nLen < nBufSize ? nLen : nBufSize] = 0 ;
	if ( nLen + 6 > nBufSize )
		return 0 ;
	OBJID idItem = 0 ;
	return g_objHero.CopyTalkWords ( pszText, pszBuf, NULL, nBufSize, idItem ) ;
}

void CDlgTalk::OnTalkBtnSend()
{
	if ( m_uTalkMode == G_CLICK && g_objHero.TestStatus ( TLK_STATUS_SILENCE ) )
	{
		g_objGameMsg.AddMsg ( _TXTATR_NORMAL, GameDataSetQuery()->GetStr ( 127000 ) ) ;
		return ;
	}

	if (!m_bEnter)
	{
		m_TalkDataCob.SetFocus();
		return;
	}

	if ( m_uTalkMode == TLK_AD_CLICK )
	{
		if ( g_objHero.GetEmoney () < TLK_AD_EMONEY )
		{
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 127043 ) ) ;
			return ;
		}
		if ( m_TalkDataCob.GetWindowTextLength () == 0 )
		{
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 127044 ) ) ;
			return ;
		}
		if ( m_TalkDataCob.GetWindowTextLength () > TLK_AD_MAXLEN )
		{
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 127045 ) ) ;
			return ;
		}
	}

	struct
	{
		char szCmd[256] ;
		char Char[256] ;
		int nTail[4] ;
	} buf ;
	memset ( buf.nTail, 0, sizeof ( buf.nTail ) ) ;
	char (&Char)[256] = buf.Char ;
	strcpy ( Char, "" ) ;
	memset(Char, 0L, sizeof(Char));

	char StrEmotion[16] = "";
	memset(StrEmotion, 0L, sizeof(StrEmotion));
	if (m_nTextActionIndex>0)
		sprintf(StrEmotion,"%d",m_nTextActionIndex);

	m_TalkDataCob.GetWindowText (Char, 256) ;
	if ( Char[0] != NULL  && m_bShow )
	{
		m_TalkDataCob.SetWindowText ( NULL ) ;
		m_TalkDataCob.SetFocus () ;

		m_bTestReply = TRUE ;
		if (Char[0] == '/')
		{
			char (&szCmd)[256] = buf.szCmd ;
			strcpy ( szCmd, "" ) ;
			memset ( szCmd + 1, 0, sizeof ( szCmd ) - 1 ) ;
			if (!sscanf(Char+1, "%s", szCmd))
				return;

			if (0 == _stricmp(szCmd, "ResetGui"))
			{
				int nParentID, nID ;
				if (3 == sscanf(Char+1, "%s %d %d", szCmd, &nParentID, &nID))
					g_objFontScale.Reload ( nParentID, nID ) ;
				else
					g_objFontScale.Reload ( 0, 0 ) ;
				strcat ( Char, " Complete" ) ;
				g_objGameMsg.AddMsg ( Char + 1 ) ;
				return ;
			}
			if (0 == _stricmp(szCmd, "AutoTest"))
			{
				CString strName ( g_objHero.GetName () ) ;
				strName.Delete ( 0, strName.GetLength () - 4 ) ;
				if ( 0 == _mbsicmp ( ( const unsigned char* )( LPCTSTR )strName, ( const unsigned char* )"[pm]" ) )
				{
					int nTest = 0 ;
					sscanf ( Char+1, "%s %d", szCmd, &nTest ) ;
					NobilityQuery ()->SetDataD8 ( nTest != 0 ) ;
					return ;
				}
			}
			if (0 == _stricmp(szCmd, "EnableFocus"))
			{
				g_objFontScale.m_bEnableFocus = true ;
				return ;
			}
			if (0 == _stricmp(szCmd, "DisableFocus"))
			{
				g_objFontScale.m_bEnableFocus = false ;
				return ;
			}
			if (0 == _stricmp(szCmd, "DumpMem"))
			{
				( ( CMyShellApp* )AfxGetApp () )->DumpMemory () ;
				return ;
			}
			if (0 == _stricmp(szCmd, "DisplayTitle"))
			{
				g_objFontScale.m_bEnableFocus = true ;
				g_objFontScale.m_bDisplayTitle = true ;
				return ;
			}
			if (0 == _stricmp(szCmd, "UnDisplayTitle"))
			{
				g_objFontScale.m_bEnableFocus = false ;
				g_objFontScale.m_bDisplayTitle = false ;
				return ;
			}
			if (0 == _stricmp(szCmd, "CardConfig"))
			{
				int nData0 = 0, nData1 = 0, nData2 = 0, nData3 = 0, nData4 = 0 ;
				int nPart1 = 0, nPart2 = 0 ;
				if (6 == sscanf(Char+1, "%s %d %d %d %d %d", szCmd, &nData0, &nData1, &nData2, &nData3, &nData4))
				{
					FeatureHubQuery ()->SetData314 ( nData0, nData1, nData2, nData3, nData4 ) ;
					::PostCmd ( TLK_MSG_CARDCONFIG, 0 ) ;
				}
				else if (4 == sscanf(Char+1, "%s %d %d %d", szCmd, &nData0, &nPart1, &nPart2))
				{
					FeatureHubQuery ()->SetData314Part ( nData0, nPart1, nPart2 ) ;
					::PostCmd ( TLK_MSG_CARDCONFIG, 1 ) ;
				}
			}
			if (0 == _stricmp(szCmd, "AddCard"))
			{
				int nCard = 0 ;
				if (2 == sscanf(Char+1, "%s %d", szCmd, &nCard))
					::PostMessage466 ( nCard, 0 ) ;
				else
					::PostMessage466 ( 1, 0 ) ;
			}
			if (0 == _stricmp(szCmd, "Alternating"))
				gpDlgShell->NextDayNightMode () ;
			if (0 == _stricmp(szCmd, "AddPass"))
			{
				DWORD dwAdd = 0 ;
				if (2 == sscanf(Char+1, "%s %u", szCmd, &dwAdd))
					gpDlgShell->m_dwDayOffset += dwAdd ;
			}
			if (0 == _stricmp(szCmd, "VtDebug"))
			{
				CString strName ( g_objHero.GetName () ) ;
				strName.Delete ( 0, strName.GetLength () - 4 ) ;
				if ( 0 == _mbsicmp ( ( const unsigned char* )( LPCTSTR )strName, ( const unsigned char* )"[pm]" ) )
					FeatureHubQuery ()->SetData4B0 ( FeatureHubQuery ()->GetData4B0 () == 0 ) ;
			}
			if (0 == _stricmp(szCmd, "TestCmd"))
			{
				DWORD dwCmd = 0 ;
				if (2 == sscanf(Char+1, "%s %u", szCmd, &dwCmd))
				{
					CMsgTaskDialog msg ;
					if ( msg.Create ( 0, ( char* )"", dwCmd, MSGDIALOG_TASKID ) )
						msg.Send () ;
					return ;
				}
			}
		}

		char strName[32]="" ;
		m_TalkNameEdt.GetWindowText ( strName, 32 ) ;

		int nNameLen = strlen ( strName ) ;
		while ( nNameLen > 0 )
		{
			char cBlank = ' ' ;
			if ( _strnicmp ( &cBlank, &strName[nNameLen - 1], 1 ) != 0 )
				break ;
			strName[nNameLen - 1] = 0 ;
			nNameLen-- ;
		}

		if (strcmp(strName,g_objHero.GetName()) == 0)
		{
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(10690));
			return;
		}

		if ( strName )
		{
			if ( m_strTalkName != strName )
			{
				m_strTalkName = strName ;
				g_objHero.AddChatFriend ( strName, false ) ;
			}
		}

		if (::TimeGet()-m_dwLastTime <= 1000/_MAX_WORDS_PS)
		{
			g_objGameMsg.AddMsg( ( char* )GameDataSetQuery()->GetStr ( 10044 ) ) ;
			return;
		}

		CCharmRank* pRank = g_objHero.GetCharmRank () ;
		if ( pRank != NULL && pRank->IsInRank () )
		{
			if ( m_TalkDataCob.GetWindowTextLength () > 250 )
			{
				g_objGameMsg.AddMsg ( _TXTATR_NORMAL, GameDataSetQuery()->GetStr ( 129010 ) ) ;
				return ;
			}
			char (&szTemp)[256] = buf.szCmd ;
			strcpy ( szTemp, "" ) ;
			memset ( szTemp + 1, 0, sizeof ( szTemp ) - 1 ) ;
			MarkChatWords ( Char, szTemp, 256 ) ;
			size_t nCopy = strlen ( buf.szCmd ) + 1 ;
			char* pDst = buf.Char ;
			const char* pSrc = buf.szCmd ;
			for ( size_t n = 0 ; n < nCopy ; n++ )
				pDst[n] = pSrc[n] ;
		}
		else
		{
			if ( IsChatEmotionLocked ( Char ) )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 129011 ) ) ;
				return ;
			}
		}

		m_dwLastTime	=::TimeGet();

		if ( strchr ( Char, '\n' ) )
		{
			char* pFeed ;
			while ( ( pFeed = strchr ( Char, '\n' ) ) != NULL )
				_strnset ( &Char[pFeed - Char], ' ', 1 ) ;
		}

		if ( ( m_uTalkMode == S_CLICK || m_uTalkMode == B_CLICK ) && strlen ( strName ) != 0 )
		{
			ChaterInfoMgrQuery ()->TalkTo ( strName, Char, m_uTalkMode != S_CLICK ) ;
		}

		DWORD dwColor;
		switch ( m_uTalkMode )
		{
		case G_CLICK:
			if ( strlen ( strName ) != 0 && g_objPlayerSet.GetPlayer ( strName ) == NULL )
				g_objGameMsg.AddMsg ( _TXTATR_NORMAL, GameDataSetQuery()->GetStr ( 129000 ), strName ) ;
			g_objGameMsg.GetChannelColor(_TXTATR_TALK,dwColor);

			if ( m_TalkNameEdt.GetWindowTextLength () > 0 )
			{
				g_objHero.Talk(	strName,
								Char,
								StrEmotion,
								dwColor,
								_TXTATR_TALK);
			}
			else
				g_objHero.Talk(	( CPlayer* )NULL,
								Char,
								NULL,
								dwColor,
								_TXTATR_TALK);
			break ;
		case S_CLICK:
			{
				if ( strName )
					g_objHero.Talk(	strName,
									Char,
									StrEmotion,
									0xffffff,
									_TXTATR_PRIVATE);
			}
			break ;
		case D_CLICK:
			if ( m_TalkNameEdt.GetWindowTextLength () > 0 )
			{
				g_objHero.Talk(	strName,
								Char,
								StrEmotion,
								0xffffff,
								_TXTATR_FRIEND);
			}
			else
			{
				g_objHero.Talk(	( CPlayer* )NULL,
								Char,
								NULL,
								0xffffff,
								_TXTATR_FRIEND);
			}
			break ;
		case B_CLICK:
			{
				if (strName && strlen(strName)>0)
				g_objHero.Talk(	strName,
							Char,
							StrEmotion,
							0xffffff,
							_TXTATR_TEAM);
				else
					g_objHero.Talk(	( CPlayer* )NULL,
					Char,
					NULL,
					0xffffff,
					_TXTATR_TEAM);
			}
			break ;
		case H_CLICK:
			{
				if (strName && strlen(strName)>0 )
					g_objHero.Talk(	strName,
									Char,
									StrEmotion,
									0xffffff,
									_TXTATR_SYNDICATE);
				else
					g_objHero.Talk(	( CPlayer* )NULL,
					Char,
					NULL,
					0xffffff,
					_TXTATR_SYNDICATE);
			}
			break ;
		case TLK_AD_CLICK:
			g_objHero.StripTalkMark ( Char, 256 ) ;
			TrimRight ( Char ) ;
			m_strAdMsg = Char ;
			CDlgTalk::GetParent()->PostMessage ( WM_MY_MESSAGE, TLK_ON_TALK_AD ) ;
			break ;
		case GM_CLICK:
			if ( m_TalkNameEdt.GetWindowTextLength () > 0 )
				g_objHero.Talk(	strName,
								Char,
								StrEmotion,
								0xffffff,
								_TXTATR_NORMAL + 6);
			else
				g_objHero.Talk(	( CPlayer* )NULL,
								Char,
								NULL,
								0xffffff,
								_TXTATR_NORMAL + 6);
			break ;
		}
		CDlgTalk::SetTalkTargetList () ;

		for ( int i = 0; i < m_nListAmount; i++ )
		{
			char tempChar[1024];
			m_ListBox.GetText ( i, tempChar ) ;
			if ( strcmp ( tempChar, Char ) == 0 )
			{
				m_ListBox.DeleteString ( i ) ;
				m_ListBox.InsertString ( 0, Char ) ;
				m_nListIndex = 0 ;
				return ;
			}
		}
		m_ListBox.InsertString ( 0, Char ) ;
		m_nListIndex = 0 ;
		m_nListAmount++ ;
		if ( m_nListAmount > 20 )
		{
			m_nListAmount-- ;
			m_ListBox.DeleteString ( 20 ) ;
		}
	}
	else
		CDlgTalk::GetParent ()->PostMessage ( WM_MY_MESSAGE, TLK_ON_TALK_CLOSE ) ;

	PostMessage(WM_KEYUP, VK_ESCAPE);
}

void CDlgTalk::OnTalkImgMode()
{
	if ( !m_MenuTalk.m_bShow )
	{
		m_MenuTalk.EnableWindow() ;
	}
	else
	{
		m_MenuTalk.EnableWindow( false ) ;
	}
}

void CDlgTalk::SetTalkName(const char* pszName, UINT uTalkMode)
{
	if ( strcmp ( pszName, "" ) != 0 )
	{
		if ( strcmp ( pszName, g_objHero.GetName () ) != 0 )
		{
			m_TalkNameEdt.SetWindowText ( pszName ) ;
			if ( m_uTalkMode > ( UINT )MENU_TALK_CLICK )
				CDlgTalk::SetTalkMode ( uTalkMode ) ;
		}
	}
}

void CDlgTalk::SetTalkTarget(CPlayer *pTalkTarget)
{
	m_TalkPlayerID = pTalkTarget->GetID() ;
	if ( pTalkTarget->GetName() )
	{
		m_TalkNameEdt.SetWindowText ( pTalkTarget->GetName () ) ;
	}
}

void CDlgTalk::OnLButtonDown(UINT nFlags, CPoint point)
{
	if ( m_PrgRect[0].PtInRect( point ) == TRUE)
	{
		CDlgTalk::GetParent()->PostMessage( WM_MY_MESSAGE, TLK_ON_MAIN_EXPDOWN ) ;
	}
	else
		CDlgTalk::GetParent ()->PostMessage ( WM_MY_MESSAGE, TLK_ON_TALK_CLOSE ) ;

	CWnd::OnLButtonDown(nFlags, point);
}

void CDlgTalk::OnUpdateTalkEdtName()
{
}

int CDlgTalk::GetTalkChannel()
{
	switch ( m_uTalkMode )
	{
	case S_CLICK:
		return _TXTATR_PRIVATE ;
	case D_CLICK:
		return _TXTATR_FRIEND ;
	case B_CLICK:
		return _TXTATR_TEAM ;
	case H_CLICK:
		return _TXTATR_SYNDICATE ;
	case TLK_AD_CLICK:
		return _TXTATR_NORMAL + 17 ;
	case GM_CLICK:
		return _TXTATR_NORMAL + 6 ;
	default:
		return _TXTATR_TALK ;
	}
}

void CDlgTalk::SetTalkMode( UINT uTalkMode )
{
	m_uTalkMode = uTalkMode ;
	switch ( m_uTalkMode )
	{
	case G_CLICK:
		m_TalkModeImg.ChangeImage( "ChatChannel01" ) ;
		break ;
	case S_CLICK:
		m_TalkModeImg.ChangeImage( "ChatChannel02" ) ;
		break ;
	case D_CLICK:
		m_TalkModeImg.ChangeImage( "ChatChannel04" ) ;
		break ;
	case B_CLICK:
		m_TalkModeImg.ChangeImage( "ChatChannel03" ) ;
		break ;
	case H_CLICK:
		m_TalkModeImg.ChangeImage( "ChatChannel05" ) ;
		break ;
	case TLK_AD_CLICK:
		m_TalkModeImg.ChangeImage( "ad_channel" ) ;
		m_TalkDataCob.SetWindowText ( GameDataSetQuery()->GetStr ( 127046 ) ) ;
		m_TalkDataCob.SetSel ( 0, -1 ) ;
		m_TalkDataCob.SetClearOnInput ( 1 ) ;
		break ;
	case GM_CLICK:
		m_TalkModeImg.ChangeImage( "ChatChannel09" ) ;
		break ;
	}
}

void CDlgTalk::DeleteTalkTarget()
{
	m_DlgListBox.m_ListBox.DeleteString ( m_uDelIndex ) ;
	m_nTargetAmount = m_DlgListBox.m_ListBox.GetCount();
	m_TalkNameEdt.SetWindowText ( NULL ) ;
	m_TalkNameEdt.SetFocus () ;
	if (m_DlgListBox.m_bShow)
	{
		CRect rect ;
		m_DlgListBox.GetDlgRect ( rect ) ;

		int nHeight = m_DlgListBox.m_ListBox.GetCount() * (CMyBitmap::GetFontSize () + 4);
		m_DlgListBox.MoveWindow(167,CMyBitmap::GetScreenHeight () - 79 - nHeight,rect.Width(),nHeight,false);
		m_DlgListBox.EnableWindow(true);
	}
}

void CDlgTalk::SetTalkTargetList()
{
	char strName[16] ;
	m_TalkNameEdt.GetWindowText ( strName, 16 ) ;
	if ( strName && strlen(strName) > 0 )
	{
		int i;
		for ( i = 0; i < 10; i++ )
		{
			if ( m_uTargetTalkMode[i] == 0 || strlen(m_strTargetName[i])<=0)
				break ;
			else if (strcmp ( strName, m_strTargetName[i] ) == 0 )
			{
				m_uTargetTalkMode[i] = m_uTalkMode ;
				return ;
			}
		}

		if ( i == 10 )
		{
			for ( int i = 0; i < 9; i++ )
			{
				m_uTargetTalkMode[i] = m_uTargetTalkMode[i + 1] ;
				strcpy ( m_strTargetName[i], m_strTargetName[i + 1] ) ;
			}
			m_uTargetTalkMode[9] = m_uTalkMode ;
			strcpy ( m_strTargetName[9], strName ) ;

			m_DlgListBox.m_ListBox.DeleteString(0);
			m_DlgListBox.m_ListBox.AddString(strName);

			m_nTargetAmount = 10 ;
		}
		else
		{
			m_uTargetTalkMode[i] = m_uTalkMode ;
			strcpy ( m_strTargetName[i], strName ) ;
			m_nTargetAmount = i + 1 ;

			m_DlgListBox.m_ListBox.AddString(strName);
		}
	}
	if(m_DlgListBox.m_bShow)
	{
		CRect rect ;
		m_DlgListBox.GetDlgRect ( rect ) ;

		int nHeight = m_DlgListBox.m_ListBox.GetCount() * (CMyBitmap::GetFontSize () + 4);
		m_DlgListBox.MoveWindow(167,CMyBitmap::GetScreenHeight () - 79 - nHeight,rect.Width(),nHeight,false);
		m_DlgListBox.EnableWindow(true);
	}
}

void CDlgTalk::CycleTalkTarget( int nDir )
{
	if ( nDir == SB_LEFT )
	{
		if ( m_nTargetAmount > 0 )
		{
			if ( m_nCurTargetIndex == 0 )
				m_nCurTargetIndex = m_nTargetAmount - 1;
			else
				m_nCurTargetIndex-- ;
			m_nCurTargetIndex %= 10 ;

			CDlgTalk::SetTalkMode ( m_uTargetTalkMode[m_nCurTargetIndex] ) ;
			if ( m_strTargetName[m_nCurTargetIndex][0] != NULL )
				m_TalkNameEdt.SetWindowText ( m_strTargetName[m_nCurTargetIndex] ) ;
			else
				m_TalkNameEdt.SetWindowText ( NULL ) ;
		}
	}
	else if ( nDir == SB_RIGHT )
	{
		if ( m_nTargetAmount > 0 )
		{
			if ( m_nCurTargetIndex == m_nTargetAmount - 1)
				m_nCurTargetIndex = 0 ;
			else
				m_nCurTargetIndex++ ;
			m_nCurTargetIndex %= 10 ;

			CDlgTalk::SetTalkMode ( m_uTargetTalkMode[m_nCurTargetIndex] ) ;
			if ( m_strTargetName[m_nCurTargetIndex][0] != NULL )
				m_TalkNameEdt.SetWindowText ( m_strTargetName[m_nCurTargetIndex] ) ;
			else
				m_TalkNameEdt.SetWindowText ( NULL ) ;
		}
	}
}

void CDlgTalk::CycleTalkChannel(int nDir)
{
	if ( nDir == SB_TOP )
	{
		if ( m_uTalkMode <= ( UINT )G_CLICK )
			CDlgTalk::SetTalkMode ( H_CLICK ) ;
		else
			CDlgTalk::SetTalkMode ( m_uTalkMode - 1 ) ;
	}
	else if ( nDir == SB_BOTTOM )
	{
		if ( m_uTalkMode >= ( UINT )H_CLICK )
			CDlgTalk::SetTalkMode ( G_CLICK ) ;
		else
			CDlgTalk::SetTalkMode ( m_uTalkMode + 1 ) ;
	}
}

void CDlgTalk::OnMouseMove(UINT nFlags, CPoint point)
{
	CMyDialog::OnMouseMove(nFlags, point);
}


void CDlgTalk::OnTalkChkPk()
{
	CDlgTalk::GetParent()->PostMessage ( WM_MY_MESSAGE, TLK_ON_TALK_LOG ) ;
}

void CDlgTalk::OnTalkChkRun()
{
	CDlgTalk::GetParent()->PostMessage ( WM_MY_MESSAGE, TLK_ON_TALK_OTHER ) ;
}

void CDlgTalk::OnTalkBtnMipmap()
{
}

void CDlgTalk::OnTalkBtnHelp()
{
	CDlgTalk::GetParent()->PostMessage(WM_MY_MESSAGE,TLK_ON_INSHELP_SHOW);
}



void CDlgTalk::OnBtnHidegoods()
{
	CDlgTalk::SetTalkTargetList () ;
}

void CDlgTalk::SetTalkDlgRgn()
{
}

void CDlgTalk::OnTalkClearbtn()
{
	g_objGameMsg.ClearMsg( true );
}

bool CDlgTalk::GetIsGameMsgEx()
{
	return m_bGameMsgEx;
}

void CDlgTalk::OnTalkMychat()
{
	m_bGameMsgEx = !m_bGameMsgEx;
	CDlgTalk::GetParent()->PostMessage(WM_MY_MESSAGE, TLK_ON_CLICK_CHATSET);
}

void CDlgTalk::OnTalkBtnViewequip()
{
	CDlgTalk::GetParent()->PostMessage(WM_MY_MESSAGE, TLK_ON_MAIN_NPCEQUIP ,1);
}

void CDlgTalk::OnTalkBtnTargetlist()
{
	if (!m_DlgListBox.m_bShow)
	{
		CRect rect ;
		m_DlgListBox.GetDlgRect ( rect ) ;

		int nHeight = m_DlgListBox.m_ListBox.GetCount() * (CMyBitmap::GetFontSize () + 4);
		m_DlgListBox.MoveWindow(104,CMyBitmap::GetScreenHeight () - 89 - nHeight,rect.Width(),nHeight,false);
		m_DlgListBox.EnableWindow(true);
	}
	else
		m_DlgListBox.EnableWindow(false);
}

void CDlgTalk::OnTalkBtnEmotionlist()
{
	CDlgTalk::GetParent()->PostMessage (WM_MY_MESSAGE,TLK_ON_DLGEMOTION_OPEN);
}

void CDlgTalk::InsertEmotion(int nEmotion)
{
	if (nEmotion >= 0 && nEmotion < RoleDataQuery()->GetEmotionAmount ())
	{
		char Char[256 + 16]="";
		char szEmotion[16]="";
		m_TalkDataCob.GetWindowText (Char, 256) ;
		if (nEmotion < 10)
		{
			sprintf(szEmotion,"#0%d",nEmotion);
		}
		else
			sprintf(szEmotion,"#%d",nEmotion);
		strcat(Char,szEmotion);
		m_TalkDataCob.SetWindowText (Char);
		m_TalkDataCob.SetFocus();
		m_TalkDataCob.GetWindowText (Char, 256) ;
		m_TalkDataCob.SetSel((int)strlen(Char), (int)strlen(Char));
	}
}



BOOL CDlgTalk::PreTranslateMessage(MSG* pMsg)
{
	if (WM_KEYUP == pMsg->message)
	{
		BYTE btKeyState[256] ;
		::GetKeyboardState ( btKeyState ) ;
		if (VK_ESCAPE == pMsg->wParam)
		{
			CDlgTalk::GetParentOwner()->SetFocus();
		}
		else if ( VK_LEFT == pMsg->wParam && ( btKeyState[VK_CONTROL] & 0x80 ) )
		{
			CDlgTalk::CycleTalkTarget ( SB_LEFT ) ;
		}
		else if ( VK_RIGHT == pMsg->wParam && ( btKeyState[VK_CONTROL] & 0x80 ) )
		{
			CDlgTalk::CycleTalkTarget ( SB_RIGHT ) ;
		}
		else if ( VK_UP == pMsg->wParam && ( btKeyState[VK_CONTROL] & 0x80 ) )
		{
			CDlgTalk::CycleTalkChannel ( SB_TOP ) ;
		}
		else if ( VK_DOWN == pMsg->wParam && ( btKeyState[VK_CONTROL] & 0x80 ) )
		{
			CDlgTalk::CycleTalkChannel ( SB_BOTTOM ) ;
		}
	}

	return CMyDialog::PreTranslateMessage(pMsg);
}

void CDlgTalk::OnSetfocusTalkEdtData()
{
	m_bEnter = true;
}

void CDlgTalk::OnChangeTalkData()
{
	static BOOL s_bFound = FALSE ;
	CString strText ;
	m_TalkDataCob.GetWindowText ( strText ) ;
	strText.MakeUpper () ;
	if ( !s_bFound )
	{
		if ( !m_bTestReply )
			return ;
		if ( strText.Find ( GameDataSetQuery()->GetStr ( 170001 ) ) >= 0
			|| strText.Find ( GameDataSetQuery()->GetStr ( 170002 ) ) >= 0
			|| strText.Find ( GameDataSetQuery()->GetStr ( 170003 ) ) >= 0 )
			s_bFound = TRUE ;
		return ;
	}
	::PostCmd ( 3001, 0 ) ;
	m_bTestReply = FALSE ;
	s_bFound = FALSE ;
}

void CDlgTalk::OnKillfocusTalkEdtData()
{
	if (GetFocus()->GetSafeHwnd() != m_TalkSendBtn.GetSafeHwnd())
	{
		m_bEnter = false;
	}
}

void CDlgTalk::OnBtnVip()
{
	::PostCmd ( CMD_NORMAL + 101, 1 ) ;
}

void CDlgTalk::AfterCreate()
{
	::SendMessage ( m_TalkDataCob.m_hWnd, WM_SETFONT, ( WPARAM )( g_pGameFont ? g_pGameFont->m_hObject : NULL ), TRUE ) ;
	::SendMessage ( m_TalkNameEdt.m_hWnd, WM_SETFONT, ( WPARAM )( g_pGameFont ? g_pGameFont->m_hObject : NULL ), TRUE ) ;
}

BOOL CDlgTalk::IsCaptureKey()
{
	if ( m_bShow )
	{
		if ( CWnd::GetFocus () == &m_TalkDataCob || CWnd::GetFocus () == &m_TalkNameEdt )
			return true ;
	}
	return false ;
}
