#include "stdafx.h"
#include "myshell.h"
#include "DlgSeizeAward.h"
#include "DlgSeizeEquip.h"

#include "Item.h"
#include "FeatureHub.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgSeizeAward::CDlgSeizeAward(CWnd* pParent )
	: CMyDialog(CDlgSeizeAward::IDD, pParent)
{
	m_nPage = 1 ;
	m_nPageNum = 1 ;
}


void CDlgSeizeAward::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 3259, m_BtnTitle);
	DDX_Control(pDX, 3249, m_StaTip);
	DDX_Control(pDX, 3252, m_StaPage);
	DDX_Control(pDX, 3250, m_GriAward);
	DDX_Control(pDX, 3251, m_BtnPageL);
	DDX_Control(pDX, 3253, m_BtnPageR);
	DDX_Control(pDX, 3260, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgSeizeAward, CMyDialog)
	ON_BN_CLICKED(3260, OnBtnClose)
	ON_BN_CLICKED(3251, OnBtnPageL)
	ON_BN_CLICKED(3253, OnBtnPageR)
END_MESSAGE_MAP()

BOOL CDlgSeizeAward::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	m_strBg = "PK_TouchEquipBG02" ;
	CRect rect ;
	CMyDialog::GetDlgRect ( rect ) ;
	m_BtnTitle.Init ( rect.left, rect.top, "PK_DrawAwardTitle" ) ;
	m_BtnTitle.EnableWindow ( false ) ;
	m_StaTip.Init ( rect.left, rect.top ) ;
	m_StaTip.SetWindowText ( GameDataSetQuery()->GetStr ( 220006 ) ) ;
	m_StaTip.SetFontColor ( 0xFF00 ) ;
	m_StaTip.SetFontType ( 0 ) ;
	m_GriAward.Init ( rect.left, rect.top, 4, 3, 0xEF ) ;
	m_StaPage.Init ( rect.left, rect.top ) ;
	m_StaPage.SetFontColor ( 0xC69608 ) ;
	char szPage[16] = "" ;
	m_nPage = 1 ;
	m_nPageNum = 1 ;
	sprintf ( szPage, "%d/%d", 1, 1 ) ;
	m_StaPage.SetWindowText ( szPage ) ;
	m_BtnPageL.Init ( rect.left, rect.top, "PublicBtnPageL" ) ;
	m_BtnPageR.Init ( rect.left, rect.top, "PublicBtnPageR" ) ;
	m_BtnClose.Init ( rect.left, rect.top, "code-close" ) ;
	this->ClearItem () ;
	return TRUE;
}

BOOL CDlgSeizeAward::Show()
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
		m_BtnTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTip.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_GriAward.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaPage.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnPageL.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnPageR.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

void CDlgSeizeAward::OnBtnPageL()
{
	if ( m_nPage == 1 )
		return ;
	char szPage[16] = "" ;
	m_nPage-- ;
	sprintf ( szPage, "%d/%d", m_nPage, m_nPageNum ) ;
	m_StaPage.SetWindowText ( szPage ) ;
	this->QueryPage () ;
}

void CDlgSeizeAward::OnBtnPageR()
{
	if ( m_nPage == m_nPageNum )
		return ;
	char szPage[16] = "" ;
	m_nPage++ ;
	sprintf ( szPage, "%d/%d", m_nPage, m_nPageNum ) ;
	m_StaPage.SetWindowText ( szPage ) ;
	this->QueryPage () ;
}

void CDlgSeizeAward::QueryPage()
{
	this->ClearItem () ;
	FeatureHubQuery ()->QuerySeized ( 1, SEIZE_AWARD_AMOUNT, m_nPage ) ;
}

void CDlgSeizeAward::ClearItem()
{
	m_GriAward.RemoveIcon ( 0, 0, true ) ;
}

void CDlgSeizeAward::SetItem()
{
	this->ClearItem () ;
	int nAmount = FeatureHubQuery ()->GetSeizedAmount ( 1 ) ;
	if ( nAmount == 0 )
		return ;
	int nTotal = FeatureHubQuery ()->GetData5BC () ;
	if ( nTotal == 0 )
		return ;
	m_nPageNum = SeizePageNum ( nTotal, SEIZE_AWARD_AMOUNT ) ;
	char szPage[16] = "" ;
	sprintf ( szPage, "%d/%d", m_nPage, m_nPageNum ) ;
	m_StaPage.SetWindowText ( szPage ) ;
	for ( int i = 0; i < nAmount && i < SEIZE_AWARD_AMOUNT; i++ )
	{
		FEATUREHUB_SEIZED* pInfo = FeatureHubQuery ()->GetSeized ( 1, i ) ;
		if ( pInfo == NULL || pInfo->pItem == NULL )
			continue ;
		int nIndex = m_GriAward.InsertIcon ( 1, 1, pInfo->pItem->GetTypeID (), i, ICON_TYPE_SEIZED1, true ) ;
		m_GriAward.AddIconEffectByIndex ( nIndex, pInfo->dwDataC <= SEIZE_REDEEM_DAYS ? "GoldArmRim" : "BlueArmRim" ) ;
	}
}

void CDlgSeizeAward::OnBtnClose()
{
	EnableWindow ( false ) ;
}
