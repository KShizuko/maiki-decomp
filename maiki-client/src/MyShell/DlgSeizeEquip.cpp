#include "stdafx.h"
#include "myshell.h"
#include "DlgSeizeEquip.h"

#include "Hero.h"
#include "GameMsg.h"
#include "FeatureHub.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgSeizeEquip::CDlgSeizeEquip(CWnd* pParent )
	: CMyDialog(CDlgSeizeEquip::IDD, pParent)
{
	m_pStaPriceTip[0] = &m_StaPriceTip1 ;
	m_pStaPriceTip[1] = &m_StaPriceTip2 ;
	m_pStaPriceTip[2] = &m_StaPriceTip3 ;
	m_pStaPriceTip[3] = &m_StaPriceTip4 ;
	m_pBtnMoney[0] = &m_BtnMoney1 ;
	m_pBtnMoney[1] = &m_BtnMoney2 ;
	m_pBtnMoney[2] = &m_BtnMoney3 ;
	m_pBtnMoney[3] = &m_BtnMoney4 ;
	m_pStaPrice[0] = &m_StaPrice1 ;
	m_pStaPrice[1] = &m_StaPrice2 ;
	m_pStaPrice[2] = &m_StaPrice3 ;
	m_pStaPrice[3] = &m_StaPrice4 ;
	m_pBtnRedeem[0] = &m_BtnRedeem1 ;
	m_pBtnRedeem[1] = &m_BtnRedeem2 ;
	m_pBtnRedeem[2] = &m_BtnRedeem3 ;
	m_pBtnRedeem[3] = &m_BtnRedeem4 ;
	m_nPage = 1 ;
	m_nPageNum = 1 ;
}


void CDlgSeizeEquip::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 3262, m_StaPriceTip4);
	DDX_Control(pDX, 3272, m_StaPriceTip3);
	DDX_Control(pDX, 3271, m_StaPriceTip2);
	DDX_Control(pDX, 3270, m_StaPriceTip1);
	DDX_Control(pDX, 3281, m_StaPage);
	DDX_Control(pDX, 3264, m_StaPrice4);
	DDX_Control(pDX, 3278, m_StaPrice3);
	DDX_Control(pDX, 3277, m_StaPrice2);
	DDX_Control(pDX, 3276, m_StaPrice1);
	DDX_Control(pDX, 3269, m_GriEquip);
	DDX_Control(pDX, 3268, m_BtnTitle);
	DDX_Control(pDX, 3279, m_BtnPageL);
	DDX_Control(pDX, 3280, m_BtnPageR);
	DDX_Control(pDX, 3263, m_BtnMoney4);
	DDX_Control(pDX, 3275, m_BtnMoney3);
	DDX_Control(pDX, 3274, m_BtnMoney2);
	DDX_Control(pDX, 3273, m_BtnMoney1);
	DDX_Control(pDX, 3282, m_BtnClose);
	DDX_Control(pDX, 3267, m_BtnRedeem4);
	DDX_Control(pDX, 3266, m_BtnRedeem3);
	DDX_Control(pDX, 3265, m_BtnRedeem2);
	DDX_Control(pDX, 3261, m_BtnRedeem1);
}


BEGIN_MESSAGE_MAP(CDlgSeizeEquip, CMyDialog)
	ON_BN_CLICKED(3282, OnBtnClose)
	ON_BN_CLICKED(3279, OnBtnPageL)
	ON_BN_CLICKED(3280, OnBtnPageR)
	ON_BN_CLICKED(3261, OnBtnRedeem1)
	ON_BN_CLICKED(3265, OnBtnRedeem2)
	ON_BN_CLICKED(3266, OnBtnRedeem3)
	ON_BN_CLICKED(3267, OnBtnRedeem4)
END_MESSAGE_MAP()

BOOL CDlgSeizeEquip::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	m_strBg = "PK_TouchEquipBG02" ;
	CRect rect ;
	CMyDialog::GetDlgRect ( rect ) ;
	m_BtnTitle.Init ( rect.left, rect.top, "PK_KeepEquipTitle" ) ;
	m_BtnTitle.EnableWindow ( false ) ;
	m_GriEquip.Init ( rect.left, rect.top, 4, 1, 0xEE ) ;
	for ( int i = 0; i < SEIZE_EQUIP_AMOUNT; i++ )
	{
		m_pStaPriceTip[i]->Init ( rect.left, rect.top ) ;
		m_pStaPriceTip[i]->SetFontName ( 1 ) ;
		m_pStaPriceTip[i]->SetFontColor ( 0xC69608 ) ;
		m_pStaPriceTip[i]->SetWindowText ( GameDataSetQuery()->GetStr ( 220005 ) ) ;
		m_pBtnMoney[i]->Init ( rect.left, rect.top, "PublicBtnMoney04" ) ;
		m_pBtnMoney[i]->EnableWindow ( false ) ;
		m_pStaPrice[i]->Init ( rect.left, rect.top ) ;
		m_pBtnRedeem[i]->Init ( rect.left, rect.top, "PK_RedeemBtn" ) ;
	}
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

BOOL CDlgSeizeEquip::Show()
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
		m_GriEquip.Show ( m_Pnt.x, m_Pnt.y ) ;
		for ( int i = 0; i < SEIZE_EQUIP_AMOUNT; i++ )
		{
			m_pStaPriceTip[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			m_pBtnMoney[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			m_pStaPrice[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			if ( m_pBtnRedeem[i]->IsWindowEnabled () )
				m_pBtnRedeem[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		}
		m_StaPage.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnPageL.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnPageR.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

void CDlgSeizeEquip::OnBtnPageL()
{
	if ( m_nPage == 1 )
		return ;
	char szPage[16] = "" ;
	m_nPage-- ;
	sprintf ( szPage, "%d/%d", m_nPage, m_nPageNum ) ;
	m_StaPage.SetWindowText ( szPage ) ;
	this->QueryPage () ;
}

void CDlgSeizeEquip::OnBtnPageR()
{
	if ( m_nPage == m_nPageNum )
		return ;
	char szPage[16] = "" ;
	m_nPage++ ;
	sprintf ( szPage, "%d/%d", m_nPage, m_nPageNum ) ;
	m_StaPage.SetWindowText ( szPage ) ;
	this->QueryPage () ;
}

void CDlgSeizeEquip::QueryPage()
{
	this->ClearItem () ;
	FeatureHubQuery ()->QuerySeized ( 2, SEIZE_EQUIP_AMOUNT, m_nPage ) ;
}

void CDlgSeizeEquip::ClearItem()
{
	m_GriEquip.RemoveIcon ( 0, 0, true ) ;
	for ( int i = 0; i < SEIZE_EQUIP_AMOUNT; i++ )
	{
		m_pStaPrice[i]->SetWindowText ( "" ) ;
		m_pBtnRedeem[i]->EnableWindow ( false ) ;
	}
}

void CDlgSeizeEquip::SetItem()
{
	this->ClearItem () ;
	int nAmount = FeatureHubQuery ()->GetSeizedAmount ( 2 ) ;
	if ( nAmount == 0 )
		return ;
	int nTotal = FeatureHubQuery ()->GetData5B8 () ;
	if ( nTotal == 0 )
		return ;
	m_nPageNum = SeizePageNum ( nTotal, SEIZE_EQUIP_AMOUNT ) ;
	char szPage[16] = "" ;
	sprintf ( szPage, "%d/%d", m_nPage, m_nPageNum ) ;
	m_StaPage.SetWindowText ( szPage ) ;
	int i = 0 ;
	for ( ; i < nAmount; i++ )
	{
		if ( i >= SEIZE_EQUIP_AMOUNT )
			return ;
		FEATUREHUB_SEIZED* pInfo = FeatureHubQuery ()->GetSeized ( 2, i ) ;
		if ( pInfo == NULL )
			continue ;
		char szPrice[32] = "" ;
		_itoa ( pInfo->dwData8, szPrice, 10 ) ;
		m_pStaPrice[i]->SetWindowText ( szPrice ) ;
		int nIndex = m_GriEquip.InsertIcon ( 1, 1, 0, i, ICON_TYPE_SEIZED2, true ) ;
		if ( pInfo->dwDataC <= SEIZE_REDEEM_DAYS )
		{
			m_GriEquip.AddIconEffectByIndex ( nIndex, "GoldArmRim" ) ;
			m_pBtnRedeem[i]->EnableWindow ( true ) ;
		}
		else
		{
			m_GriEquip.AddIconEffectByIndex ( nIndex, "BlueArmRim" ) ;
			m_pBtnRedeem[i]->EnableWindow ( false ) ;
		}
	}
	for ( ; i < SEIZE_EQUIP_AMOUNT; i++ )
		m_pBtnRedeem[i]->EnableWindow ( false ) ;
}

void CDlgSeizeEquip::Redeem(int nIndex)
{
	if ( nIndex < 0 || nIndex > 16 )
		return ;
	FEATUREHUB_SEIZED* pInfo = FeatureHubQuery ()->GetSeized ( 2, nIndex ) ;
	if ( pInfo == NULL )
		return ;
	if ( g_objHero.GetEmoney () < pInfo->dwData8 )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 190029 ), 0x7D5, 0xFF0000, 0, false, false ) ;
		return ;
	}
	if ( g_objHero.GetPackageLimit ( PACKAGE_BAG ) - g_objHero.GetItemAmount ( PACKAGE_BAG ) < 1 )
	{
		::PostCmd ( ::CMD_NORMAL + 197, 190030 ) ;
		return ;
	}
	::PostCmd ( 733, nIndex ) ;
}

void CDlgSeizeEquip::OnBtnRedeem1()
{
	this->Redeem ( 0 ) ;
}

void CDlgSeizeEquip::OnBtnRedeem2()
{
	this->Redeem ( 1 ) ;
}

void CDlgSeizeEquip::OnBtnRedeem3()
{
	this->Redeem ( 2 ) ;
}

void CDlgSeizeEquip::OnBtnRedeem4()
{
	this->Redeem ( 3 ) ;
}

LRESULT CDlgSeizeEquip::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE && !wParam )
	{
		if ( ( int )FeatureHubQuery ()->GetData5B8 () > 0 )
			FeatureHubQuery ()->SendSeized8 () ;
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

void CDlgSeizeEquip::OnBtnClose()
{
	EnableWindow ( false ) ;
}
