#include "stdafx.h"
#include "MyShell.h"
#include "MenuTalk.h"

#include "Hero.h"
#include "3DRoleData.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CMenuTalk::CMenuTalk(CWnd* pParent )
	: CMyDialog(CMenuTalk::IDD, pParent)
{
	m_ParentWnd = NULL ;
}


void CMenuTalk::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1187, m_TalkBtnGM ) ;
	DDX_Control(pDX, IDC_TALK_BTN_G, m_TalkBtnG ) ;
	DDX_Control(pDX, IDC_TALK_BTN_S, m_TalkBtnS ) ;
	DDX_Control(pDX, IDC_TALK_BTN_D, m_TalkBtnD ) ;
	DDX_Control(pDX, 1185, m_TalkBtnB ) ;
	DDX_Control(pDX, 1186, m_TalkBtnH ) ;
	DDX_Control(pDX, IDC_TALK_BTN_W, m_TalkBtnW ) ;
}


BEGIN_MESSAGE_MAP(CMenuTalk, CMyDialog)
	ON_BN_CLICKED(IDC_TALK_BTN_G, OnTalkBtnG)
	ON_BN_CLICKED(IDC_TALK_BTN_S, OnTalkBtnS)
	ON_BN_CLICKED(IDC_TALK_BTN_D, OnTalkBtnD)
	ON_BN_CLICKED(1185, OnTalkBtnB)
	ON_BN_CLICKED(1186, OnTalkBtnH)
	ON_BN_CLICKED(IDC_TALK_BTN_W, OnTalkBtnW)
	ON_BN_CLICKED(1187, OnTalkBtnGM)
END_MESSAGE_MAP()

LRESULT CMenuTalk::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		const char* pszSound ;
		if (wParam)
		{
			pszSound = g_objFontScale.GetString ( this, CMenuTalk::IDD, "SoundOpen" ) ;
		}
		else
			pszSound = g_objFontScale.GetString ( this, CMenuTalk::IDD, "SoundClose" ) ;
		if ( pszSound && pszSound[0] != 0 )
			RoleDataQuery()->PlaySound ( pszSound, 0, 0, 0, 0, 100 ) ;
	}

	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CMenuTalk::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CMyDialog::GetDlgRect ( rect ) ;

	if ( ! ( m_TalkBtnG.Init ( rect.left, rect.top, "ChatChannel01" ) ) )
		return false ;
	if ( ! ( m_TalkBtnS.Init ( rect.left, rect.top, "ChatChannel02" ) ) )
		return false ;
	if ( ! ( m_TalkBtnD.Init ( rect.left, rect.top, "ChatChannel03" ) ) )
		return false ;
	if ( ! ( m_TalkBtnB.Init ( rect.left, rect.top, "ChatChannel05" ) ) )
		return false ;
	if ( ! ( m_TalkBtnH.Init ( rect.left, rect.top, "ChatChannel04" ) ) )
		return false ;
	if ( ! ( m_TalkBtnW.Init ( rect.left, rect.top, "ad_channel" ) ) )
		return false ;
	if ( ! ( m_TalkBtnGM.Init ( rect.left, rect.top, "ChatChannel09" ) ) )
		return false ;

	m_TalkBtnG.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 150006 ), 0xFFFFFF ) ;
	m_TalkBtnG.SetTipPos ( 18, 16 ) ;
	m_TalkBtnS.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 150007 ), 0xFFFFFF ) ;
	m_TalkBtnS.SetTipPos ( 18, 16 ) ;
	m_TalkBtnD.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 150008 ), 0xFFFFFF ) ;
	m_TalkBtnD.SetTipPos ( 18, 16 ) ;
	m_TalkBtnB.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 150009 ), 0xFFFFFF ) ;
	m_TalkBtnB.SetTipPos ( 18, 16 ) ;
	m_TalkBtnH.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 150010 ), 0xFFFFFF ) ;
	m_TalkBtnH.SetTipPos ( 18, 16 ) ;
	m_TalkBtnW.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 150011 ), 0xFFFFFF ) ;
	m_TalkBtnH.SetTipPos ( 18, 16 ) ;
	m_TalkBtnGM.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 150012 ), 0xFFFFFF ) ;
	m_TalkBtnGM.SetTipPos ( 18, 16 ) ;

	return TRUE;
}

BOOL CMenuTalk::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		m_TalkBtnG.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_TalkBtnS.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_TalkBtnD.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_TalkBtnB.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_TalkBtnH.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_TalkBtnW.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_TalkBtnGM.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return TRUE ;
}

void CMenuTalk::SetParentWnd(CWnd *pParentWnd)
{
	m_ParentWnd = pParentWnd ;
}

void CMenuTalk::OnTalkBtnG()
{
	if ( m_ParentWnd )
	{
		m_ParentWnd->PostMessage ( WM_MY_MESSAGE, MENU_TALK_CLICK, G_CLICK ) ;
	}
	CMenuTalk::EnableWindow( false ) ;
}

void CMenuTalk::OnTalkBtnS()
{
	if ( m_ParentWnd )
	{
		m_ParentWnd->PostMessage ( WM_MY_MESSAGE, MENU_TALK_CLICK, S_CLICK ) ;
	}
	CMenuTalk::EnableWindow( false ) ;
}

void CMenuTalk::OnTalkBtnD()
{
	if ( m_ParentWnd )
	{
		m_ParentWnd->PostMessage ( WM_MY_MESSAGE, MENU_TALK_CLICK, B_CLICK ) ;
	}
	CMenuTalk::EnableWindow( false ) ;
}

void CMenuTalk::OnTalkBtnB()
{
	if ( m_ParentWnd )
	{
		m_ParentWnd->PostMessage ( WM_MY_MESSAGE, MENU_TALK_CLICK, H_CLICK ) ;
	}
	CMenuTalk::EnableWindow( false ) ;
}

void CMenuTalk::OnTalkBtnH()
{
	if ( m_ParentWnd )
	{
		m_ParentWnd->PostMessage ( WM_MY_MESSAGE, MENU_TALK_CLICK, D_CLICK ) ;
	}
	CMenuTalk::EnableWindow( false ) ;
}

void CMenuTalk::OnTalkBtnW()
{
	if ( m_ParentWnd )
	{
		if ( g_objHero.GetLev () < 50 )
		{
			::PostCmd ( CMD_NORMAL + 86, 0 ) ;
			g_objHero.SetActionMessage ( GameDataSetQuery()->GetStr ( 129272 ) ) ;
		}
		else
			::PostCmd ( CMD_NORMAL + 477, 0 ) ;
	}
	CMenuTalk::EnableWindow( false ) ;
}

void CMenuTalk::OnTalkBtnGM()
{
	if ( m_ParentWnd )
	{
		m_ParentWnd->PostMessage ( WM_MY_MESSAGE, MENU_TALK_CLICK, GM_CLICK ) ;
	}
	CMenuTalk::EnableWindow( false ) ;
}
