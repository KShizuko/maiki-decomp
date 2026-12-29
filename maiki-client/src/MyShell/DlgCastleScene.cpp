#include "stdafx.h"
#include "myshell.h"
#include "DlgCastleScene.h"
#include "MyShellDlg.h"

#include "Hero.h"
#include "RecordMap.h"
#include "SynTotem.h"
#include "SynPrompt.h"
#include "Instruct.h"
#include "3DGameMap.h"
#include "GameMsg.h"
#include "3DRoleData.h"
#include "Shop.h"
#include "GameDataSetProvisional.h"
#include <new>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgCastleScene::CDlgCastleScene(CWnd* pParent )
	: CMyDialog(CDlgCastleScene::IDD, pParent)
{
	m_nMode = 0 ;
	m_bPageDown = false ;
	m_setFrontInfo.clear () ;
	m_setBackInfo.clear () ;
	m_bWait = false ;
	m_dwWaitTime = 0 ;
	m_nType = -1 ;
	m_bDebug = false ;
	m_bLButton = false ;
	m_bAfficheDetail = false ;
	m_bRandom = true ;
	m_mapEffect.clear () ;
}


void CDlgCastleScene::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2449, m_StaEmoney);
	DDX_Control(pDX, 2451, m_StaEmoneyData);
	DDX_Control(pDX, 1723, m_BtnJobOrdain);
	DDX_Control(pDX, 2450, m_StaInstructText);
	DDX_Control(pDX, 2448, m_StaInstruct);
	DDX_Control(pDX, 2534, m_BtnAfficheDetail);
	DDX_Control(pDX, 2023, m_SliAffiche);
	DDX_Control(pDX, 2535, m_BtnAfficheDown);
	DDX_Control(pDX, 2533, m_BtnAfficheUp);
	DDX_Control(pDX, 1180, m_BtnClose);
	DDX_Control(pDX, 2531, m_BtnPage);
	DDX_Control(pDX, 2529, m_BtnTotemAltar);
	DDX_Control(pDX, 2530, m_BtnMagicGuild);
	DDX_Control(pDX, 2528, m_BtnCorpsHall);
	DDX_Control(pDX, 2526, m_BtnSoldierSmall);
	DDX_Control(pDX, 2527, m_BtnSoldierBig);
	DDX_Control(pDX, 2525, m_BtnCancelIssue);
	DDX_Control(pDX, 2524, m_BtnIssue);
	DDX_Control(pDX, 2447, m_StaAfficheTime);
	DDX_Control(pDX, 2446, m_StaAfficheWriter);
	DDX_Control(pDX, 2445, m_StaHello);
	DDX_Control(pDX, 2444, m_StaAfficheTitle);
	DDX_Control(pDX, 1093, m_EdtAffiche);
	DDX_Control(pDX, 2523, m_BtnHowUpCorpsGrade);
	DDX_Control(pDX, 2519, m_BtnHowUpJob);
	DDX_Control(pDX, 2517, m_BtnCorpsFrame);
	DDX_Control(pDX, 2520, m_BtnAllOffer);
	DDX_Control(pDX, 2522, m_BtnPersonnel);
	DDX_Control(pDX, 2515, m_BtnAffichePos);
	DDX_Control(pDX, 2521, m_BtnGetOut);
	DDX_Control(pDX, 2518, m_BtnContribute);
	DDX_Control(pDX, 2516, m_BtnDiplomacy);
	DDX_Control(pDX, 2514, m_BtnMDetail);
	DDX_Control(pDX, 2426, m_StaPopulation);
	DDX_Control(pDX, 2429, m_StaPopulationText);
	DDX_Control(pDX, 2422, m_StaCorpsNameText);
	DDX_Control(pDX, 2423, m_StaCorpsLevel);
	DDX_Control(pDX, 2424, m_StaCorpsLevelText);
	DDX_Control(pDX, 2425, m_StaLeader);
	DDX_Control(pDX, 2428, m_StaLeaderText);
	DDX_Control(pDX, 2427, m_StaFund);
	DDX_Control(pDX, 2430, m_StaFundText);
	DDX_Control(pDX, 2432, m_StaPower);
	DDX_Control(pDX, 2433, m_StaPowerText);
	DDX_Control(pDX, 2434, m_StaRank);
	DDX_Control(pDX, 2437, m_StaRankText);
	DDX_Control(pDX, 2431, m_StaNameText);
	DDX_Control(pDX, 2442, m_StaMTreatment);
	DDX_Control(pDX, 2443, m_StaMTreatmentText);
	DDX_Control(pDX, 2441, m_StaMOffer);
	DDX_Control(pDX, 2440, m_StaMOfferText);
	DDX_Control(pDX, 2435, m_StaHTreatment);
	DDX_Control(pDX, 2438, m_StaHTreatmentText);
	DDX_Control(pDX, 2436, m_StaHOffer);
	DDX_Control(pDX, 2439, m_StaHOfferText);
	DDX_Control(pDX, 2503, m_ImgCorpsBadge);
	DDX_Control(pDX, 1439, m_ImgBadge);
	DDX_Control(pDX, 1438, m_ImgFace);
	DDX_Control(pDX, 2504, m_BtnRecruit);
	DDX_Control(pDX, 2511, m_BtnMSecret);
	DDX_Control(pDX, 2512, m_BtnMEudRegister);
	DDX_Control(pDX, 2513, m_BtnMReconnoitre);
	DDX_Control(pDX, 2502, m_BtnCorpsInfoPos);
	DDX_Control(pDX, 2506, m_BtnSelfInfoPos);
	DDX_Control(pDX, 2508, m_BtnHSecret);
	DDX_Control(pDX, 2509, m_BtnHEudRegister);
	DDX_Control(pDX, 2510, m_BtnHReconnoitre);
	DDX_Control(pDX, 2507, m_BtnHDetail);
	DDX_Control(pDX, 2505, m_BtnOffer);
}


BEGIN_MESSAGE_MAP(CDlgCastleScene, CMyDialog)
	ON_BN_CLICKED(2505, OnBtnOffer)
	ON_BN_CLICKED(2507, OnBtnDetail)
	ON_BN_CLICKED(2510, OnBtnReconnoitre)
	ON_BN_CLICKED(2509, OnBtnEudRegister)
	ON_BN_CLICKED(2508, OnBtnHSecret)
	ON_BN_CLICKED(2513, OnBtnReconnoitre)
	ON_BN_CLICKED(2512, OnBtnEudRegister)
	ON_BN_CLICKED(2511, OnBtnMSecret)
	ON_BN_CLICKED(2504, OnBtnRecruit)
	ON_BN_CLICKED(2514, OnBtnDetail)
	ON_BN_CLICKED(2516, OnBtnDiplomacy)
	ON_BN_CLICKED(2518, OnBtnOffer)
	ON_BN_CLICKED(2521, OnBtnGetOut)
	ON_BN_CLICKED(2520, OnBtnAllOffer)
	ON_BN_CLICKED(2522, OnBtnPersonnel)
	ON_BN_CLICKED(2517, OnBtnCorpsFrame)
	ON_BN_CLICKED(2519, OnBtnHowUpJob)
	ON_BN_CLICKED(2523, OnBtnHowUpCorpsGrade)
	ON_BN_CLICKED(2525, OnBtnCancelIssue)
	ON_BN_CLICKED(2524, OnBtnIssue)
	ON_EN_SETFOCUS(1093, OnSetfocusEdtAffiche)
	ON_BN_CLICKED(2529, OnBtnTotemAltar)
	ON_BN_CLICKED(2530, OnBtnMagicGuild)
	ON_BN_CLICKED(2528, OnBtnCorpsHall)
	ON_BN_CLICKED(2531, OnBtnPage)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_WM_LBUTTONDOWN()
	ON_WM_TIMER()
	ON_WM_LBUTTONUP()
	ON_BN_CLICKED(2534, OnBtnAfficheDetail)
	ON_WM_RBUTTONDOWN()
	ON_WM_DESTROY()
	ON_BN_CLICKED(1723, OnBtnJobOrdain)
END_MESSAGE_MAP()

BOOL CDlgCastleScene::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow || m_bWait )
		return true ;
	this->ShowBackBuilding () ;
	IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
		m_strBg.c_str (),
		EXIGENCE_IMMEDIATE );
	if ( pShowAni == NULL )
		return false ;
	pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
	if ( m_nType == 1 )
	{
		IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "NSmb", EXIGENCE_IMMEDIATE ) ;
		if ( pAni )
			pAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
	}
	this->ShowBuilding () ;
	IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "OutlineBorder01", EXIGENCE_IMMEDIATE ) ;
	if ( pAni )
		pAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
	pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "OutlineBorder02", EXIGENCE_IMMEDIATE ) ;
	if ( pAni )
		pAni->Show ( 0, m_Pnt.x + 0x200, m_Pnt.y ) ;
	pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "OutlineBorder03", EXIGENCE_IMMEDIATE ) ;
	if ( pAni )
		pAni->Show ( 0, m_Pnt.x, m_Pnt.y + 0x200 ) ;
	pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "OutlineBorder04", EXIGENCE_IMMEDIATE ) ;
	if ( pAni )
		pAni->Show ( 0, m_Pnt.x + 0x200, m_Pnt.y + 0x200 ) ;

	CRect rect ;
	if ( !m_bPageDown )
	{
		m_BtnPage.ChangeImage ( "CorpsPgdn" ) ;
		::GetWindowRect ( m_BtnSoldierSmall.m_hWnd, rect ) ;
		CDlgCastleScene::ScreenToClient ( rect ) ;
		pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "npc", EXIGENCE_IMMEDIATE ) ;
		if ( pAni )
			pAni->Show ( 0, m_Pnt.x + rect.left, m_Pnt.y + rect.top ) ;
	}
	if ( m_nMode == 1 )
	{
		::GetWindowRect ( m_BtnSoldierBig.m_hWnd, rect ) ;
		CDlgCastleScene::ScreenToClient ( rect ) ;
		pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "Npc_bigpic", EXIGENCE_IMMEDIATE ) ;
		if ( pAni )
			pAni->Show ( 0, m_Pnt.x + rect.left, m_Pnt.y + rect.top ) ;
	}
	::GetWindowRect ( m_BtnCorpsInfoPos.m_hWnd, rect ) ;
	CDlgCastleScene::ScreenToClient ( rect ) ;
	pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "FactionhallBG01", EXIGENCE_IMMEDIATE ) ;
	if ( pAni )
		pAni->Show ( 0, m_Pnt.x + rect.left, m_Pnt.y + rect.top ) ;
	::GetWindowRect ( m_BtnSelfInfoPos.m_hWnd, rect ) ;
	CDlgCastleScene::ScreenToClient ( rect ) ;
	pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "FactionhallBG02", EXIGENCE_IMMEDIATE ) ;
	if ( pAni )
		pAni->Show ( 0, m_Pnt.x + rect.left, m_Pnt.y + rect.top ) ;
	if ( !m_bAfficheDetail )
	{
		::GetWindowRect ( m_BtnAffichePos.m_hWnd, rect ) ;
		CDlgCastleScene::ScreenToClient ( rect ) ;
		pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "CorpsAfficheBG", EXIGENCE_IMMEDIATE ) ;
		if ( pAni )
			pAni->Show ( 0, m_Pnt.x + rect.left, m_Pnt.y + rect.top ) ;
	}

	m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnSelfInfoPos.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnCorpsInfoPos.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_ImgFace.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_ImgBadge.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_ImgCorpsBadge.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnOffer.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaNameText.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaRankText.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaRank.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaPowerText.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaPower.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaFundText.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaFund.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaLeaderText.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaLeader.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaCorpsLevelText.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaCorpsLevel.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaCorpsNameText.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaPopulationText.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaPopulation.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaCorpsNameText.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaInstruct.IsWindowEnabled () )
		m_StaInstruct.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaInstructText.IsWindowEnabled () )
		m_StaInstructText.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaMTreatmentText.IsWindowEnabled () )
		m_StaMTreatmentText.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaMTreatment.IsWindowEnabled () )
		m_StaMTreatment.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaHOfferText.IsWindowEnabled () )
		m_StaHOfferText.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaHOffer.IsWindowEnabled () )
		m_StaHOffer.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnRecruit.IsWindowEnabled () )
		m_BtnRecruit.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnMReconnoitre.IsWindowEnabled () )
		m_BtnMReconnoitre.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnMEudRegister.IsWindowEnabled () )
		m_BtnMEudRegister.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnMSecret.IsWindowEnabled () )
		m_BtnMSecret.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaMOffer.IsWindowEnabled () )
		m_StaMOffer.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaMOfferText.IsWindowEnabled () )
		m_StaMOfferText.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnHDetail.IsWindowEnabled () )
		m_BtnHDetail.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnMDetail.IsWindowEnabled () )
		m_BtnMDetail.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnHReconnoitre.IsWindowEnabled () )
		m_BtnHReconnoitre.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnHEudRegister.IsWindowEnabled () )
		m_BtnHEudRegister.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnHSecret.IsWindowEnabled () )
		m_BtnHSecret.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaHTreatment.IsWindowEnabled () )
		m_StaHTreatment.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaHTreatmentText.IsWindowEnabled () )
		m_StaHTreatmentText.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( !m_bAfficheDetail )
	{
		m_StaAfficheTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaAfficheWriter.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaHello.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaAfficheTime.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnIssue.IsWindowEnabled () )
			m_BtnIssue.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnAfficheDetail.IsWindowEnabled () )
			m_BtnAfficheDetail.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	if ( m_BtnHowUpCorpsGrade.IsWindowEnabled () )
		m_BtnHowUpCorpsGrade.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnHowUpJob.IsWindowEnabled () )
		m_BtnHowUpJob.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnCorpsFrame.IsWindowEnabled () )
		m_BtnCorpsFrame.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnAllOffer.IsWindowEnabled () )
		m_BtnAllOffer.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_nMode == 0 )
		m_EdtAffiche.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnGetOut.IsWindowEnabled () )
		m_BtnGetOut.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnDiplomacy.IsWindowEnabled () )
		m_BtnDiplomacy.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnPage.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnCorpsHall.IsWindowEnabled () )
		m_BtnCorpsHall.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnTotemAltar.IsWindowEnabled () )
		m_BtnTotemAltar.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnJobOrdain.IsWindowEnabled () )
		m_BtnJobOrdain.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaEmoney.IsWindowEnabled () )
		m_StaEmoney.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaEmoneyData.IsWindowEnabled () )
		m_StaEmoneyData.Show ( m_Pnt.x, m_Pnt.y ) ;
	for ( int nBoard = 0; nBoard < 3; nBoard++ )
		if ( m_DlgAdBoard[nBoard].IsWindowEnabled () )
			m_DlgAdBoard[nBoard].Show ( m_Pnt.x, m_Pnt.y ) ;
	return true ;
}

BOOL CDlgCastleScene::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_BtnSelfInfoPos.Init ( rect.left, rect.top, "" ) ;
	m_BtnCorpsInfoPos.Init ( rect.left, rect.top, "" ) ;
	m_BtnAffichePos.Init ( rect.left, rect.top, "" ) ;
	m_BtnSoldierSmall.Init ( rect.left, rect.top, "" ) ;
	m_BtnSoldierBig.Init ( rect.left, rect.top, "" ) ;
	m_BtnClose.Init ( rect.left, rect.top, "nsclose" ) ;
	m_BtnCorpsHall.Init ( rect.left, rect.top, "CorpsHall" ) ;
	m_BtnTotemAltar.Init ( rect.left, rect.top, "TotemAltar" ) ;
	m_BtnMagicGuild.Init ( rect.left, rect.top, "MagicGuild" ) ;
	m_BtnPage.Init ( rect.left, rect.top, "CorpsPgdn" ) ;
	m_ImgFace.Init ( rect.left, rect.top, NULL, 3, -1, "CorpsBG06" ) ;
	m_ImgBadge.Init ( rect.left, rect.top, NULL, 2, -1, "NULL" ) ;
	m_ImgCorpsBadge.Init ( rect.left, rect.top, NULL, 2, -1, "NULL" ) ;
	m_BtnOffer.Init ( rect.left, rect.top, "Offer" ) ;
	m_BtnRecruit.Init ( rect.left, rect.top, "Recruit" ) ;
	m_StaNameText.Init ( rect.left, rect.top, 3, NULL, "CorpsBG02" ) ;
	m_StaNameText.SetFontName ( 1 ) ;
	m_StaNameText.SetBkOffset ( 5, 5 ) ;
	m_StaNameText.SetStaticPosType ( 0 ) ;
	m_StaRankText.Init ( rect.left, rect.top, 3, NULL, "CorpsBG05" ) ;
	m_StaRankText.SetFontName ( 1 ) ;
	m_StaRankText.SetFontColor ( 0xAEAFB1 ) ;
	m_StaRankText.SetStaticPosType ( 1 ) ;
	m_StaRank.Init ( rect.left, rect.top, 3 ) ;
	m_StaRank.SetFontColor ( 0xCEB07E ) ;
	m_StaRank.SetFontName ( 1 ) ;
	m_StaPowerText.Init ( rect.left, rect.top, 3, NULL, "CorpsBG03" ) ;
	m_StaPowerText.SetBkOffset ( 0, 5 ) ;
	m_StaPowerText.SetFontColor ( 0x0CA3D2 ) ;
	m_StaPowerText.SetFontName ( 1 ) ;
	m_StaPower.Init ( rect.left, rect.top, 3 ) ;
	m_StaPower.SetFontColor ( 0xCEB07E ) ;
	m_StaPower.SetWindowText ( GameDataSetQuery()->GetStr ( 160603 ) ) ;
	m_StaPower.SetFontName ( 1 ) ;
	m_StaFundText.Init ( rect.left, rect.top, 3, NULL, "CorpsBG05" ) ;
	m_StaFundText.SetStaticPosType ( 1 ) ;
	m_StaFundText.SetFontColor ( 0xAEAFB1 ) ;
	m_StaFundText.SetFontName ( 1 ) ;
	m_StaFund.Init ( rect.left, rect.top, 3 ) ;
	m_StaFund.SetFontColor ( 0xCEB07E ) ;
	m_StaFund.SetFontName ( 1 ) ;
	m_StaLeaderText.Init ( rect.left, rect.top, 3, NULL, "CorpsBG05" ) ;
	m_StaLeaderText.SetFontColor ( 0xAEAFB1 ) ;
	m_StaLeaderText.SetFontName ( 1 ) ;
	m_StaLeader.Init ( rect.left, rect.top, 3 ) ;
	m_StaLeader.SetFontColor ( 0xCEB07E ) ;
	m_StaLeader.SetFontName ( 1 ) ;
	m_StaCorpsLevelText.Init ( rect.left, rect.top, 3, NULL, "CorpsBG04" ) ;
	m_StaCorpsLevelText.SetBkOffset ( 0, 5 ) ;
	m_StaCorpsLevelText.SetFontName ( 1 ) ;
	m_StaCorpsLevel.Init ( rect.left, rect.top, 3 ) ;
	m_StaCorpsLevel.SetFontColor ( 0xCEB07E ) ;
	m_StaCorpsLevel.SetFontName ( 1 ) ;
	m_StaCorpsNameText.Init ( rect.left, rect.top, 3, NULL, "CorpsBG02" ) ;
	m_StaCorpsNameText.SetBkOffset ( 5, 5 ) ;
	m_StaCorpsNameText.SetFontName ( 1 ) ;
	m_StaPopulationText.Init ( rect.left, rect.top, 3, NULL, "CorpsBG05" ) ;
	m_StaPopulationText.SetFontColor ( 0xAEAFB1 ) ;
	m_StaPopulationText.SetFontName ( 1 ) ;
	m_StaPopulation.Init ( rect.left, rect.top, 3 ) ;
	m_StaPopulation.SetFontColor ( 0xCEB07E ) ;
	m_StaPopulation.SetFontName ( 1 ) ;
	m_BtnMReconnoitre.Init ( rect.left, rect.top, "Reconnoitre" ) ;
	m_BtnMDetail.Init ( rect.left, rect.top, "Particular_SM" ) ;
	m_BtnMEudRegister.Init ( rect.left, rect.top, "NSEudRegister" ) ;
	m_BtnMSecret.Init ( rect.left, rect.top, "Secret" ) ;
	m_StaMTreatmentText.Init ( rect.left, rect.top, 3, NULL, "CorpsBG07" ) ;
	m_StaMTreatmentText.SetBkOffset ( 5, 5 ) ;
	m_StaMTreatmentText.SetFontColor ( 0xAEAFB1 ) ;
	m_StaMTreatmentText.SetFontName ( 1 ) ;
	m_StaMTreatment.Init ( rect.left, rect.top, 3 ) ;
	m_StaMTreatment.SetFontColor ( 0xCEB07E ) ;
	m_StaMTreatment.SetFontName ( 1 ) ;
	m_StaMOfferText.Init ( rect.left, rect.top, 3, NULL, "CorpsBG05" ) ;
	m_StaMOfferText.SetFontColor ( 0xAEAFB1 ) ;
	m_StaMOfferText.SetFontName ( 1 ) ;
	m_StaMOffer.Init ( rect.left, rect.top, 3 ) ;
	m_StaMOffer.SetFontColor ( 0xCEB07E ) ;
	m_StaMOffer.SetFontName ( 1 ) ;
	m_BtnHDetail.Init ( rect.left, rect.top, "Particular_SM" ) ;
	m_BtnHReconnoitre.Init ( rect.left, rect.top, "Reconnoitre" ) ;
	m_BtnHEudRegister.Init ( rect.left, rect.top, "NSEudRegister" ) ;
	m_BtnHSecret.Init ( rect.left, rect.top, "Syn_SeeJobBtn" ) ;
	m_StaHOfferText.Init ( rect.left, rect.top, 3, NULL, "CorpsBG05" ) ;
	m_StaHOfferText.SetFontColor ( 0xAEAFB1 ) ;
	m_StaHOfferText.SetFontName ( 1 ) ;
	m_StaHOffer.Init ( rect.left, rect.top, 3 ) ;
	m_StaHOffer.SetFontColor ( 0xCEB07E ) ;
	m_StaHOffer.SetFontName ( 1 ) ;
	m_StaHTreatment.Init ( rect.left, rect.top, 3 ) ;
	m_StaHTreatment.SetFontColor ( 0xCEB07E ) ;
	m_StaHTreatment.SetFontName ( 1 ) ;
	m_StaHTreatmentText.Init ( rect.left, rect.top, 3, NULL, "CorpsBG07" ) ;
	m_StaHTreatmentText.SetBkOffset ( 5, 5 ) ;
	m_StaHTreatmentText.SetFontColor ( 0xAEAFB1 ) ;
	m_StaHTreatmentText.SetFontName ( 1 ) ;
	m_StaAfficheTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaAfficheTitle.SetFontName ( 1 ) ;
	m_StaAfficheTitle.SetFontType ( 2 ) ;
	CMyDialog::AddKeyDlg ( this ) ;
	m_EdtAffiche.Init ( rect.left, rect.top, 1, NULL, 0, 0xFFFFFF ) ;
	m_EdtAffiche.SetFontColor ( 0 ) ;
	::SendMessage ( m_EdtAffiche.m_hWnd, EM_LIMITTEXT, 255, 0 ) ;
	m_StaAfficheWriter.Init ( rect.left, rect.top ) ;
	m_StaAfficheWriter.SetStaticPosType ( 0 ) ;
	m_StaAfficheWriter.SetFontName ( 1 ) ;
	m_StaAfficheTime.Init ( rect.left, rect.top ) ;
	m_StaAfficheTime.SetStaticPosType ( 0 ) ;
	m_StaAfficheTime.SetFontName ( 1 ) ;
	m_BtnIssue.Init ( rect.left, rect.top, "issuanceBtn", 0, 0, "NULL", 2 ) ;
	m_BtnCancelIssue.Init ( rect.left, rect.top, "CorpsCancel" ) ;
	m_StaHello.Init ( rect.left, rect.top, 2 ) ;
	m_StaHello.SetFontColor ( 0xCEB07E ) ;
	m_StaHello.SetFontSize ( 7, 14 ) ;
	m_StaHello.SetFontName ( 1 ) ;
	m_StaHello.SetStaticPosType ( 0 ) ;
	m_BtnHowUpCorpsGrade.Init ( rect.left, rect.top, "HowUpCorpsGrade" ) ;
	m_BtnHowUpJob.Init ( rect.left, rect.top, "HowUpJob" ) ;
	m_BtnCorpsFrame.Init ( rect.left, rect.top, "SeeCorpsFrame" ) ;
	m_BtnAllOffer.Init ( rect.left, rect.top, "SeeAllOffer" ) ;
	m_BtnPersonnel.Init ( rect.left, rect.top, "PersonnelOrdain" ) ;
	m_BtnGetOut.Init ( rect.left, rect.top, "GetOutStroll" ) ;
	m_BtnContribute.Init ( rect.left, rect.top, "NSContribute" ) ;
	m_BtnDiplomacy.Init ( rect.left, rect.top, "SeeCorpsDiplomatism" ) ;
	m_BtnAfficheUp.Init ( &m_EdtAffiche, 0, rect.left, rect.top ) ;
	m_BtnAfficheUp.Load ( "PublicSelectR" ) ;
	m_BtnAfficheDown.Init ( &m_EdtAffiche, 1, rect.left, rect.top ) ;
	m_BtnAfficheDown.Load ( "PublicSelectR" ) ;
	m_SliAffiche.Init ( rect.left, rect.top, "PublicBtnDrag", 1, "NULL" ) ;
	CRect rectSlider ;
	::GetWindowRect ( m_SliAffiche.m_hWnd, rectSlider ) ;
	m_SliAffiche.SetSliderWidth ( rectSlider.right - rectSlider.left - 20 ) ;
	m_SliAffiche.SetMaxValue ( 100 ) ;
	m_EdtAffiche.SetScroll ( &m_BtnAfficheUp, &m_BtnAfficheDown, &m_SliAffiche ) ;
	m_BtnAfficheDetail.Init ( rect.left, rect.top, "ButParticular" ) ;
	m_StaInstruct.Init ( rect.left, rect.top, 3 ) ;
	m_StaInstruct.SetStaticPosType ( 0 ) ;
	m_StaInstruct.SetFontColor ( 0xCEB07E ) ;
	m_StaInstruct.SetFontName ( 1 ) ;
	m_StaInstructText.Init ( rect.left, rect.top, 3 ) ;
	m_StaInstructText.SetStaticPosType ( 0 ) ;
	m_StaInstructText.SetFontColor ( 0xAEAFB1 ) ;
	m_StaInstructText.SetFontName ( 1 ) ;
	m_BtnJobOrdain.Init ( rect.left, rect.top, "jobOrdain" ) ;
	m_BtnJobOrdain.EnableWindow ( false ) ;
	m_StaEmoney.Init ( rect.left, rect.top, 3 ) ;
	m_StaEmoney.SetFontColor ( 0xCEB07E ) ;
	m_StaEmoney.SetFontName ( 1 ) ;
	m_StaEmoneyData.Init ( rect.left, rect.top, 3, NULL, "CorpsBG05" ) ;
	m_StaEmoneyData.SetStaticPosType ( 1 ) ;
	m_StaEmoneyData.SetFontColor ( 0xAEAFB1 ) ;
	m_StaEmoneyData.SetFontName ( 1 ) ;
	for ( int nBoard = 0; nBoard < 3; nBoard++ )
	{
		m_DlgAdBoard[nBoard].Register ( 694, this, 2, 0 ) ;
		m_DlgAdBoard[nBoard].ShowWindow ( SW_SHOW ) ;
	}

	m_strBg = "jtbjtk";
	return TRUE;
}

void CDlgCastleScene::ClearInfo(int nType)
{
	m_ImgFace.RemoveImage () ;
	m_ImgBadge.RemoveImage () ;
	m_ImgCorpsBadge.RemoveImage () ;
	m_StaNameText.SetWindowText ( NULL ) ;
	m_StaRankText.SetWindowText ( NULL ) ;
	m_StaRank.SetWindowText ( NULL ) ;
	m_StaPowerText.SetWindowText ( NULL ) ;
	m_StaFundText.SetWindowText ( NULL ) ;
	m_StaFund.SetWindowText ( NULL ) ;
	m_StaLeaderText.SetWindowText ( NULL ) ;
	m_StaLeader.SetWindowText ( NULL ) ;
	m_StaCorpsLevelText.SetWindowText ( NULL ) ;
	m_StaCorpsLevel.SetWindowText ( NULL ) ;
	m_StaPopulationText.SetWindowText ( NULL ) ;
	m_StaPopulation.SetWindowText ( NULL ) ;
	m_EdtAffiche.SetWindowText ( NULL ) ;
	m_StaHello.SetWindowText ( NULL ) ;
	m_StaAfficheWriter.SetWindowText ( NULL ) ;
	m_StaAfficheTime.SetWindowText ( NULL ) ;
	m_StaMOfferText.SetWindowText ( NULL ) ;
	m_StaHTreatmentText.SetWindowText ( NULL ) ;
	m_StaInstruct.SetWindowText ( NULL ) ;
	m_StaInstructText.SetWindowText ( NULL ) ;
	m_StaEmoney.SetWindowText ( NULL ) ;
	m_StaEmoneyData.SetWindowText ( NULL ) ;
	m_BtnRecruit.EnableWindow ( false ) ;
	m_BtnMDetail.EnableWindow ( false ) ;
	m_BtnMReconnoitre.EnableWindow ( false ) ;
	m_BtnMEudRegister.EnableWindow ( false ) ;
	m_BtnMSecret.EnableWindow ( false ) ;
	m_StaMTreatmentText.SetWindowText ( NULL ) ;
	m_StaMTreatment.SetWindowText ( NULL ) ;
	m_StaInstruct.EnableWindow ( false ) ;
	m_StaInstructText.EnableWindow ( false ) ;
	m_BtnHDetail.EnableWindow ( false ) ;
	m_BtnHReconnoitre.EnableWindow ( false ) ;
	m_BtnHEudRegister.EnableWindow ( false ) ;
	m_BtnHSecret.EnableWindow ( false ) ;
	m_StaHOfferText.SetWindowText ( NULL ) ;
	m_StaHOffer.SetWindowText ( NULL ) ;
	m_EdtAffiche.EnableWindow ( false ) ;
	m_BtnIssue.EnableWindow ( false ) ;
	m_BtnCancelIssue.EnableWindow ( false ) ;
	m_BtnAfficheDetail.EnableWindow ( false ) ;
	m_BtnHowUpCorpsGrade.EnableWindow ( false ) ;
	m_BtnHowUpJob.EnableWindow ( false ) ;
	m_BtnCorpsFrame.EnableWindow ( false ) ;
	m_BtnAllOffer.EnableWindow ( false ) ;
	m_BtnPersonnel.EnableWindow ( false ) ;
	m_BtnGetOut.EnableWindow ( false ) ;
	m_BtnContribute.EnableWindow ( false ) ;
	m_BtnDiplomacy.EnableWindow ( false ) ;
	m_BtnCorpsHall.EnableWindow ( true ) ;
	m_BtnTotemAltar.EnableWindow ( true ) ;
	m_BtnMagicGuild.EnableWindow ( true ) ;
	m_bPageDown = false ;
	m_bLButton = false ;
	m_bAfficheDetail = false ;
	m_setFrontInfo.clear () ;
	m_setBackInfo.clear () ;
	m_setEffectInfo.clear () ;
	m_BtnAfficheUp.EnableWindow ( false ) ;
	m_BtnAfficheDown.EnableWindow ( false ) ;
	m_SliAffiche.EnableWindow ( false ) ;
	m_BtnJobOrdain.EnableWindow ( false ) ;
	m_objEffect.Clear () ;
	m_rcFocus.left = 0 ;
	m_rcFocus.top = 0 ;
	m_rcFocus.right = 0 ;
	m_rcFocus.bottom = 0 ;
	this->SetButtonImage ( nType ) ;
	if ( m_nMode == 1 )
		CDlgCastleScene::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x234, 0 ) ;
	this->ClearEffect () ;
}

void CDlgCastleScene::Refresh(int nMode, int nType)
{
	if ( m_bWait )
	{
		::SetTimer ( m_hWnd, 1, 100, NULL ) ;
		m_dwWaitTime = ::TimeGet () ;
		return ;
	}
	if ( !g_objHero.QueryStateFlag ()->CheckState () )
		g_objHero.QueryStateFlag ()->SetState ( 1 ) ;
	m_nMode = nMode ;
	m_nType = nType ;
	this->ClearInfo ( nType ) ;
	if ( m_nType == 0 )
	{
		if ( g_objHero.GetSydicateID () == ID_NONE )
			return ;
		this->RefreshAdBoard () ;
		UCHAR ucSynRank = g_objHero.GetSyndicateSynRank () ;
		m_ImgCorpsBadge.InsertImage ( ( char* )GameDataSetQuery()->GetStr ( 160609 + ucSynRank ), 0, 0, false, 0xFF ) ;
		m_StaCorpsNameText.SetWindowText ( g_objHero.GetSyndicate () ) ;
		char szText[256] = "" ;
		{
			UCHAR ucType = g_objHero.GetDataEBC () ;
			IGameDataSet* pDataSet = GameDataSetQuery () ;
			char* pszRank = CPlayer::GetRankName ( 9999, ucType ) ;
			sprintf ( szText, pDataSet->GetStr ( 160625 ), pszRank ) ;
			m_StaCorpsLevel.SetWindowText ( szText ) ;
		}
		sprintf ( szText, "%d", g_objHero.GetSyndicateSynRank () ) ;
		m_StaCorpsLevelText.SetWindowText ( szText ) ;
		m_StaLeader.SetWindowText ( CPlayer::GetRankName ( 1000, g_objHero.GetDataEBC () ) ) ;
		m_StaLeaderText.SetWindowText ( g_objHero.GetSyndicateLeaderName () ) ;
		{
			UCHAR ucType = g_objHero.GetDataEBC () ;
			IGameDataSet* pDataSet = GameDataSetQuery () ;
			char* pszRank = CPlayer::GetRankName ( 9999, ucType ) ;
			sprintf ( szText, pDataSet->GetStr ( 160626 ), pszRank ) ;
			m_StaPopulation.SetWindowText ( szText ) ;
		}
		sprintf ( szText, "%d", g_objHero.GetSyndicatePopulation () ) ;
		m_StaPopulationText.SetWindowText ( szText ) ;
		{
			UCHAR ucType = g_objHero.GetDataEBC () ;
			IGameDataSet* pDataSet = GameDataSetQuery () ;
			char* pszRank = CPlayer::GetRankName ( 9999, ucType ) ;
			sprintf ( szText, pDataSet->GetStr ( 160627 ), pszRank ) ;
			m_StaFund.SetWindowText ( szText ) ;
		}
		_i64toa ( g_objHero.GetSyndicateFund (), szText, 10 ) ;
		InsertComma ( szText ) ;
		m_StaFundText.SetWindowText ( szText ) ;
		{
			UCHAR ucType = g_objHero.GetDataEBC () ;
			IGameDataSet* pDataSet = GameDataSetQuery () ;
			char* pszRank = CPlayer::GetRankName ( 9999, ucType ) ;
			sprintf ( szText, pDataSet->GetStr ( 161585 ), pszRank ) ;
			m_StaEmoney.SetWindowText ( szText ) ;
			sprintf ( szText, "%u", g_objHero.GetSyndicateEmoney () ) ;
			InsertComma ( szText ) ;
			m_StaEmoneyData.SetWindowText ( szText ) ;
		}
		if ( g_objHero.GetSyndicateRank () >= 880 )
			m_BtnRecruit.EnableWindow ( true ) ;
		{
			UCHAR ucType = g_objHero.GetDataEBC () ;
			IGameDataSet* pDataSet = GameDataSetQuery () ;
			char* pszRank = CPlayer::GetRankName ( 9999, ucType ) ;
			sprintf ( szText, pDataSet->GetStr ( 160946 ), pszRank ) ;
			m_StaInstruct.SetWindowText ( szText ) ;
		}
		{
			CInstruct* pInstruct = g_objHero.QueryInstruct () ;
			IGameDataSet* pDataSet = GameDataSetQuery () ;
			int nTimes = pInstruct->GetLegionTimes () ;
			sprintf ( szText, pDataSet->GetStr ( 160947 ), nTimes ) ;
			m_StaInstructText.SetWindowText ( szText ) ;
		}
		int nCompatible = 0 ;
		RoleDataQueryEx ()->GetCompatible ( "10004", &nCompatible ) ;
		if ( nCompatible == 1 )
		{
			m_StaInstruct.EnableWindow ( true ) ;
			m_StaInstructText.EnableWindow ( true ) ;
		}
		else
		{
			m_StaInstruct.EnableWindow ( false ) ;
			m_StaInstructText.EnableWindow ( false ) ;
		}
		m_ImgFace.InsertImage ( NULL, g_objHero.GetFace (), g_objHero.GetLook (), true, 0xFF ) ;
		m_StaNameText.SetWindowText ( g_objHero.GetName () ) ;
		sprintf ( szText, "%d", g_objHero.GetSynTotemBonus () ) ;
		m_StaPowerText.SetWindowText ( szText ) ;
		{
			UCHAR ucType = g_objHero.GetDataEBC () ;
			IGameDataSet* pDataSet = GameDataSetQuery () ;
			char* pszRank = CPlayer::GetRankName ( 9999, ucType ) ;
			sprintf ( szText, pDataSet->GetStr ( 160628 ), pszRank ) ;
			m_StaRank.SetWindowText ( szText ) ;
		}
		m_StaRankText.SetWindowText ( g_objHero.GetSynRankName () ) ;
		{
			IRoleDataEx* pDataEx = RoleDataQueryEx () ;
			const char* pszBadge = pDataEx->GetSynBadge ( g_objHero.GetSyndicateRank () ) ;
			if ( pszBadge )
				m_ImgBadge.InsertImage ( ( char* )pszBadge, 0, 0, false, 0xFF ) ;
		}
		if ( g_objHero.GetSyndicateRank () >= 840 )
			m_BtnJobOrdain.EnableWindow ( true ) ;
		if ( nMode == 1 )
		{
			m_StaMOffer.EnableWindow ( false ) ;
			m_StaMOfferText.EnableWindow ( false ) ;
			m_StaMTreatmentText.EnableWindow ( false ) ;
			m_StaMTreatment.EnableWindow ( false ) ;
			strcpy ( szText, GameDataSetQuery()->GetStr ( 160629 ) ) ;
			m_StaHTreatment.SetWindowText ( szText ) ;
			{
				UCHAR ucType = g_objHero.GetDataEBC () ;
				m_StaHTreatmentText.SetWindowText ( CPlayer::GetSynRankNameGroup ( g_objHero.GetSyndicateRank (), ucType ) ) ;
			}
			m_StaHOffer.SetWindowText ( GameDataSetQuery()->GetStr ( 160274 ) ) ;
			_i64toa ( g_objHero.GetData2768Sum (), szText, 10 ) ;
			m_StaHOfferText.SetWindowText ( szText ) ;
			m_BtnHDetail.EnableWindow ( true ) ;
			m_BtnHReconnoitre.EnableWindow ( true ) ;
			m_BtnHEudRegister.EnableWindow ( true ) ;
			m_BtnHSecret.EnableWindow ( true ) ;
			m_StaHTreatment.EnableWindow ( true ) ;
			m_StaHTreatmentText.EnableWindow ( true ) ;
			m_StaHOffer.EnableWindow ( true ) ;
			m_StaHOfferText.EnableWindow ( true ) ;
			{
				UCHAR ucType = g_objHero.GetDataEBC () ;
				IGameDataSet* pDataSet = GameDataSetQuery () ;
				char* pszRank = CPlayer::GetRankName ( 9999, ucType ) ;
				sprintf ( szText, pDataSet->GetStr ( 160640 ), pszRank ) ;
				m_StaAfficheTitle.SetWindowText ( szText ) ;
			}
			{
				IGameDataSet* pDataSet = GameDataSetQuery () ;
				const char* pszName = g_objHero.GetName () ;
				char* pszRank = g_objHero.GetSynRankName () ;
				sprintf ( szText, pDataSet->GetStr ( 160641 ), pszRank, pszName ) ;
				m_StaHello.SetWindowText ( szText ) ;
			}
			m_BtnHowUpCorpsGrade.EnableWindow ( true ) ;
			m_BtnHowUpJob.EnableWindow ( true ) ;
			m_BtnCorpsFrame.EnableWindow ( true ) ;
			m_BtnAllOffer.EnableWindow ( true ) ;
			m_BtnGetOut.EnableWindow ( true ) ;
			m_BtnDiplomacy.EnableWindow ( true ) ;
		}
		else if ( nMode == 0 )
		{
			m_StaHOffer.EnableWindow ( false ) ;
			m_StaHOfferText.EnableWindow ( false ) ;
			m_StaHTreatmentText.EnableWindow ( false ) ;
			m_StaHTreatment.EnableWindow ( false ) ;
			strcpy ( szText, GameDataSetQuery()->GetStr ( 160629 ) ) ;
			m_StaMTreatment.SetWindowText ( szText ) ;
			{
				UCHAR ucType = g_objHero.GetDataEBC () ;
				m_StaMTreatmentText.SetWindowText ( CPlayer::GetSynRankNameGroup ( g_objHero.GetSyndicateRank (), ucType ) ) ;
			}
			m_StaMOffer.SetWindowText ( GameDataSetQuery()->GetStr ( 160274 ) ) ;
			_i64toa ( g_objHero.GetData2768Sum (), szText, 10 ) ;
			m_StaMOfferText.SetWindowText ( szText ) ;
			m_BtnMDetail.EnableWindow ( true ) ;
			m_BtnMReconnoitre.EnableWindow ( true ) ;
			m_BtnMEudRegister.EnableWindow ( true ) ;
			m_BtnMSecret.EnableWindow ( true ) ;
			m_StaMOffer.EnableWindow ( true ) ;
			m_StaMOfferText.EnableWindow ( true ) ;
			m_StaMTreatment.EnableWindow ( true ) ;
			m_StaMTreatmentText.EnableWindow ( true ) ;
			{
				UCHAR ucType = g_objHero.GetDataEBC () ;
				IGameDataSet* pDataSet = GameDataSetQuery () ;
				char* pszRank = CPlayer::GetRankName ( 9999, ucType ) ;
				sprintf ( szText, pDataSet->GetStr ( 160638 ), pszRank ) ;
				m_StaAfficheTitle.SetWindowText ( szText ) ;
			}
			this->RefreshAffiche () ;
		}
	}
	else if ( m_nType == 1 )
	{
		SyndicateInfo* pInfo = g_objHero.GetSynInfo6328 () ;
		if ( pInfo != NULL )
		{
			m_BtnRecruit.EnableWindow ( true ) ;
			char szText[256] = "" ;
			USHORT usRank = pInfo->usRank ;
			m_ImgCorpsBadge.InsertImage ( ( char* )GameDataSetQuery()->GetStr ( 160609 + usRank ), 0, 0, false, 0xFF ) ;
			m_StaCorpsNameText.SetWindowText ( pInfo->szName ) ;
			UCHAR ucType = g_objHero.GetSynInfo6328Data37 () ;
			{
				IGameDataSet* pDataSet = GameDataSetQuery () ;
				char* pszRank = CPlayer::GetRankName ( 9999, ucType ) ;
				sprintf ( szText, pDataSet->GetStr ( 160625 ), pszRank ) ;
				m_StaCorpsLevel.SetWindowText ( szText ) ;
			}
			sprintf ( szText, "%d", pInfo->usRank ) ;
			m_StaCorpsLevelText.SetWindowText ( szText ) ;
			m_StaLeader.SetWindowText ( CPlayer::GetRankName ( 1000, ucType ) ) ;
			m_StaLeaderText.SetWindowText ( pInfo->szLeader ) ;
			{
				IGameDataSet* pDataSet = GameDataSetQuery () ;
				char* pszRank = CPlayer::GetRankName ( 9999, ucType ) ;
				sprintf ( szText, pDataSet->GetStr ( 160626 ), pszRank ) ;
				m_StaPopulation.SetWindowText ( szText ) ;
			}
			sprintf ( szText, "%d", pInfo->dwSyndicatePopulation ) ;
			m_StaPopulationText.SetWindowText ( szText ) ;
			{
				IGameDataSet* pDataSet = GameDataSetQuery () ;
				char* pszRank = CPlayer::GetRankName ( 9999, ucType ) ;
				sprintf ( szText, pDataSet->GetStr ( 160627 ), pszRank ) ;
				m_StaFund.SetWindowText ( szText ) ;
			}
			_i64toa ( pInfo->i64SyndicateFund, szText, 10 ) ;
			InsertComma ( szText ) ;
			m_StaFundText.SetWindowText ( szText ) ;
			{
				IGameDataSet* pDataSet = GameDataSetQuery () ;
				char* pszRank = CPlayer::GetRankName ( 9999, ucType ) ;
				sprintf ( szText, pDataSet->GetStr ( 161585 ), pszRank ) ;
				m_StaEmoney.SetWindowText ( szText ) ;
				sprintf ( szText, "%u", pInfo->dwSyndicateEmoney ) ;
				InsertComma ( szText ) ;
				m_StaEmoneyData.SetWindowText ( szText ) ;
			}
			m_ImgFace.InsertImage ( NULL, g_objHero.GetFace (), g_objHero.GetLook (), true, 0xFF ) ;
			m_StaNameText.SetWindowText ( g_objHero.GetName () ) ;
			{
				IRoleDataEx* pDataEx = RoleDataQueryEx () ;
				const char* pszBadge = pDataEx->GetSynBadge ( g_objHero.GetSyndicateRank () ) ;
				if ( pszBadge )
					m_ImgBadge.InsertImage ( ( char* )pszBadge, 0, 0, false, 0xFF ) ;
			}
			{
				IGameDataSet* pDataSet = GameDataSetQuery () ;
				char* pszRank = CPlayer::GetRankName ( 9999, ucType ) ;
				sprintf ( szText, pDataSet->GetStr ( 160628 ), pszRank ) ;
				m_StaRank.SetWindowText ( szText ) ;
			}
			if ( nMode == 0 )
			{
				m_StaHOffer.EnableWindow ( false ) ;
				m_StaHOfferText.EnableWindow ( false ) ;
				m_StaHTreatmentText.EnableWindow ( false ) ;
				m_StaHTreatment.EnableWindow ( false ) ;
				strcpy ( szText, GameDataSetQuery()->GetStr ( 160629 ) ) ;
				m_StaMTreatment.SetWindowText ( szText ) ;
				m_StaMOffer.SetWindowText ( GameDataSetQuery()->GetStr ( 160274 ) ) ;
				m_BtnMDetail.EnableWindow ( true ) ;
				m_BtnMReconnoitre.EnableWindow ( true ) ;
				m_BtnMEudRegister.EnableWindow ( true ) ;
				m_BtnMSecret.EnableWindow ( true ) ;
				m_StaMOffer.EnableWindow ( true ) ;
				m_StaMOfferText.EnableWindow ( true ) ;
				m_StaMTreatment.EnableWindow ( true ) ;
				m_StaMTreatmentText.EnableWindow ( true ) ;
				{
					IGameDataSet* pDataSet = GameDataSetQuery () ;
					char* pszRank = CPlayer::GetRankName ( 9999, ucType ) ;
					sprintf ( szText, pDataSet->GetStr ( 160638 ), pszRank ) ;
					m_StaAfficheTitle.SetWindowText ( szText ) ;
				}
				this->RefreshAffiche () ;
			}
			else if ( nMode == 1 )
			{
				m_StaMOffer.EnableWindow ( false ) ;
				m_StaMOfferText.EnableWindow ( false ) ;
				m_StaMTreatmentText.EnableWindow ( false ) ;
				m_StaMTreatment.EnableWindow ( false ) ;
				strcpy ( szText, GameDataSetQuery()->GetStr ( 160629 ) ) ;
				m_StaHTreatment.SetWindowText ( szText ) ;
				m_StaHOffer.SetWindowText ( GameDataSetQuery()->GetStr ( 160274 ) ) ;
				m_StaHOfferText.EnableWindow ( true ) ;
				m_StaHTreatmentText.EnableWindow ( true ) ;
				m_BtnHDetail.EnableWindow ( true ) ;
				m_BtnHReconnoitre.EnableWindow ( true ) ;
				m_BtnHEudRegister.EnableWindow ( true ) ;
				m_BtnHSecret.EnableWindow ( true ) ;
				m_StaHTreatment.EnableWindow ( true ) ;
				m_StaHOffer.EnableWindow ( true ) ;
				{
					IGameDataSet* pDataSet = GameDataSetQuery () ;
					char* pszRank = CPlayer::GetRankName ( 9999, ucType ) ;
					sprintf ( szText, pDataSet->GetStr ( 160640 ), pszRank ) ;
					m_StaAfficheTitle.SetWindowText ( szText ) ;
				}
				m_BtnHowUpCorpsGrade.EnableWindow ( true ) ;
				m_BtnHowUpJob.EnableWindow ( true ) ;
				m_BtnCorpsFrame.EnableWindow ( true ) ;
				m_BtnAllOffer.EnableWindow ( true ) ;
				m_BtnGetOut.EnableWindow ( true ) ;
				m_BtnDiplomacy.EnableWindow ( true ) ;
			}
		}
	}
	this->LoadBuilding () ;
}

LRESULT CDlgCastleScene::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE && wParam )
		for ( int nBoard = 0; nBoard < 3; nBoard++ )
			m_DlgAdBoard[nBoard].EnableWindow ( false ) ;
	if ( message == WM_ENABLE && wParam == 0 )
	{
		::KillTimer ( m_hWnd, 1 ) ;
		CStateFlag* pFlag = g_objHero.QueryStateFlag () ;
		CStateFlag* pFlag2 = g_objHero.QueryStateFlag () ;
		pFlag2->SetState ( pFlag->GetData08 () ) ;
		CDlgCastleScene::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x22A, 0 ) ;
		m_bRandom = true ;
		m_objEffect.Clear () ;
		CDlgCastleScene::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x278, 0 ) ;
		this->ClearEffect () ;
	}
	return CMyDialog::WindowProc ( message, wParam, lParam ) ;
}

void CDlgCastleScene::OnBtnOffer()
{
	if ( m_nType == 0 )
		CDlgCastleScene::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x187, 0 ) ;
}

void CDlgCastleScene::OnBtnReconnoitre()
{
	if ( m_nType == 0 )
		CDlgCastleScene::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x1D2, 0 ) ;
}

void CDlgCastleScene::OnBtnEudRegister()
{
	if ( m_nType == 0 )
		CDlgCastleScene::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x21D, 0 ) ;
}

void CDlgCastleScene::OnBtnHSecret()
{
	::PostCmd ( CMD_NORMAL + 828, 0 ) ;
}

void CDlgCastleScene::OnBtnMSecret()
{
	if ( m_nType == 0 )
		CDlgCastleScene::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x21C, 0 ) ;
}

void CDlgCastleScene::OnBtnRecruit()
{
	if ( g_objGameMap.GetType () & 0x80 )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161342 ), 0x7D5, 0xFF0000, 0, false, false ) ;
		return ;
	}
	if ( m_nType == 0 )
		CDlgCastleScene::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x21B, 0 ) ;
}

void CDlgCastleScene::OnBtnDetail()
{
	if ( m_nType == 0 )
		CDlgCastleScene::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x21A, m_nType ) ;
	else if ( m_nType == 1 )
		CDlgCastleScene::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x2A4, 1 ) ;
}

void CDlgCastleScene::OnBtnDiplomacy()
{
	if ( m_nType == 0 )
		CDlgCastleScene::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x21E, 0 ) ;
	else if ( m_nType == 1 )
		g_objHero.SendName132 ( g_objHero.m_idData6360 ) ;
}

void CDlgCastleScene::OnBtnGetOut()
{
	m_bRandom = false ;
	this->Refresh ( 0, m_nType ) ;
}

void CDlgCastleScene::OnBtnAllOffer()
{
	g_objHero.ClearRecord2780 () ;
	if ( m_nType == 0 )
		CDlgCastleScene::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x2A4, 0 ) ;
	else if ( m_nType == 1 )
		CDlgCastleScene::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x2A4, 1 ) ;
}

void CDlgCastleScene::OnBtnPersonnel()
{
}

void CDlgCastleScene::OnBtnCorpsFrame()
{
	if ( m_nType == 0 )
		CDlgCastleScene::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x224, 0 ) ;
	else if ( m_nType == 1 )
	{
		SyndicateInfo* pInfo = g_objHero.GetSynInfo6328 () ;
		if ( pInfo != NULL )
			g_objHero.QuerySynPrompt ()->SendName1C ( pInfo->szName ) ;
	}
}

void CDlgCastleScene::OnBtnHowUpJob()
{
	if ( m_nType == 0 )
		CDlgCastleScene::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x21C, 2 ) ;
}

void CDlgCastleScene::OnBtnHowUpCorpsGrade()
{
	if ( m_nType == 0 )
		CDlgCastleScene::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x21C, 1 ) ;
}

void CDlgCastleScene::OnBtnCancelIssue()
{
}

void CDlgCastleScene::OnBtnIssue()
{
	if ( ( USHORT ) g_objHero.GetSyndicateRank () == 1000 && m_nType == 0 )
	{
		char szAffiche[256] = "" ;
		m_EdtAffiche.GetWindowText ( szAffiche, 256 ) ;
		FeatureHubQuery ()->MaskMutedWord ( szAffiche ) ;
		g_objHero.SendSyndicateAnnounce ( szAffiche ) ;
	}
}

void CDlgCastleScene::OnSetfocusEdtAffiche()
{
	if ( ( USHORT ) g_objHero.GetSyndicateRank () == 1000 && m_nType == 0 )
	{
		m_EdtAffiche.SetFocus () ;
		m_BtnCancelIssue.EnableWindow ( true ) ;
		m_BtnIssue.EnableWindow ( true ) ;
	}
}

void CDlgCastleScene::AfterCreate()
{
	if ( g_pGameFont )
		m_EdtAffiche.SetFont ( g_pGameFont ) ;
}

BOOL CDlgCastleScene::IsCaptureKey()
{
	if ( m_bShow && CWnd::GetFocus () == &m_EdtAffiche )
		return true ;
	return false ;
}

void CDlgCastleScene::RefreshAffiche()
{
	m_EdtAffiche.SetWindowText ( NULL ) ;
	m_StaAfficheWriter.SetWindowText ( NULL ) ;
	m_StaAfficheTime.SetWindowText ( NULL ) ;
	m_EdtAffiche.EnableWindow ( false ) ;
	m_BtnIssue.EnableWindow ( false ) ;
	m_BtnCancelIssue.EnableWindow ( false ) ;
	m_BtnAfficheDetail.EnableWindow ( true ) ;
	if ( m_nType == 0 )
	{
		if ( g_objHero.GetSydicateID () == ID_NONE )
			return ;
		char szAffiche[256 + 16] = "" ;
		strcpy ( szAffiche, g_objHero.GetSyndicateAnnounce () ) ;
		if ( strlen ( szAffiche ) > 0 )
		{
			m_EdtAffiche.SetWindowText ( szAffiche ) ;
			if ( ::SendMessage ( m_EdtAffiche.m_hWnd, EM_GETLINECOUNT, 0, 0 ) >= 4 )
			{
				int nIndex = ::SendMessage ( m_EdtAffiche.m_hWnd, EM_LINEINDEX, 3, 0 ) ;
				int nLength = ::SendMessage ( m_EdtAffiche.m_hWnd, EM_LINELENGTH, nIndex, 0 ) ;
				sprintf ( szAffiche + nLength + nIndex, "%s", GameDataSetQuery()->GetStr ( 160734 ) ) ;
				m_EdtAffiche.SetWindowText ( szAffiche ) ;
			}
			char szWriter[256] = "" ;
			UCHAR ucType = g_objHero.GetDataEBC () ;
			IGameDataSet* pDataSet = GameDataSetQuery () ;
			char* pszLeader = g_objHero.GetSyndicateLeaderName () ;
			char* pszRank = CPlayer::GetRankName ( 1000, ucType ) ;
			sprintf ( szWriter, pDataSet->GetStr ( 160639 ), pszRank, pszLeader ) ;
			m_StaAfficheWriter.SetWindowText ( szWriter ) ;
			m_StaAfficheTime.SetWindowText ( g_objHero.GetSyndicateAnnounceTime () ) ;
		}
	}
	else if ( m_nType == 1 )
	{
		SyndicateInfo* pInfo = g_objHero.GetSynInfo6328 () ;
		if ( pInfo == NULL )
			return ;
		char szAffiche[256 + 16] = "" ;
		strcpy ( szAffiche, g_objHero.m_szData64C4 ) ;
		if ( strlen ( szAffiche ) > 0 )
		{
			UCHAR ucType = g_objHero.GetSynInfo6328Data37 () ;
			m_EdtAffiche.SetWindowText ( szAffiche ) ;
			if ( ::SendMessage ( m_EdtAffiche.m_hWnd, EM_GETLINECOUNT, 0, 0 ) > 2 )
			{
				m_EdtAffiche.SetWindowText ( szAffiche ) ;
				if ( ::SendMessage ( m_EdtAffiche.m_hWnd, EM_GETLINECOUNT, 0, 0 ) > 2 )
				{
					int nIndex = ::SendMessage ( m_EdtAffiche.m_hWnd, EM_LINEINDEX, 1, 0 ) ;
					int nLength = ::SendMessage ( m_EdtAffiche.m_hWnd, EM_LINELENGTH, nIndex, 0 ) ;
					sprintf ( szAffiche + nLength + nIndex, "%s", GameDataSetQuery()->GetStr ( 160734 ) ) ;
					m_EdtAffiche.SetWindowText ( szAffiche ) ;
				}
			}
			char szWriter[256] = "" ;
			IGameDataSet* pDataSet = GameDataSetQuery () ;
			char* pszRank = CPlayer::GetRankName ( 1000, ucType ) ;
			sprintf ( szWriter, pDataSet->GetStr ( 160639 ), pszRank, pInfo->szLeader ) ;
			m_StaAfficheWriter.SetWindowText ( szWriter ) ;
			m_StaAfficheTime.SetWindowText ( g_objHero.m_szData65C4 ) ;
		}
	}
}

void CDlgCastleScene::OnBtnTotemAltar()
{
	::PostCmd ( CMD_NORMAL + 835, m_nType ) ;
	EnableWindow ( false ) ;
}

void CDlgCastleScene::OnBtnMagicGuild()
{
}

void CDlgCastleScene::OnBtnCorpsHall()
{
	if ( m_nMode == 0 )
	{
		m_bRandom = false ;
		this->Refresh ( 1, m_nType ) ;
	}
}

void CDlgCastleScene::OnBtnPage()
{
	m_bPageDown = !m_bPageDown ;
	if ( m_bPageDown )
	{
		m_BtnPage.ChangeImage ( "CorpsPgup" ) ;
		m_BtnCorpsHall.EnableWindow ( false ) ;
		m_BtnTotemAltar.EnableWindow ( false ) ;
		m_BtnMagicGuild.EnableWindow ( false ) ;
	}
	else
	{
		m_BtnPage.ChangeImage ( "CorpsPgdn" ) ;
		m_BtnCorpsHall.EnableWindow ( true ) ;
		m_BtnTotemAltar.EnableWindow ( true ) ;
		m_BtnMagicGuild.EnableWindow ( true ) ;
	}
}

void CDlgCastleScene::LoadBuilding()
{
	int nLevel = 0 ;
	DWORD dwPopulation = 0 ;
	int nTotem = 0 ;
	if ( m_nType == 0 )
	{
		nLevel = g_objHero.GetSyndicateSynRank () ;
		dwPopulation = g_objHero.GetSyndicatePopulation () ;
		nTotem = g_objHero.QuerySynTotem ()->GetData94 () ;
	}
	else if ( m_nType == 1 )
	{
		nLevel = g_objHero.GetSynInfo6328Rank () ;
		dwPopulation = g_objHero.GetSynInfo6328Population () ;
		nTotem = g_objHero.QuerySynTotem ()->GetData98 () ;
	}
	int i ;
	for ( i = 0 ; i < RoleDataQueryEx ()->GetSynCastleAmount0 () ; i++ )
	{
		SynCastleInfo* pInfo = RoleDataQueryEx ()->GetSynCastle0 ( i ) ;
		if ( pInfo && nLevel >= pInfo->nMinData && nLevel <= pInfo->nMaxData )
		{
			if ( !pInfo->ucBackScreen )
				m_setFrontInfo.push_back ( pInfo ) ;
			else
				m_setBackInfo.push_back ( pInfo ) ;
		}
	}
	for ( i = 0 ; i < RoleDataQueryEx ()->GetSynCastleAmount1 () ; i++ )
	{
		SynCastleInfo* pInfo = RoleDataQueryEx ()->GetSynCastle1 ( i ) ;
		if ( pInfo && dwPopulation >= ( DWORD )pInfo->nMinData && dwPopulation <= ( DWORD )pInfo->nMaxData )
		{
			if ( !pInfo->ucBackScreen )
				m_setFrontInfo.push_back ( pInfo ) ;
			else
				m_setBackInfo.push_back ( pInfo ) ;
		}
	}
	for ( i = 0 ; i < RoleDataQueryEx ()->GetSynCastleAmount2 () ; i++ )
	{
		SynCastleInfo* pInfo = RoleDataQueryEx ()->GetSynCastle2 ( i ) ;
		if ( pInfo && nTotem >= pInfo->nMinData && nTotem <= pInfo->nMaxData )
		{
			if ( !pInfo->ucBackScreen )
				m_setFrontInfo.push_back ( pInfo ) ;
			else
				m_setBackInfo.push_back ( pInfo ) ;
		}
	}
	if ( m_bRandom )
	{
		VECTOR_CASTLESCENE_INFO setInfo ;
		for ( i = 0 ; i < RoleDataQueryEx ()->GetSynCastleAmount3 () ; i++ )
		{
			SynCastleInfo* pInfo = RoleDataQueryEx ()->GetSynCastle3 ( i ) ;
			if ( pInfo == NULL )
				continue ;
			if ( pInfo->ucBackScreen == 1 )
			{
				if ( nLevel >= pInfo->nMinData && nLevel <= pInfo->nMaxData )
					setInfo.push_back ( pInfo ) ;
			}
			else if ( pInfo->ucBackScreen == 2 )
			{
				if ( dwPopulation >= ( DWORD )pInfo->nMinData && dwPopulation <= ( DWORD )pInfo->nMaxData )
					setInfo.push_back ( pInfo ) ;
			}
			else if ( pInfo->ucBackScreen == 3 )
			{
				if ( nTotem >= pInfo->nMinData && nTotem <= pInfo->nMaxData )
					setInfo.push_back ( pInfo ) ;
			}
		}
		if ( setInfo.size () != 0 )
		{
			int nAmount = ::RandGet ( setInfo.size () + 1, true ) ;
			for ( int j = 0 ; j < nAmount ; j++ )
			{
				if ( setInfo[j] )
					m_setFrontInfo.push_back ( setInfo[j] ) ;
			}
		}
	}
	for ( i = 0 ; i < RoleDataQueryEx ()->GetSynCastleAmount4 () ; i++ )
	{
		SynCastleInfo* pInfo = RoleDataQueryEx ()->GetSynCastle4 ( i ) ;
		if ( pInfo == NULL || strlen ( pInfo->strEffect.c_str () ) == 0 || _stricmp ( pInfo->strEffect.c_str (), "null" ) == 0 )
			continue ;
		if ( pInfo->ucBackScreen == 1 )
		{
			if ( nLevel >= pInfo->nMinData && nLevel <= pInfo->nMaxData )
				m_setEffectInfo.push_back ( pInfo ) ;
		}
		else if ( pInfo->ucBackScreen == 2 )
		{
			if ( dwPopulation >= ( DWORD )pInfo->nMinData && dwPopulation <= ( DWORD )pInfo->nMaxData )
				m_setEffectInfo.push_back ( pInfo ) ;
		}
		else if ( pInfo->ucBackScreen == 3 )
		{
			if ( nTotem >= pInfo->nMinData && nTotem <= pInfo->nMaxData )
				m_setEffectInfo.push_back ( pInfo ) ;
		}
	}
}

void CDlgCastleScene::ShowBackBuilding()
{
	for ( UINT i = 0 ; i < m_setBackInfo.size () ; i++ )
	{
		SynCastleInfo* pInfo = m_setBackInfo[i] ;
		if ( pInfo == NULL )
			continue ;
		IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, pInfo->strFrame1.c_str (), EXIGENCE_IMMEDIATE ) ;
		if ( pAni == NULL )
			continue ;
		pAni->Show ( 0, pInfo->nX + m_Pnt.x, pInfo->nY + m_Pnt.y ) ;
		CPoint pt ;
		::GetCursorPos ( &pt ) ;
		::ScreenToClient ( m_hWnd, &pt ) ;
		if ( pt.x >= pInfo->nLeft && pt.x <= pInfo->nRight && pt.y >= pInfo->nTop && pt.y <= pInfo->nBottom && m_bDebug )
		{
			CMyBitmap::ShowRect ( m_Pnt.x + pInfo->nX, m_Pnt.y + pInfo->nY, m_Pnt.x + pInfo->nRight, m_Pnt.y + pInfo->nBottom, 0xFFFFFFFF ) ;
			char szInfo[256] = "" ;
			sprintf ( szInfo, "%s---Show Position: nX=%d, nY=%d, nRight=%d, nBottom=%d\n", pInfo->strName.c_str (), pInfo->nX, pInfo->nY,
				pInfo->nRight, pInfo->nBottom ) ;
			CMyBitmap::ShowString ( pt.x + m_Pnt.x + 0x32, m_Pnt.y + pt.y, 0xFFFFFF, szInfo ) ;
		}
	}
}

#pragma runtime_checks ( "u", off )
void CDlgCastleScene::ShowBuilding()
{
	int nBgX, nBgY ;
	int nWorldX, nWorldY ;
	for ( UINT i = 0 ; i < m_setFrontInfo.size () ; i++ )
	{
		SynCastleInfo* pInfo = m_setFrontInfo[i] ;
		if ( pInfo == NULL )
			continue ;
		IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, pInfo->strFrame1.c_str (), EXIGENCE_IMMEDIATE ) ;
		if ( pAni == NULL )
			continue ;
		pAni->Show ( 0, pInfo->nX + m_Pnt.x, pInfo->nY + m_Pnt.y ) ;
		CPoint pt ;
		::GetCursorPos ( &pt ) ;
		::ScreenToClient ( m_hWnd, &pt ) ;
		if ( m_bDebug )
		{
			char szMouse[128] = "" ;
			sprintf ( szMouse, "Mouse Point: x=%d, y=%d\n", pt.x, pt.y ) ;
			CMyBitmap::ShowString ( pt.x + m_Pnt.x + 0x32, m_Pnt.y + pt.y - CMyBitmap::GetFontSize (), 0xFFFFFF, szMouse ) ;
		}
		if ( !pInfo->ucFocusOn )
			continue ;
		if ( pt.x < pInfo->nLeft || pt.x > pInfo->nRight || pt.y < pInfo->nTop || pt.y > pInfo->nBottom )
			continue ;
		CRoleEffect* pGameEffect = m_mapEffect[pInfo] ;
		if ( pGameEffect == NULL )
		{
#pragma push_macro("new")
#undef new
			pGameEffect = new ( std::nothrow ) CRoleEffect ;
#pragma pop_macro("new")
			MYASSERT ( pGameEffect ) ;
			m_mapEffect[pInfo] = pGameEffect ;
		}
		if ( !::PtInRect ( &m_rcFocus, pt ) )
			pGameEffect->Clear () ;
		m_rcFocus.left = pInfo->nLeft ;
		m_rcFocus.top = pInfo->nTop ;
		m_rcFocus.right = pInfo->nRight ;
		m_rcFocus.bottom = pInfo->nBottom ;
		IAni* pAni2 = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, pInfo->strFrame2.c_str (), EXIGENCE_IMMEDIATE ) ;
		if ( pAni2 && _stricmp ( pInfo->strFrame2.c_str (), "null" ) != 0 )
			pAni2->Show ( 0, pInfo->nX + m_Pnt.x, pInfo->nY + m_Pnt.y ) ;
		if ( m_bDebug )
		{
			CMySize sizeAni = pAni->GetSize ( 0 ) ;
			CMyBitmap::ShowRect ( m_Pnt.x + pInfo->nX, m_Pnt.y + pInfo->nY, sizeAni.iWidth + m_Pnt.x, sizeAni.iHeight + m_Pnt.y, 0xFFFFFFFF ) ;
			char szInfo[256] = "" ;
			sprintf ( szInfo, "%s---Show Position: nX=%d, nY=%d, nRight=%d, nBottom=%d\n", pInfo->strName.c_str (), pInfo->nX, pInfo->nY,
				pInfo->nRight, pInfo->nBottom ) ;
			CMyBitmap::ShowString ( pt.x + m_Pnt.x + 0x32, m_Pnt.y + pt.y, 0xFFFFFF, szInfo ) ;
			sprintf ( szInfo, "%s---Valid Rect: nLeft=%d, nTop=%d, nRight=%d, nBottom=%d\n", pInfo->strName.c_str (), pInfo->nLeft, pInfo->nTop,
				pInfo->nRight, pInfo->nBottom ) ;
			CMyBitmap::ShowString ( pt.x + m_Pnt.x + 0x32, CMyBitmap::GetFontSize () + m_Pnt.y + pt.y, 0xFFFFFF, szInfo ) ;
			CMyBitmap::ShowRect ( m_Pnt.x + pInfo->nLeft, m_Pnt.y + pInfo->nTop, m_Pnt.x + pInfo->nRight, m_Pnt.y + pInfo->nBottom, 0xFFFF0000 ) ;
		}
		for ( UINT j = 0 ; j < pInfo->setFrameEffect.size () ; j++ )
		{
			std::string strEffect = pInfo->setFrameEffect[j] ;
			if ( _stricmp ( strEffect.c_str (), "null" ) != 0 && !pGameEffect->TestEffect ( strEffect.c_str () ) )
				pGameEffect->Add ( strEffect.c_str (), false, 0, 0, false ) ;
		}
		g_objGameMap.Screen2World ( pInfo->nX + m_Pnt.x, pInfo->nY + m_Pnt.y, nWorldX, nWorldY ) ;
		g_objGameMap.World2Bg ( nWorldX, nWorldY, nBgX, nBgY ) ;
		pGameEffect->Process () ;
		pGameEffect->Show ( nBgX, nBgY, NULL ) ;
		if ( pInfo->ucFocusOn && m_bLButton )
		{
			if ( pInfo->ucFocusOn == 1 )
				this->OnBtnCorpsHall () ;
			else if ( pInfo->ucFocusOn == 2 )
				this->OnBtnTotemAltar () ;
		}
		if ( m_bLButton && strlen ( pInfo->strClickMusic.c_str () ) != 0 && _stricmp ( pInfo->strClickMusic.c_str (), "null" ) != 0 )
			RoleDataQuery ()->PlaySound ( pInfo->strClickMusic.c_str (), 0, 0, 0, 0, 100 ) ;
	}
	for ( UINT k = 0 ; k < m_setEffectInfo.size () ; k++ )
	{
		SynCastleInfo* pInfo = m_setEffectInfo[k] ;
		if ( pInfo == NULL )
			continue ;
		g_objGameMap.Screen2World ( pInfo->nX + m_Pnt.x, pInfo->nY + m_Pnt.y, nWorldX, nWorldY ) ;
		g_objGameMap.World2Bg ( nWorldX, nWorldY, nBgX, nBgY ) ;
		if ( _stricmp ( pInfo->strEffect.c_str (), "null" ) != 0 && !m_objEffect.TestEffect ( pInfo->strEffect.c_str () ) )
			m_objEffect.Add ( pInfo->strEffect.c_str (), false, 0, 0, false ) ;
	}
	m_objEffect.Process () ;
	m_objEffect.Show ( nBgX, nBgY, NULL ) ;
}
#pragma runtime_checks ( "", restore )
void CDlgCastleScene::OnBtnClose()
{
	if ( m_nType == 0 )
		EnableWindow ( false ) ;
	else if ( m_nType == 1 )
		CDlgCastleScene::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x1D5, 0 ) ;
}

void CDlgCastleScene::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_bLButton = true ;
	CMyDialog::OnLButtonDown ( nFlags, point ) ;
}

void CDlgCastleScene::OnTimer(UINT nIDEvent)
{
	if ( nIDEvent == 1 )
	{
		int nDelay = atoi ( GameDataSetQuery()->GetStr ( 160685 ) ) ;
		DWORD dwNow = ::TimeGet () ;
		if ( m_dwWaitTime + nDelay < dwNow )
		{
			::KillTimer ( m_hWnd, 1 ) ;
			m_bWait = false ;
			this->Refresh ( 0, m_nType ) ;
		}
	}
	CMyDialog::OnTimer ( nIDEvent ) ;
}

void CDlgCastleScene::SetButtonImage(int nType)
{
	if ( nType == 0 )
	{
		m_BtnRecruit.ChangeImage ( "Recruit" ) ;
		m_BtnMReconnoitre.ChangeImage ( "Reconnoitre" ) ;
		m_BtnMEudRegister.ChangeImage ( "NSEudRegister" ) ;
		m_BtnMSecret.ChangeImage ( "Secret" ) ;
		m_BtnHReconnoitre.ChangeImage ( "Reconnoitre" ) ;
		m_BtnHEudRegister.ChangeImage ( "NSEudRegister" ) ;
		m_BtnHSecret.ChangeImage ( "Syn_SeeJobBtn" ) ;
		m_BtnIssue.ChangeImage ( "issuanceBtn" ) ;
		m_BtnHowUpCorpsGrade.ChangeImage ( "HowUpCorpsGrade" ) ;
		m_BtnHowUpJob.ChangeImage ( "HowUpJob" ) ;
		m_BtnCorpsFrame.ChangeImage ( "SeeCorpsFrame" ) ;
		m_BtnAllOffer.ChangeImage ( "SeeAllOffer" ) ;
		m_BtnPersonnel.ChangeImage ( "PersonnelOrdain" ) ;
		m_BtnGetOut.ChangeImage ( "GetOutStroll" ) ;
		m_BtnOffer.ChangeImage ( "Offer" ) ;
		m_BtnContribute.ChangeImage ( "NSContribute" ) ;
		m_BtnDiplomacy.ChangeImage ( "SeeCorpsDiplomatism" ) ;
	}
	else if ( nType == 1 )
	{
		m_BtnRecruit.ChangeImage ( "Recruit03" ) ;
		m_BtnMReconnoitre.ChangeImage ( "Reconnoitre03" ) ;
		m_BtnMEudRegister.ChangeImage ( "NSEudRegister3" ) ;
		m_BtnMSecret.ChangeImage ( "Secret03" ) ;
		m_BtnHReconnoitre.ChangeImage ( "Reconnoitre03" ) ;
		m_BtnHEudRegister.ChangeImage ( "NSEudRegister3" ) ;
		m_BtnHSecret.ChangeImage ( "Syn_SeeJobBtn03" ) ;
		m_BtnHowUpCorpsGrade.ChangeImage ( "HowUpCorpsGrade03" ) ;
		m_BtnHowUpJob.ChangeImage ( "HowUpJob03" ) ;
		m_BtnPersonnel.ChangeImage ( "PersonnelOrdain03" ) ;
		m_BtnOffer.ChangeImage ( "Offer03" ) ;
		m_BtnContribute.ChangeImage ( "NSContribute03" ) ;
	}
}

void CDlgCastleScene::OnLButtonUp(UINT nFlags, CPoint point)
{
	m_bLButton = false ;
	CMyDialog::OnLButtonUp ( nFlags, point ) ;
}

void CDlgCastleScene::OnBtnAfficheDetail()
{
	m_bAfficheDetail = true ;
	CDlgCastleScene::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x232, m_nType ) ;
}

BOOL CDlgCastleScene::PreTranslateMessage(MSG* pMsg)
{
	if ( pMsg->message == WM_RBUTTONDOWN )
	{
		CRect rect ;
		::GetWindowRect ( m_EdtAffiche.m_hWnd, rect ) ;
		rect.right = m_EdtAffiche.GetWidth () + rect.left ;
		rect.bottom = m_EdtAffiche.GetHeight () + rect.top ;
		CPoint pt ;
		::GetCursorPos ( &pt ) ;
		if ( ::PtInRect ( rect, pt ) )
			return true ;
	}
	return CMyDialog::PreTranslateMessage ( pMsg ) ;
}

void CDlgCastleScene::RefreshInstruct()
{
	char szText[256] = "" ;
	CInstruct* pInstruct = g_objHero.QueryInstruct () ;
	IGameDataSet* pDataSet = GameDataSetQuery () ;
	int nTimes = pInstruct->GetLegionTimes () ;
	sprintf ( szText, pDataSet->GetStr ( 160947 ), nTimes ) ;
	m_StaInstructText.SetWindowText ( szText ) ;
}

void CDlgCastleScene::ClearEffect()
{
	for ( MAP_CASTLESCENE_EFFECT::iterator it = m_mapEffect.begin () ; it != m_mapEffect.end () ; it++ )
	{
		if ( it->second )
			delete it->second ;
	}
	m_mapEffect.clear () ;
}

void CDlgCastleScene::OnDestroy()
{
	CMyDialog::OnDestroy () ;
	this->ClearEffect () ;
}

void CDlgCastleScene::OnBtnJobOrdain()
{
	CDlgCastleScene::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x2A2, 0 ) ;
}

void CDlgCastleScene::OnRButtonDown(UINT nFlags, CPoint point)
{
	CMyDialog::OnRButtonDown(nFlags, point);
}

void CDlgCastleScene::RefreshAdBoard()
{
	int nStr[6] = { 161591, 161592, 161593, 161594, 161595, 161596 } ;
	for ( int i = 0; i < 3; i++ )
	{
		OBJID idAd = 0 ;
		int nState = -1 ;
		std::string strText = "" ;
		std::string strName = "" ;
		FeatureHubQuery ()->GetBoard ( i, idAd, nState, strText, strName ) ;
		if ( !m_DlgAdBoard[i].IsWindowEnabled () )
		{
			m_DlgAdBoard[i].EnableWindow ( true ) ;
			CRect rect ;
			m_DlgAdBoard[i].GetDlgRect ( rect ) ;
			int nX = atoi ( GameDataSetQuery()->GetStr ( nStr[2 * i] ) ) ;
			int nY = atoi ( GameDataSetQuery()->GetStr ( nStr[2 * i + 1] ) ) ;
			m_DlgAdBoard[i].MoveWindow ( nX, nY, rect.right - rect.left, rect.bottom - rect.top, true ) ;
		}
		char szText[512] ;
		CorpsAdBoardText ( szText, nState, strText, strName ) ;
		m_DlgAdBoard[i].SetAd ( idAd, nState, std::string ( szText ) ) ;
	}
}
