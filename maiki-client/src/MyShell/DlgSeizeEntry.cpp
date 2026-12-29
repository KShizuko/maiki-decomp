#include "stdafx.h"
#include "myshell.h"
#include "DlgSeizeEntry.h"
#include "DlgSeizeEquip.h"

#include "Item.h"
#include "FeatureHub.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgSeizeEntry::CDlgSeizeEntry(CWnd* pParent )
	: CMyDialog(CDlgSeizeEntry::IDD, pParent)
{
	m_pStaPriceTip[0] = &m_StaPriceTip1 ;
	m_pStaPriceTip[1] = &m_StaPriceTip2 ;
	m_pStaPriceTip[2] = &m_StaPriceTip3 ;
	m_pBtnMoney[0] = &m_BtnMoney1 ;
	m_pBtnMoney[1] = &m_BtnMoney2 ;
	m_pBtnMoney[2] = &m_BtnMoney3 ;
	m_pStaPrice[0] = &m_StaPrice1 ;
	m_pStaPrice[1] = &m_StaPrice2 ;
	m_pStaPrice[2] = &m_StaPrice3 ;
	m_nPage = 1 ;
	m_nPageNum = 1 ;
	m_bGotSeized = false ;
}


void CDlgSeizeEntry::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 3261, m_GriAward);
	DDX_Control(pDX, 3260, m_BtnKeep);
	DDX_Control(pDX, 3259, m_BtnAward);
	DDX_Control(pDX, 3258, m_BtnPageR);
	DDX_Control(pDX, 3257, m_BtnPageL);
	DDX_Control(pDX, 3256, m_StaPage);
	DDX_Control(pDX, 3255, m_StaTip);
	DDX_Control(pDX, 3254, m_StaPrice3);
	DDX_Control(pDX, 3251, m_StaPrice2);
	DDX_Control(pDX, 3248, m_StaPrice1);
	DDX_Control(pDX, 3253, m_BtnMoney3);
	DDX_Control(pDX, 3250, m_BtnMoney2);
	DDX_Control(pDX, 3247, m_BtnMoney1);
	DDX_Control(pDX, 3252, m_StaPriceTip3);
	DDX_Control(pDX, 3249, m_StaPriceTip2);
	DDX_Control(pDX, 3246, m_StaPriceTip1);
	DDX_Control(pDX, 3244, m_GriSeized);
	DDX_Control(pDX, 3245, m_StaTitle);
}


BEGIN_MESSAGE_MAP(CDlgSeizeEntry, CMyDialog)
	ON_BN_CLICKED(3257, OnBtnPageL)
	ON_BN_CLICKED(3258, OnBtnPageR)
	ON_BN_CLICKED(3259, OnBtnAward)
	ON_BN_CLICKED(3260, OnBtnKeep)
END_MESSAGE_MAP()

BOOL CDlgSeizeEntry::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	m_nSlideFrom = 2 ;
	m_strBg = "PK_TouchEquipBG01" ;
	m_nMode = SEIZE_ENTRY_SEIZED ;
	CRect rect ;
	CMyDialog::GetDlgRect ( rect ) ;
	m_StaTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaTip.Init ( rect.left, rect.top, 2 ) ;
	m_StaTip.SetFontName ( 1 ) ;
	m_StaTip.SetFontColor ( 0xFF00 ) ;
	m_StaTip.SetFontType ( 0 ) ;
	m_GriSeized.Init ( rect.left, rect.top, 3, 1, 0xED ) ;
	m_GriAward.Init ( rect.left, rect.top, 3, 3, 0xED ) ;
	for ( int i = 0; i < SEIZE_ENTRY_SEIZED_AMOUNT; i++ )
	{
		m_pStaPriceTip[i]->Init ( rect.left, rect.top ) ;
		m_pStaPriceTip[i]->SetFontName ( 1 ) ;
		m_pStaPriceTip[i]->SetFontColor ( 0xC69608 ) ;
		m_pStaPriceTip[i]->SetWindowText ( GameDataSetQuery()->GetStr ( 220005 ) ) ;
		m_pBtnMoney[i]->Init ( rect.left, rect.top, "PublicBtnMoney04" ) ;
		m_pStaPrice[i]->Init ( rect.left, rect.top ) ;
	}
	m_StaPage.Init ( rect.left, rect.top ) ;
	m_StaPage.SetFontColor ( 0xC69608 ) ;
	m_BtnPageL.Init ( rect.left, rect.top, "PublicBtnPageL" ) ;
	m_BtnPageR.Init ( rect.left, rect.top, "PublicBtnPageR" ) ;
	m_BtnAward.Init ( rect.left, rect.top, "PK_DrawAwardBtn" ) ;
	m_BtnKeep.Init ( rect.left, rect.top, "PK_KeepEquipBtn" ) ;
	this->ResetMode () ;
	return TRUE;
}

void CDlgSeizeEntry::ResetMode()
{
	char szPage[16] = "" ;
	m_nPage = 1 ;
	m_nPageNum = 1 ;
	sprintf ( szPage, "%d/%d", 1, 1 ) ;
	m_StaPage.SetWindowText ( szPage ) ;
	m_GriSeized.EnableWindow ( false ) ;
	m_GriAward.EnableWindow ( false ) ;
	if ( m_nMode == SEIZE_ENTRY_SEIZED )
	{
		m_BtnAward.SetCurFrame ( 0 ) ;
		m_BtnKeep.SetCurFrame ( 1 ) ;
		m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 220002 ) ) ;
		m_StaTip.SetWindowText ( GameDataSetQuery()->GetStr ( 220004 ) ) ;
		m_GriSeized.EnableWindow ( true ) ;
		m_GriAward.EnableWindow ( false ) ;
		for ( int i = 0; i < SEIZE_ENTRY_SEIZED_AMOUNT; i++ )
		{
			m_pStaPriceTip[i]->EnableWindow ( true ) ;
			m_pBtnMoney[i]->EnableWindow ( true ) ;
			m_pStaPrice[i]->SetWindowText ( "" ) ;
			m_pStaPrice[i]->EnableWindow ( true ) ;
		}
	}
	else if ( m_nMode == SEIZE_ENTRY_AWARD )
	{
		m_BtnKeep.SetCurFrame ( 0 ) ;
		m_BtnAward.SetCurFrame ( 1 ) ;
		m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 220003 ) ) ;
		m_StaTip.SetWindowText ( GameDataSetQuery()->GetStr ( 190028 ) ) ;
		m_GriSeized.EnableWindow ( false ) ;
		m_GriAward.EnableWindow ( true ) ;
		for ( int i = 0; i < SEIZE_ENTRY_SEIZED_AMOUNT; i++ )
		{
			m_pStaPriceTip[i]->EnableWindow ( false ) ;
			m_pBtnMoney[i]->EnableWindow ( false ) ;
			m_pStaPrice[i]->EnableWindow ( false ) ;
		}
	}
}

void CDlgSeizeEntry::ClearItem()
{
	if ( m_nMode == SEIZE_ENTRY_SEIZED )
	{
		m_GriSeized.RemoveIcon ( 0, 0, true ) ;
		for ( int i = 0; i < SEIZE_ENTRY_SEIZED_AMOUNT; i++ )
			m_pStaPrice[i]->SetWindowText ( "" ) ;
	}
	else if ( m_nMode == SEIZE_ENTRY_AWARD )
		m_GriAward.RemoveIcon ( 0, 0, true ) ;
}

void CDlgSeizeEntry::QueryPage()
{
	this->ClearItem () ;
	if ( m_nMode == SEIZE_ENTRY_SEIZED )
		FeatureHubQuery ()->QuerySeized ( 4, SEIZE_ENTRY_SEIZED_AMOUNT, m_nPage ) ;
	else if ( m_nMode == SEIZE_ENTRY_AWARD )
		FeatureHubQuery ()->QuerySeized ( 3, SEIZE_ENTRY_AWARD_AMOUNT, m_nPage ) ;
}

void CDlgSeizeEntry::Refresh(int nMode)
{
	if ( nMode == m_nMode )
		this->QueryPage () ;
}

BOOL CDlgSeizeEntry::Show()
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
		m_StaTip.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_GriSeized.IsWindowEnabled () )
			m_GriSeized.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_GriAward.IsWindowEnabled () )
			m_GriAward.Show ( m_Pnt.x, m_Pnt.y ) ;
		for ( int i = 0; i < SEIZE_ENTRY_SEIZED_AMOUNT; i++ )
		{
			if ( m_pStaPriceTip[i]->IsWindowEnabled () )
				m_pStaPriceTip[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			if ( m_pBtnMoney[i]->IsWindowEnabled () )
				m_pBtnMoney[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			if ( m_pStaPrice[i]->IsWindowEnabled () )
				m_pStaPrice[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		}
		m_StaPage.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnPageL.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnPageR.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnAward.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnKeep.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

void CDlgSeizeEntry::OnBtnPageL()
{
	if ( m_nPage == 1 )
		return ;
	char szPage[16] = "" ;
	m_nPage-- ;
	sprintf ( szPage, "%d/%d", m_nPage, m_nPageNum ) ;
	m_StaPage.SetWindowText ( szPage ) ;
	this->QueryPage () ;
}

void CDlgSeizeEntry::OnBtnPageR()
{
	if ( m_nPage == m_nPageNum )
		return ;
	char szPage[16] = "" ;
	m_nPage++ ;
	sprintf ( szPage, "%d/%d", m_nPage, m_nPageNum ) ;
	m_StaPage.SetWindowText ( szPage ) ;
	this->QueryPage () ;
}

void CDlgSeizeEntry::OnBtnKeep()
{
	m_nMode = SEIZE_ENTRY_SEIZED ;
	this->ResetMode () ;
	FeatureHubQuery ()->QuerySeized ( 4, SEIZE_ENTRY_SEIZED_AMOUNT, m_nPage ) ;
}

void CDlgSeizeEntry::OnBtnAward()
{
	m_nMode = SEIZE_ENTRY_AWARD ;
	this->ResetMode () ;
	FeatureHubQuery ()->QuerySeized ( 3, SEIZE_ENTRY_AWARD_AMOUNT, m_nPage ) ;
}

void CDlgSeizeEntry::Open(int nMode)
{
	if ( nMode > SEIZE_ENTRY_AWARD )
		return ;
	m_nMode = nMode ;
	if ( !m_bShow )
		EnableWindow ( true ) ;
}

void CDlgSeizeEntry::SetItem()
{
	if ( m_nMode == SEIZE_ENTRY_SEIZED )
	{
		m_bGotSeized = true ;
		m_GriSeized.RemoveIcon ( 0, 0, true ) ;
		for ( int i = 0; i < SEIZE_ENTRY_SEIZED_AMOUNT; i++ )
			m_pStaPrice[i]->SetWindowText ( "" ) ;
		int nAmount = FeatureHubQuery ()->GetSeizedAmount ( 4 ) ;
		if ( nAmount == 0 )
			return ;
		int nTotal = FeatureHubQuery ()->GetData5B8 () ;
		if ( nTotal == 0 )
			return ;
		m_nPageNum = SeizeEntryPageNum ( nTotal, SEIZE_ENTRY_SEIZED_AMOUNT ) ;
		char szPage[16] = "" ;
		sprintf ( szPage, "%d/%d", m_nPage, m_nPageNum ) ;
		m_StaPage.SetWindowText ( szPage ) ;
		for ( int i = 0; i < nAmount && i < SEIZE_ENTRY_SEIZED_AMOUNT; i++ )
		{
			FEATUREHUB_SEIZED* pInfo = FeatureHubQuery ()->GetSeized ( 4, i ) ;
			if ( pInfo == NULL || pInfo->pItem == NULL )
				continue ;
			char szPrice[32] = "" ;
			_itoa ( pInfo->dwData8, szPrice, 10 ) ;
			m_pStaPrice[i]->SetWindowText ( szPrice ) ;
			int nIndex = m_GriSeized.InsertIcon ( 1, 1, pInfo->pItem->GetTypeID (), i, ICON_TYPE_SEIZED4, true ) ;
			m_GriSeized.AddIconEffectByIndex ( nIndex, pInfo->dwDataC <= SEIZE_REDEEM_DAYS ? "GoldArmRim" : "BlueArmRim" ) ;
		}
	}
	else if ( m_nMode == SEIZE_ENTRY_AWARD )
	{
		m_GriAward.EnableWindow ( true ) ;
		m_GriAward.RemoveIcon ( 0, 0, true ) ;
		int nAmount = FeatureHubQuery ()->GetSeizedAmount ( 3 ) ;
		if ( nAmount == 0 )
			return ;
		int nTotal = FeatureHubQuery ()->GetData5BC () ;
		if ( nTotal == 0 )
			return ;
		m_nPageNum = SeizeEntryPageNum ( nTotal, SEIZE_ENTRY_AWARD_AMOUNT ) ;
		char szPage[16] = "" ;
		sprintf ( szPage, "%d/%d", m_nPage, m_nPageNum ) ;
		m_StaPage.SetWindowText ( szPage ) ;
		for ( int i = 0; i < nAmount && i < SEIZE_ENTRY_AWARD_AMOUNT; i++ )
		{
			FEATUREHUB_SEIZED* pInfo = FeatureHubQuery ()->GetSeized ( 3, i ) ;
			if ( pInfo == NULL || pInfo->pItem == NULL )
				continue ;
			int nIndex = m_GriAward.InsertIcon ( 1, 1, pInfo->pItem->GetTypeID (), i, ICON_TYPE_SEIZED3, true ) ;
			m_GriAward.AddIconEffectByIndex ( nIndex, pInfo->dwDataC <= SEIZE_REDEEM_DAYS ? "GoldArmRim" : "BlueArmRim" ) ;
		}
	}
}

LRESULT CDlgSeizeEntry::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam )
			m_bGotSeized = false ;
		else if ( m_bGotSeized && ( int )FeatureHubQuery ()->GetData5B8 () > 0 )
			FeatureHubQuery ()->SendSeized8 () ;
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}
