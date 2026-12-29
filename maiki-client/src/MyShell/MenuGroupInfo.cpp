#include "stdafx.h"
#include "MyShell.h"
#include "MenuGroupInfo.h"

#include "Hero.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	MGI_ON_MEMBER_MENU	= 0xB8 ;
const int	MGI_ON_CHAT_E		= 0xED ;
const int	MGI_DATA_CHAT_E		= 0x57 ;

CMenuGroupInfo::CMenuGroupInfo(CWnd* pParent )
	: CMyDialog(CMenuGroupInfo::IDD, pParent), m_nData68 ( 0 )
{
}


void CMenuGroupInfo::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1971, m_BtnLeader);
	DDX_Control(pDX, 1972, m_BtnKick);
	DDX_Control(pDX, 1191, m_BtnChat);
	DDX_Control(pDX, 1968, m_BtnFriend);
	DDX_Control(pDX, 1969, m_BtnInfo);
}


BEGIN_MESSAGE_MAP(CMenuGroupInfo, CMyDialog)
	ON_BN_CLICKED(1969, OnBtnInfo)
	ON_BN_CLICKED(1968, OnBtnFriend)
	ON_BN_CLICKED(1191, OnBtnChat)
	ON_BN_CLICKED(1972, OnBtnKick)
	ON_BN_CLICKED(1971, OnBtnLeader)
END_MESSAGE_MAP()

LRESULT CMenuGroupInfo::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam )
		{
			if ( g_objHero.IsTeamLeader () )
			{
				if ( !m_BtnLeader.IsWindowEnabled () )
					m_BtnLeader.EnableWindow ( true ) ;
				if ( !m_BtnKick.IsWindowEnabled () )
					m_BtnKick.EnableWindow ( true ) ;
			}
			else
			{
				if ( m_BtnLeader.IsWindowEnabled () )
					m_BtnLeader.EnableWindow ( false ) ;
				if ( m_BtnKick.IsWindowEnabled () )
					m_BtnKick.EnableWindow ( false ) ;
			}
		}
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CMenuGroupInfo::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CMyDialog::GetDlgRect ( rect ) ;

	m_BtnFriend.Init ( rect.left, rect.top, "TeamSetBtn06" ) ;
	m_BtnInfo.Init ( rect.left, rect.top, "TeamSetBtn07" ) ;
	m_BtnChat.Init ( rect.left, rect.top, "TeamSetBtn08" ) ;
	m_BtnLeader.Init ( rect.left, rect.top, "TeamSetBtn09" ) ;
	m_BtnKick.Init ( rect.left, rect.top, "TeamSetBtn10" ) ;
	m_strBg = "SynBtnBG" ;
	return TRUE;
}

void CMenuGroupInfo::SetData68(int nData)
{
	m_nData68 = nData ;
}

void CMenuGroupInfo::Show(int x, int y)
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return ;
	IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, m_strBg.c_str (), EXIGENCE_IMMEDIATE ) ;
	if ( ShowAni == NULL )
		return ;
	ShowAni->Show ( 0, m_Pnt.x + x, m_Pnt.y + y ) ;
	CMyBitmap* pFrame = ShowAni->GetFrame ( 1 ) ;
	if ( pFrame == NULL )
		return ;
	CRect rect ( 0, 0, pFrame->GetWidth (), pFrame->GetHeight () ) ;
	if ( m_btMode == 1 )
	{
		ShowAni->ShowEx ( 1, m_Pnt.x + x, m_Pnt.y + y + 42, rect, pFrame->GetWidth (), 60 ) ;
		ShowAni->Show ( 2, m_Pnt.x + x, m_Pnt.y + y + 85 ) ;
	}
	else
		ShowAni->Show ( 2, m_Pnt.x + x, m_Pnt.y + y + 42 ) ;

	m_BtnFriend.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_BtnInfo.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_BtnChat.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	if ( m_BtnLeader.IsWindowEnabled () )
		m_BtnLeader.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	if ( m_BtnKick.IsWindowEnabled () )
		m_BtnKick.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
}

void CMenuGroupInfo::OnBtnInfo()
{
	CMenuGroupInfo::GetParent ()->PostMessage ( WM_MY_MESSAGE, MGI_ON_MEMBER_MENU, 2 ) ;
	this->EnableWindow ( false ) ;
}

void CMenuGroupInfo::OnBtnFriend()
{
	CMenuGroupInfo::GetParent ()->PostMessage ( WM_MY_MESSAGE, MGI_ON_MEMBER_MENU, 1 ) ;
	this->EnableWindow ( false ) ;
}

void CMenuGroupInfo::OnBtnChat()
{
	if ( m_nData68 == MGI_DATA_CHAT_E )
		CMenuGroupInfo::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, MGI_ON_CHAT_E, 3 ) ;
	else
		CMenuGroupInfo::GetParent ()->PostMessage ( WM_MY_MESSAGE, MGI_ON_MEMBER_MENU, 3 ) ;
	this->EnableWindow ( false ) ;
}

void CMenuGroupInfo::OnBtnKick()
{
	CMenuGroupInfo::GetParent ()->PostMessage ( WM_MY_MESSAGE, MGI_ON_MEMBER_MENU, 5 ) ;
	this->EnableWindow ( false ) ;
}

void CMenuGroupInfo::OnBtnLeader()
{
	CMenuGroupInfo::GetParent ()->PostMessage ( WM_MY_MESSAGE, MGI_ON_MEMBER_MENU, 4 ) ;
	this->EnableWindow ( false ) ;
}
