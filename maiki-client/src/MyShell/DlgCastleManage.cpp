#include "stdafx.h"
#include "myshell.h"
#include "DlgCastleManage.h"

#include "CastleManager.h"
#include "FeatureHub.h"
#include "Shop.h"
#include "GameDataSetProvisional.h"
#include <algorithm>
#include <vector>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const DWORD	CASTLEMANAGE_COLOR_DEFAULT	= 0xC69608 ;

CDlgCastleManage::CDlgCastleManage(CWnd* pParent )
	: CMyDialog(CDlgCastleManage::IDD, pParent)
{
	m_pChkTab[2] = &m_ChkDecoration ;
	m_dwColorValue = CASTLEMANAGE_COLOR_DEFAULT ;
	m_dwColorLabel = CASTLEMANAGE_COLOR_DEFAULT ;
	m_dwColorUnused = CASTLEMANAGE_COLOR_DEFAULT ;
	m_pChkTab[1] = &m_ChkBuilding ;
	m_nTab = CASTLEMANAGE_TAB_CASTLE ;
	m_pChkTab[0] = &m_ChkOverview ;
}


void CDlgCastleManage::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2613, m_StaBuildTodayTx);
	DDX_Control(pDX, 2608, m_StaBuildToday);
	DDX_Control(pDX, 2607, m_StaOwnerPotency);
	DDX_Control(pDX, 2606, m_StaLineBg);
	DDX_Control(pDX, 2488, m_BtnNext);
	DDX_Control(pDX, 2610, m_StaDecoMaxTx);
	DDX_Control(pDX, 2602, m_StaDecoMax);
	DDX_Control(pDX, 2600, m_StaDecoTotalTx);
	DDX_Control(pDX, 2599, m_StaDecoTotal);
	DDX_Control(pDX, 2612, m_StaDecoKindChoiceTx);
	DDX_Control(pDX, 2604, m_StaDecoKindChoice);
	DDX_Control(pDX, 2611, m_StaDecoKindPlacedTx);
	DDX_Control(pDX, 2603, m_StaDecoKindPlaced);
	DDX_Control(pDX, 2609, m_StaDecoPlacedTx);
	DDX_Control(pDX, 2601, m_StaDecoPlaced);
	DDX_Control(pDX, 2234, m_BtnOk);
	DDX_Control(pDX, 2605, m_BtnUpgrade);
	DDX_Control(pDX, 2598, m_StaLine3);
	DDX_Control(pDX, 2585, m_StaLine2);
	DDX_Control(pDX, 2584, m_StaLine1);
	DDX_Control(pDX, 2596, m_StaSatisfyAmountTx);
	DDX_Control(pDX, 2591, m_StaSatisfyAmount);
	DDX_Control(pDX, 2597, m_StaBaseAmountTx);
	DDX_Control(pDX, 2592, m_StaBaseAmount);
	DDX_Control(pDX, 2594, m_StaHouseAmountTx);
	DDX_Control(pDX, 2589, m_StaHouseAmount);
	DDX_Control(pDX, 2582, m_StaFoodMaxTx);
	DDX_Control(pDX, 2583, m_StaFoodTx);
	DDX_Control(pDX, 2590, m_StaFarmAmount);
	DDX_Control(pDX, 2595, m_StaFarmAmountTx);
	DDX_Control(pDX, 2579, m_StaSatisfyTx);
	DDX_Control(pDX, 2580, m_StaPopulationTx);
	DDX_Control(pDX, 2581, m_StaPopStateTx);
	DDX_Control(pDX, 2578, m_StaLevelTx);
	DDX_Control(pDX, 2593, m_StaUpgradableTx);
	DDX_Control(pDX, 2588, m_StaUpgradable);
	DDX_Control(pDX, 2587, m_StaBuildingTotalTx);
	DDX_Control(pDX, 2586, m_StaBuildingTotal);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 2576, m_StaFoodMax);
	DDX_Control(pDX, 2577, m_StaFood);
	DDX_Control(pDX, 2573, m_StaSatisfy);
	DDX_Control(pDX, 2575, m_StaPopState);
	DDX_Control(pDX, 2574, m_StaPopulation);
	DDX_Control(pDX, 2570, m_StaCastleName);
	DDX_Control(pDX, 2572, m_StaLevel);
	DDX_Control(pDX, 2569, m_ChkDecoration);
	DDX_Control(pDX, 2567, m_ChkOverview);
	DDX_Control(pDX, 2568, m_ChkBuilding);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1180, m_BtnClose);
	DDX_Control(pDX, 2571, m_BtnRename);
}


BEGIN_MESSAGE_MAP(CDlgCastleManage, CMyDialog)
	ON_BN_CLICKED(2571, OnBtnRename)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(2568, OnChkBuilding)
	ON_BN_CLICKED(2567, OnChkOverview)
	ON_BN_CLICKED(2569, OnChkDecoration)
	ON_BN_CLICKED(2234, OnBtnOk)
	ON_BN_CLICKED(2605, OnBtnUpgrade)
	ON_BN_CLICKED(2488, OnBtnNext)
END_MESSAGE_MAP()

LRESULT CDlgCastleManage::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
		EnablePage ( wParam != 0 ) ;
	return CMyDialog::WindowProc ( message, wParam, lParam ) ;
}

BOOL CDlgCastleManage::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return true ;
	IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
		m_strBg.c_str (),
		EXIGENCE_IMMEDIATE );
	if ( pShowAni == NULL )
		return false ;
	pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;

	m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_ChkDecoration.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_ChkOverview.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_ChkBuilding.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnOk.Show ( m_Pnt.x, m_Pnt.y ) ;
	ShowPage () ;
	return true ;
}

void CDlgCastleManage::ShowPage()
{
	switch ( m_nTab )
	{
	case CASTLEMANAGE_TAB_CASTLE:
		ShowCastle () ;
		break ;
	case CASTLEMANAGE_TAB_BUILDING:
		m_DlgCastleBuildingInfo.Show ( m_Pnt.x, m_Pnt.y ) ;
		break ;
	case CASTLEMANAGE_TAB_DECORATION:
		m_DlgCastleDecoration.Show ( m_Pnt.x, m_Pnt.y ) ;
		break ;
	default:
		break ;
	}
}

void CDlgCastleManage::ShowCastle()
{
	m_StaLineBg.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnRename.IsWindowEnabled () )
		m_BtnRename.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnUpgrade.IsWindowEnabled () )
		m_BtnUpgrade.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaCastleName.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaLevel.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaSatisfy.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaPopState.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaFoodMax.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaFood.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaBuildingTotal.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaUpgradable.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaHouseAmount.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaFarmAmount.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaSatisfyAmount.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaBaseAmount.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaDecoPlaced.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaDecoKindPlaced.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaPopulation.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaPopulationTx.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaLevelTx.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaSatisfyTx.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaPopStateTx.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaFoodMaxTx.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaFoodTx.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaBuildingTotalTx.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaUpgradableTx.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaHouseAmountTx.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaFarmAmountTx.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaSatisfyAmountTx.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaBaseAmountTx.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaDecoPlacedTx.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaDecoKindPlacedTx.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaOwnerPotency.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaBuildToday.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaBuildTodayTx.Show ( m_Pnt.x, m_Pnt.y ) ;
}

BOOL CDlgCastleManage::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_dwColorUnused = strtol ( GameDataSetQuery()->GetStr ( 160828 ), NULL, 16 ) ;
	m_dwColorLabel = strtol ( GameDataSetQuery()->GetStr ( 160827 ), NULL, 16 ) ;
	m_dwColorValue = strtol ( GameDataSetQuery()->GetStr ( 160866 ), NULL, 16 ) ;

	m_StaTitle.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaTitle.SetWindowText ( "" ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose", 0, 0, "NULL", 0 ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp", 0, 0, "NULL", 0 ) ;
	m_BtnOk.Init ( rect.left, rect.top, "PublicConfirm", 0, 0, "NULL", 0 ) ;
	m_BtnRename.Init ( rect.left, rect.top, "PetChange", 0, 0, "NULL", 2 ) ;
	m_BtnUpgrade.Init ( rect.left, rect.top, "alc_but_sj", 0, 0, "NULL", 2 ) ;
	m_ChkOverview.Init ( rect.left, rect.top, "alc_b_info", 2, "NULL" ) ;
	m_ChkBuilding.Init ( rect.left, rect.top, "alc_b_buildinfo", 2, "NULL" ) ;
	m_ChkDecoration.Init ( rect.left, rect.top, "alc_b_sight", 2, "NULL" ) ;

	m_StaCastleName.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaCastleName.SetFontType ( 2 ) ;
	m_StaCastleName.SetStaticPosType ( 1 ) ;
	m_StaCastleName.SetFontColor ( 0xFFFFFF ) ;
	m_StaLine1.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaLine1.SetWindowText ( GameDataSetQuery()->GetStr ( 160792 ) ) ;
	m_StaLine1.SetFontColor ( m_dwColorLabel ) ;
	m_StaLine2.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaLine2.SetWindowText ( GameDataSetQuery()->GetStr ( 160792 ) ) ;
	m_StaLine2.SetFontColor ( m_dwColorLabel ) ;
	m_StaLine3.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaLine3.SetWindowText ( GameDataSetQuery()->GetStr ( 160792 ) ) ;
	m_StaLine3.SetFontColor ( m_dwColorLabel ) ;
	m_StaLevel.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaLevel.SetWindowText ( GameDataSetQuery()->GetStr ( 160775 ) ) ;
	m_StaLevel.SetFontColor ( m_dwColorLabel ) ;
	m_StaLevel.SetFontName ( 1 ) ;
	m_StaLevelTx.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaLevelTx.SetFontColor ( m_dwColorValue ) ;
	m_StaLevelTx.SetFontName ( 1 ) ;
	m_StaSatisfy.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaSatisfy.SetFontColor ( m_dwColorLabel ) ;
	m_StaSatisfy.SetWindowText ( GameDataSetQuery()->GetStr ( 160776 ) ) ;
	m_StaSatisfy.SetFontName ( 1 ) ;
	m_StaSatisfyTx.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaSatisfyTx.SetFontColor ( m_dwColorValue ) ;
	m_StaSatisfyTx.SetFontName ( 1 ) ;
	m_StaPopulation.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaPopulation.SetFontColor ( m_dwColorLabel ) ;
	m_StaPopulation.SetWindowText ( GameDataSetQuery()->GetStr ( 160777 ) ) ;
	m_StaPopulation.SetFontName ( 1 ) ;
	m_StaPopulationTx.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaPopulationTx.SetFontColor ( m_dwColorValue ) ;
	m_StaPopulationTx.SetFontName ( 1 ) ;
	m_StaPopState.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaPopState.SetFontColor ( m_dwColorLabel ) ;
	m_StaPopState.SetWindowText ( GameDataSetQuery()->GetStr ( 160791 ) ) ;
	m_StaPopState.SetFontName ( 1 ) ;
	m_StaPopStateTx.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaPopStateTx.SetFontColor ( m_dwColorValue ) ;
	m_StaPopStateTx.SetFontName ( 1 ) ;
	m_StaFoodMax.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaFoodMax.SetFontColor ( m_dwColorLabel ) ;
	m_StaFoodMax.SetWindowText ( GameDataSetQuery()->GetStr ( 160778 ) ) ;
	m_StaFoodMax.SetFontName ( 1 ) ;
	m_StaFoodMaxTx.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaFoodMaxTx.SetFontColor ( m_dwColorValue ) ;
	m_StaFoodMaxTx.SetFontName ( 1 ) ;
	m_StaFood.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaFood.SetWindowText ( GameDataSetQuery()->GetStr ( 160779 ) ) ;
	m_StaFood.SetFontColor ( m_dwColorLabel ) ;
	m_StaFood.SetFontName ( 1 ) ;
	m_StaFoodTx.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaFoodTx.SetFontColor ( m_dwColorValue ) ;
	m_StaFoodTx.SetFontName ( 1 ) ;
	m_StaBuildingTotal.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaBuildingTotal.SetFontColor ( m_dwColorLabel ) ;
	m_StaBuildingTotal.SetFontType ( 2 ) ;
	m_StaBuildingTotal.SetWindowText ( GameDataSetQuery()->GetStr ( 160780 ) ) ;
	m_StaBuildingTotalTx.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaBuildingTotalTx.SetFontColor ( m_dwColorLabel ) ;
	m_StaBuildingTotalTx.SetFontType ( 2 ) ;
	m_StaBuildingTotalTx.SetFontName ( 1 ) ;
	m_StaUpgradable.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaUpgradable.SetFontColor ( m_dwColorLabel ) ;
	m_StaUpgradable.SetWindowText ( GameDataSetQuery()->GetStr ( 160781 ) ) ;
	m_StaUpgradable.SetFontName ( 1 ) ;
	m_StaUpgradableTx.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaUpgradableTx.SetFontColor ( m_dwColorValue ) ;
	m_StaUpgradableTx.SetFontName ( 1 ) ;
	m_StaHouseAmount.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaHouseAmount.SetFontColor ( m_dwColorLabel ) ;
	m_StaHouseAmount.SetWindowText ( GameDataSetQuery()->GetStr ( 160782 ) ) ;
	m_StaHouseAmount.SetFontName ( 1 ) ;
	m_StaHouseAmountTx.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaHouseAmountTx.SetFontColor ( m_dwColorValue ) ;
	m_StaHouseAmountTx.SetFontName ( 1 ) ;
	m_StaFarmAmount.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaFarmAmount.SetFontColor ( m_dwColorLabel ) ;
	m_StaFarmAmount.SetWindowText ( GameDataSetQuery()->GetStr ( 160783 ) ) ;
	m_StaFarmAmount.SetFontName ( 1 ) ;
	m_StaFarmAmountTx.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaFarmAmountTx.SetFontColor ( m_dwColorLabel ) ;
	m_StaFarmAmountTx.SetFontName ( 1 ) ;
	m_StaSatisfyAmount.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaSatisfyAmount.SetFontColor ( m_dwColorLabel ) ;
	m_StaSatisfyAmount.SetWindowText ( GameDataSetQuery()->GetStr ( 160784 ) ) ;
	m_StaSatisfyAmount.SetFontName ( 1 ) ;
	m_StaSatisfyAmountTx.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaSatisfyAmountTx.SetFontColor ( m_dwColorValue ) ;
	m_StaSatisfyAmountTx.SetFontName ( 1 ) ;
	m_StaBaseAmount.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaBaseAmount.SetFontColor ( m_dwColorLabel ) ;
	m_StaBaseAmount.SetWindowText ( GameDataSetQuery()->GetStr ( 160785 ) ) ;
	m_StaBaseAmount.SetFontName ( 1 ) ;
	m_StaBaseAmountTx.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaBaseAmountTx.SetFontColor ( m_dwColorValue ) ;
	m_StaBaseAmountTx.SetFontName ( 1 ) ;
	m_StaDecoTotal.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaDecoTotal.SetFontColor ( m_dwColorLabel ) ;
	m_StaDecoTotal.SetFontType ( 2 ) ;
	m_StaDecoTotal.SetWindowText ( GameDataSetQuery()->GetStr ( 160786 ) ) ;
	m_StaDecoTotalTx.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaDecoTotalTx.SetFontColor ( m_dwColorValue ) ;
	m_StaDecoTotalTx.SetFontName ( 1 ) ;
	m_StaDecoPlaced.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaDecoPlaced.SetFontColor ( m_dwColorLabel ) ;
	m_StaDecoPlaced.SetWindowText ( GameDataSetQuery()->GetStr ( 160787 ) ) ;
	m_StaDecoPlaced.SetFontName ( 1 ) ;
	m_StaDecoPlacedTx.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaDecoPlacedTx.SetFontColor ( m_dwColorValue ) ;
	m_StaDecoPlacedTx.SetFontName ( 1 ) ;
	m_StaDecoMax.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaDecoMax.SetFontColor ( m_dwColorLabel ) ;
	m_StaDecoMax.SetWindowText ( GameDataSetQuery()->GetStr ( 160788 ) ) ;
	m_StaDecoMax.SetFontName ( 1 ) ;
	m_StaDecoMaxTx.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaDecoMaxTx.SetFontColor ( m_dwColorValue ) ;
	m_StaDecoMaxTx.SetFontName ( 1 ) ;
	m_StaDecoKindPlaced.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaDecoKindPlaced.SetFontColor ( m_dwColorLabel ) ;
	m_StaDecoKindPlaced.SetWindowText ( GameDataSetQuery()->GetStr ( 160789 ) ) ;
	m_StaDecoKindPlaced.SetFontName ( 1 ) ;
	m_StaDecoKindPlacedTx.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaDecoKindPlacedTx.SetFontColor ( m_dwColorValue ) ;
	m_StaDecoKindPlacedTx.SetFontName ( 1 ) ;
	m_StaDecoKindChoice.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaDecoKindChoice.SetFontColor ( m_dwColorLabel ) ;
	m_StaDecoKindChoice.SetWindowText ( GameDataSetQuery()->GetStr ( 160790 ) ) ;
	m_StaDecoKindChoice.SetFontName ( 1 ) ;
	m_StaDecoKindChoiceTx.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaDecoKindChoiceTx.SetFontColor ( m_dwColorValue ) ;
	m_StaDecoKindChoiceTx.SetFontName ( 1 ) ;
	m_StaOwnerPotency.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaOwnerPotency.SetFontColor ( m_dwColorValue ) ;
	m_StaOwnerPotency.SetFontName ( 1 ) ;
	m_StaBuildToday.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaBuildToday.SetWindowText ( GameDataSetQuery()->GetStr ( 161485 ) ) ;
	m_StaBuildToday.SetFontColor ( 0xFF0000 ) ;
	m_StaBuildToday.SetFontName ( 1 ) ;
	m_StaBuildTodayTx.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaBuildTodayTx.SetFontColor ( 0xFF0000 ) ;
	m_StaBuildTodayTx.SetFontName ( 1 ) ;
	m_StaLineBg.Init ( rect.left, rect.top, 0, NULL, "alc_btc", 0 ) ;
	m_StaLineBg.SetWindowText ( "" ) ;
	m_BtnNext.Init ( rect.left, rect.top, "PosTurnR", 0, 0, "NULL", 0 ) ;
	m_BtnNext.EnableWindow ( false ) ;

	m_DlgCastleBuildingInfo.Register ( 628, this, 2, 0 ) ;
	m_DlgCastleBuildingInfo.ShowWindow ( SW_SHOW ) ; m_DlgCastleBuildingInfo.EnableWindow ( false ) ;
	m_DlgCastleDecoration.Register ( 629, this, 2, 0 ) ;
	m_DlgCastleDecoration.ShowWindow ( SW_SHOW ) ;
	m_DlgCastleDecoration.EnableWindow ( false ) ;

	m_strBg = "alc_b_cbglbt" ;
	ClearCastle () ;

	return TRUE;
}

void CDlgCastleManage::ClearCastle()
{
	if ( !m_bCreated )
		return ;
	m_StaCastleName.SetWindowText ( NULL ) ;
	m_StaLevelTx.SetWindowText ( NULL ) ;
	m_StaSatisfyTx.SetWindowText ( NULL ) ;
	m_StaPopStateTx.SetWindowText ( NULL ) ;
	m_StaFoodMaxTx.SetWindowText ( NULL ) ;
	m_StaFoodTx.SetWindowText ( NULL ) ;
	m_StaBuildingTotalTx.SetWindowText ( NULL ) ;
	m_StaUpgradableTx.SetWindowText ( NULL ) ;
	m_StaHouseAmountTx.SetWindowText ( NULL ) ;
	m_StaFarmAmountTx.SetWindowText ( NULL ) ;
	m_StaSatisfyAmountTx.SetWindowText ( NULL ) ;
	m_StaBaseAmountTx.SetWindowText ( NULL ) ;
	m_StaDecoPlacedTx.SetWindowText ( NULL ) ;
	m_StaDecoKindPlacedTx.SetWindowText ( NULL ) ;
	m_StaOwnerPotency.SetWindowText ( NULL ) ;
	m_StaBuildTodayTx.SetWindowText ( NULL ) ;
}

void CDlgCastleManage::SetCheck(int nTab)
{
	if ( nTab < 0 || nTab >= CASTLEMANAGE_TABS )
		return ;
	for ( int i = 0; i < CASTLEMANAGE_TABS; i++ )
		m_pChkTab[i]->SetCheckValue ( 0 ) ;
	m_pChkTab[nTab]->SetCheckValue ( 1 ) ;
}

void CDlgCastleManage::EnablePage(bool bEnable)
{
	switch ( m_nTab )
	{
	case CASTLEMANAGE_TAB_CASTLE:
		m_BtnRename.EnableWindow ( bEnable ) ;
		if ( !CastleManagerQuery ()->IsState0 () )
			m_BtnRename.EnableWindow ( false ) ;
		m_BtnUpgrade.EnableWindow ( bEnable ) ;
		if ( !CastleManagerQuery ()->IsState0 () )
			m_BtnUpgrade.EnableWindow ( false ) ;
		break ;
	case CASTLEMANAGE_TAB_BUILDING:
		m_DlgCastleBuildingInfo.EnableWindow ( bEnable ) ;
		break ;
	case CASTLEMANAGE_TAB_DECORATION:
		m_DlgCastleDecoration.EnableWindow ( bEnable ) ;
		break ;
	default:
		break ;
	}
	if ( bEnable )
		Refresh () ;
}

void CDlgCastleManage::Refresh()
{
	if ( m_nTab == CASTLEMANAGE_TAB_CASTLE )
		ClearCastle () ;
	switch ( m_nTab )
	{
	case CASTLEMANAGE_TAB_CASTLE:
		ShowCastleInfo () ;
		break ;
	case CASTLEMANAGE_TAB_BUILDING:
		if ( m_DlgCastleBuildingInfo.IsWindowEnabled () ) m_DlgCastleBuildingInfo.Refresh () ;
		break ;
	case CASTLEMANAGE_TAB_DECORATION:
		if ( m_DlgCastleDecoration.IsWindowEnabled () )
			m_DlgCastleDecoration.Refresh () ;
		break ;
	default:
		break ;
	}
}

void CDlgCastleManage::ShowCastleInfo()
{
	SetCheck ( CASTLEMANAGE_TAB_CASTLE ) ;
	char* pszName = CastleManagerQuery ()->GetCastleText ( 0 ) ;
	if ( pszName != NULL && strlen ( pszName ) != 0 )
		m_StaCastleName.SetWindowText ( pszName ) ;
	char szText[256] ;
	memset ( szText, 0L, sizeof ( szText ) ) ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( 160816 ), CastleManagerQuery ()->GetCastleData ( 3 ) ) ;
	m_StaLevelTx.SetWindowText ( szText ) ;
	sprintf ( szText, "%d", CastleManagerQuery ()->GetCastleData ( 4 ) ) ;
	m_StaSatisfyTx.SetWindowText ( szText ) ;
	sprintf ( szText, "%d/%d", CastleManagerQuery ()->GetCastleData ( 7 ), CastleManagerQuery ()->GetCastleData ( 8 ) ) ;
	m_StaPopulationTx.SetWindowText ( szText ) ;
	m_StaPopStateTx.SetWindowText ( GameDataSetQuery()->GetStr ( GetPopStateStr () ) ) ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( 160817 ), CastleManagerQuery ()->GetCastleData ( 10 ) ) ;
	m_StaFoodMaxTx.SetWindowText ( szText ) ;
	_itoa ( ( int )CastleManagerQuery ()->GetCastleData ( 9 ), szText, 10 ) ;
	InsertComma ( szText ) ;
	strcat ( szText, GameDataSetQuery()->GetStr ( 160818 ) ) ;
	m_StaFoodTx.SetWindowText ( szText ) ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( 160819 ), ( WORD )CastleManagerQuery ()->GetObjAmount () ) ;
	m_StaBuildingTotalTx.SetWindowText ( szText ) ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( 160819 ), GetUpgradableAmount () ) ;
	m_StaUpgradableTx.SetWindowText ( szText ) ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( 160819 ), GetObjAmountByKind ( 4 ) ) ;
	m_StaHouseAmountTx.SetWindowText ( szText ) ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( 160820 ), GetObjAmountByKind ( 8 ) ) ;
	m_StaFarmAmountTx.SetWindowText ( szText ) ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( 160819 ), GetObjAmountByKind ( 2 ) ) ;
	m_StaSatisfyAmountTx.SetWindowText ( szText ) ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( 160819 ), GetObjAmountByKind ( CASTLEMANAGE_KIND_BASE ) ) ;
	m_StaBaseAmountTx.SetWindowText ( szText ) ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( 160814 ), ( WORD )CastleManagerQuery ()->GetUnitAmount () ) ;
	m_StaDecoPlacedTx.SetWindowText ( szText ) ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( 160815 ), GetUnitTypeAmount () ) ;
	m_StaDecoKindPlacedTx.SetWindowText ( szText ) ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( 161367 ), FeatureHubQuery ()->GetData1B8 () ) ;
	m_StaOwnerPotency.SetWindowText ( szText ) ;
	sprintf ( szText, "%d", CastleManagerQuery ()->GetLevelLimit () ) ;
	m_StaBuildTodayTx.SetWindowText ( szText ) ;
}

void CDlgCastleManage::OnBtnRename()
{
	if ( CastleManagerQuery ()->IsState0 () )
		::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 577, 0 ) ;
}

void CDlgCastleManage::OnChkBuilding()
{
	SetCheck ( CASTLEMANAGE_TAB_BUILDING ) ;
	EnablePage ( false ) ;
	m_nTab = CASTLEMANAGE_TAB_BUILDING ;
	EnablePage ( true ) ;
}

void CDlgCastleManage::OnChkOverview()
{
	SetCheck ( CASTLEMANAGE_TAB_CASTLE ) ;
	EnablePage ( false ) ;
	m_nTab = CASTLEMANAGE_TAB_CASTLE ;
	EnablePage ( true ) ;
}

void CDlgCastleManage::OnChkDecoration()
{
	SetCheck ( CASTLEMANAGE_TAB_DECORATION ) ;
	EnablePage ( false ) ;
	m_nTab = CASTLEMANAGE_TAB_DECORATION ;
	EnablePage ( true ) ;
}

void CDlgCastleManage::OnBtnUpgrade()
{
	if ( CastleManagerQuery ()->IsState0 () )
	{
		if ( CastleManagerQuery ()->GetCastleData ( 3 ) >= CastleManagerQuery ()->GetCastleData ( 12 ) )
			::PostCmd ( CMD_NORMAL + 197, 160861 ) ;
		else
			::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 588, 0 ) ;
	}
}

int CDlgCastleManage::GetUpgradableAmount()
{
	int nAmount = 0 ;
	int nObjAmount = ( WORD )CastleManagerQuery ()->GetObjAmount () ;
	for ( int i = 0; i < nObjAmount; i++ )
	{
		CastleObj* pObj = CastleManagerQuery ()->GetObjByIndex ( i ) ;
		if ( pObj == NULL )
			continue ;
		int nResult ;
		if ( CastleManagerQuery ()->TestUpgrade ( pObj->id, &nResult ) )
			nAmount++ ;
	}
	return nAmount ;
}

int CDlgCastleManage::GetObjAmountByKind(int nKind)
{
	int nAmount = 0 ;
	if ( nKind == CASTLEMANAGE_KIND_BASE )
	{
		for ( int i = 0; i < ( WORD )CastleManagerQuery ()->GetObjAmount (); i++ )
		{
			CastleObj* pObj = CastleManagerQuery ()->GetObjByIndex ( i ) ;
			if ( pObj != NULL && !( pObj->ucData28 & 0x0E ) )
				nAmount++ ;
		}
	}
	else
	{
		for ( int i = 0; i < ( WORD )CastleManagerQuery ()->GetObjAmount (); i++ )
		{
			CastleObj* pObj = CastleManagerQuery ()->GetObjByIndex ( i ) ;
			if ( pObj != NULL && ( pObj->ucData28 & ( BYTE )nKind ) )
				nAmount++ ;
		}
	}
	return nAmount ;
}

int CDlgCastleManage::GetUnitTypeAmount()
{
	std::vector<OBJID> setType ;
	int nUnitAmount = ( WORD )CastleManagerQuery ()->GetUnitAmount () ;
	for ( int i = 0; i < nUnitAmount; i++ )
	{
		CastleUnit* pUnit = CastleManagerQuery ()->GetUnitByIndex ( i ) ;
		if ( pUnit == NULL )
			continue ;
		if ( std::find ( setType.begin (), setType.end (), pUnit->dwData14 ) == setType.end () )
			setType.push_back ( pUnit->dwData14 ) ;
	}
	return setType.size () ;
}

void CDlgCastleManage::SelectTab(int nTab)
{
	if ( nTab == CASTLEMANAGE_TAB_BUILDING )
		OnChkBuilding () ;
	else if ( nTab == CASTLEMANAGE_TAB_DECORATION )
		OnChkDecoration () ;
}

bool CDlgCastleManage::IsDecorationBuy()
{
	if ( m_nTab == CASTLEMANAGE_TAB_DECORATION && m_DlgCastleDecoration.m_nMode == 0 )
		return true ;
	return false ;
}

OBJID CDlgCastleManage::GetPopStateStr()
{
	DWORD dwPopulation = CastleManagerQuery ()->GetCastleData ( 7 ) ;
	if ( dwPopulation >= CastleManagerQuery ()->GetCastleData ( 8 ) )
		return 160926 ;
	DWORD dwData9 = CastleManagerQuery ()->GetCastleData ( 9 ) ;
	if ( dwPopulation < CastleManagerQuery ()->GetCastleData ( 10 ) )
		return 160927 ;
	return 160928 + ( dwData9 != 0 ? 1 : 0 ) ;
}

void CDlgCastleManage::OnBtnClose()
{
	this->EnableWindow ( false ) ;
}

void CDlgCastleManage::OnBtnOk()
{
	this->EnableWindow ( false ) ;
}

void CDlgCastleManage::OnBtnHelp()
{
}

void CDlgCastleManage::OnBtnNext()
{
}
