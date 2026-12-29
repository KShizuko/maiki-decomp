#include "stdafx.h"
#include "MyShell.h"
#include "DlgGroupInfo.h"

#include "Hero.h"
#include "3DRoleData.h"
#include "3DRoleDataEx.h"
#include "TeamSearch.h"
#include "MsgTeam.h"
#include "GameMsg.h"
#include "ND_Bitmap.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	GIF_ON_MEMBER_MENU	= 0xB8 ;

static void GifPlaySound(CWnd* pWnd, const char* pszIndex)
{
	const char* pszSound = g_objFontScale.GetString(pWnd, CDlgGroupInfo::IDD, pszIndex);
	if (pszSound && pszSound[0] != 0)
		RoleDataQuery()->PlaySound(pszSound, 0, 0, 0, 0, 100);
}

static const char* GifProfession(USHORT usProfession)
{
	if (usProfession == 10)
		return GameDataSetQuery()->GetStr(61119);
	else if (usProfession == 20)
		return GameDataSetQuery()->GetStr(61120);
	else
		return GameDataSetQuery()->GetStr(61121);
}

CDlgGroupInfo::CDlgGroupInfo(CWnd* pParent )
	: CMyDialog(CDlgGroupInfo::IDD, pParent)
{
	m_btMenuIndex = 0 ;
	m_strTalkName = "" ;
	m_idSearchLeader = 0 ;
	for ( int i = 0; i < 5; i++ )
		m_pStaMember[i] = NULL ;
}


void CDlgGroupInfo::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 3072, m_BtnReturn);
	DDX_Control(pDX, 3073, m_BtnJoin);
	DDX_Control(pDX, 1186, m_BtnLeader);
	DDX_Control(pDX, 2024, m_Sta2024);
	DDX_Control(pDX, 1395, m_Sta1395);
	DDX_Control(pDX, 1965, m_Sta1965);
	DDX_Control(pDX, 1392, m_Sta1392);
	DDX_Control(pDX, 1390, m_Sta1390);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 1393, m_Sta1393);
	DDX_Control(pDX, 1708, m_Sta1708);
	DDX_Control(pDX, 1389, m_Sta1389);
	DDX_Control(pDX, 1716, m_Sta1716);
	DDX_Control(pDX, 1715, m_Sta1715);
	DDX_Control(pDX, 1714, m_Sta1714);
	DDX_Control(pDX, 1713, m_Sta1713);
	DDX_Control(pDX, 1964, m_Sta1964);
	DDX_Control(pDX, 1399, m_Sta1399);
	DDX_Control(pDX, 1397, m_Sta1397);
	DDX_Control(pDX, 1398, m_Sta1398);
	DDX_Control(pDX, 1396, m_Sta1396);
	DDX_Control(pDX, 1711, m_Sta1711);
	DDX_Control(pDX, 1712, m_Sta1712);
	DDX_Control(pDX, 1391, m_Sta1391);
	DDX_Control(pDX, 1709, m_Sta1709);
	DDX_Control(pDX, 1710, m_Sta1710);
	DDX_Control(pDX, 1394, m_Sta1394);
	DDX_Control(pDX, 1438, m_ImgFace);
	DDX_Control(pDX, 1439, m_ImgNobility);
	DDX_Control(pDX, 1440, m_BtnXp);
	DDX_Control(pDX, 1115, m_ChkForbid);
	DDX_Control(pDX, 1114, m_ChkAutoInvite);
	DDX_Control(pDX, 1185, m_BtnMember4);
	DDX_Control(pDX, 1184, m_BtnMember3);
	DDX_Control(pDX, 1183, m_BtnMember2);
	DDX_Control(pDX, 1182, m_BtnMember1);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1963, m_BtnAllot);
	DDX_Control(pDX, 1180, m_BtnClose);
}

BEGIN_MESSAGE_MAP(CDlgGroupInfo, CMyDialog)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(1182, OnBtnMember1)
	ON_BN_CLICKED(1183, OnBtnMember2)
	ON_BN_CLICKED(1184, OnBtnMember3)
	ON_BN_CLICKED(1185, OnBtnMember4)
	ON_BN_CLICKED(1114, OnChkAutoInvite)
	ON_BN_CLICKED(1115, OnChkForbid)
	ON_BN_CLICKED(1963, OnBtnAllot)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(1186, OnBtnLeader)
	ON_WM_LBUTTONDOWN()
	ON_BN_CLICKED(3072, OnBtnReturn)
	ON_BN_CLICKED(3073, OnBtnJoin)
END_MESSAGE_MAP()

LRESULT CDlgGroupInfo::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_ENABLE:
		if ( wParam )
		{
			GifPlaySound ( this, "SoundOpen" ) ;
			if ( m_nViewMode == 0 )
				UpdateInfo () ;
			else
				UpdateSearchInfo () ;
		}
		else
		{
			if ( m_MenuGroupInfo.m_bShow )
				m_MenuGroupInfo.EnableWindow ( false ) ;
			if ( m_MenuGroup.m_bShow )
				m_MenuGroup.EnableWindow ( false ) ;
		}
		break ;
	case WM_MY_MESSAGE:
		if ( wParam == MENU_GROUP_CLICK )
		{
			switch ( lParam )
			{
			case GEAR_CLICK:
				g_objHero.SetTeamGemAccess ( m_MenuGroup.m_GroupChkStop.GetCheckValue () ) ;
				break ;
			case MONEY_CLICK:
				g_objHero.SetTeamMoneyAccess ( m_MenuGroup.m_GroupChkMoney.GetCheckValue () ) ;
				break ;
			case ITEM_CLICK:
				g_objHero.SetTeamAccess17 ( m_MenuGroup.m_GroupChkItem.GetCheckValue () ) ;
				break ;
			case JOIN_CLICK:
				g_objHero.SetTeamAccess19 ( m_MenuGroup.m_GroupChkJoin.GetCheckValue () ) ;
				break ;
			case OTHER_CLICK:
				g_objHero.SetTeamItemAccess ( m_MenuGroup.m_GroupChkOther.GetCheckValue () ) ;
				break ;
			}
		}
		else if ( wParam == GIF_ON_MEMBER_MENU )
		{
			switch ( lParam )
			{
			case 1:
				g_objHero.MakeFriend ( m_idMember[m_btMenuIndex - 1], 0 ) ;
				break ;
			case 2:
				if ( g_objHero.GetID () != m_idMember[m_btMenuIndex - 1] )
				{
					if ( !g_objHero.m_objPlayerDummy.LockDummy ( m_idMember[m_btMenuIndex - 1], 0, 0 ) )
						g_objHero.SendAction266D ( m_idMember[m_btMenuIndex - 1] ) ;
				}
				break ;
			case 4:
				if ( m_btMenuIndex != 0 && m_idMember[m_btMenuIndex - 1] != 0 && m_btMenuIndex != 5 )
					g_objHero.TeamAction21 ( m_idMember[m_btMenuIndex - 1] ) ;
				break ;
			case 5:
				if ( m_btMenuIndex != 0 && m_idMember[m_btMenuIndex - 1] != 0 )
					g_objHero.TeamKickOut ( m_idMember[m_btMenuIndex - 1] ) ;
				break ;
			}
		}
		break ;
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgGroupInfo::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CDlgGroupInfo::GetDlgRect ( rect ) ;

	m_Sta1395.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1965.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1965.SetStaticPosType ( 0 ) ;
	m_StaTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_Sta1393.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1393.SetStaticPosType ( 0 ) ;
	m_Sta1708.Init ( rect.left, rect.top, 1, "DelEnemyBtn" ) ;
	m_Sta1389.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1389.SetStaticPosType ( 0 ) ;
	m_Sta1390.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1390.SetStaticPosType ( 0 ) ;
	m_Sta1716.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1716.SetStaticPosType ( 0 ) ;
	m_Sta1715.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1715.SetStaticPosType ( 0 ) ;
	m_Sta1714.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1714.SetStaticPosType ( 0 ) ;
	m_Sta1713.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1713.SetStaticPosType ( 0 ) ;
	m_Sta1964.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1964.SetStaticPosType ( 0 ) ;
	m_Sta1392.Init ( rect.left, rect.top, 3, NULL, "TeamMate" ) ;
	m_Sta1392.SetBkOffset ( 5, 5 ) ;
	m_Sta1399.Init ( rect.left, rect.top, 3, NULL, "TeamMate" ) ;
	m_Sta1399.SetBkOffset ( 5, 5 ) ;
	m_Sta1397.Init ( rect.left, rect.top, 3, NULL, "TeamMate" ) ;
	m_Sta1397.SetBkOffset ( 5, 5 ) ;
	m_Sta1398.Init ( rect.left, rect.top, 3, NULL, "TeamMate" ) ;
	m_Sta1398.SetBkOffset ( 5, 5 ) ;
	m_Sta1396.Init ( rect.left, rect.top, 3, NULL, "TeamMate" ) ;
	m_Sta1396.SetBkOffset ( 5, 5 ) ;
	m_pStaMember[0] = &m_Sta1392 ;
	m_pStaMember[1] = &m_Sta1396 ;
	m_pStaMember[2] = &m_Sta1397 ;
	m_pStaMember[3] = &m_Sta1398 ;
	m_pStaMember[4] = &m_Sta1399 ;
	m_Sta1711.Init ( rect.left, rect.top, 1, "DelEnemyBtn" ) ;
	m_Sta1712.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1391.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1391.SetStaticPosType ( 0 ) ;
	m_Sta1709.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1710.Init ( rect.left, rect.top, 1, "DelEnemyBtn" ) ;
	m_Sta1394.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1394.SetStaticPosType ( 0 ) ;
	m_Sta2024.Init ( rect.left, rect.top, 1, "DelEnemyBtn" ) ;

	m_ImgFace.Init ( rect.left, rect.top, NULL, FACE_IMAGE ) ;
	m_ImgNobility.Init ( rect.left, rect.top, NULL, 2 ) ;
	m_BtnXp.Init ( rect.left, rect.top, "DelEnemyBtn" ) ;
	m_ChkForbid.Init ( rect.left, rect.top, "PublicBtnChecked", 2 ) ;
	m_ChkAutoInvite.Init ( rect.left, rect.top, "PublicBtnChecked", 2 ) ;
	m_BtnLeader.Init ( rect.left, rect.top, "PublicSelectD" ) ;
	m_BtnMember4.Init ( rect.left, rect.top, "PublicSelectD" ) ;
	m_BtnMember3.Init ( rect.left, rect.top, "PublicSelectD" ) ;
	m_BtnMember2.Init ( rect.left, rect.top, "PublicSelectD" ) ;
	m_BtnMember1.Init ( rect.left, rect.top, "PublicSelectD" ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp" ) ;
	m_BtnAllot.Init ( rect.left, rect.top, "PublicSelectD" ) ;
	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose" ) ;
	m_BtnJoin.Init ( rect.left, rect.top, "SynJoinBtn" ) ;
	m_BtnReturn.Init ( rect.left, rect.top, "return" ) ;

	m_Sta1390.SetWindowText ( GameDataSetQuery()->GetStr ( 61115 ) ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 61114 ) ) ;
	m_Sta1713.SetWindowText ( GameDataSetQuery()->GetStr ( 61115 ) ) ;
	m_Sta1714.SetWindowText ( GameDataSetQuery()->GetStr ( 61115 ) ) ;
	m_Sta1715.SetWindowText ( GameDataSetQuery()->GetStr ( 61115 ) ) ;
	m_Sta1716.SetWindowText ( GameDataSetQuery()->GetStr ( 61115 ) ) ;
	m_Sta1712.SetWindowText ( GameDataSetQuery()->GetStr ( 61118 ) ) ;

	m_MenuGroupInfo.Register ( CMenuGroupInfo::IDD, this, 0, 0 ) ;
	m_MenuGroupInfo.SetData68 ( 0x57 ) ;
	m_MenuGroupInfo.ShowWindow ( SW_SHOW ) ;
	m_MenuGroupInfo.EnableWindow ( false ) ;
	m_MenuGroup.Register ( CMenuGroup::IDD, this, 0, 0 ) ;
	m_MenuGroup.SetParentWnd ( CDlgGroupInfo::GetParent () ) ;
	m_MenuGroup.ShowWindow ( SW_SHOW ) ;
	m_MenuGroup.EnableWindow ( false ) ;

	m_strBg = "TeamBg" ;

	return TRUE;
}

void CDlgGroupInfo::OnBtnHelp()
{
}

void CDlgGroupInfo::ShowMemberMenu(int nIndex, CWnd* pBtn)
{
	if ( m_idMember[nIndex - 1] == 0 )
		return ;
	if ( !m_MenuGroupInfo.IsWindowEnabled () )
	{
		if ( m_MenuGroup.IsWindowEnabled () )
			m_MenuGroup.EnableWindow ( false ) ;
		CRect rectBtn, rect ;
		pBtn->GetWindowRect ( rectBtn ) ;
		CDlgGroupInfo::GetDlgRect ( rect ) ;
		m_MenuGroupInfo.MoveWindow ( rectBtn.right - m_nMenuWidth - rect.left, rectBtn.top - m_nMenuHeight - rect.top,
									 m_nMenuWidth, m_nMenuHeight, false ) ;
		m_MenuGroupInfo.EnableWindow ( true ) ;
		m_btMenuIndex = ( BYTE )nIndex ;
	}
	else if ( m_idMember[nIndex - 1] != 0 )
		m_MenuGroupInfo.EnableWindow ( false ) ;
}

void CDlgGroupInfo::OnBtnMember1()
{
	this->ShowMemberMenu ( 1, &m_BtnMember1 ) ;
}

void CDlgGroupInfo::OnBtnMember2()
{
	this->ShowMemberMenu ( 2, &m_BtnMember1 ) ;
}

void CDlgGroupInfo::OnBtnMember3()
{
	this->ShowMemberMenu ( 3, &m_BtnMember1 ) ;
}

void CDlgGroupInfo::OnBtnMember4()
{
	this->ShowMemberMenu ( 4, &m_BtnMember1 ) ;
}

void CDlgGroupInfo::OnBtnLeader()
{
	this->ShowMemberMenu ( 5, &m_BtnLeader ) ;
}

void CDlgGroupInfo::OnChkAutoInvite()
{
	if ( g_objHero.IsTeamLeader () )
	{
		if ( m_ChkAutoInvite.GetCheckValue () )
			g_objHero.SetAutoJoin ( true ) ;
		else
			g_objHero.SetAutoJoin ( false ) ;
	}
}

void CDlgGroupInfo::OnChkForbid()
{
	if ( g_objHero.IsTeamLeader () )
	{
		if ( m_ChkForbid.GetCheckValue () )
			g_objHero.TeamClose () ;
		else
			g_objHero.TeamOpen () ;
	}
}

void CDlgGroupInfo::OnBtnAllot()
{
	if ( !m_MenuGroup.m_bShow )
	{
		CRect rectBtn, rect, rectMenu ;
		m_BtnAllot.GetWindowRect ( rectBtn ) ;
		CDlgGroupInfo::GetDlgRect ( rect ) ;
		m_MenuGroup.GetDlgRect ( rectMenu ) ;
		m_MenuGroup.MoveWindow ( rectBtn.right - rectMenu.right - rect.left + rectMenu.left, rectBtn.bottom - rect.top,
								 rectMenu.right - rectMenu.left, rectMenu.bottom - rectMenu.top, false ) ;
		if ( g_objHero.IsTeamLeader () )
			m_MenuGroup.SetEnable ( true ) ;
		else
			m_MenuGroup.SetEnable ( false ) ;
		if ( m_MenuGroupInfo.IsWindowEnabled () )
		{
			m_btMenuIndex = 0 ;
			m_MenuGroupInfo.EnableWindow ( false ) ;
		}
	}
	m_MenuGroup.EnableWindow ( !m_MenuGroup.m_bShow ) ;
}

void CDlgGroupInfo::ResetChecks()
{
	if ( !g_objHero.IsTeamLeader () )
		return ;
	m_MenuGroup.m_GroupChkMoney.SetCheckValue ( 1 ) ;
	m_MenuGroup.m_GroupChkItem.SetCheckValue ( 0 ) ;
	m_MenuGroup.m_GroupChkStop.SetCheckValue ( 0 ) ;
	m_MenuGroup.m_GroupChkJoin.SetCheckValue ( 0 ) ;
	m_MenuGroup.m_GroupChkOther.SetCheckValue ( 0 ) ;
	m_ChkAutoInvite.SetCheckValue ( 0 ) ;
	m_ChkForbid.SetCheckValue ( 0 ) ;
	g_objHero.SetTeamMoneyAccess ( m_MenuGroup.m_GroupChkMoney.GetCheckValue () ) ;
	g_objHero.SetTeamItemAccess ( m_MenuGroup.m_GroupChkItem.GetCheckValue () ) ;
	g_objHero.SetTeamGemAccess ( m_MenuGroup.m_GroupChkStop.GetCheckValue () ) ;
	g_objHero.TeamOpen () ;
}

BOOL CDlgGroupInfo::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return true ;
	IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, m_strBg.c_str (), EXIGENCE_IMMEDIATE ) ;
	if ( ShowAni == NULL )
		return false ;
	ShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;

	char szText[64] ;
	sprintf ( szText, "%d", g_objHero.m_dwData1D70 ) ;
	m_Sta1393.SetWindowText ( szText ) ;
	DWORD dwTime = 0 ;
	if ( m_nViewMode == 0 )
		dwTime = ::ServerSecond () - m_dwCreateTime ;
	else if ( m_nViewMode == 1 )
		dwTime = ::ServerSecond () - m_dwViewTime ;
	DWORD dwHour = dwTime / 3600 ;
	sprintf ( szText, "%0d:%0d:%0d", dwHour, ( dwTime - dwHour * 3600 ) / 60, dwTime % 60 ) ;
	m_Sta1391.SetWindowText ( szText ) ;

	m_ImgFace.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_ImgNobility.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta1965.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta1393.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta1389.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta1964.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta1392.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta1399.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta1397.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta1398.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta1396.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_Sta1390.IsWindowEnabled () )
		m_Sta1390.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_Sta1716.IsWindowEnabled () )
		m_Sta1716.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_Sta1715.IsWindowEnabled () )
		m_Sta1715.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_Sta1714.IsWindowEnabled () )
		m_Sta1714.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_Sta1713.IsWindowEnabled () )
		m_Sta1713.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta1712.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta1391.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta1709.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta1394.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_ChkForbid.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_ChkAutoInvite.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnLeader.IsWindowEnabled () )
		m_BtnLeader.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnMember4.IsWindowEnabled () )
		m_BtnMember4.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnMember3.IsWindowEnabled () )
		m_BtnMember3.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnMember2.IsWindowEnabled () )
		m_BtnMember2.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnMember1.IsWindowEnabled () )
		m_BtnMember1.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnReturn.IsWindowEnabled () )
		m_BtnReturn.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnJoin.IsWindowEnabled () )
		m_BtnJoin.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnAllot.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_MenuGroupInfo.m_bShow )
		m_MenuGroupInfo.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_MenuGroup.m_bShow )
		m_MenuGroup.Show ( m_Pnt.x, m_Pnt.y ) ;
	this->ShowMemberTip () ;
	return true ;
}

void CDlgGroupInfo::UpdateInfo()
{
	ResetInfo () ;
	char szText[256] = "" ;
	int nMinNobility = 9999 ;
	for ( int i = 0; i < g_objHero.GetTeamMemberAmount (); i++ )
	{
		TeamMemberInfo* pInfo = g_objHero.GetTeamMemberInfo ( i ) ;
		if ( pInfo == NULL )
			continue ;
		if ( pInfo->ucNobility != 0 && ( int )pInfo->ucNobility < nMinNobility )
			nMinNobility = pInfo->ucNobility ;
		if ( pInfo->usData30 == 20 )
			sprintf ( szText, "%-16s%-6d%-6s", pInfo->szName, pInfo->usData32, GifProfession ( pInfo->usData30 ) ) ;
		else
			sprintf ( szText, "%-16s%-6d%-s", pInfo->szName, pInfo->usData32, GifProfession ( pInfo->usData30 ) ) ;
		CMyStatic* pSta = NULL ;
		switch ( i )
		{
		case 0:	pSta = &m_Sta1392 ;	break ;
		case 1:	pSta = &m_Sta1396 ;	break ;
		case 2:	pSta = &m_Sta1397 ;	break ;
		case 3:	pSta = &m_Sta1398 ;	break ;
		case 4:	pSta = &m_Sta1399 ;	break ;
		}
		if ( pSta )
		{
			pSta->SetWindowText ( szText ) ;
			if ( pInfo->id == g_objHero.GetID () )
				pSta->SetFontColor ( 0xFF00F0FF ) ;
			else
				pSta->SetFontColor ( i == 0 ? 0xFFFFFFFF : 0xC69608 ) ;
		}
		if ( i == 0 )
			m_idMember[4] = pInfo->id ;
		else
			m_idMember[i - 1] = pInfo->id ;
	}

	TeamMemberInfo* pInfo = g_objHero.GetTeamMemberInfo ( 0 ) ;
	if ( pInfo == NULL )
	{
		this->EnableWindow ( false ) ;
		return ;
	}
	if ( pInfo->ucNobility != 0 && ( int )pInfo->ucNobility < nMinNobility )
		nMinNobility = pInfo->ucNobility ;
	const ChawDetailInfo* pTitle = RoleDataQueryEx()->GetChawDetail ( nMinNobility ) ;
	if ( pTitle )
		m_Sta1394.SetWindowText ( pTitle->strText[0].c_str () ) ;
	else
		m_Sta1394.SetWindowText ( GameDataSetQuery()->GetStr ( 10550 ) ) ;
	DWORD dwColor = ( DWORD )strtol ( GameDataSetQuery()->GetStr ( 161023 ), NULL, 16 ) ;
	if ( dwColor == 0 )
		dwColor = 0xFC00FF ;
	switch ( nMinNobility )
	{
	case 0:	m_Sta1394.SetFontColor ( 0xFFC69608 ) ;	break ;
	case 1:	m_Sta1394.SetFontColor ( dwColor ) ;	break ;
	case 2:	m_Sta1394.SetFontColor ( dwColor ) ;	break ;
	case 3:	m_Sta1394.SetFontColor ( 0xFF00FF18 ) ;	break ;
	case 4:	m_Sta1394.SetFontColor ( 0xFFFF0000 ) ;	break ;
	case 5:	m_Sta1394.SetFontColor ( 0xFFFF8A00 ) ;	break ;
	}
	m_Sta1389.SetWindowText ( pInfo->szName ) ;
	sprintf ( szText, "%5d%s", pInfo->usData32, GifProfession ( pInfo->usData30 ) ) ;
	m_Sta1964.SetWindowText ( szText ) ;
	m_ImgFace.InsertImage ( NULL, pInfo->dwFace, pInfo->dwLook, true ) ;
	m_ImgNobility.RemoveImage () ;
	pTitle = RoleDataQueryEx()->GetChawDetail ( pInfo->ucNobility ) ;
	if ( pTitle )
		m_ImgNobility.InsertImage ( ( char * )pTitle->strText[2].c_str () ) ;
	else
		m_ImgNobility.InsertImage ( "InsigniaNoble01" ) ;
	m_ImgNobility.ChangeImageType ( 0 ) ;
	m_Sta1709.SetWindowText ( pInfo->szNobility ) ;
	m_Sta1965.SetWindowText ( pInfo->szData34 ) ;
	CRect rect ;
	m_MenuGroupInfo.GetDlgRect ( rect ) ;
	m_dwCreateTime = g_objHero.m_dwData17C0 ;
	if ( pInfo->id == g_objHero.GetID () )
	{
		m_ChkForbid.SetEnable ( true ) ;
		m_ChkAutoInvite.SetEnable ( true ) ;
		m_nMenuWidth = 91 ;
		m_nMenuHeight = 121 ;
		m_MenuGroupInfo.m_btMode = 1 ;
	}
	else
	{
		m_ChkForbid.SetEnable ( false ) ;
		m_ChkAutoInvite.SetEnable ( false ) ;
		g_objHero.GetTeamMemberInfoByID ( g_objHero.GetID () ) ;
		m_nMenuWidth = 91 ;
		m_nMenuHeight = 81 ;
		m_MenuGroupInfo.m_btMode = 2 ;
	}
	m_BtnReturn.EnableWindow ( false ) ;
	m_BtnJoin.EnableWindow ( false ) ;
	m_Sta1392.SetBkAni ( "TeamMate" ) ;
	m_Sta1399.SetBkAni ( "TeamMate" ) ;
	m_Sta1398.SetBkAni ( "TeamMate" ) ;
	m_Sta1397.SetBkAni ( "TeamMate" ) ;
	m_Sta1396.SetBkAni ( "TeamMate" ) ;
}

void CDlgGroupInfo::SetViewMode(int nMode)
{
	m_nViewMode = nMode ;
}

void CDlgGroupInfo::UpdateSearchInfo()
{
	ResetInfo () ;
	char szLevels[64] = "" ;
	char szText[256] ;
	char szNum[16] ;
	int nMinNobility = 9999 ;
	for ( int i = 0; i < g_objHero.QueryTeamSearch ()->GetMemberAmount (); i++ )
	{
		TeamSearchMemberInfo* pInfo = g_objHero.QueryTeamSearch ()->GetMemberByIndex ( i ) ;
		if ( pInfo == NULL )
			continue ;
		if ( pInfo->ucNobility != 0 && ( int )pInfo->ucNobility < nMinNobility )
			nMinNobility = pInfo->ucNobility ;
		sprintf ( szText, "%-16s%-6d%s", pInfo->szName, pInfo->usData22, GifProfession ( pInfo->usData20 ) ) ;
		CMyStatic* pSta = NULL ;
		switch ( i )
		{
		case 0:	pSta = &m_Sta1392 ;	break ;
		case 1:	pSta = &m_Sta1396 ;	break ;
		case 2:	pSta = &m_Sta1397 ;	break ;
		case 3:	pSta = &m_Sta1398 ;	break ;
		case 4:	pSta = &m_Sta1399 ;	break ;
		}
		if ( pSta )
		{
			pSta->SetWindowText ( szText ) ;
			if ( pInfo->id == g_objHero.GetID () )
				pSta->SetFontColor ( 0xFF00F0FF ) ;
			else
				pSta->SetFontColor ( i == 0 ? 0xFFFFFFFF : 0xC69608 ) ;
		}
		if ( i == 0 )
			m_idMember[4] = pInfo->id ;
		else
			m_idMember[i - 1] = pInfo->id ;
		sprintf ( szNum, "%-8d", pInfo->usData22 ) ;
		strcat ( szLevels, szNum ) ;
	}

	TeamSearchMemberInfo* pInfo = g_objHero.QueryTeamSearch ()->GetMemberByIndex ( 0 ) ;
	if ( pInfo == NULL )
	{
		this->EnableWindow ( false ) ;
		return ;
	}
	m_idSearchLeader = pInfo->id ;
	if ( pInfo->ucNobility != 0 && ( int )pInfo->ucNobility < nMinNobility )
		nMinNobility = pInfo->ucNobility ;
	const ChawDetailInfo* pTitle = RoleDataQueryEx()->GetChawDetail ( nMinNobility ) ;
	if ( pTitle )
		m_Sta1394.SetWindowText ( pTitle->strText[0].c_str () ) ;
	else
		m_Sta1394.SetWindowText ( GameDataSetQuery()->GetStr ( 10550 ) ) ;
	DWORD dwColor = ( DWORD )strtol ( GameDataSetQuery()->GetStr ( 161023 ), NULL, 16 ) ;
	if ( dwColor == 0 )
		dwColor = 0xFC00FF ;
	switch ( nMinNobility )
	{
	case 0:	m_Sta1394.SetFontColor ( 0xFFC69608 ) ;	break ;
	case 1:	m_Sta1394.SetFontColor ( dwColor ) ;	break ;
	case 2:	m_Sta1394.SetFontColor ( dwColor ) ;	break ;
	case 3:	m_Sta1394.SetFontColor ( 0xFF00FF18 ) ;	break ;
	case 4:	m_Sta1394.SetFontColor ( 0xFFFF0000 ) ;	break ;
	case 5:	m_Sta1394.SetFontColor ( 0xFFFF8A00 ) ;	break ;
	}
	m_Sta1389.SetWindowText ( pInfo->szName ) ;
	sprintf ( szText, "%5d%s", pInfo->usData22, GifProfession ( pInfo->usData20 ) ) ;
	m_Sta1964.SetWindowText ( szText ) ;
	m_ImgFace.InsertImage ( NULL, pInfo->dwFace, pInfo->dwLook, true ) ;
	m_ImgNobility.RemoveImage () ;
	pTitle = RoleDataQueryEx()->GetChawDetail ( pInfo->ucNobility ) ;
	if ( pTitle )
		m_ImgNobility.InsertImage ( ( char * )pTitle->strText[2].c_str () ) ;
	else
		m_ImgNobility.InsertImage ( "InsigniaNoble01" ) ;
	m_ImgNobility.ChangeImageType ( 0 ) ;
	m_Sta1709.SetWindowText ( pInfo->szNobility ) ;
	m_Sta1965.SetWindowText ( pInfo->szData24 ) ;
	CRect rect ;
	m_MenuGroupInfo.GetDlgRect ( rect ) ;
	m_Sta1390.EnableWindow ( false ) ;
	m_Sta1716.EnableWindow ( false ) ;
	m_Sta1715.EnableWindow ( false ) ;
	m_Sta1714.EnableWindow ( false ) ;
	m_Sta1713.EnableWindow ( false ) ;
	m_BtnLeader.EnableWindow ( false ) ;
	m_BtnMember4.EnableWindow ( false ) ;
	m_BtnMember3.EnableWindow ( false ) ;
	m_BtnMember2.EnableWindow ( false ) ;
	m_BtnMember1.EnableWindow ( false ) ;
	m_ChkForbid.SetEnable ( false ) ;
	m_ChkAutoInvite.SetEnable ( false ) ;
	m_BtnReturn.EnableWindow ( true ) ;
	m_BtnJoin.EnableWindow ( true ) ;
}

void CDlgGroupInfo::ResetInfo()
{
	m_btMenuIndex = 0 ;
	m_Sta1965.SetWindowText ( "" ) ;
	m_Sta1393.SetWindowText ( "" ) ;
	m_Sta1389.SetWindowText ( "" ) ;
	m_Sta1964.SetWindowText ( "" ) ;
	m_Sta1392.SetWindowText ( "" ) ;
	m_Sta1399.SetWindowText ( "" ) ;
	m_Sta1397.SetWindowText ( "" ) ;
	m_Sta1398.SetWindowText ( "" ) ;
	m_Sta1396.SetWindowText ( "" ) ;
	m_Sta1391.SetWindowText ( "" ) ;
	m_Sta1709.SetWindowText ( "" ) ;
	m_Sta1394.SetFontColor ( 0xC69608 ) ;
	for ( int i = 0; i < 5; i++ )
		m_idMember[i] = 0 ;
	m_Sta1392.SetBkAni ( "TeamredMate" ) ;
	m_Sta1399.SetBkAni ( "TeamredMate" ) ;
	m_Sta1398.SetBkAni ( "TeamredMate" ) ;
	m_Sta1397.SetBkAni ( "TeamredMate" ) ;
	m_Sta1396.SetBkAni ( "TeamredMate" ) ;
	m_Sta1390.EnableWindow ( true ) ;
	m_Sta1716.EnableWindow ( true ) ;
	m_Sta1715.EnableWindow ( true ) ;
	m_Sta1714.EnableWindow ( true ) ;
	m_Sta1713.EnableWindow ( true ) ;
	m_BtnLeader.EnableWindow ( true ) ;
	m_BtnMember4.EnableWindow ( true ) ;
	m_BtnMember3.EnableWindow ( true ) ;
	m_BtnMember2.EnableWindow ( true ) ;
	m_BtnMember1.EnableWindow ( true ) ;
}

void CDlgGroupInfo::OnBtnClose()
{
	GifPlaySound ( this, "SoundClose" ) ;
	this->EnableWindow ( false ) ;
}

void CDlgGroupInfo::OnLButtonDown(UINT nFlags, CPoint point)
{
	for ( int i = 0; i < 5; i++ )
	{
		CRect rect ;
		::GetWindowRect ( m_pStaMember[i]->m_hWnd, rect ) ;
		char szText[255] = "" ;
		char szName[128] = "" ;
		m_pStaMember[i]->GetWindowText ( szText, 255 ) ;
		if ( sscanf ( szText, "%s", szName ) != 1 )
			return ;
		if ( ( ::GetKeyState ( VK_MENU ) & 0xFF00 ) && m_pStaMember[i]->IsMouseFocus () && strlen ( szName ) != 0 )
		{
			m_strTalkName = szName ;
			::PostMessage ( CDlgGroupInfo::GetParent ()->m_hWnd, WM_MY_MESSAGE, 335, 87 ) ;
		}
	}
	CMyDialog::OnLButtonDown ( nFlags, point ) ;
}

static DWORD s_dwMemberTipBlink = 0 ;

void CDlgGroupInfo::ShowMemberTip()
{
	for ( int i = 0; i < 5; i++ )
	{
		s_dwMemberTipBlink++ ;
		DWORD dwPeriod = ( DWORD )strtol ( GameDataSetQuery()->GetStr ( 160158 ), NULL, 10 ) ;
		DWORD dwColor = ( dwPeriod >> 1 ) < s_dwMemberTipBlink % ( dwPeriod + 1 ) ? 0xFF0000FF : 0xFFFFFF00 ;
		char szText[255] = "" ;
		m_pStaMember[i]->GetWindowText ( szText, 255 ) ;
		if ( ( ::GetKeyState ( VK_MENU ) & 0xFF00 ) && m_pStaMember[i]->IsMouseFocus () && strlen ( szText ) != 0 )
		{
			CRect rect ;
			::GetWindowRect ( m_pStaMember[i]->m_hWnd, rect ) ;
			CDlgGroupInfo::ScreenToClient ( rect ) ;
			CMyBitmap::ShowRect ( m_Pnt.x + rect.left, m_Pnt.y + rect.top, m_Pnt.x + rect.right, m_Pnt.y + rect.bottom, dwColor ) ;
		}
	}
}

void CDlgGroupInfo::OnBtnReturn()
{
	::PostMessage ( CDlgGroupInfo::GetParent ()->m_hWnd, WM_MY_MESSAGE, 613, 0 ) ;
	this->EnableWindow ( false ) ;
}

void CDlgGroupInfo::OnBtnJoin()
{
	if ( m_idSearchLeader == 0 )
		return ;
	if ( g_objHero.m_objTeam.GetMemberInfoAmount () )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 127357 ) ) ;
		this->EnableWindow ( false ) ;
		return ;
	}
	CMsgTeam msg ;
	if ( msg.Create ( m_idSearchLeader, 34 ) )
	{
		msg.Send () ;
		::PostMessage ( CDlgGroupInfo::GetParent ()->m_hWnd, WM_MY_MESSAGE, 613, 0 ) ;
		this->EnableWindow ( false ) ;
	}
}

void CDlgGroupInfo::SetViewTime(DWORD dwTime)
{
	g_objHero.Ping ( true ) ;
	m_dwViewTime = dwTime ;
}
