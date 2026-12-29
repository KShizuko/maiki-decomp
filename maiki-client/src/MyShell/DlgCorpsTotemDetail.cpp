#include "stdafx.h"
#include "myshell.h"
#include "DlgCorpsTotemDetail.h"
#include "Hero.h"
#include "SynTotem.h"
#include "Player.h"

#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgCorpsTotemDetail::CDlgCorpsTotemDetail(CWnd* pParent )
	: CMyDialog(CDlgCorpsTotemDetail::IDD, pParent)
{
	m_idEudemon = 0 ;
	m_nPage = 0 ;
	m_nMode = 0 ;
	m_pStaPlace[0] = &m_StaPlace1 ;
	m_pStaPlace[1] = &m_StaPlace2 ;
	m_pStaPlace[2] = &m_StaPlace3 ;
	m_pStaPlace[3] = &m_StaPlace4 ;
	m_pStaPlace[4] = &m_StaPlace5 ;
	m_pStaStarRank[0] = &m_StaStarRank1 ;
	m_pStaStarRank[1] = &m_StaStarRank2 ;
	m_pStaStarRank[2] = &m_StaStarRank3 ;
	m_pStaReward[0] = &m_StaReward1 ;
	m_pStaReward[1] = &m_StaReward2 ;
	m_pStaReward[2] = &m_StaReward3 ;
	m_pStaReward[3] = &m_StaReward4 ;
	m_pStaReward[4] = &m_StaReward5 ;
	m_pStaName[0] = &m_StaName1 ;
	m_pStaStarRank[3] = &m_StaStarRank4 ;
	m_pStaStarRank[4] = &m_StaStarRank5 ;
	m_pStaName[1] = &m_StaName2 ;
	m_pStaName[2] = &m_StaName3 ;
	m_pStaName[3] = &m_StaName4 ;
	m_pStaName[4] = &m_StaName5 ;
	m_pStaStar[0] = &m_StaStar1 ;
	m_pStaStar[1] = &m_StaStar2 ;
	m_pStaStar[2] = &m_StaStar3 ;
	m_pStaStar[3] = &m_StaStar4 ;
	m_pStaStar[4] = &m_StaStar5 ;
	m_pStaOwner[0] = &m_StaOwner1 ;
	m_pStaOwner[1] = &m_StaOwner2 ;
	m_pStaOwner[2] = &m_StaOwner3 ;
	m_pStaOwner[3] = &m_StaOwner4 ;
	m_pStaOwner[4] = &m_StaOwner5 ;
}


void CDlgCorpsTotemDetail::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 3134, m_BtnSecretInfo);
	DDX_Control(pDX, 2340, m_StaSecretInfo);
	DDX_Control(pDX, 2447, m_StaBlessTerm);
	DDX_Control(pDX, 1180, m_BtnClose);
	DDX_Control(pDX, 2534, m_StaPower);
	DDX_Control(pDX, 2533, m_StaPowerTitle);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 2543, m_StaStarRank5);
	DDX_Control(pDX, 2542, m_StaStarRank4);
	DDX_Control(pDX, 2541, m_StaStarRank3);
	DDX_Control(pDX, 2539, m_StaStarRank2);
	DDX_Control(pDX, 2538, m_StaStarRank1);
	DDX_Control(pDX, 2536, m_StaStarRankTitle);
	DDX_Control(pDX, 2446, m_StaStar5);
	DDX_Control(pDX, 2445, m_StaStar4);
	DDX_Control(pDX, 2444, m_StaStar3);
	DDX_Control(pDX, 2443, m_StaStar2);
	DDX_Control(pDX, 2442, m_StaStar1);
	DDX_Control(pDX, 2441, m_StaStarTitle);
	DDX_Control(pDX, 1473, m_StaPlace5);
	DDX_Control(pDX, 1472, m_StaPlace4);
	DDX_Control(pDX, 1471, m_StaPlace3);
	DDX_Control(pDX, 1470, m_StaPlace2);
	DDX_Control(pDX, 2338, m_StaPlace1);
	DDX_Control(pDX, 2337, m_StaPlaceTitle);
	DDX_Control(pDX, 2557, m_StaOwner5);
	DDX_Control(pDX, 2556, m_StaOwner4);
	DDX_Control(pDX, 2555, m_StaOwner3);
	DDX_Control(pDX, 2554, m_StaOwner2);
	DDX_Control(pDX, 2553, m_StaOwner1);
	DDX_Control(pDX, 2540, m_StaOwnerTitle);
	DDX_Control(pDX, 2365, m_StaLine);
	DDX_Control(pDX, 2552, m_StaName5);
	DDX_Control(pDX, 2551, m_StaName4);
	DDX_Control(pDX, 2550, m_StaName3);
	DDX_Control(pDX, 2549, m_StaName2);
	DDX_Control(pDX, 2535, m_StaName1);
	DDX_Control(pDX, 2333, m_StaNameTitle);
	DDX_Control(pDX, 2548, m_StaReward5);
	DDX_Control(pDX, 2547, m_StaReward4);
	DDX_Control(pDX, 2546, m_StaReward3);
	DDX_Control(pDX, 2545, m_StaReward2);
	DDX_Control(pDX, 2544, m_StaReward1);
	DDX_Control(pDX, 2537, m_StaRewardTitle);
	DDX_Control(pDX, 2339, m_StaBless);
	DDX_Control(pDX, 2411, m_BtnNext);
	DDX_Control(pDX, 2410, m_BtnPrev);
	DDX_Control(pDX, 2412, m_BtnSecret);
	DDX_Control(pDX, 2413, m_BtnBless);
}


BEGIN_MESSAGE_MAP(CDlgCorpsTotemDetail, CMyDialog)
	ON_BN_CLICKED(2413, OnBtnBless)
	ON_BN_CLICKED(2412, OnBtnSecret)
	ON_BN_CLICKED(2410, OnBtnPrev)
	ON_BN_CLICKED(2411, OnBtnNext)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(3134, OnBtnSecretInfo)
END_MESSAGE_MAP()

LRESULT CDlgCorpsTotemDetail::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgCorpsTotemDetail::Show()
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
		m_StaPowerTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaPower.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaPlaceTitle.IsWindowEnabled () )
			m_StaPlaceTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaStarRankTitle.IsWindowEnabled () )
			m_StaStarRankTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaRewardTitle.IsWindowEnabled () )
			m_StaRewardTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaNameTitle.IsWindowEnabled () )
			m_StaNameTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaStarTitle.IsWindowEnabled () )
			m_StaStarTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaOwnerTitle.IsWindowEnabled () )
			m_StaOwnerTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaBless.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaBlessTerm.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaSecretInfo.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnSecret.IsWindowEnabled () )
			m_BtnSecret.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnBless.IsWindowEnabled () )
			m_BtnBless.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnNext.IsWindowEnabled () )
			m_BtnNext.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnPrev.IsWindowEnabled () )
			m_BtnPrev.Show ( m_Pnt.x, m_Pnt.y ) ;

		for ( int i = 0; i < 5; i++ )
		{
			m_pStaPlace[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			m_pStaStarRank[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			m_pStaReward[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			m_pStaName[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			m_pStaStar[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			m_pStaOwner[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		}
	}
	return true ;
}

BOOL CDlgCorpsTotemDetail::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_StaTitle.Init(rect.left, rect.top, 3);
	m_StaTitle.SetFontType(2);
	m_StaPowerTitle.Init(rect.left, rect.top, 3);
	m_StaPowerTitle.SetWindowText(GameDataSetQuery()->GetStr(129296));
	m_StaPowerTitle.SetFontType(2);
	m_StaPower.Init(rect.left, rect.top, 3);
	m_StaPower.SetFontType(2);
	m_StaPlaceTitle.Init(rect.left, rect.top, 3);
	m_StaPlaceTitle.SetWindowText(GameDataSetQuery()->GetStr(129298));
	m_StaStarRankTitle.Init(rect.left, rect.top, 3);
	m_StaStarRankTitle.SetWindowText(GameDataSetQuery()->GetStr(129299));
	m_StaRewardTitle.Init(rect.left, rect.top, 3);
	m_StaRewardTitle.SetWindowText(GameDataSetQuery()->GetStr(129332));
	m_StaNameTitle.Init(rect.left, rect.top, 3);
	m_StaNameTitle.SetWindowText(GameDataSetQuery()->GetStr(129300));
	m_StaStarTitle.Init(rect.left, rect.top, 3);
	m_StaStarTitle.SetWindowText(GameDataSetQuery()->GetStr(129301));
	m_StaOwnerTitle.Init(rect.left, rect.top, 3);
	m_StaOwnerTitle.SetWindowText(GameDataSetQuery()->GetStr(160667));
	m_StaLine.Init(rect.left, rect.top, 3);
	m_StaLine.SetWindowText(GameDataSetQuery()->GetStr(129351));

	m_StaBless.Init(rect.left, rect.top, 2);
	m_StaBless.SetFontSize(7, 14);
	m_StaBless.SetLineHeight(22);
	m_StaBless.SetFontColor(0xC69608);
	m_StaBless.SetFontType(1);
	m_StaSecretInfo.Init(rect.left, rect.top, 3);
	m_StaSecretInfo.SetFontSize(7, 14);
	m_StaSecretInfo.SetFontColor(0xC69608);
	m_StaBlessTerm.Init(rect.left, rect.top, 3);
	m_StaBlessTerm.SetFontType(2);

	m_BtnClose.Init(rect.left, rect.top, "CorpsClose", 0, 0, "NULL", 2);
	m_BtnSecret.Init(rect.left, rect.top, "Secret", 0, 0, "NULL", 2);
	m_BtnBless.Init(rect.left, rect.top, "jc");
	m_BtnNext.Init(rect.left, rect.top, "CorpsTurnRight");
	m_BtnNext.SetTipShow((char*)GameDataSetQuery()->GetStr(129294), 0xFFFFFF);
	m_BtnNext.SetTipPos(10, 10);
	m_BtnPrev.Init(rect.left, rect.top, "CorpsTurnLeft");
	m_BtnPrev.SetTipShow((char*)GameDataSetQuery()->GetStr(129295), 0xFFFFFF);
	m_BtnPrev.SetTipPos(10, 10);

	for ( int i = 0; i < 5; i++ )
	{
		m_pStaPlace[i]->Init(rect.left, rect.top, 3);
		m_pStaStarRank[i]->Init(rect.left, rect.top, 3);
		m_pStaReward[i]->Init(rect.left, rect.top, 3);
		m_pStaName[i]->Init(rect.left, rect.top, 3);
		m_pStaStar[i]->Init(rect.left, rect.top, 3);
		m_pStaOwner[i]->Init(rect.left, rect.top, 3);
	}
	this->ClearTexts () ;

	m_BtnSecretInfo.Init(rect.left, rect.top, "bat_secretBtn");

	m_strBg = "nsytotembg";
	return TRUE;
}

void CDlgCorpsTotemDetail::ClearTexts ()
{
	if ( !m_bCreated )
		return ;
	m_StaTitle.SetWindowText ( NULL ) ;
	m_StaBlessTerm.SetWindowText ( NULL ) ;
	m_StaPower.SetWindowText ( NULL ) ;
	m_StaBless.SetWindowText ( NULL ) ;
	m_StaSecretInfo.SetWindowText ( NULL ) ;
	for ( int i = 0; i < 5; i++ )
	{
		m_pStaPlace[i]->SetWindowText ( NULL ) ;
		m_pStaStarRank[i]->SetWindowText ( NULL ) ;
		m_pStaReward[i]->SetWindowText ( NULL ) ;
		m_pStaName[i]->SetWindowText ( NULL ) ;
		m_pStaStar[i]->SetWindowText ( NULL ) ;
		m_pStaOwner[i]->SetWindowText ( NULL ) ;
	}
	m_BtnNext.EnableWindow ( false ) ;
	m_BtnPrev.EnableWindow ( false ) ;
	m_BtnBless.EnableWindow ( false ) ;
	m_BtnSecret.EnableWindow ( false ) ;
	m_StaPlaceTitle.EnableWindow ( false ) ;
	m_StaStarRankTitle.EnableWindow ( false ) ;
	m_StaRewardTitle.EnableWindow ( false ) ;
	m_StaStarTitle.EnableWindow ( false ) ;
	m_StaNameTitle.EnableWindow ( false ) ;
	m_StaOwnerTitle.EnableWindow ( false ) ;
	m_StaLine.EnableWindow ( false ) ;
}

void CDlgCorpsTotemDetail::Refresh ()
{
	this->ClearTexts () ;
	if ( m_nMode == 1 )
	{
		m_StaPlaceTitle.EnableWindow ( true ) ;
		m_StaStarRankTitle.EnableWindow ( true ) ;
		m_StaRewardTitle.EnableWindow ( true ) ;
		m_StaStarTitle.EnableWindow ( true ) ;
		m_StaNameTitle.EnableWindow ( true ) ;
		m_StaOwnerTitle.EnableWindow ( true ) ;
		m_StaLine.EnableWindow ( true ) ;

		char szText[256] = "" ;
		SynTotemEudemon* pEudemon = g_objHero.QuerySynTotem ()->FindEudemon ( m_nType, m_idEudemon ) ;
		if ( pEudemon )
		{
			sprintf ( szText, GameDataSetQuery()->GetStr ( 129314 ), pEudemon->strName.c_str () ) ;
			m_StaTitle.SetWindowText ( szText ) ;
		}
		int nPower = pEudemon->dwData8 + pEudemon->dwData10 ;
		if ( nPower > 8 )
			nPower = 8 ;
		sprintf ( szText, "%d", nPower ) ;
		m_StaPower.SetWindowText ( szText ) ;

		char szBless[512] = "" ;
		if ( ( int )pEudemon->dwData10 > 0 )
		{
			int nMax = pEudemon->dwData8 + pEudemon->dwData10 ;
			if ( nMax > 8 )
				nMax = 8 ;
			sprintf ( szBless, GameDataSetQuery()->GetStr ( 129350 ), pEudemon->dwData8, pEudemon->dwData10, nMax, pEudemon->dwData10 ) ;
		}
		else
		{
			int nMax = 8 ;
			if ( ( int )( pEudemon->dwData10 + pEudemon->dwData8 ) <= 8 )
				nMax = pEudemon->dwData10 + pEudemon->dwData8 ;
			sprintf ( szBless, GameDataSetQuery()->GetStr ( 129349 ), pEudemon->dwData8, pEudemon->dwData10, nMax ) ;
		}
		CMyShellApp::StringChange ( szBless, 0 ) ;
		m_StaBless.SetWindowText ( szBless ) ;

		IGameDataSet* pDataSet = GameDataSetQuery () ;
		DWORD dwTerm = pEudemon->dwData14 ;
		sprintf ( szText, pDataSet->GetStr ( 129346 ), dwTerm % 10000 / 100, dwTerm % 100 ) ;
		m_StaBlessTerm.SetWindowText ( szText ) ;

		this->ShowRanks () ;
		if ( m_nPage > 1 )
			m_BtnPrev.EnableWindow ( true ) ;
		if ( m_nPage < ( int )g_objHero.QuerySynTotem ()->GetDataAC () )
			m_BtnNext.EnableWindow ( true ) ;
		m_BtnSecret.EnableWindow ( true ) ;
		if ( g_objHero.m_ucData6364 == 1 )
		{
			SynTotemEudemon* pEudemon2 = g_objHero.QuerySynTotem ()->FindEudemon ( m_nType, m_idEudemon ) ;
			if ( pEudemon2 && g_objHero.GetSyndicateRank () >= 900 && ( int )pEudemon2->dwData8 < 8 )
				m_BtnBless.EnableWindow ( true ) ;
		}
	}
	else if ( m_nMode == 2 )
	{
		m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 129331 ) ) ;
		char szText[256] = "" ;
		sprintf ( szText, GameDataSetQuery()->GetStr ( 129330 ) ) ;
		CMyShellApp::StringChange ( szText, 0 ) ;
		m_StaSecretInfo.SetWindowText ( szText ) ;
	}
}

void CDlgCorpsTotemDetail::ShowRanks ()
{
	for ( int i = 0; i < 5; i++ )
	{
		if ( i >= g_objHero.QuerySynTotem ()->GetRankAmount () )
			break ;
		SynTotemRank* pRank = g_objHero.QuerySynTotem ()->GetRank ( i ) ;
		if ( pRank == NULL )
			continue ;
		char szText[128] = "" ;
		sprintf ( szText, "%d", pRank->dwData0 ) ;
		m_pStaPlace[i]->SetWindowText ( szText ) ;
		sprintf ( szText, "%d", pRank->dwData4 ) ;
		m_pStaStarRank[i]->SetWindowText ( szText ) ;
		sprintf ( szText, "%d", pRank->dwData8 ) ;
		m_pStaReward[i]->SetWindowText ( szText ) ;
		m_pStaName[i]->SetWindowText ( pRank->strName20.c_str () ) ;
		sprintf ( szText, "%d", pRank->nData18 ) ;
		m_pStaStar[i]->SetWindowText ( szText ) ;
		m_pStaOwner[i]->SetWindowText ( pRank->strName30.c_str () ) ;
	}
}

void CDlgCorpsTotemDetail::OnBtnBless()
{
	SynTotemEudemon* pEudemon = g_objHero.QuerySynTotem ()->FindEudemon ( m_nType, m_idEudemon ) ;
	if ( pEudemon && ( int )pEudemon->dwData10 > 0 )
	{
		GetParent ()->PostMessage ( WM_MY_MESSAGE, 430, pEudemon->idKey ) ;
		return ;
	}
	GetParent ()->PostMessage ( WM_MY_MESSAGE, 431, pEudemon->idKey ) ;
}

void CDlgCorpsTotemDetail::OnBtnSecret()
{
	GetParent ()->PostMessage ( WM_MY_MESSAGE, 540, 0 ) ;
	EnableWindow ( false ) ;
}

void CDlgCorpsTotemDetail::OnBtnPrev()
{
	BYTE ucData6364 = g_objHero.m_ucData6364 ;
	if ( ucData6364 == 1 && m_nPage > 1 )
	{
		g_objHero.QuerySynTotem ()->SendAction2670 ( m_idEudemon, m_nPage - 1 ) ;
		return ;
	}
	if ( ucData6364 == 2 )
		g_objHero.QuerySynTotem ()->SendAction267A ( m_idEudemon, m_nPage - 1, g_objHero.m_idData6360 ) ;
}

void CDlgCorpsTotemDetail::OnBtnNext()
{
	BYTE ucData6364 = g_objHero.m_ucData6364 ;
	if ( ucData6364 == 1 )
	{
		if ( ( int )g_objHero.QuerySynTotem ()->GetDataAC () > m_nPage )
			g_objHero.QuerySynTotem ()->SendAction2670 ( m_idEudemon, m_nPage + 1 ) ;
	}
	else if ( ucData6364 == 2 )
	{
		if ( ( int )g_objHero.QuerySynTotem ()->GetDataAC () > m_nPage )
			g_objHero.QuerySynTotem ()->SendAction267A ( m_idEudemon, m_nPage + 1, g_objHero.m_idData6360 ) ;
	}
}

void CDlgCorpsTotemDetail::OnBtnClose()
{
	this->EnableWindow(false);
}

void CDlgCorpsTotemDetail::OnBtnSecretInfo()
{
	GetParent ()->PostMessage ( WM_MY_MESSAGE, 652, 0x60001 ) ;
}
