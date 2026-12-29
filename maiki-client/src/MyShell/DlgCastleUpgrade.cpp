#include "stdafx.h"
#include "myshell.h"
#include "DlgCastleUpgrade.h"

#include "Hero.h"
#include "CastleManager.h"
#include "CastleObjSet.h"
#include "MyGameDataImp.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const DWORD	CASTLEUPGRADE_COLOR_SHORT	= 0xFF0000 ;
const DWORD	CASTLEUPGRADE_COLOR_ENOUGH	= 0xC69608 ;

CDlgCastleUpgrade::CDlgCastleUpgrade(CWnd* pParent )
	: CMyDialog(CDlgCastleUpgrade::IDD, pParent)
{
	m_bShort = false ;
	m_bBuildingLow = false ;
}


void CDlgCastleUpgrade::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2641, m_StaEmoney);
	DDX_Control(pDX, 2640, m_StaEmoneyTitle);
	DDX_Control(pDX, 2630, m_StaLevel);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 2639, m_StaBuildNeed);
	DDX_Control(pDX, 2638, m_StaPopulation);
	DDX_Control(pDX, 2637, m_StaPopulationTitle);
	DDX_Control(pDX, 2636, m_StaWoods);
	DDX_Control(pDX, 2635, m_StaWoodsTitle);
	DDX_Control(pDX, 2634, m_StaMoney);
	DDX_Control(pDX, 2633, m_StaMoneyTitle);
	DDX_Control(pDX, 2632, m_StaNextLevel);
	DDX_Control(pDX, 2631, m_StaNextLevelTitle);
	DDX_Control(pDX, 2629, m_StaLevelTitle);
	DDX_Control(pDX, 2606, m_BtnUpgrade);
	DDX_Control(pDX, 1528, m_BtnDetail);
	DDX_Control(pDX, 1180, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgCastleUpgrade, CMyDialog)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(1528, OnBtnDetail)
	ON_BN_CLICKED(2606, OnBtnUpgrade)
END_MESSAGE_MAP()

BOOL CDlgCastleUpgrade::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_StaTitle.Init(rect.left, rect.top, 3, NULL, "alc_upc");
	m_StaLevelTitle.Init(rect.left, rect.top, 3);
	m_StaLevelTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 160835 ) ) ;
	m_StaLevelTitle.SetStaticPosType(0);
	m_StaLevelTitle.SetFontName(1);
	m_StaLevel.Init(rect.left, rect.top, 3);
	m_StaLevel.SetFontName(1);
	m_StaLevel.SetStaticPosType(0);
	m_StaNextLevelTitle.Init(rect.left, rect.top, 3);
	m_StaNextLevelTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 160836 ) ) ;
	m_StaNextLevelTitle.SetFontName(1);
	m_StaNextLevelTitle.SetStaticPosType(0);
	m_StaNextLevel.Init(rect.left, rect.top, 3);
	m_StaNextLevel.SetFontName(1);
	m_StaNextLevel.SetStaticPosType(0);
	m_StaEmoneyTitle.Init(rect.left, rect.top, 3);
	m_StaEmoneyTitle.SetFontName(1);
	m_StaEmoneyTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 160842 ) ) ;
	m_StaEmoneyTitle.SetStaticPosType(0);
	m_StaEmoney.Init(rect.left, rect.top, 3);
	m_StaEmoney.SetFontName(1);
	m_StaEmoney.SetStaticPosType(0);
	m_StaMoneyTitle.Init(rect.left, rect.top, 3);
	m_StaMoneyTitle.SetFontName(1);
	m_StaMoneyTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 160837 ) ) ;
	m_StaMoneyTitle.SetStaticPosType(0);
	m_StaMoney.Init(rect.left, rect.top, 3);
	m_StaMoney.SetFontName(1);
	m_StaMoney.SetStaticPosType(0);
	m_StaWoodsTitle.Init(rect.left, rect.top, 3);
	m_StaWoodsTitle.SetFontName(1);
	m_StaWoodsTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 160838 ) ) ;
	m_StaWoodsTitle.SetStaticPosType(0);
	m_StaWoods.Init(rect.left, rect.top, 3);
	m_StaWoods.SetFontName(1);
	m_StaWoods.SetStaticPosType(0);
	m_StaPopulationTitle.Init(rect.left, rect.top, 3);
	m_StaPopulationTitle.SetFontName(1);
	m_StaPopulationTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 160839 ) ) ;
	m_StaPopulationTitle.SetStaticPosType(0);
	m_StaPopulation.Init(rect.left, rect.top, 3);
	m_StaPopulation.SetFontName(1);
	m_StaPopulation.SetStaticPosType(0);
	m_StaBuildNeed.Init(rect.left, rect.top, 3);
	m_StaBuildNeed.SetFontName(1);
	m_StaBuildNeed.SetWindowText ( GameDataSetQuery()->GetStr ( 160840 ) ) ;
	m_StaBuildNeed.SetStaticPosType(0);

	m_BtnDetail.Init(rect.left, rect.top, "fh_xx");
	m_BtnUpgrade.Init(rect.left, rect.top, "alc_upc_sj");
	m_BtnClose.Init(rect.left, rect.top, "alc_but_gbc", 0, 0, "NULL", 2);
	m_strBg = "alc_alcdt" ;
	this->Reset () ;
	return TRUE;
}

BOOL CDlgCastleUpgrade::Show()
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
		m_StaLevelTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaLevel.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaNextLevelTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaNextLevel.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaEmoneyTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaEmoney.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaMoneyTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaMoney.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaWoodsTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaWoods.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaPopulationTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaPopulation.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaBuildNeed.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnDetail.IsWindowEnabled () )
			m_BtnDetail.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnUpgrade.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

void CDlgCastleUpgrade::Reset()
{
	if ( m_bCreated )
	{
		m_StaLevel.SetWindowText ( NULL ) ;
		m_StaNextLevel.SetWindowText ( NULL ) ;
		m_StaEmoney.SetWindowText ( NULL ) ;
		m_StaMoney.SetWindowText ( NULL ) ;
		m_StaWoods.SetWindowText ( NULL ) ;
		m_StaPopulation.SetWindowText ( NULL ) ;
		m_bShort = false ;
		m_bBuildingLow = false ;
	}
}

void CDlgCastleUpgrade::Refresh()
{
	this->Reset () ;
	char szText[256] = "" ;
	sprintf ( szText, "%d", CastleManagerQuery ()->GetCastleData ( 3 ) ) ;
	m_StaLevel.SetWindowText ( szText ) ;
	sprintf ( szText, "%d", CastleManagerQuery ()->GetCastleData ( 3 ) + 1 ) ;
	m_StaNextLevel.SetWindowText ( szText ) ;

	ICastleManager* pCastle = CastleManagerQuery () ;
	IMyGameData* pData = MyGameDataImpQuery () ;
	CastleLevelInfo* pInfo = pData->GetCastleLevel ( pCastle->GetCastleData ( 3 ) + 1 ) ;
	if ( pInfo == NULL )
		return ;

	sprintf ( szText, "%u", pInfo->dwEmoney ) ;
	m_StaEmoney.SetWindowText ( szText ) ;
	if ( !g_objHero.TestEmoney ( pInfo->dwEmoney, true ) )
	{
		m_StaEmoney.SetFontColor ( CASTLEUPGRADE_COLOR_SHORT ) ;
		m_bShort = true ;
	}
	else
		m_StaEmoney.SetFontColor ( CASTLEUPGRADE_COLOR_ENOUGH ) ;

	sprintf ( szText, "%u", pInfo->dwMoney ) ;
	m_StaMoney.SetWindowText ( szText ) ;
	if ( pInfo->dwMoney > ( DWORD )g_objHero.m_dataMoney.GetValue () )
	{
		m_StaMoney.SetFontColor ( CASTLEUPGRADE_COLOR_SHORT ) ;
		m_bShort = true ;
	}
	else
		m_StaMoney.SetFontColor ( CASTLEUPGRADE_COLOR_ENOUGH ) ;

	sprintf ( szText, "%u", pInfo->dwWoods ) ;
	m_StaWoods.SetWindowText ( szText ) ;
	if ( pInfo->dwWoods > ( DWORD )g_objHero.m_dataData664C.GetValue () )
	{
		m_StaWoods.SetFontColor ( CASTLEUPGRADE_COLOR_SHORT ) ;
		m_bShort = true ;
	}
	else
		m_StaWoods.SetFontColor ( CASTLEUPGRADE_COLOR_ENOUGH ) ;

	sprintf ( szText, "%u", pInfo->dwPopulation ) ;
	m_StaPopulation.SetWindowText ( szText ) ;
	if ( pInfo->dwPopulation > CastleManagerQuery ()->GetCastleData ( 7 ) )
	{
		m_StaPopulation.SetFontColor ( CASTLEUPGRADE_COLOR_SHORT ) ;
		m_bShort = true ;
	}
	else
		m_StaPopulation.SetFontColor ( CASTLEUPGRADE_COLOR_ENOUGH ) ;

	VECTOR_CASTLEOBJ setObj ;
	CastleManagerQuery ()->GetObjBelowLevel ( setObj ) ;
	if ( setObj.size () == 0 )
		m_BtnDetail.EnableWindow ( false ) ;
	else
	{
		m_BtnDetail.EnableWindow ( true ) ;
		m_bBuildingLow = true ;
	}
	if ( !m_bShort && !m_bBuildingLow )
		m_StaBuildNeed.SetWindowText ( GameDataSetQuery()->GetStr ( 160840 ) ) ;
	else
		m_StaBuildNeed.SetWindowText ( GameDataSetQuery()->GetStr ( 160841 ) ) ;
}

void CDlgCastleUpgrade::OnBtnClose()
{
	this->EnableWindow(false);
}

void CDlgCastleUpgrade::OnBtnDetail()
{
	CDlgCastleUpgrade::GetParent()->PostMessage(WM_MY_MESSAGE, 584, 0);
}

void CDlgCastleUpgrade::OnBtnUpgrade()
{
	if ( m_bShort )
	{
		::PostCmd ( CMD_NORMAL + 197, 160845 ) ;
		return ;
	}
	if ( m_bBuildingLow )
	{
		::PostCmd ( CMD_NORMAL + 197, 160846 ) ;
		return ;
	}
	CastleManagerQuery ()->SendCmd25 () ;
	this->EnableWindow ( false ) ;
}
