#include "stdafx.h"
#include "myshell.h"
#include "DlgCorpsRankChart.h"
#include "Hero.h"
#include "Player.h"
#include "SynPrompt.h"

#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgCorpsRankChart::CDlgCorpsRankChart(CWnd* pParent )
	: CMyDialog(CDlgCorpsRankChart::IDD, pParent)
{
	m_nMode = -1 ;
}


void CDlgCorpsRankChart::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1180, m_BtnClose);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 2529, m_StaTeamLeader);
	DDX_Control(pDX, 2527, m_StaSmallLeader);
	DDX_Control(pDX, 2524, m_StaSecondLeader);
	DDX_Control(pDX, 2528, m_StaNewbie);
	DDX_Control(pDX, 2523, m_StaLeader);
	DDX_Control(pDX, 2530, m_StaGuard);
	DDX_Control(pDX, 2526, m_StaGroupLeader);
	DDX_Control(pDX, 2525, m_StaElder);
	DDX_Control(pDX, 2536, m_BtnTeamLeader);
	DDX_Control(pDX, 2537, m_BtnSmallLeader);
	DDX_Control(pDX, 2532, m_BtnSecondLeader);
	DDX_Control(pDX, 2538, m_BtnNewbie);
	DDX_Control(pDX, 2531, m_BtnLeader);
	DDX_Control(pDX, 2535, m_BtnGuard);
	DDX_Control(pDX, 2534, m_BtnGroupLeader);
	DDX_Control(pDX, 2533, m_BtnElder);
	DDX_Control(pDX, 2539, m_BtnAllMember);
}


BEGIN_MESSAGE_MAP(CDlgCorpsRankChart, CMyDialog)
	ON_BN_CLICKED(2539, OnBtnAllMember)
	ON_BN_CLICKED(2533, OnBtnElder)
	ON_BN_CLICKED(2534, OnBtnGroupLeader)
	ON_BN_CLICKED(2535, OnBtnGuard)
	ON_BN_CLICKED(2531, OnBtnLeader)
	ON_BN_CLICKED(2538, OnBtnNewbie)
	ON_BN_CLICKED(2532, OnBtnSecondLeader)
	ON_BN_CLICKED(2537, OnBtnSmallLeader)
	ON_BN_CLICKED(2536, OnBtnTeamLeader)
	ON_BN_CLICKED(1180, OnBtnClose)
END_MESSAGE_MAP()

BOOL CDlgCorpsRankChart::Show()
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

		m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTeamLeader.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaSmallLeader.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaSecondLeader.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaGroupLeader.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaNewbie.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaLeader.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaGuard.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaElder.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnTeamLeader.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnSmallLeader.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnSecondLeader.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnNewbie.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnLeader.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnGuard.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnGroupLeader.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnElder.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnAllMember.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

BOOL CDlgCorpsRankChart::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_StaTitle.Init(rect.left, rect.top, 3);
	m_StaTitle.SetFontType(2);
	m_StaTeamLeader.Init(rect.left, rect.top, 3);
	m_StaTeamLeader.SetFontColor(0xAEB07E);
	m_StaSmallLeader.Init(rect.left, rect.top, 3);
	m_StaSmallLeader.SetFontColor(0xAEB07E);
	m_StaSecondLeader.Init(rect.left, rect.top, 3);
	m_StaSecondLeader.SetFontColor(0xAEB07E);
	m_StaNewbie.Init(rect.left, rect.top, 3);
	m_StaNewbie.SetFontColor(0xAEB07E);
	m_StaLeader.Init(rect.left, rect.top, 3);
	m_StaLeader.SetFontColor(0xAEB07E);
	m_StaGuard.Init(rect.left, rect.top, 3);
	m_StaGuard.SetFontColor(0xAEB07E);
	m_StaGroupLeader.Init(rect.left, rect.top, 3);
	m_StaGroupLeader.SetFontColor(0xAEB07E);
	m_StaElder.Init(rect.left, rect.top, 3);
	m_StaElder.SetFontColor(0xAEB07E);

	m_BtnClose.Init(rect.left, rect.top, "CorpsClose");
	m_BtnTeamLeader.Init(rect.left, rect.top, "");
	m_BtnTeamLeader.SetTipShow((char*)GameDataSetQuery()->GetStr(160668), 0xFFFFFF);
	m_BtnSmallLeader.Init(rect.left, rect.top, "");
	m_BtnSmallLeader.SetTipShow((char*)GameDataSetQuery()->GetStr(160668), 0xFFFFFF);
	m_BtnSecondLeader.Init(rect.left, rect.top, "");
	m_BtnSecondLeader.SetTipShow((char*)GameDataSetQuery()->GetStr(160668), 0xFFFFFF);
	m_BtnNewbie.Init(rect.left, rect.top, "");
	m_BtnNewbie.SetTipShow((char*)GameDataSetQuery()->GetStr(160668), 0xFFFFFF);
	m_BtnLeader.Init(rect.left, rect.top, "");
	m_BtnLeader.SetTipShow((char*)GameDataSetQuery()->GetStr(160668), 0xFFFFFF);
	m_BtnGuard.Init(rect.left, rect.top, "");
	m_BtnGuard.SetTipShow((char*)GameDataSetQuery()->GetStr(160668), 0xFFFFFF);
	m_BtnGroupLeader.Init(rect.left, rect.top, "");
	m_BtnGroupLeader.SetTipShow((char*)GameDataSetQuery()->GetStr(160668), 0xFFFFFF);
	m_BtnElder.Init(rect.left, rect.top, "");
	m_BtnElder.SetTipShow((char*)GameDataSetQuery()->GetStr(160668), 0xFFFFFF);
	m_BtnAllMember.Init(rect.left, rect.top, "cysy", 0, 0, "NULL", 2);

	this->ClearTexts () ;
	m_strBg = "syfabric" ;
	return TRUE;
}

void CDlgCorpsRankChart::ClearTexts()
{
	if ( !m_bCreated )
		return ;
	m_StaTeamLeader.SetWindowText ( NULL ) ;
	m_StaSmallLeader.SetWindowText ( NULL ) ;
	m_StaSecondLeader.SetWindowText ( NULL ) ;
	m_StaNewbie.SetWindowText ( NULL ) ;
	m_StaLeader.SetWindowText ( NULL ) ;
	m_StaGuard.SetWindowText ( NULL ) ;
	m_StaGroupLeader.SetWindowText ( NULL ) ;
	m_StaElder.SetWindowText ( NULL ) ;
	m_BtnTeamLeader.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 160668 ), 0xFFFFFF ) ;
	m_BtnSmallLeader.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 160668 ), 0xFFFFFF ) ;
	m_BtnSecondLeader.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 160668 ), 0xFFFFFF ) ;
	m_BtnNewbie.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 160668 ), 0xFFFFFF ) ;
	m_BtnLeader.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 160668 ), 0xFFFFFF ) ;
	m_BtnGuard.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 160668 ), 0xFFFFFF ) ;
	m_BtnGroupLeader.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 160668 ), 0xFFFFFF ) ;
	m_BtnElder.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 160668 ), 0xFFFFFF ) ;
}

void CDlgCorpsRankChart::SetMode(int nMode)
{
	this->ClearTexts () ;
	m_nMode = nMode ;
	UCHAR ucType = 0 ;
	if ( nMode == 0 )
		ucType = g_objHero.GetDataEBC () ;
	else if ( nMode == 1 )
		ucType = g_objHero.GetSynInfo6328Data37 () ;
	char szTitle[256] = "" ;
	IGameDataSet* pDataSet = GameDataSetQuery () ;
	char* pszRank = CPlayer::GetRankName ( 9999, ucType ) ;
	sprintf ( szTitle, pDataSet->GetStr ( 160656 ), pszRank ) ;
	m_StaTitle.SetWindowText ( szTitle ) ;
	m_StaLeader.SetWindowText ( CPlayer::GetRankName ( 1000, ucType ) ) ;
	m_StaSecondLeader.SetWindowText ( CPlayer::GetRankName ( 990, ucType ) ) ;
	if ( !g_objHero.QuerySynPrompt ()->HasKey ( 990, m_nMode ) )
		m_BtnSecondLeader.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 160672 ), 0xFFFFFF ) ;
	m_StaElder.SetWindowText ( CPlayer::GetRankName ( 890, ucType ) ) ;
	if ( !g_objHero.QuerySynPrompt ()->HasKey ( 890, m_nMode ) )
		m_BtnElder.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 160672 ), 0xFFFFFF ) ;
	m_StaGuard.SetWindowText ( CPlayer::GetRankName ( 850, ucType ) ) ;
	if ( !g_objHero.QuerySynPrompt ()->HasKey ( 850, m_nMode ) )
		m_BtnGuard.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 160672 ), 0xFFFFFF ) ;
	m_StaGroupLeader.SetWindowText ( CPlayer::GetRankName ( 690, ucType ) ) ;
	if ( !g_objHero.QuerySynPrompt ()->HasKey ( 690, m_nMode ) )
		m_BtnGroupLeader.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 160672 ), 0xFFFFFF ) ;
	m_StaTeamLeader.SetWindowText ( CPlayer::GetRankName ( 590, ucType ) ) ;
	if ( !g_objHero.QuerySynPrompt ()->HasKey ( 590, m_nMode ) )
		m_BtnTeamLeader.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 160672 ), 0xFFFFFF ) ;
	m_StaSmallLeader.SetWindowText ( CPlayer::GetRankName ( 490, ucType ) ) ;
	if ( !g_objHero.QuerySynPrompt ()->HasKey ( 490, m_nMode ) )
		m_BtnSmallLeader.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 160672 ), 0xFFFFFF ) ;
	m_StaNewbie.SetWindowText ( CPlayer::GetRankName ( 200, ucType ) ) ;
}

void CDlgCorpsRankChart::OnBtnAllMember()
{
	g_objHero.SetSynListIndex ( -1 ) ;
	g_objHero.ClearSynMember () ;
	if ( m_nMode == 0 )
		g_objHero.QuerySynMemberList ( g_objHero.GetSydicateID (), 1, TRUE ) ;
	else if ( m_nMode == 1 )
		g_objHero.QuerySynMemberList ( g_objHero.m_idData6360, 1, TRUE ) ;
	GetParent ()->PostMessage ( WM_MY_MESSAGE, 547, 0 ) ;
}

void CDlgCorpsRankChart::OnBtnElder()
{
	if ( !g_objHero.QuerySynPrompt ()->HasKey ( 890, m_nMode ) )
		return ;
	g_objHero.ClearSynMember () ;
	if ( m_nMode == 0 )
		g_objHero.SendName129 ( g_objHero.GetSydicateID (), 890 ) ;
	else if ( m_nMode == 1 )
		g_objHero.SendName129 ( g_objHero.m_idData6360, 890 ) ;
	GetParent ()->PostMessage ( WM_MY_MESSAGE, 547, 890 ) ;
}

void CDlgCorpsRankChart::OnBtnGroupLeader()
{
	if ( !g_objHero.QuerySynPrompt ()->HasKey ( 690, m_nMode ) )
		return ;
	g_objHero.ClearSynMember () ;
	if ( m_nMode == 0 )
		g_objHero.SendName129 ( g_objHero.GetSydicateID (), 690 ) ;
	else if ( m_nMode == 1 )
		g_objHero.SendName129 ( g_objHero.m_idData6360, 690 ) ;
	GetParent ()->PostMessage ( WM_MY_MESSAGE, 547, 690 ) ;
}

void CDlgCorpsRankChart::OnBtnGuard()
{
	if ( !g_objHero.QuerySynPrompt ()->HasKey ( 850, m_nMode ) )
		return ;
	g_objHero.ClearSynMember () ;
	if ( m_nMode == 0 )
		g_objHero.SendName129 ( g_objHero.GetSydicateID (), 850 ) ;
	else if ( m_nMode == 1 )
		g_objHero.SendName129 ( g_objHero.m_idData6360, 850 ) ;
	GetParent ()->PostMessage ( WM_MY_MESSAGE, 547, 850 ) ;
}

void CDlgCorpsRankChart::OnBtnLeader()
{
	g_objHero.ClearSynMember () ;
	if ( m_nMode == 0 )
		g_objHero.SendName129 ( g_objHero.GetSydicateID (), 1000 ) ;
	else if ( m_nMode == 1 )
		g_objHero.SendName129 ( g_objHero.m_idData6360, 1000 ) ;
	GetParent ()->PostMessage ( WM_MY_MESSAGE, 547, 1000 ) ;
}

void CDlgCorpsRankChart::OnBtnNewbie()
{
	g_objHero.SetSynListIndex ( -1 ) ;
	g_objHero.ClearSynMember () ;
	if ( m_nMode == 0 )
		g_objHero.QuerySynMemberList ( g_objHero.GetSydicateID (), 1, FALSE ) ;
	else if ( m_nMode == 1 )
		g_objHero.QuerySynMemberList ( g_objHero.m_idData6360, 1, FALSE ) ;
	GetParent ()->PostMessage ( WM_MY_MESSAGE, 547, 200 ) ;
}

void CDlgCorpsRankChart::OnBtnSecondLeader()
{
	if ( !g_objHero.QuerySynPrompt ()->HasKey ( 990, m_nMode ) )
		return ;
	g_objHero.ClearSynMember () ;
	if ( m_nMode == 0 )
		g_objHero.SendName129 ( g_objHero.GetSydicateID (), 990 ) ;
	else if ( m_nMode == 1 )
		g_objHero.SendName129 ( g_objHero.m_idData6360, 990 ) ;
	GetParent ()->PostMessage ( WM_MY_MESSAGE, 547, 990 ) ;
}

void CDlgCorpsRankChart::OnBtnSmallLeader()
{
	if ( !g_objHero.QuerySynPrompt ()->HasKey ( 490, m_nMode ) )
		return ;
	g_objHero.ClearSynMember () ;
	if ( m_nMode == 0 )
		g_objHero.SendName129 ( g_objHero.GetSydicateID (), 490 ) ;
	else if ( m_nMode == 1 )
		g_objHero.SendName129 ( g_objHero.m_idData6360, 490 ) ;
	GetParent ()->PostMessage ( WM_MY_MESSAGE, 547, 490 ) ;
}

void CDlgCorpsRankChart::OnBtnTeamLeader()
{
	if ( !g_objHero.QuerySynPrompt ()->HasKey ( 590, m_nMode ) )
		return ;
	g_objHero.ClearSynMember () ;
	if ( m_nMode == 0 )
		g_objHero.SendName129 ( g_objHero.GetSydicateID (), 590 ) ;
	else if ( m_nMode == 1 )
		g_objHero.SendName129 ( g_objHero.m_idData6360, 590 ) ;
	GetParent ()->PostMessage ( WM_MY_MESSAGE, 547, 590 ) ;
}

void CDlgCorpsRankChart::OnBtnClose()
{
	this->EnableWindow(false);
}
