#include "stdafx.h"
#include "myshell.h"
#include "DlgKnightageMemList.h"

#include "Player.h"
#include "Hero.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	KNM_ON_MEMBER_SELECT	= 0x196 ;
const int	KNM_ON_MEMBER_TALK		= 0x11A ;
const int	KNM_ON_MEMBER_DEMISE	= 0x11B ;
const int	KNM_ON_MEMBER_EXPEL		= 0x147 ;
const int	KNM_ON_MEMBER_NAME		= 0x14F ;

CDlgKnightageMemList::CDlgKnightageMemList(CWnd* pParent )
	: CMyDialog(CDlgKnightageMemList::IDD, pParent)
{
	m_nMemberIndex = 0;
	m_nCurSelMember = -1;
	m_strSelName = "";
}


void CDlgKnightageMemList::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1719, m_BtnExpel);
	DDX_Control(pDX, 1718, m_BtnDemise);
	DDX_Control(pDX, 1928, m_StaBg);
	DDX_Control(pDX, 1115, m_BtnRight);
	DDX_Control(pDX, 1463, m_BtnLeft);
	DDX_Control(pDX, 1605, m_StaTeamHead1);
	DDX_Control(pDX, 1620, m_MemberList);
}


BEGIN_MESSAGE_MAP(CDlgKnightageMemList, CMyDialog)
	ON_BN_CLICKED(1718, OnBtnDemise)
	ON_BN_CLICKED(1719, OnBtnExpel)
	ON_WM_LBUTTONDOWN()
END_MESSAGE_MAP()

void CDlgKnightageMemList::Show(int x, int y)
{
	CMyDialog::Show () ;
	if (m_bShow)
	{
		m_StaBg.Show(m_Pnt.x + x, m_Pnt.y + y);
		m_StaTeamHead1.Show(m_Pnt.x +x, m_Pnt.y + y);
		m_MemberList.Show (m_Pnt.x + x, m_Pnt.y + y);
		CDlgKnightageMemList::ShowFocusRect () ;
		if (m_BtnLeft.IsWindowEnabled())
			m_BtnLeft.Show (m_Pnt.x + x, m_Pnt.y + y);
		if (m_BtnRight.IsWindowEnabled())
			m_BtnRight.Show (m_Pnt.x + x, m_Pnt.y + y);
		if (m_BtnDemise.IsWindowEnabled())
			m_BtnDemise.Show (m_Pnt.x + x, m_Pnt.y + y);
		if (m_BtnExpel.IsWindowEnabled())
			m_BtnExpel.Show (m_Pnt.x + x, m_Pnt.y + y);
		if (m_DlgFacState.m_bShow)
			m_DlgFacState.Show();
	}
}

LRESULT CDlgKnightageMemList::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if (message == WM_ENABLE)
	{
		if (wParam)
		{
			CDlgKnightageMemList::ResetSelMember();
			::SendMessage(m_MemberList.m_hWnd, LB_RESETCONTENT, 0, 0);
		}
		else
		{
			if (m_DlgFacState.m_bShow)
				m_DlgFacState.EnableWindow(false);
			m_nMemberIndex = 0;
			m_nCurSelMember = -1;
		}
	}
	else if (message == LB_SETSEL)
	{
		CDlgKnightageMemList::GetParent()->GetParent()->PostMessage(WM_MY_MESSAGE, KNM_ON_MEMBER_SELECT, 0);
		if ( wParam == 0 )
		{
			m_nCurSelMember = lParam;
			SetKgButtonStatus();
			if (m_DlgFacState.m_bShow)
				m_DlgFacState.EnableWindow(false);
		}
		else if ( wParam == -1 )
		{
			if (m_DlgFacState.m_bShow)
				m_DlgFacState.EnableWindow(false);
			if ( lParam != -1 )
			{
				m_nCurSelMember = lParam;
				SetKgButtonStatus();
			}
		}
		else if (wParam == 1)
		{
			if (m_DlgFacState.m_bShow)
				m_DlgFacState.EnableWindow(false);
			m_nCurSelMember = lParam;
			char strName[_MAX_NAMESIZE]="";
			if(GetMemberName(m_nCurSelMember, strName))
			{
				g_objHero.Send2051Action13(strName);
				CDlgKnightageMemList::GetParent()->GetParent()->PostMessage(WM_MY_MESSAGE, KNM_ON_MEMBER_TALK, 0);
			}
		}
		else if (wParam == 2)
		{
			if (m_DlgFacState.m_bShow)
				m_DlgFacState.EnableWindow(false);
		}
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgKnightageMemList::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CDlgKnightageMemList::GetDlgRect(rect);

	m_StaBg.Init(rect.left, rect.top, 1, "SynListBG");
	m_StaBg.InsertImage();
	m_StaTeamHead1.Init(rect.left,rect.top);
	m_BtnLeft.Init(rect.left, rect.top, "PublicTurnL");
	m_BtnLeft.SetTipShow((char*)GameDataSetQuery()->GetStr(10852),0xffff00);
	m_BtnRight.Init(rect.left, rect.top, "PublicTurnR");
	m_BtnRight.SetTipShow((char*)GameDataSetQuery()->GetStr(10853), 0xffff00);
	m_MemberList.Init(rect.left,rect.top,NULL,2);
	m_MemberList.SetListLine(2);
	m_MemberList.SetFontColor(0xffffff);
	m_MemberList.SetParentCob(this);
	m_DlgFacState.Register(257, CDlgKnightageMemList::GetParent()->GetParent(), 2, 0);
	CRect Frect;
	m_DlgFacState.GetDlgRect(Frect);
	m_DlgFacState.SetDlgPos(CMyBitmap::GetScreenWidth() - rect.Width() - Frect.Width() - 100,
		450 - rect.Height(),
		Frect.Width(),
		Frect.Height());
	m_DlgFacState.ShowWindow(SW_SHOW);
	m_DlgFacState.EnableWindow(false);
	m_BtnExpel.Init(rect.left, rect.top, "SynManageBtn04");
	m_BtnDemise.Init(rect.left, rect.top, "Fam-Demise");
	return TRUE;
}

void CDlgKnightageMemList::ResetSelMember()
{
	m_idSelMember = 0;
	m_BtnExpel.EnableWindow(false);
	m_BtnDemise.EnableWindow(false);
}

DWORD CDlgKnightageMemList::GetSelMemberId()
{
	return m_idSelMember;
}

void CDlgKnightageMemList::SetMemList()
{
	CDlgKnightageMemList::ResetSelMember();
	::SendMessage(m_MemberList.m_hWnd, LB_RESETCONTENT, 0, 0);
	m_nCurSelMember = -1;
	if (g_objHero.GetDataDD8()->idLink == 0)
		return;
	int nAmount = atoi(GameDataSetQuery()->GetStr(128099));
	if (m_nMemberIndex > 0)
		m_BtnLeft.EnableWindow();
	else
		m_BtnLeft.EnableWindow(false);
	if (m_nMemberIndex + 15 > nAmount)
		m_BtnRight.EnableWindow(false);
	else
		m_BtnRight.EnableWindow();

	if (nAmount > m_nMemberIndex+15)
		nAmount = m_nMemberIndex+15;
	for (int i = m_nMemberIndex; i < nAmount - m_nMemberIndex; i++)
	{
		HeroRecord14AC* pInfo = g_objHero.GetRecord14ACByIndex(i);
		if (pInfo == NULL)
			break;
		char strListData[64] ;
		sprintf ( strListData, "%-16s%-16s", pInfo->szName, g_objHero.GetRecordTitle(pInfo->usData06) ) ;
		::SendMessage(m_MemberList.m_hWnd, LB_ADDSTRING, 0, (LPARAM)strListData);
		if (pInfo->bData18)
			m_MemberList.SetListRealIndex ( i, 1 ) ;
		else
			m_MemberList.SetListRealIndex ( i, -1 ) ;
	}
	char szMsg[32]="";
	m_StaTeamHead1.SetWindowText(szMsg);
	CDlgKnightageMemList::SetKgButtonStatus();
}

void CDlgKnightageMemList::OnBtnDemise()
{
	if (m_idSelMember)
		CDlgKnightageMemList::GetParent()->GetParent()->PostMessage(WM_MY_MESSAGE, KNM_ON_MEMBER_DEMISE, m_idSelMember);
}

void CDlgKnightageMemList::OnBtnExpel()
{
	if (!m_idSelMember)
		return;
	HeroRecord14AC* pInfo = g_objHero.GetRecord14AC(m_idSelMember);
	if (!pInfo)
		return;
	if (pInfo->usData06 == 50)
	{
		g_objHero.SetActionMessage(GameDataSetQuery()->GetStr(129200));
		::PostCmd ( CMD_NORMAL + 86, 0 ) ;
		return;
	}
	if (pInfo->usData06 == 100)
	{
		g_objHero.SetActionMessage(GameDataSetQuery()->GetStr(129201));
		::PostCmd ( CMD_NORMAL + 86, 0 ) ;
		return;
	}
	CDlgKnightageMemList::GetParent()->GetParent()->PostMessage(WM_MY_MESSAGE, KNM_ON_MEMBER_EXPEL, m_idSelMember);
}

void CDlgKnightageMemList::SetKgButtonStatus()
{
	m_BtnExpel.EnableWindow(false);
	m_BtnDemise.EnableWindow(false);
	if (g_objHero.GetDataDD8()->usData == 100 && m_nCurSelMember != -1)
	{
		char strName[_MAX_NAMESIZE]="";
		if (GetMemberName(m_nCurSelMember,strName))
		{
			HeroRecord14AC* pInfo = g_objHero.GetRecord14ACByName(strName);
			if (pInfo)
			{
				if (pInfo->usData06 == 100)
				{
					m_BtnExpel.EnableWindow(false);
					m_BtnDemise.EnableWindow(false);
				}
				else
				{
					m_BtnExpel.EnableWindow();
					m_BtnDemise.EnableWindow();
				}
				m_idSelMember = pInfo->id;
			}
		}
	}
}

void CDlgKnightageMemList::OpenFacState()
{
	char strName[_MAX_NAMESIZE] ="";
	if(GetMemberName(m_nCurSelMember,strName))
	{
		m_DlgFacState.m_bSelf = false;
		if ( strcmp ( strName, g_objHero.GetName () ) == 0 )
			m_DlgFacState.m_bSelf = true;
		m_DlgFacState.SetFacState(strName, 1);
	}
}

BOOL CDlgKnightageMemList::GetMemberName(int nIndex , char* szName)
{
	char szLine[64] = "";
	m_MemberList.GetText(nIndex ,szLine );
	if (strlen(szLine))
	{
		char szRank[_MAX_NAMESIZE] ="";
		int nResult = sscanf(szLine, "%s %s", szName, szRank);
		if (nResult == 2)
			return TRUE;
	}
	return FALSE;
}

void CDlgKnightageMemList::ShowFocusRect()
{
	static unsigned int s_uDrawCount = 0;
	BYTE btTop = (BYTE)::SendMessage(m_MemberList.m_hWnd, LB_GETTOPINDEX, 0, 0);
	BYTE btLines = m_MemberList.GetShowLineNum();
	CPoint pt;
	::GetCursorPos(&pt);
	::ScreenToClient(m_hWnd, &pt);
	CPoint ptInt = m_MemberList.GetIntPoint();
	CPoint ptList = m_MemberList.GetListPoint();
	int nEnd = btTop + btLines;
	for (int i = btTop; i < nEnd; i++)
	{
		CRect rc;
		::SendMessage(m_MemberList.m_hWnd, LB_GETITEMRECT, i, (LPARAM)&rc);
		::OffsetRect(&rc, ptInt.x, ptInt.y);
		s_uDrawCount++;
		unsigned int uPeriod = strtol(GameDataSetQuery()->GetStr(160157), NULL, 10);
		DWORD dwColor = (uPeriod >> 1 < s_uDrawCount % (uPeriod + 1)) ? 0xff0000ff : 0xffffff00;
		if ((::GetKeyState(VK_MENU) & 0xff00) && ::PtInRect(&rc, pt))
		{
			::SendMessage(m_MemberList.m_hWnd, LB_GETITEMRECT, i, (LPARAM)&rc);
			::OffsetRect(&rc, ptList.x, ptList.y - 2);
			CMyBitmap::ShowRect(rc.left, rc.top - 2, rc.right, rc.bottom - 1, dwColor);
		}
	}
}

void CDlgKnightageMemList::OnLButtonDown(UINT nFlags, CPoint point)
{
	if (::GetKeyState(VK_MENU) & 0xff00)
	{
		char szName[128] = "";
		CDlgKnightageMemList::GetMemberName(m_nCurSelMember, szName);
		m_strSelName.assign(szName, strlen(szName));
		CDlgKnightageMemList::GetParent()->GetParent()->PostMessage(WM_MY_MESSAGE, KNM_ON_MEMBER_NAME, 0x88);
	}
	CMyDialog::OnLButtonDown(nFlags, point);
}
