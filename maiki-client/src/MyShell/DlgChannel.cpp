#include "stdafx.h"
#include "MyShell.h"
#include "DlgChannel.h"

#include "GameMsg.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	CHN_CHANGE		= 0xCC ;

CDlgChannel::CDlgChannel(CWnd* pParent )
	: CMyDialog(CDlgChannel::IDD, pParent)
{
}


void CDlgChannel::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2025, m_ChkSetup);
	DDX_Control(pDX, 2026, m_ChkTalk);
	DDX_Control(pDX, 1191, m_ChkPrivate);
	DDX_Control(pDX, 1190, m_ChkTeam);
	DDX_Control(pDX, 1189, m_ChkFriend);
	DDX_Control(pDX, 2027, m_ChkSyndicate);
	DDX_Control(pDX, 1615, m_ChkAuction);
	DDX_Control(pDX, 1621, m_ChkAboutMe);
	DDX_Control(pDX, 1622, m_ChkSystem);
	DDX_Control(pDX, 1187, m_ChkAll);
}

BEGIN_MESSAGE_MAP(CDlgChannel, CMyDialog)
	ON_BN_CLICKED(2025, OnChkSetup)
	ON_BN_CLICKED(2026, OnChkTalk)
	ON_BN_CLICKED(1191, OnChkPrivate)
	ON_BN_CLICKED(1190, OnChkTeam)
	ON_BN_CLICKED(1189, OnChkFriend)
	ON_BN_CLICKED(2027, OnChkSyndicate)
	ON_BN_CLICKED(1615, OnChkAuction)
	ON_BN_CLICKED(1621, OnChkAboutMe)
	ON_BN_CLICKED(1622, OnChkSystem)
	ON_BN_CLICKED(1187, OnChkAll)
END_MESSAGE_MAP()

LRESULT CDlgChannel::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgChannel::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_ChkSetup.Init(rect.left, rect.top, "ChatInfoBtn02", 2);
	m_ChkSetup.SetCheckValue(0);
	m_ChkTalk.Init(rect.left, rect.top, "ChannelLook02", 2);
	m_ChkTalk.SetCheckValue(0);
	m_ChkPrivate.Init(rect.left, rect.top, "ChannelLook01", 2);
	m_ChkPrivate.SetCheckValue(0);
	m_ChkTeam.Init(rect.left, rect.top, "ChannelLook03", 2);
	m_ChkTeam.SetCheckValue(0);
	m_ChkFriend.Init(rect.left, rect.top, "ChannelLook04", 2);
	m_ChkFriend.SetCheckValue(0);
	m_ChkSyndicate.Init(rect.left, rect.top, "ChannelLook05", 2);
	m_ChkSyndicate.SetCheckValue(0);
	m_ChkAuction.Init(rect.left, rect.top, "ChannelLook06", 2);
	m_ChkAuction.SetCheckValue(0);
	m_ChkAboutMe.Init(rect.left, rect.top, "ChannelLook07", 2);
	m_ChkAboutMe.SetCheckValue(0);
	m_ChkSystem.Init(rect.left, rect.top, "ChannelLook09", 2);
	m_ChkSystem.SetCheckValue(0);
	m_ChkAll.Init(rect.left, rect.top, "ChannelLook08", 2);
	m_ChkAll.SetCheckValue(0);
	return TRUE;
}

BOOL CDlgChannel::Show()
{
	CMyDialog::Show () ;
	if (m_bShow)
	{
		m_ChkTalk.Show(m_Pnt.x, m_Pnt.y);
		m_ChkPrivate.Show(m_Pnt.x, m_Pnt.y);
		m_ChkTeam.Show(m_Pnt.x, m_Pnt.y);
		m_ChkFriend.Show(m_Pnt.x, m_Pnt.y);
		m_ChkSyndicate.Show(m_Pnt.x, m_Pnt.y);
		m_ChkAuction.Show(m_Pnt.x, m_Pnt.y);
		m_ChkAboutMe.Show(m_Pnt.x, m_Pnt.y);
		m_ChkSystem.Show(m_Pnt.x, m_Pnt.y);
		m_ChkAll.Show(m_Pnt.x, m_Pnt.y);
	}
	return TRUE;
}

void CDlgChannel::SetChannel(BYTE btOn, int nCheck)
{
	g_objGameMsg.SetChannelStatus(_TXTATR_TALK, btOn);
	g_objGameMsg.SetChannelStatus(_TXTATR_TEAM, btOn);
	g_objGameMsg.SetChannelStatus(_TXTATR_FRIEND, btOn);
	g_objGameMsg.SetChannelStatus(_TXTATR_SYNDICATE, btOn);
	g_objGameMsg.SetChannelStatus(_TXTATR_SYSTEM, btOn);
	g_objGameMsg.SetPrivateChannelStatusExceptFriend(btOn);
	if (nCheck != 0)
		m_ChkAll.SetCheckValue(0);
	if (nCheck != 1)
		m_ChkAboutMe.SetCheckValue(0);
	if (nCheck != 2)
		m_ChkSystem.SetCheckValue(0);
	if (nCheck != 3)
		m_ChkTalk.SetCheckValue(0);
	if (nCheck != 4)
		m_ChkPrivate.SetCheckValue(0);
	if (nCheck != 5)
		m_ChkTeam.SetCheckValue(0);
	if (nCheck != 6)
		m_ChkFriend.SetCheckValue(0);
	if (nCheck != 7)
		m_ChkSyndicate.SetCheckValue(0);
	if (nCheck != 8)
		m_ChkAuction.SetCheckValue(0);
}

void CDlgChannel::OnChkAll()
{
	if (!m_bCreated)
		return;
	g_objGameMsg.SetCurShowChannel(_TXTATR_NORMAL);
	CDlgChannel::SetChannel(m_ChkAll.GetCheckValue() != 0, 0);
	CDlgChannel::GetParent()->PostMessage(WM_MY_MESSAGE, CHN_CHANGE, 1);
	CDlgChannel::GetParent()->PostMessage(WM_MY_MESSAGE, CHN_CHANGE, 2);
}

void CDlgChannel::OnChkAboutMe()
{
	g_objGameMsg.SetCurShowChannel(_TXTATR_MY);
	CDlgChannel::SetChannel(1, 1);
	CDlgChannel::GetParent()->PostMessage(WM_MY_MESSAGE, CHN_CHANGE, 2);
}

void CDlgChannel::OnChkSystem()
{
	CDlgChannel::SetChannel(0, 2);
	g_objGameMsg.SetCurShowChannel(_TXTATR_SYSTEM);
	g_objGameMsg.SetChannelStatus(_TXTATR_TALK, m_ChkSystem.GetCheckValue());
	CDlgChannel::GetParent()->PostMessage(WM_MY_MESSAGE, CHN_CHANGE, 2);
}

void CDlgChannel::OnChkTalk()
{
	CDlgChannel::SetChannel(0, 3);
	g_objGameMsg.SetCurShowChannel(_TXTATR_TALK);
	g_objGameMsg.SetChannelStatus(_TXTATR_TALK, m_ChkTalk.GetCheckValue());
	CDlgChannel::GetParent()->PostMessage(WM_MY_MESSAGE, CHN_CHANGE, 2);
}

void CDlgChannel::OnChkPrivate()
{
	CDlgChannel::SetChannel(0, 4);
	g_objGameMsg.SetCurShowChannel(_TXTATR_PRIVATE);
	g_objGameMsg.SetPrivateChannelStatusExceptFriend(m_ChkPrivate.GetCheckValue());
	CDlgChannel::GetParent()->PostMessage(WM_MY_MESSAGE, CHN_CHANGE, 2);
}

void CDlgChannel::OnChkTeam()
{
	CDlgChannel::SetChannel(0, 5);
	g_objGameMsg.SetCurShowChannel(_TXTATR_TEAM);
	g_objGameMsg.SetChannelStatus(_TXTATR_TEAM, m_ChkTeam.GetCheckValue());
	CDlgChannel::GetParent()->PostMessage(WM_MY_MESSAGE, CHN_CHANGE, 2);
}

void CDlgChannel::OnChkFriend()
{
	CDlgChannel::SetChannel(0, 6);
	g_objGameMsg.SetCurShowChannel(_TXTATR_FRIEND);
	g_objGameMsg.SetChannelStatus(_TXTATR_FRIEND, m_ChkFriend.GetCheckValue());
	CDlgChannel::GetParent()->PostMessage(WM_MY_MESSAGE, CHN_CHANGE, 2);
}

void CDlgChannel::OnChkSyndicate()
{
	CDlgChannel::SetChannel(0, 7);
	g_objGameMsg.SetCurShowChannel(_TXTATR_SYNDICATE);
	g_objGameMsg.SetChannelStatus(_TXTATR_SYNDICATE, m_ChkSyndicate.GetCheckValue());
	CDlgChannel::GetParent()->PostMessage(WM_MY_MESSAGE, CHN_CHANGE, 2);
}

void CDlgChannel::OnChkAuction()
{
	m_ChkAuction.SetCheckValue(0);
	g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(129211));
}

void CDlgChannel::OnChkSetup()
{
}
