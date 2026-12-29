#include "stdafx.h"
#include "myshell.h"
#include "DlgTeamList.h"

#include "Hero.h"
#include "TeamSearch.h"
#include "MsgTeam.h"
#include "MsgDataArray.h"
#include "GameMsg.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"
#include <stdlib.h>
#include <stdio.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgTeamList::CDlgTeamList(CWnd* pParent )
	: CMyDialog(CDlgTeamList::IDD, pParent)
{
	m_dwPage = 0 ;
	m_dwPageAmount = 0 ;
	for ( int i = 0 ; i < ROW_AMOUNT ; i ++ )
	{
		m_pBtnDetail[i] = NULL ;
		m_pBtnJoin[i] = NULL ;
		m_pStaActive[i] = NULL ;
		m_pStaMember[i] = NULL ;
		m_pStaLeader[i] = NULL ;
		m_pImgExp[i] = NULL ;
		m_pStaLeaderLabel[i] = NULL ;
		m_pStaMemberLabel[i] = NULL ;
		m_pStaActiveLabel[i] = NULL ;
	}
}


void CDlgTeamList::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2535, m_StaPage);
	DDX_Control(pDX, 3039, m_StaLeaderLabel1);
	DDX_Control(pDX, 3043, m_StaLeaderLabel2);
	DDX_Control(pDX, 3050, m_StaLeaderLabel3);
	DDX_Control(pDX, 3057, m_StaLeaderLabel4);
	DDX_Control(pDX, 3064, m_StaLeaderLabel5);
	DDX_Control(pDX, 3042, m_StaLeader1);
	DDX_Control(pDX, 3044, m_StaLeader2);
	DDX_Control(pDX, 3051, m_StaLeader3);
	DDX_Control(pDX, 3058, m_StaLeader4);
	DDX_Control(pDX, 3065, m_StaLeader5);
	DDX_Control(pDX, 3040, m_StaMemberLabel1);
	DDX_Control(pDX, 3046, m_StaMemberLabel2);
	DDX_Control(pDX, 3053, m_StaMemberLabel3);
	DDX_Control(pDX, 3060, m_StaMemberLabel4);
	DDX_Control(pDX, 3067, m_StaMemberLabel5);
	DDX_Control(pDX, 2525, m_StaMember1);
	DDX_Control(pDX, 2527, m_StaMember2);
	DDX_Control(pDX, 2529, m_StaMember3);
	DDX_Control(pDX, 2531, m_StaMember4);
	DDX_Control(pDX, 2533, m_StaMember5);
	DDX_Control(pDX, 3041, m_StaActiveLabel1);
	DDX_Control(pDX, 3047, m_StaActiveLabel2);
	DDX_Control(pDX, 3054, m_StaActiveLabel3);
	DDX_Control(pDX, 3161, m_StaActiveLabel4);
	DDX_Control(pDX, 3068, m_StaActiveLabel5);
	DDX_Control(pDX, 2526, m_StaActive1);
	DDX_Control(pDX, 2528, m_StaActive2);
	DDX_Control(pDX, 2530, m_StaActive3);
	DDX_Control(pDX, 2532, m_StaActive4);
	DDX_Control(pDX, 2534, m_StaActive5);
	DDX_Control(pDX, 3076, m_ImgExp5);
	DDX_Control(pDX, 3075, m_ImgExp4);
	DDX_Control(pDX, 3074, m_ImgExp3);
	DDX_Control(pDX, 3073, m_ImgExp2);
	DDX_Control(pDX, 3072, m_ImgExp1);
	DDX_Control(pDX, 3062, m_BtnDetail5);
	DDX_Control(pDX, 3055, m_BtnDetail4);
	DDX_Control(pDX, 3048, m_BtnDetail3);
	DDX_Control(pDX, 3037, m_BtnDetail2);
	DDX_Control(pDX, 3034, m_BtnDetail1);
	DDX_Control(pDX, 3063, m_BtnJoin5);
	DDX_Control(pDX, 3056, m_BtnJoin4);
	DDX_Control(pDX, 3049, m_BtnJoin3);
	DDX_Control(pDX, 3038, m_BtnJoin2);
	DDX_Control(pDX, 3035, m_BtnJoin1);
	DDX_Control(pDX, 1623, m_BtnPageUp);
	DDX_Control(pDX, 1624, m_BtnPageDown);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1180, m_BtnCloseX);
}


BEGIN_MESSAGE_MAP(CDlgTeamList, CMyDialog)
	ON_BN_CLICKED(1180, OnBtnCloseX)
	ON_BN_CLICKED(1623, OnBtnPageUp)
	ON_BN_CLICKED(1624, OnBtnPageDown)
END_MESSAGE_MAP()

BOOL CDlgTeamList::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	CRect rect ;
	this->GetDlgRect ( rect ) ;
	m_StaLeaderLabel1.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaLeaderLabel2.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaLeaderLabel3.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaLeaderLabel4.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaLeaderLabel5.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_pStaLeaderLabel[0] = &m_StaLeaderLabel1 ;
	m_pStaLeaderLabel[1] = &m_StaLeaderLabel2 ;
	m_pStaLeaderLabel[2] = &m_StaLeaderLabel3 ;
	m_pStaLeaderLabel[3] = &m_StaLeaderLabel4 ;
	m_pStaLeaderLabel[4] = &m_StaLeaderLabel5 ;
	m_StaLeader1.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaLeader2.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaLeader3.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaLeader4.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaLeader5.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_pStaLeader[0] = &m_StaLeader1 ;
	m_pStaLeader[1] = &m_StaLeader2 ;
	m_pStaLeader[2] = &m_StaLeader3 ;
	m_pStaLeader[3] = &m_StaLeader4 ;
	m_pStaLeader[4] = &m_StaLeader5 ;
	m_StaMemberLabel1.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaMemberLabel2.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaMemberLabel3.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaMemberLabel4.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaMemberLabel5.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_pStaMemberLabel[0] = &m_StaMemberLabel1 ;
	m_pStaMemberLabel[1] = &m_StaMemberLabel2 ;
	m_pStaMemberLabel[2] = &m_StaMemberLabel3 ;
	m_pStaMemberLabel[3] = &m_StaMemberLabel4 ;
	m_pStaMemberLabel[4] = &m_StaMemberLabel5 ;
	m_StaMember1.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaMember2.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaMember3.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaMember4.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaMember5.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_pStaMember[0] = &m_StaMember1 ;
	m_pStaMember[1] = &m_StaMember2 ;
	m_pStaMember[2] = &m_StaMember3 ;
	m_pStaMember[3] = &m_StaMember4 ;
	m_pStaMember[4] = &m_StaMember5 ;
	m_StaActiveLabel1.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaActiveLabel2.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaActiveLabel3.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaActiveLabel4.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaActiveLabel5.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_pStaActiveLabel[2] = &m_StaActiveLabel3 ;
	m_pStaActiveLabel[0] = &m_StaActiveLabel1 ;
	m_pStaActiveLabel[3] = &m_StaActiveLabel4 ;
	m_pStaActiveLabel[1] = &m_StaActiveLabel2 ;
	m_pStaActiveLabel[4] = &m_StaActiveLabel5 ;
	m_StaActive1.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaActive2.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaActive3.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaActive4.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaActive5.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_pStaActive[2] = &m_StaActive3 ;
	m_pStaActive[0] = &m_StaActive1 ;
	m_pStaActive[3] = &m_StaActive4 ;
	m_pStaActive[1] = &m_StaActive2 ;
	m_pStaActive[4] = &m_StaActive5 ;
	m_ImgExp5.Init ( rect.left, rect.top, "groseaEXP", 2, -1, "NULL" ) ;
	m_ImgExp4.Init ( rect.left, rect.top, "groseaEXP", 2, -1, "NULL" ) ;
	m_ImgExp3.Init ( rect.left, rect.top, "groseaEXP", 2, -1, "NULL" ) ;
	m_ImgExp2.Init ( rect.left, rect.top, "groseaEXP", 2, -1, "NULL" ) ;
	m_ImgExp1.Init ( rect.left, rect.top, "groseaEXP", 2, -1, "NULL" ) ;
	m_pImgExp[0] = &m_ImgExp1 ;
	m_pImgExp[4] = &m_ImgExp5 ;
	m_pImgExp[1] = &m_ImgExp2 ;
	m_pImgExp[2] = &m_ImgExp3 ;
	m_pImgExp[3] = &m_ImgExp4 ;
	m_BtnDetail5.Init ( rect.left, rect.top, "fh_xx", 0, 0, "NULL", 0 ) ;
	m_BtnDetail4.Init ( rect.left, rect.top, "fh_xx", 0, 0, "NULL", 0 ) ;
	m_BtnDetail3.Init ( rect.left, rect.top, "fh_xx", 0, 0, "NULL", 0 ) ;
	m_BtnDetail2.Init ( rect.left, rect.top, "fh_xx", 0, 0, "NULL", 0 ) ;
	m_BtnDetail1.Init ( rect.left, rect.top, "fh_xx", 0, 0, "NULL", 0 ) ;
	m_pBtnDetail[0] = &m_BtnDetail1 ;
	m_pBtnDetail[4] = &m_BtnDetail5 ;
	m_pBtnDetail[1] = &m_BtnDetail2 ;
	m_pBtnDetail[2] = &m_BtnDetail3 ;
	m_pBtnDetail[3] = &m_BtnDetail4 ;
	m_BtnJoin5.Init ( rect.left, rect.top, "SynJoinBtn", 0, 0, "NULL", 0 ) ;
	m_BtnJoin4.Init ( rect.left, rect.top, "SynJoinBtn", 0, 0, "NULL", 0 ) ;
	m_BtnJoin3.Init ( rect.left, rect.top, "SynJoinBtn", 0, 0, "NULL", 0 ) ;
	m_BtnJoin2.Init ( rect.left, rect.top, "SynJoinBtn", 0, 0, "NULL", 0 ) ;
	m_BtnJoin1.Init ( rect.left, rect.top, "SynJoinBtn", 0, 0, "NULL", 0 ) ;
	m_pBtnJoin[3] = &m_BtnJoin4 ;
	m_pBtnJoin[0] = &m_BtnJoin1 ;
	m_pBtnJoin[1] = &m_BtnJoin2 ;
	m_pBtnJoin[2] = &m_BtnJoin3 ;
	m_pBtnJoin[4] = &m_BtnJoin5 ;
	for ( int i = 0 ; i < ROW_AMOUNT ; i ++ )
	{
		m_pStaActive[i]->SetWindowText ( "" ) ;
		m_pStaMember[i]->SetWindowText ( "" ) ;
		m_pStaLeader[i]->SetWindowText ( "" ) ;
		m_pStaLeaderLabel[i]->SetWindowText ( GameDataSetQuery()->GetStr ( 127510 ) ) ;
		m_pStaMemberLabel[i]->SetWindowText ( GameDataSetQuery()->GetStr ( 127511 ) ) ;
		m_pStaActiveLabel[i]->SetWindowText ( GameDataSetQuery()->GetStr ( 127512 ) ) ;
	}
	m_BtnPageUp.Init ( rect.left, rect.top, "PublicTurnL", 0, 0, "NULL", 0 ) ;
	m_BtnPageDown.Init ( rect.left, rect.top, "PublicTurnR", 0, 0, "NULL", 0 ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp", 0, 0, "NULL", 0 ) ;
	m_BtnCloseX.Init ( rect.left, rect.top, "PublicBtnClose", 0, 0, "NULL", 0 ) ;
	m_StaPage.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_strBg = "grosealistdi2" ;
	return TRUE ;
}

BOOL CDlgTeamList::Show()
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
		for ( int i = 0 ; i < ROW_AMOUNT ; i ++ )
		{
			if ( m_pStaLeaderLabel[i]->IsWindowEnabled () )
				m_pStaLeaderLabel[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			if ( m_pStaMemberLabel[i]->IsWindowEnabled () )
				m_pStaMemberLabel[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			if ( m_pStaActiveLabel[i]->IsWindowEnabled () )
				m_pStaActiveLabel[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			if ( m_pBtnDetail[i]->IsWindowEnabled () )
				m_pBtnDetail[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			if ( m_pBtnJoin[i]->IsWindowEnabled () )
				m_pBtnJoin[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			if ( m_pStaActive[i]->IsWindowEnabled () )
				m_pStaActive[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			if ( m_pStaMember[i]->IsWindowEnabled () )
				m_pStaMember[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			if ( m_pStaLeader[i]->IsWindowEnabled () )
				m_pStaLeader[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			if ( m_pImgExp[i]->IsWindowEnabled () )
				m_pImgExp[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		}
		if ( m_BtnPageUp.IsWindowEnabled () )
			m_BtnPageUp.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnPageDown.IsWindowEnabled () )
			m_BtnPageDown.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaPage.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnCloseX.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

void CDlgTeamList::Refresh()
{
	CDlgTeamList::ClearRows () ;
	int nRow = 0 ;
	DWORD dwIndex = m_dwPage * 5 ;
	int nAmount = g_objHero.QueryTeamSearch ()->GetTeamAmount () ;
	m_dwPageAmount = nAmount / 5 ;
	if ( nAmount % 5 != 0 || nAmount == 0 )
		m_dwPageAmount = nAmount / 5 + 1 ;
	g_objHero.QueryTeamSearch ()->SortTeam () ;
	for ( ; dwIndex < ( m_dwPage + 1 ) * 5 && ( int )dwIndex < nAmount ; dwIndex ++ )
	{
		TeamSearchTeamInfo* pTeam = g_objHero.QueryTeamSearch ()->GetTeamByIndex ( dwIndex ) ;
		if ( pTeam == NULL )
			continue ;
		char szText[256] = "" ;
		const char* pszName = pTeam->strName.c_str () ;
		IGameDataSet* pDataSet = GameDataSetQuery () ;
		sprintf ( szText, pDataSet->GetStr ( 127519 ), pszName, pTeam->nLevel ) ;
		m_pStaLeader[nRow]->SetWindowText ( szText ) ;
		m_pStaLeader[nRow]->EnableWindow ( true ) ;
		char szMember[16] = "" ;
		sprintf ( szMember, "%d/%d", pTeam->nData18, pTeam->nData1C ) ;
		m_pStaMember[nRow]->SetWindowText ( szMember ) ;
		m_pStaMember[nRow]->EnableWindow ( true ) ;
		char szActive[16] = "" ;
		_itoa ( pTeam->nData20, szActive, 10 ) ;
		m_pStaActive[nRow]->SetWindowText ( szActive ) ;
		m_pStaActive[nRow]->EnableWindow ( true ) ;
		if ( pTeam->bData24 )
			m_pImgExp[nRow]->EnableWindow ( true ) ;
		m_pBtnDetail[nRow]->EnableWindow ( true ) ;
		m_pBtnJoin[nRow]->EnableWindow ( true ) ;
		m_pStaLeaderLabel[nRow]->EnableWindow ( true ) ;
		m_pStaMemberLabel[nRow]->EnableWindow ( true ) ;
		m_pStaActiveLabel[nRow]->EnableWindow ( true ) ;
		nRow ++ ;
		if ( nRow >= ROW_AMOUNT )
			break ;
	}
	char szPage[16] = "" ;
	sprintf ( szPage, "%d/%d", m_dwPage + 1, m_dwPageAmount ) ;
	m_StaPage.SetWindowText ( szPage ) ;
	m_BtnPageUp.EnableWindow ( true ) ;
	m_BtnPageDown.EnableWindow ( true ) ;
	if ( m_dwPage == 0 )
		m_BtnPageUp.EnableWindow ( false ) ;
	if ( m_dwPage >= m_dwPageAmount - 1 )
		m_BtnPageDown.EnableWindow ( false ) ;
}

void CDlgTeamList::ClearRows()
{
	for ( int i = 0 ; i < ROW_AMOUNT ; i ++ )
	{
		m_pStaActive[i]->SetWindowText ( "" ) ;
		m_pStaMember[i]->SetWindowText ( "" ) ;
		m_pStaLeader[i]->SetWindowText ( "" ) ;
		m_pBtnDetail[i]->EnableWindow ( false ) ;
		m_pBtnJoin[i]->EnableWindow ( false ) ;
		m_pStaActive[i]->EnableWindow ( false ) ;
		m_pStaMember[i]->EnableWindow ( false ) ;
		m_pStaLeader[i]->EnableWindow ( false ) ;
		m_pImgExp[i]->EnableWindow ( false ) ;
		m_pStaLeaderLabel[i]->EnableWindow ( false ) ;
		m_pStaMemberLabel[i]->EnableWindow ( false ) ;
		m_pStaActiveLabel[i]->EnableWindow ( false ) ;
	}
}

LRESULT CDlgTeamList::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE && wParam )
	{
		m_dwPage = 0 ;
		CDlgTeamList::Refresh () ;
	}
	return CMyDialog::WindowProc ( message, wParam, lParam ) ;
}

void CDlgTeamList::OnBtnPageUp()
{
	if ( m_dwPage > 0 )
	{
		m_dwPage = m_dwPage - 1 ;
		CDlgTeamList::Refresh () ;
	}
}

void CDlgTeamList::OnBtnPageDown()
{
	ITeamSearch* pTeamSearch = g_objHero.QueryTeamSearch () ;
	DWORD dwNext = m_dwPage + 1 ;
	if ( dwNext * 5 < ( DWORD )pTeamSearch->GetTeamAmount () )
	{
		m_dwPage = dwNext ;
		CDlgTeamList::Refresh () ;
	}
}

BOOL CDlgTeamList::PreTranslateMessage(MSG* pMsg)
{
	if ( pMsg->message == WM_LBUTTONUP )
	{
		CPoint pt ;
		::GetCursorPos ( &pt ) ;
		for ( int i = 0 ; i < ROW_AMOUNT ; i ++ )
		{
			CRect rc ;
			if ( m_pBtnJoin[i] && m_pBtnJoin[i]->IsWindowEnabled () )
			{
				::GetWindowRect ( m_pBtnJoin[i]->m_hWnd, rc ) ;
				if ( ::PtInRect ( rc, pt ) )
				{
					CDlgTeamList::Join ( i ) ;
					break ;
				}
			}
			if ( m_pBtnDetail[i] && m_pBtnDetail[i]->IsWindowEnabled () )
			{
				::GetWindowRect ( m_pBtnDetail[i]->m_hWnd, rc ) ;
				if ( ::PtInRect ( rc, pt ) )
				{
					CDlgTeamList::Detail ( i ) ;
					break ;
				}
			}
		}
	}
	return CMyDialog::PreTranslateMessage ( pMsg ) ;
}

void CDlgTeamList::Join(int nRow)
{
	TeamSearchTeamInfo* pTeam = g_objHero.QueryTeamSearch ()->GetTeamByIndex ( m_dwPage * 5 + nRow ) ;
	if ( pTeam == NULL )
		return ;
	if ( g_objHero.m_objTeam.GetMemberInfoAmount () )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 127357 ), 2005, 0xFF0000, 0, 0, 0 ) ;
		::PostCmd ( CMD_NORMAL + 456, 0 ) ;
		return ;
	}
	CMsgTeam msg ;
	if ( msg.Create ( pTeam->idLeader, 34 ) )
		msg.Send () ;
}

void CDlgTeamList::Detail(int nRow)
{
	TeamSearchTeamInfo* pTeam = g_objHero.QueryTeamSearch ()->GetTeamByIndex ( m_dwPage * 5 + nRow ) ;
	if ( pTeam == NULL )
		return ;
	DWORD dwLeader = pTeam->idLeader ;
	CMsgDataArray msg ;
	if ( msg.Create ( 0xDA, 1, &dwLeader ) )
		msg.Send () ;
}

void CDlgTeamList::OnBtnCloseX()
{
	EnableWindow ( false ) ;
}
