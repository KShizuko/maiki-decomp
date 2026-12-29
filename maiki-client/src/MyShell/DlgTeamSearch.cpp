#include "stdafx.h"
#include "myshell.h"
#include "DlgTeamSearch.h"

#include "Hero.h"
#include "GameMsg.h"
#include "MsgTeam.h"
#include "MsgPlayer.h"
#include "TeamSearch.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	TSR_MSGTEAM_INVITE		= 36 ;

CDlgTeamSearch::CDlgTeamSearch(CWnd* pParent )
	: CMyDialog(CDlgTeamSearch::IDD, pParent)
{
	m_nCurPage = 0 ;
	m_nPageAmount = 0 ;
	for ( int i = 0; i < TEAMSEARCH_PAGE_AMOUNT; i++ )
	{
		m_pImgExp[i] = NULL ;
		m_pStaName[i] = NULL ;
		m_pStaLev[i] = NULL ;
		m_pBtnDetail[i] = NULL ;
		m_pBtnInvite[i] = NULL ;
	}
}


void CDlgTeamSearch::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 3061, m_StaPage);
	DDX_Control(pDX, 3060, m_BtnTurnL);
	DDX_Control(pDX, 3062, m_BtnTurnR);
	DDX_Control(pDX, 3031, m_StaNameTitle);
	DDX_Control(pDX, 1475, m_StaName1);
	DDX_Control(pDX, 1476, m_StaName2);
	DDX_Control(pDX, 1477, m_StaName3);
	DDX_Control(pDX, 1478, m_StaName4);
	DDX_Control(pDX, 1479, m_StaName5);
	DDX_Control(pDX, 1480, m_StaName6);
	DDX_Control(pDX, 1481, m_StaName7);
	DDX_Control(pDX, 1482, m_StaName8);
	DDX_Control(pDX, 1483, m_StaName9);
	DDX_Control(pDX, 1484, m_StaName10);
	DDX_Control(pDX, 3032, m_StaLevTitle);
	DDX_Control(pDX, 1439, m_StaLev1);
	DDX_Control(pDX, 1440, m_StaLev2);
	DDX_Control(pDX, 1441, m_StaLev3);
	DDX_Control(pDX, 1442, m_StaLev4);
	DDX_Control(pDX, 1443, m_StaLev5);
	DDX_Control(pDX, 1444, m_StaLev6);
	DDX_Control(pDX, 1445, m_StaLev7);
	DDX_Control(pDX, 1446, m_StaLev8);
	DDX_Control(pDX, 1447, m_StaLev9);
	DDX_Control(pDX, 1448, m_StaLev10);
	DDX_Control(pDX, 3071, m_ImgExp1);
	DDX_Control(pDX, 3072, m_ImgExp2);
	DDX_Control(pDX, 3073, m_ImgExp3);
	DDX_Control(pDX, 3074, m_ImgExp4);
	DDX_Control(pDX, 3075, m_ImgExp5);
	DDX_Control(pDX, 3076, m_ImgExp6);
	DDX_Control(pDX, 3077, m_ImgExp7);
	DDX_Control(pDX, 3078, m_ImgExp8);
	DDX_Control(pDX, 3079, m_ImgExp9);
	DDX_Control(pDX, 3080, m_ImgExp10);
	DDX_Control(pDX, 3134, m_BtnInvite1);
	DDX_Control(pDX, 3135, m_BtnInvite2);
	DDX_Control(pDX, 3136, m_BtnInvite3);
	DDX_Control(pDX, 3137, m_BtnInvite4);
	DDX_Control(pDX, 3138, m_BtnInvite5);
	DDX_Control(pDX, 3139, m_BtnInvite6);
	DDX_Control(pDX, 3140, m_BtnInvite7);
	DDX_Control(pDX, 3141, m_BtnInvite8);
	DDX_Control(pDX, 3142, m_BtnInvite9);
	DDX_Control(pDX, 3143, m_BtnInvite10);
	DDX_Control(pDX, 3033, m_BtnDetail1);
	DDX_Control(pDX, 3034, m_BtnDetail2);
	DDX_Control(pDX, 3035, m_BtnDetail3);
	DDX_Control(pDX, 3036, m_BtnDetail4);
	DDX_Control(pDX, 3037, m_BtnDetail5);
	DDX_Control(pDX, 3038, m_BtnDetail6);
	DDX_Control(pDX, 3039, m_BtnDetail7);
	DDX_Control(pDX, 3040, m_BtnDetail8);
	DDX_Control(pDX, 3041, m_BtnDetail9);
	DDX_Control(pDX, 3042, m_BtnDetail10);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1181, m_BtnCloseX);
	DDX_Control(pDX, 1180, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgTeamSearch, CMyDialog)
	ON_BN_CLICKED(1181, OnBtnCloseX)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(3060, OnBtnTurnL)
	ON_BN_CLICKED(3062, OnBtnTurnR)
END_MESSAGE_MAP()

BOOL CDlgTeamSearch::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_StaNameTitle.Init(rect.left, rect.top);
	m_StaName1.Init(rect.left, rect.top);
	m_StaName2.Init(rect.left, rect.top);
	m_StaName3.Init(rect.left, rect.top);
	m_StaName4.Init(rect.left, rect.top);
	m_StaName5.Init(rect.left, rect.top);
	m_StaName6.Init(rect.left, rect.top);
	m_StaName7.Init(rect.left, rect.top);
	m_StaName8.Init(rect.left, rect.top);
	m_StaName9.Init(rect.left, rect.top);
	m_StaName10.Init(rect.left, rect.top);
	m_pStaName[0] = &m_StaName1;	m_pStaName[1] = &m_StaName2;	m_pStaName[2] = &m_StaName3;	m_pStaName[3] = &m_StaName4;	m_pStaName[4] = &m_StaName5;
	m_pStaName[5] = &m_StaName6;	m_pStaName[6] = &m_StaName7;	m_pStaName[7] = &m_StaName8;	m_pStaName[8] = &m_StaName9;	m_pStaName[9] = &m_StaName10;

	m_StaLevTitle.Init(rect.left, rect.top);
	m_StaLev1.Init(rect.left, rect.top);
	m_StaLev2.Init(rect.left, rect.top);
	m_StaLev3.Init(rect.left, rect.top);
	m_StaLev4.Init(rect.left, rect.top);
	m_StaLev5.Init(rect.left, rect.top);
	m_StaLev6.Init(rect.left, rect.top);
	m_StaLev7.Init(rect.left, rect.top);
	m_StaLev8.Init(rect.left, rect.top);
	m_StaLev9.Init(rect.left, rect.top);
	m_StaLev10.Init(rect.left, rect.top);
	m_pStaLev[0] = &m_StaLev1;	m_pStaLev[1] = &m_StaLev2;	m_pStaLev[2] = &m_StaLev3;	m_pStaLev[3] = &m_StaLev4;	m_pStaLev[4] = &m_StaLev5;
	m_pStaLev[5] = &m_StaLev6;	m_pStaLev[6] = &m_StaLev7;	m_pStaLev[7] = &m_StaLev8;	m_pStaLev[8] = &m_StaLev9;	m_pStaLev[9] = &m_StaLev10;

	m_ImgExp1.Init(rect.left, rect.top, "groseaEXP", BG_IMAGE);
	m_ImgExp2.Init(rect.left, rect.top, "groseaEXP", BG_IMAGE);
	m_ImgExp3.Init(rect.left, rect.top, "groseaEXP", BG_IMAGE);
	m_ImgExp4.Init(rect.left, rect.top, "groseaEXP", BG_IMAGE);
	m_ImgExp5.Init(rect.left, rect.top, "groseaEXP", BG_IMAGE);
	m_ImgExp6.Init(rect.left, rect.top, "groseaEXP", BG_IMAGE);
	m_ImgExp7.Init(rect.left, rect.top, "groseaEXP", BG_IMAGE);
	m_ImgExp8.Init(rect.left, rect.top, "groseaEXP", BG_IMAGE);
	m_ImgExp9.Init(rect.left, rect.top, "groseaEXP", BG_IMAGE);
	m_ImgExp10.Init(rect.left, rect.top, "groseaEXP", BG_IMAGE);
	m_pImgExp[0] = &m_ImgExp1;	m_pImgExp[1] = &m_ImgExp2;	m_pImgExp[2] = &m_ImgExp3;	m_pImgExp[3] = &m_ImgExp4;	m_pImgExp[4] = &m_ImgExp5;
	m_pImgExp[5] = &m_ImgExp6;	m_pImgExp[6] = &m_ImgExp7;	m_pImgExp[7] = &m_ImgExp8;	m_pImgExp[8] = &m_ImgExp9;	m_pImgExp[9] = &m_ImgExp10;

	m_BtnInvite1.Init(rect.left, rect.top, "groseainvite");
	m_BtnInvite2.Init(rect.left, rect.top, "groseainvite");
	m_BtnInvite3.Init(rect.left, rect.top, "groseainvite");
	m_BtnInvite4.Init(rect.left, rect.top, "groseainvite");
	m_BtnInvite5.Init(rect.left, rect.top, "groseainvite");
	m_BtnInvite6.Init(rect.left, rect.top, "groseainvite");
	m_BtnInvite7.Init(rect.left, rect.top, "groseainvite");
	m_BtnInvite8.Init(rect.left, rect.top, "groseainvite");
	m_BtnInvite9.Init(rect.left, rect.top, "groseainvite");
	m_BtnInvite10.Init(rect.left, rect.top, "groseainvite");
	m_pBtnInvite[0] = &m_BtnInvite1;
	m_pBtnInvite[1] = &m_BtnInvite2;
	m_pBtnInvite[2] = &m_BtnInvite3;
	m_pBtnInvite[3] = &m_BtnInvite4;
	m_pBtnInvite[4] = &m_BtnInvite5;
	m_pBtnInvite[5] = &m_BtnInvite6;
	m_pBtnInvite[6] = &m_BtnInvite7;
	m_pBtnInvite[7] = &m_BtnInvite8;
	m_pBtnInvite[8] = &m_BtnInvite9;
	m_pBtnInvite[9] = &m_BtnInvite10;

	m_BtnDetail1.Init(rect.left, rect.top, "fh_xx");
	m_BtnDetail2.Init(rect.left, rect.top, "fh_xx");
	m_BtnDetail3.Init(rect.left, rect.top, "fh_xx");
	m_BtnDetail4.Init(rect.left, rect.top, "fh_xx");
	m_BtnDetail5.Init(rect.left, rect.top, "fh_xx");
	m_BtnDetail6.Init(rect.left, rect.top, "fh_xx");
	m_BtnDetail7.Init(rect.left, rect.top, "fh_xx");
	m_BtnDetail8.Init(rect.left, rect.top, "fh_xx");
	m_BtnDetail9.Init(rect.left, rect.top, "fh_xx");
	m_BtnDetail10.Init(rect.left, rect.top, "fh_xx");
	m_pBtnDetail[0] = &m_BtnDetail1;
	m_pBtnDetail[1] = &m_BtnDetail2;
	m_pBtnDetail[2] = &m_BtnDetail3;
	m_pBtnDetail[3] = &m_BtnDetail4;
	m_pBtnDetail[4] = &m_BtnDetail5;
	m_pBtnDetail[5] = &m_BtnDetail6;
	m_pBtnDetail[6] = &m_BtnDetail7;
	m_pBtnDetail[7] = &m_BtnDetail8;
	m_pBtnDetail[8] = &m_BtnDetail9;
	m_pBtnDetail[9] = &m_BtnDetail10;
	m_BtnHelp.Init(rect.left, rect.top, "PublicBtnHelp");
	m_BtnCloseX.Init(rect.left, rect.top, "PublicBtnClose");
	m_BtnClose.Init(rect.left, rect.top, "PublicClose");
	m_BtnTurnL.Init(rect.left, rect.top, "PublicTurnL");
	m_BtnTurnR.Init(rect.left, rect.top, "PublicTurnR");
	m_StaPage.Init(rect.left, rect.top);

	for ( int i = 0; i < TEAMSEARCH_PAGE_AMOUNT; i++ )
	{
		MYASSERT ( m_pImgExp[i] ) ;
		MYASSERT ( m_pStaName[i] ) ;
		MYASSERT ( m_pStaLev[i] ) ;
		MYASSERT ( m_pBtnDetail[i] ) ;
		MYASSERT ( m_pBtnInvite[i] ) ;
		m_pStaName[i]->SetFontName ( 1 ) ;
		m_pStaLev[i]->SetFontName ( 2 ) ;
	}
	m_StaNameTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 127513 ) ) ;
	m_StaLevTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 127514 ) ) ;
	m_strBg = "groseaclewdi2" ;
	return TRUE;
}

BOOL CDlgTeamSearch::Show()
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

		m_StaNameTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaLevTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnCloseX.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		for ( int i = 0; i < TEAMSEARCH_PAGE_AMOUNT; i++ )
		{
			if ( m_pImgExp[i]->IsWindowEnabled () )
				m_pImgExp[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			if ( m_pStaName[i]->IsWindowEnabled () )
				m_pStaName[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			if ( m_pStaLev[i]->IsWindowEnabled () )
				m_pStaLev[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			if ( m_pBtnDetail[i]->IsWindowEnabled () )
				m_pBtnDetail[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			if ( m_pBtnInvite[i]->IsWindowEnabled () )
				m_pBtnInvite[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		}
		m_StaPage.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnTurnL.IsWindowEnabled () )
			m_BtnTurnL.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnTurnR.IsWindowEnabled () )
			m_BtnTurnR.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

void CDlgTeamSearch::HideList()
{
	for ( int i = 0; i < TEAMSEARCH_PAGE_AMOUNT; i++ )
	{
		m_pBtnDetail[i]->EnableWindow ( false ) ;
		m_pBtnInvite[i]->EnableWindow ( false ) ;
		m_pStaName[i]->EnableWindow ( false ) ;
		m_pStaLev[i]->EnableWindow ( false ) ;
		m_pImgExp[i]->EnableWindow ( false ) ;
	}
}

void CDlgTeamSearch::UpdateList()
{
	this->HideList () ;
	int nRow = 0 ;
	int i = m_nCurPage * TEAMSEARCH_PAGE_AMOUNT ;
	int nAmount = g_objHero.QueryTeamSearch()->GetPlayerAmount () ;
	m_nPageAmount = nAmount / TEAMSEARCH_PAGE_AMOUNT ;
	if ( nAmount % TEAMSEARCH_PAGE_AMOUNT != 0 || nAmount == 0 )
		m_nPageAmount++ ;
	for ( ; ( DWORD )i < ( m_nCurPage + 1 ) * TEAMSEARCH_PAGE_AMOUNT; i++ )
	{
		if ( i >= nAmount )
			break ;
		const TeamSearchPlayerInfo* pInfo = g_objHero.QueryTeamSearch()->GetPlayerByIndex ( i ) ;
		if ( pInfo )
		{
			m_pStaName[nRow]->SetWindowText ( pInfo->strName.c_str () ) ;
			m_pStaName[nRow]->EnableWindow ( true ) ;
			char szLevel[16] = "" ;
			_itoa ( pInfo->nLevel, szLevel, 10 ) ;
			m_pStaLev[nRow]->SetWindowText ( szLevel ) ;
			m_pStaLev[nRow]->EnableWindow ( true ) ;
			if ( pInfo->bExpDouble )
				m_pImgExp[nRow]->EnableWindow ( true ) ;
			m_pBtnDetail[nRow]->EnableWindow ( true ) ;
			m_pBtnInvite[nRow]->EnableWindow ( true ) ;
			nRow++ ;
			if ( nRow >= TEAMSEARCH_PAGE_AMOUNT )
				break ;
		}
	}
	char szPage[16] = "" ;
	sprintf ( szPage, "%d/%d", m_nCurPage + 1, m_nPageAmount ) ;
	m_StaPage.SetWindowText ( szPage ) ;
	m_BtnTurnL.EnableWindow ( true ) ;
	m_BtnTurnR.EnableWindow ( true ) ;
	if ( m_nCurPage <= 0 )
		m_BtnTurnL.EnableWindow ( false ) ;
	if ( m_nCurPage >= ( DWORD )( m_nPageAmount - 1 ) )
		m_BtnTurnR.EnableWindow ( false ) ;
}

LRESULT CDlgTeamSearch::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam )
			this->UpdateList () ;
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgTeamSearch::PreTranslateMessage(MSG* pMsg)
{
	if ( pMsg->message == WM_LBUTTONUP )
	{
		CPoint pt ;
		::GetCursorPos ( &pt ) ;
		for ( int i = 0; i < TEAMSEARCH_PAGE_AMOUNT; i++ )
		{
			CRect rect ;
			if ( m_pBtnInvite[i] && m_pBtnInvite[i]->IsWindowEnabled () )
			{
				m_pBtnInvite[i]->GetWindowRect ( rect ) ;
				if ( rect.PtInRect ( pt ) )
				{
					this->OnBtnInvite ( i ) ;
					break ;
				}
			}
			if ( m_pBtnDetail[i] && m_pBtnDetail[i]->IsWindowEnabled () )
			{
				m_pBtnDetail[i]->GetWindowRect ( rect ) ;
				if ( rect.PtInRect ( pt ) )
				{
					this->OnBtnDetail ( i ) ;
					break ;
				}
			}
		}
	}
	return CMyDialog::PreTranslateMessage(pMsg);
}

void CDlgTeamSearch::OnBtnInvite(int nIndex)
{
	const TeamSearchPlayerInfo* pInfo = g_objHero.QueryTeamSearch()->GetPlayerByIndex ( m_nCurPage * TEAMSEARCH_PAGE_AMOUNT + nIndex ) ;
	if ( pInfo )
	{
		if ( !g_objHero.m_objTeam.GetMemberInfoAmount () )
		{
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 127358 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false, false ) ;
			::PostCmd ( CMD_NORMAL + 457, 0 ) ;
			return ;
		}
		CMsgTeam msg ;
		if ( msg.Create ( pInfo->idPlayer, TSR_MSGTEAM_INVITE ) )
			msg.Send () ;
	}
}

void CDlgTeamSearch::OnBtnDetail(int nIndex)
{
	const TeamSearchPlayerInfo* pInfo = g_objHero.QueryTeamSearch()->GetPlayerByIndex ( m_nCurPage * TEAMSEARCH_PAGE_AMOUNT + nIndex ) ;
	if ( pInfo )
	{
		g_idViewPlayer = pInfo->idPlayer ;
		SAFE_DELETE ( g_pViewPlayer ) ;
		if ( !g_objHero.m_objPlayerDummy.LockDummy ( pInfo->idPlayer, 0, 0 ) )
			g_objHero.SendAction266D ( pInfo->idPlayer ) ;
	}
}

void CDlgTeamSearch::OnBtnTurnL()
{
	if ( m_nCurPage > 0 )
	{
		m_nCurPage-- ;
		this->UpdateList () ;
	}
}

void CDlgTeamSearch::OnBtnTurnR()
{
	DWORD nNextPage = m_nCurPage + 1 ;
	int nAmount = g_objHero.QueryTeamSearch()->GetPlayerAmount () ;
	if ( nNextPage * TEAMSEARCH_PAGE_AMOUNT < ( DWORD )nAmount )
	{
		m_nCurPage = nNextPage ;
		this->UpdateList () ;
	}
}

void CDlgTeamSearch::OnBtnCloseX()
{
	this->EnableWindow(false);
}

void CDlgTeamSearch::OnBtnClose()
{
	this->EnableWindow(false);
}
