#include "stdafx.h"
#include "myshell.h"
#include "DlgFamilyWar.h"

#include "Hero.h"
#include "Item.h"
#include "RecordMap.h"
#include "FeatureHub.h"
#include "GameMsg.h"
#include "3DGameMap.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"
#include <stdio.h>
#include <string.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgFamilyWar::CDlgFamilyWar(CWnd* pParent )
	: CMyDialog(CDlgFamilyWar::IDD, pParent)
{
	m_dwChallenge = 0 ;
	m_dwMode = 0 ;
}


void CDlgFamilyWar::DoDataExchange(CDataExchange* pDX)
{
	DDX_Control(pDX, 2241, m_StaAvoidWar);
	DDX_Control(pDX, 3233, m_BtnAvoidWar);
	DDX_Control(pDX, 1528, m_BtnDetail);
	DDX_Control(pDX, 3051, m_StaTip3);
	DDX_Control(pDX, 2240, m_StaEnterTip);
	DDX_Control(pDX, 2509, m_BtnAbandon);
	DDX_Control(pDX, 2239, m_StaGainDays);
	DDX_Control(pDX, 2462, m_ImgGain);
	DDX_Control(pDX, 2238, m_StaGainTip);
	DDX_Control(pDX, 2460, m_BtnGain);
	DDX_Control(pDX, 2461, m_ImgPrize);
	DDX_Control(pDX, 2237, m_StaPrize);
	DDX_Control(pDX, 2236, m_StaTip2);
	DDX_Control(pDX, 2235, m_StaTip1);
	DDX_Control(pDX, 2459, m_BtnCancel);
	DDX_Control(pDX, 2234, m_StaApplied);
	DDX_Control(pDX, 2229, m_StaTitle);
	DDX_Control(pDX, 2232, m_StaOccupier);
	DDX_Control(pDX, 2230, m_StaOccupy);
	DDX_Control(pDX, 2233, m_StaFee);
	DDX_Control(pDX, 2231, m_StaFeeLabel);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1180, m_BtnClose);
	DDX_Control(pDX, 2458, m_BtnChallenge);
}


BEGIN_MESSAGE_MAP(CDlgFamilyWar, CMyDialog)
	ON_BN_CLICKED(2458, OnBtnChallenge)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(2459, OnBtnCancel)
	ON_BN_CLICKED(2460, OnBtnGain)
	ON_BN_CLICKED(2509, OnBtnAbandon)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(1528, OnBtnDetail)
	ON_BN_CLICKED(3233, OnBtnAvoidWar)
END_MESSAGE_MAP()

BOOL CDlgFamilyWar::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	CRect rect ;
	CMyDialog::GetDlgRect ( rect ) ;
	m_StaTitle.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaTitle.SetFontColor ( 0xFFFFAA00 ) ;
	m_StaOccupier.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaOccupier.SetFontName ( 0 ) ;
	m_StaOccupier.SetFontType ( 3 ) ;
	m_StaOccupier.SetFontColor ( 0xFFFFFFFF ) ;
	m_StaOccupy.Init ( rect.left, rect.top, 1, "Fam-SeiDay", "NULL", 0 ) ;
	m_StaFee.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaFee.SetFontName ( 0 ) ;
	m_StaFee.SetFontType ( 3 ) ;
	m_StaFee.SetFontColor ( 0xFFFFFFFF ) ;
	m_StaFeeLabel.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaFeeLabel.SetFontName ( 0 ) ;
	m_StaFeeLabel.SetFontType ( 3 ) ;
	m_StaFeeLabel.SetFontColor ( 0xFFFFAA00 ) ;
	m_StaApplied.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaApplied.SetFontName ( 0 ) ;
	m_StaApplied.SetFontType ( 3 ) ;
	m_StaApplied.SetFontColor ( 0xFFFF0000 ) ;
	m_StaApplied.SetWindowText ( GameDataSetQuery()->GetStr ( 143231 ) ) ;
	m_StaEnterTip.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaEnterTip.SetFontName ( 0 ) ;
	m_StaEnterTip.SetFontType ( 3 ) ;
	m_StaEnterTip.SetFontColor ( 0xFFFF0000 ) ;
	m_StaEnterTip.SetWindowText ( GameDataSetQuery()->GetStr ( 127270 ) ) ;
	m_ImgPrize.Init ( rect.left, rect.top, NULL, 8, -1, "PublicSash32" ) ;
	m_ImgPrize.SetBkOffset ( 0, 1 ) ;
	m_ImgPrize.SetItemPos ( 0x9B ) ;
	m_StaPrize.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaPrize.SetFontName ( 0 ) ;
	m_StaPrize.SetFontType ( 3 ) ;
	m_ImgGain.Init ( rect.left, rect.top, NULL, 8, -1, "PublicSash32" ) ;
	m_ImgGain.SetBkOffset ( 0, 1 ) ;
	m_ImgGain.SetItemPos ( 0xAB ) ;
	m_StaGainTip.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaGainTip.SetFontName ( 0 ) ;
	m_StaGainTip.SetFontType ( 3 ) ;
	m_StaGainTip.SetFontColor ( 0xFFFFFFFF ) ;
	m_StaGainDays.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaGainDays.SetFontName ( 0 ) ;
	m_StaGainDays.SetFontType ( 3 ) ;
	m_StaGainDays.SetFontColor ( 0xFFFFFFFF ) ;
	m_BtnGain.Init ( rect.left, rect.top, "fam_gain", 0, 0, "NULL", 0 ) ;
	m_StaTip1.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_StaTip1.SetFontName ( 0 ) ;
	m_StaTip1.SetFontSize ( 7, 14 ) ;
	m_StaTip1.SetFontColor ( 0xFFFFAA00 ) ;
	char szText[256] = { 0 } ;
	strcpy ( szText, GameDataSetQuery()->GetStr ( 143236 ) ) ;
	CMyShellApp::StringChange ( szText, 0 ) ;
	m_StaTip1.SetWindowText ( szText ) ;
	m_StaTip2.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_StaTip2.SetFontName ( 0 ) ;
	m_StaTip2.SetFontSize ( 7, 14 ) ;
	m_StaTip2.SetFontColor ( 0xFFFFAA00 ) ;
	strcpy ( szText, GameDataSetQuery()->GetStr ( 143237 ) ) ;
	CMyShellApp::StringChange ( szText, 0 ) ;
	m_StaTip2.SetWindowText ( szText ) ;
	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose", 0, 0, "NULL", 0 ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp", 0, 0, "NULL", 0 ) ;
	m_BtnChallenge.Init ( rect.left, rect.top, "Fam-dareon", 0, 0, "NULL", 0 ) ;
	m_BtnCancel.Init ( rect.left, rect.top, "Fam-dareout", 0, 0, "NULL", 0 ) ;
	m_BtnAbandon.Init ( rect.left, rect.top, "Fam-Abandon", 0, 0, "NULL", 0 ) ;
	m_BtnDetail.Init ( rect.left, rect.top, "Fam-Seizparticular", 0, 0, "NULL", 0 ) ;
	m_StaTip3.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaTip3.SetFontColor ( 0xC69608 ) ;
	m_StaTip3.SetWindowText ( GameDataSetQuery()->GetStr ( 161532 ) ) ;
	m_BtnAvoidWar.Init ( rect.left, rect.top, "Fam_avoidwar", 0, 0, "NULL", 0 ) ;
	m_StaAvoidWar.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaAvoidWar.SetFontName ( 1 ) ;
	m_StaAvoidWar.SetFontColor ( 0xFF00 ) ;
	m_StaAvoidWar.SetStaticPosType ( 0 ) ;
	m_strBg = "Fam-SeizesBG" ;
	return TRUE ;
}

BOOL CDlgFamilyWar::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, m_strBg.c_str (), EXIGENCE_IMMEDIATE ) ;
		if ( pShowAni == NULL )
			return FALSE ;
		pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y, 0, 0 ) ;
		if ( m_StaTitle.IsWindowEnabled () ) m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaOccupier.IsWindowEnabled () ) m_StaOccupier.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaOccupy.IsWindowEnabled () ) m_StaOccupy.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaFee.IsWindowEnabled () ) m_StaFee.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaFeeLabel.IsWindowEnabled () ) m_StaFeeLabel.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnHelp.IsWindowEnabled () ) m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnClose.IsWindowEnabled () ) m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnCancel.IsWindowEnabled () ) m_BtnCancel.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnChallenge.IsWindowEnabled () ) m_BtnChallenge.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaTip1.IsWindowEnabled () ) m_StaTip1.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaTip2.IsWindowEnabled () ) m_StaTip2.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaApplied.IsWindowEnabled () ) m_StaApplied.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnGain.IsWindowEnabled () ) m_BtnGain.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaPrize.IsWindowEnabled () ) m_StaPrize.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_ImgPrize.IsWindowEnabled () ) m_ImgPrize.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaGainTip.IsWindowEnabled () ) m_StaGainTip.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_ImgGain.IsWindowEnabled () ) m_ImgGain.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaGainDays.IsWindowEnabled () ) m_StaGainDays.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnAbandon.IsWindowEnabled () ) m_BtnAbandon.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaEnterTip.IsWindowEnabled () ) m_StaEnterTip.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaTip3.IsWindowEnabled () ) m_StaTip3.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnDetail.IsWindowEnabled () ) m_BtnDetail.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnAvoidWar.IsWindowEnabled () ) m_BtnAvoidWar.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaAvoidWar.IsWindowEnabled () ) m_StaAvoidWar.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return TRUE ;
}

void CDlgFamilyWar::SetWarInfo( DWORD dwMode, DWORD dwChallenge )
{
	m_dwMode = dwMode ;
	m_dwChallenge = dwChallenge ;
	m_BtnChallenge.EnableWindow ( false ) ;
	m_BtnCancel.EnableWindow ( false ) ;
	m_StaFee.EnableWindow ( false ) ;
	m_StaApplied.EnableWindow ( false ) ;
	m_StaEnterTip.EnableWindow ( false ) ;
	m_ImgPrize.EnableWindow ( false ) ;
	m_StaPrize.EnableWindow ( false ) ;
	m_BtnGain.EnableWindow ( false ) ;
	m_StaGainTip.EnableWindow ( false ) ;
	m_ImgGain.EnableWindow ( false ) ;
	m_StaGainDays.EnableWindow ( false ) ;
	m_BtnAbandon.EnableWindow ( false ) ;
	m_BtnDetail.EnableWindow ( false ) ;
	m_StaTip3.EnableWindow ( false ) ;
	m_BtnAvoidWar.EnableWindow ( false ) ;
	m_StaAvoidWar.EnableWindow ( false ) ;
	char szText[255] = { 0 } ;
	GameMapFileInfo* pMap = GetGameMapFile ( g_objHero.GetData1440 () ) ;
	if ( pMap != NULL )
		strcpy ( szText, pMap->strName.c_str () ) ;
	m_StaTitle.SetWindowText ( szText ) ;
	m_StaOccupier.SetWindowText ( g_objHero.GetData142C () ) ;
	if ( dwMode == 1 )
	{
		m_StaFee.EnableWindow ( true ) ;
		m_StaFeeLabel.SetFontColor ( 0xFFFFAA00 ) ;
		m_StaFeeLabel.SetWindowText ( GameDataSetQuery()->GetStr ( 143224 ) ) ;
		sprintf ( szText, "%d", g_objHero.GetData143C () ) ;
		m_StaFee.SetWindowText ( szText ) ;
	}
	else if ( dwMode == 0 )
	{
		int nTextID ;
		if ( ( int )dwChallenge > 0 )
		{
			m_StaFeeLabel.SetFontColor ( 0xFFFF0000 ) ;
			nTextID = 143222 ;
		}
		else
		{
			m_StaFeeLabel.SetFontColor ( 0xFFFFFFFF ) ;
			nTextID = 143221 ;
		}
		m_StaFeeLabel.SetWindowText ( GameDataSetQuery()->GetStr ( nTextID ) ) ;
		if ( g_objHero.GetDataDD8 ()->usData == 100 )
			m_BtnAbandon.EnableWindow ( true ) ;
	}
	if ( this->IsEntryOpen () )
		this->Refresh () ;
	else
	{
		this->Refresh () ;
		if ( g_objHero.GetDataDD8 ()->usData == 100 )
		{
			if ( m_dwMode == 1 )
			{
				if ( m_dwChallenge )
					m_BtnCancel.EnableWindow ( true ) ;
				else
					m_BtnChallenge.EnableWindow ( true ) ;
			}
		}
		else if ( m_dwMode == 1 && g_objHero.GetRecord1C04 ()->bData1C )
			m_StaApplied.EnableWindow ( true ) ;
	}
	this->ShowAvoidWar ( m_dwMode ) ;
}

void CDlgFamilyWar::Refresh()
{
	HERO_RECORD1C04* pRecord = g_objHero.GetRecord1C04 () ;
	if ( pRecord == NULL )
		return ;
	if ( g_objHero.GetData1440 () != pRecord->dwData0C )
		return ;
	m_ImgPrize.EnableWindow ( true ) ;
	m_StaPrize.EnableWindow ( true ) ;
	if ( pRecord->dwData0C != 0 )
	{
		m_ImgGain.EnableWindow ( true ) ;
		m_StaGainTip.EnableWindow ( true ) ;
		m_StaGainDays.EnableWindow ( true ) ;
	}
	if ( pRecord->bData1C )
	{
		if ( this->IsEntryOpen () )
		{
			m_BtnChallenge.EnableWindow ( true ) ;
			m_BtnChallenge.ChangeImage ( "Fam-jrzc" ) ;
		}
		m_StaEnterTip.EnableWindow ( true ) ;
	}
	if ( g_objHero.GetDataDD8 ()->usData == 100 && m_dwMode == 0 && CDlgFamilyWar::IsOutsideWarTime () )
		m_BtnGain.EnableWindow ( true ) ;
	if ( pRecord->bData00 == 1 )
	{
		m_BtnGain.EnableWindow ( false ) ;
		if ( m_dwMode == 0 )
		{
			m_StaPrize.SetWindowText ( GameDataSetQuery()->GetStr ( 129354 ) ) ;
			m_StaPrize.SetFontColor ( 0xFFFFFF ) ;
		}
		else
		{
			m_StaPrize.SetWindowText ( GameDataSetQuery()->GetStr ( 129355 ) ) ;
			m_StaPrize.SetFontColor ( 0xFFFFAA00 ) ;
		}
	}
	else if ( m_dwMode == 0 )
	{
		m_StaPrize.SetWindowText ( GameDataSetQuery()->GetStr ( 129353 ) ) ;
		m_StaPrize.SetFontColor ( 0xFF0000 ) ;
		HeroInfo1510* pInfo = g_objHero.GetInfo1510 () ;
		if ( pInfo != NULL && pInfo->usData14 + 1 < 5 )
		{
			m_StaTip3.EnableWindow ( true ) ;
			m_BtnDetail.EnableWindow ( true ) ;
		}
	}
	else
	{
		m_StaPrize.SetWindowText ( GameDataSetQuery()->GetStr ( 129355 ) ) ;
		m_StaPrize.SetFontColor ( 0xFFFFAA00 ) ;
		if ( ( int )pRecord->dwData28 + 1 < 5 )
		{
			m_StaTip3.EnableWindow ( true ) ;
			m_BtnDetail.EnableWindow ( true ) ;
		}
	}
	char szIcon[32] ;
	if ( pRecord->dwData04 != 0 )
	{
		CItem* pItem = g_objHero.GetItem1BF8 () ;
		if ( pItem != NULL )
		{
			sprintf ( szIcon, "Item%u", pItem->GetTypeID () ) ;
			m_ImgPrize.InsertImage ( szIcon, 0, 0, true, 0xFF ) ;
		}
	}
	if ( pRecord->dwData10 != 0 )
	{
		CItem* pItem = g_objHero.GetItem1BFC () ;
		if ( pItem != NULL )
		{
			sprintf ( szIcon, "Item%u", pItem->GetTypeID () ) ;
			m_ImgGain.InsertImage ( szIcon, 0, 0, true, 0xFF ) ;
		}
	}
	m_BtnGain.ChangeImage ( "fam_gain" ) ;
	char szText[256] = "" ;
	if ( ( int )pRecord->dwData18 > 0 && ( int )pRecord->dwData18 % 7 == 0 )
	{
		sprintf ( szText, GameDataSetQuery()->GetStr ( 127233 ) ) ;
		m_BtnGain.ChangeImage ( "fam_gain_special" ) ;
	}
	else
	{
		IGameDataSet* pDataSet = GameDataSetQuery () ;
		sprintf ( szText, pDataSet->GetStr ( 127234 ), 7 - ( int )pRecord->dwData18 % 7 ) ;
	}
	m_StaGainTip.SetWindowText ( szText ) ;
	sprintf ( szText, "%u", pRecord->dwData18 ) ;
	m_StaGainDays.SetWindowText ( szText ) ;
	if ( m_dwMode != 0 )
		return ;
	int nDays = ( int )pRecord->dwData18 ;
	if ( nDays > 0 && ( BYTE )pRecord->dwData08 == 0 && nDays % 7 == 0 && ( BYTE )pRecord->dwData14 != 0 )
		CDlgFamilyWar::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x208, 0 ) ;
	else if ( ( BYTE )pRecord->dwData08 == 0 && ( BYTE )pRecord->dwData14 != 0 )
		CDlgFamilyWar::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x205, 0 ) ;
	else if ( ( nDays + 1 ) % 7 == 0 && g_objHero.GetData1BF4 () == 0 )
		CDlgFamilyWar::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x209, 0 ) ;
}

void CDlgFamilyWar::ShowAvoidWar( int nMode )
{
	m_BtnAvoidWar.EnableWindow ( false ) ;
	m_StaAvoidWar.EnableWindow ( false ) ;
	if ( FeatureHubQuery ()->GetData310 () == 5 )
	{
		m_StaAvoidWar.SetWindowText ( GameDataSetQuery()->GetStr ( 161542 ) ) ;
		m_StaAvoidWar.EnableWindow ( true ) ;
		m_BtnChallenge.EnableWindow ( false ) ;
		return ;
	}
	if ( nMode == 0 )
	{
		HERO_RECORD1C04* pRecord = g_objHero.GetRecord1C04 () ;
		if ( pRecord == NULL )
			return ;
		if ( g_objHero.GetData1440 () != pRecord->dwData0C )
			return ;
		if ( pRecord->bData1C )
			return ;
		if ( g_objHero.GetDataDD8 ()->usData == 100 && FeatureHubQuery ()->GetData370 () == 0 )
		{
			int nTextID = 0 ;
			if ( FeatureHubQuery ()->GetData310 () == 0 )
				nTextID = 161538 ;
			else if ( FeatureHubQuery ()->GetData310 () == 2 )
				nTextID = 161539 ;
			if ( nTextID != 0 )
			{
				m_StaAvoidWar.SetWindowText ( GameDataSetQuery()->GetStr ( nTextID ) ) ;
				m_StaAvoidWar.EnableWindow ( true ) ;
				m_BtnAvoidWar.EnableWindow ( true ) ;
			}
		}
		if ( FeatureHubQuery ()->GetData310 () == 1 || FeatureHubQuery ()->GetData310 () == 3 )
		{
			m_StaAvoidWar.SetWindowText ( GameDataSetQuery()->GetStr ( 161540 ) ) ;
			m_StaAvoidWar.EnableWindow ( true ) ;
		}
		return ;
	}
	if ( FeatureHubQuery ()->GetData310 () == 1 || FeatureHubQuery ()->GetData310 () == 3 )
	{
		m_StaAvoidWar.SetWindowText ( GameDataSetQuery()->GetStr ( 161541 ) ) ;
		m_StaAvoidWar.EnableWindow ( true ) ;
		m_BtnChallenge.EnableWindow ( false ) ;
	}
}

BOOL CDlgFamilyWar::IsEntryOpen()
{
	return g_objHero.QueryEntryMap ()->GetData14 () ;
}

BOOL CDlgFamilyWar::IsOutsideWarTime()
{
	struct tm* pTime = ServerTime () ;
	int nTime = pTime->tm_hour * 100 + pTime->tm_min ;
	if ( nTime >= 2030 && nTime < 2100 )
		return FALSE ;
	return TRUE ;
}

void CDlgFamilyWar::OnBtnChallenge()
{
	if ( m_dwMode == 1 )
	{
		if ( strcmp ( m_BtnChallenge.m_pszImage, "Fam-jrzc" ) == 0 )
		{
			if ( g_objHero.GetRecord1C04 ()->bData1C )
				g_objHero.Send2051Action24 () ;
		}
		else if ( g_objHero.GetInfo1510 ()->dwData38 == 0 )
			CDlgFamilyWar::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x175, 0 ) ;
		else
			CDlgFamilyWar::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x200, 0 ) ;
	}
	else if ( g_objHero.GetRecord1C04 ()->bData1C )
		g_objHero.Send2051Action24 () ;
	this->OnBtnClose () ;
}

void CDlgFamilyWar::OnBtnCancel()
{
	if ( m_dwChallenge )
	{
		if ( CDlgFamilyWar::IsOutsideWarTime () )
			CDlgFamilyWar::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x177, 0 ) ;
		else
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 143239 ), _TXTATR_SYSTEM, 0xFF0000, 0, 0, 0 ) ;
	}
	this->OnBtnClose () ;
}

void CDlgFamilyWar::OnBtnGain()
{
	g_objHero.Send2051Action29 () ;
	HeroInfo1510* pInfo = g_objHero.GetInfo1510 () ;
	if ( pInfo != NULL && pInfo->usData14 + 1 < 5 )
		CDlgFamilyWar::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x2B2, 0 ) ;
}

void CDlgFamilyWar::OnBtnAbandon()
{
	HERO_RECORD1C04* pRecord = g_objHero.GetRecord1C04 () ;
	if ( g_objHero.GetData1440 () == pRecord->dwData0C )
	{
		if ( pRecord->bData00 == 0 )
			CDlgFamilyWar::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x218, 1 ) ;
		else
			CDlgFamilyWar::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x218, 2 ) ;
	}
}

void CDlgFamilyWar::OnBtnDetail()
{
	if ( m_dwMode == 0 )
		CDlgFamilyWar::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x2B2, 0 ) ;
	else
		CDlgFamilyWar::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x2B2, 1 ) ;
}

void CDlgFamilyWar::OnBtnAvoidWar()
{
	HERO_RECORD1C04* pRecord = g_objHero.GetRecord1C04 () ;
	if ( pRecord != NULL && g_objHero.GetData1440 () == pRecord->dwData0C )
	{
		if ( FeatureHubQuery ()->GetData310 () == 0 )
			CDlgFamilyWar::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x2B3, 0 ) ;
		else if ( FeatureHubQuery ()->GetData310 () == 2 )
			CDlgFamilyWar::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x2B3, 1 ) ;
	}
}

DWORD CDlgFamilyWar::GetOccupyMap()
{
	HERO_RECORD1C04* pRecord = g_objHero.GetRecord1C04 () ;
	if ( pRecord != NULL )
	{
		DWORD idMap = pRecord->dwData0C ;
		if ( g_objHero.GetData1440 () == idMap )
			return idMap ;
	}
	return 0 ;
}

void CDlgFamilyWar::OnBtnHelp()
{
}

void CDlgFamilyWar::OnBtnClose()
{
	this->EnableWindow(false);
}
