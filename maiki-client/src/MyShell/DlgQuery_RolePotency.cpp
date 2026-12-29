#include "stdafx.h"
#include "MyShell.h"
#include "DlgQuery_RolePotency.h"

#include "Hero.h"
#include "Item.h"
#include "3dRoleData.h"
#include "GameDataSetProvisional.h"
#include "FeatureHub.h"
#include "Nobility.h"
#include "Counsellor.h"
#include "PotencyShare.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	QRP_MSG_11F			= 0x11F ;
const int	QRP_MSG_28C			= 0x28C ;

CDlgQuery_RolePotency::CDlgQuery_RolePotency(CWnd* pParent )
	: CMyDialog(CDlgQuery_RolePotency::IDD, pParent)
{
	m_dwOpenData = 0 ;
}


void CDlgQuery_RolePotency::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2221, m_StaCastleValue);
	DDX_Control(pDX, 2220, m_StaCastlePotency);
	DDX_Control(pDX, 2218, m_StaCastleTitle);
	DDX_Control(pDX, 2267, m_StaEquipBonus);
	DDX_Control(pDX, 2217, m_ImgBar5);
	DDX_Control(pDX, 2216, m_ImgBar4);
	DDX_Control(pDX, 2215, m_ImgBar3);
	DDX_Control(pDX, 2214, m_ImgBar2);
	DDX_Control(pDX, 2213, m_ImgBar1);
	DDX_Control(pDX, 2212, m_BtnSecret4);
	DDX_Control(pDX, 2211, m_BtnSecret3);
	DDX_Control(pDX, 2210, m_BtnSecret2);
	DDX_Control(pDX, 2230, m_BtnSecret1);
	DDX_Control(pDX, 2209, m_StaSetCount);
	DDX_Control(pDX, 2208, m_StaSetCountValue);
	DDX_Control(pDX, 2203, m_StaDouble);
	DDX_Control(pDX, 2206, m_StaOtherPotency);
	DDX_Control(pDX, 2207, m_StaOtherValue);
	DDX_Control(pDX, 2204, m_StaOther);
	DDX_Control(pDX, 2205, m_BtnDetail);
	DDX_Control(pDX, 2202, m_StaSetLevel);
	DDX_Control(pDX, 2201, m_StaBonusHead);
	DDX_Control(pDX, 2200, m_StaBonusLine);
	DDX_Control(pDX, 2196, m_StaSuperGemTitle);
	DDX_Control(pDX, 2199, m_StaSuperGemValue);
	DDX_Control(pDX, 2197, m_StaSuperGem);
	DDX_Control(pDX, 2198, m_StaSuperGemPotency);
	DDX_Control(pDX, 2195, m_StaGemValue);
	DDX_Control(pDX, 2194, m_StaGemPotency);
	DDX_Control(pDX, 2187, m_StaGem);
	DDX_Control(pDX, 2173, m_StaGemTitle);
	DDX_Control(pDX, 2170, m_StaTotal);
	DDX_Control(pDX, 2169, m_StaHoles);
	DDX_Control(pDX, 2168, m_StaAddition);
	DDX_Control(pDX, 2166, m_StaLev);
	DDX_Control(pDX, 2165, m_StaTotalTitle);
	DDX_Control(pDX, 2164, m_StaBaseHead);
	DDX_Control(pDX, 2163, m_StaHolesTitle);
	DDX_Control(pDX, 2162, m_StaAdditionTitle);
	DDX_Control(pDX, 2161, m_StaQualityTitle);
	DDX_Control(pDX, 2160, m_StaLevTitle);
	DDX_Control(pDX, 2159, m_StaBaseLine);
	DDX_Control(pDX, 2178, m_StaPetRank3);
	DDX_Control(pDX, 2177, m_StaPetRank2);
	DDX_Control(pDX, 2176, m_StaPetRank1);
	DDX_Control(pDX, 2175, m_StaPetName3);
	DDX_Control(pDX, 2174, m_StaPetName2);
	DDX_Control(pDX, 2171, m_StaPetName1);
	DDX_Control(pDX, 2193, m_StaHolesValue);
	DDX_Control(pDX, 2192, m_StaAdditionValue);
	DDX_Control(pDX, 2191, m_StaQualityValue);
	DDX_Control(pDX, 2190, m_StaLevValue);
	DDX_Control(pDX, 2189, m_StaPetPotency3);
	DDX_Control(pDX, 2188, m_StaPetPotency2);
	DDX_Control(pDX, 2186, m_StaPetPotency1);
	DDX_Control(pDX, 2185, m_StaHolesPotency);
	DDX_Control(pDX, 2184, m_StaAdditionPotency);
	DDX_Control(pDX, 2183, m_StaQualityPotency);
	DDX_Control(pDX, 2182, m_StaLevPotency);
	DDX_Control(pDX, 2181, m_StaPetPotencyTitle3);
	DDX_Control(pDX, 2180, m_StaPetPotencyTitle2);
	DDX_Control(pDX, 2179, m_StaPetPotencyTitle1);
	DDX_Control(pDX, 2172, m_BtnOk);
	DDX_Control(pDX, 2156, m_StaTitle);
	DDX_Control(pDX, 2157, m_BtnHelp);
	DDX_Control(pDX, 2158, m_BtnClose);
}

BEGIN_MESSAGE_MAP(CDlgQuery_RolePotency, CMyDialog)
	ON_BN_CLICKED(2157, OnBtnHelp)
	ON_BN_CLICKED(2158, OnBtnClose)
	ON_BN_CLICKED(2172, OnBtnOk)
	ON_BN_CLICKED(2205, OnBtnDetail)
	ON_BN_CLICKED(2230, OnBtnSecret1)
	ON_BN_CLICKED(2210, OnBtnSecret2)
	ON_BN_CLICKED(2211, OnBtnSecret3)
	ON_BN_CLICKED(2212, OnBtnSecret4)
END_MESSAGE_MAP()

LRESULT CDlgQuery_RolePotency::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam == 0 )
		{
			RoleDataQuery()->PlaySound ( g_objFontScale.GetString ( this, IDD, "SoundOpen" ), 0, 0, 0, 0, 100 ) ;
			CDlgQuery_RolePotency::ClearPotency () ;
		}
		else
		{
			RoleDataQuery()->PlaySound ( g_objFontScale.GetString ( this, IDD, "SoundClose" ), 0, 0, 0, 0, 100 ) ;
		}
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgQuery_RolePotency::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CDlgQuery_RolePotency::GetDlgRect ( rect ) ;

	m_StaBaseLine.Init ( rect.left, rect.top, 3 ) ;
	m_StaBonusHead.Init ( rect.left, rect.top, 3 ) ;
	m_StaSetLevel.Init ( rect.left, rect.top, 3 ) ;
	m_StaSetLevel.SetWindowText ( GameDataSetQuery()->GetStr ( 160227 ) ) ;
	m_StaBonusLine.Init ( rect.left, rect.top, 3 ) ;
	m_StaLevTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaQualityTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaAdditionTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaHolesTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaBaseHead.Init ( rect.left, rect.top, 3 ) ;
	m_StaTotalTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaGemTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaGemPotency.Init ( rect.left, rect.top, 3 ) ;
	m_StaSuperGemTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaSuperGemValue.Init ( rect.left, rect.top ) ;
	m_StaSuperGem.Init ( rect.left, rect.top ) ;
	m_StaSuperGemPotency.Init ( rect.left, rect.top, 3 ) ;

	m_StaBonusHead.SetWindowText ( GameDataSetQuery()->GetStr ( 161335 ) ) ;
	m_StaSuperGemTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 127003 ) ) ;
	m_StaSuperGemPotency.SetWindowText ( GameDataSetQuery()->GetStr ( 140608 ) ) ;
	m_StaGemTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 120160 ) ) ;
	m_StaGemPotency.SetWindowText ( GameDataSetQuery()->GetStr ( 140608 ) ) ;
	m_StaLevTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 140602 ) ) ;
	m_StaQualityTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 160226 ) ) ;
	m_StaAdditionTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 140604 ) ) ;
	m_StaHolesTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 140605 ) ) ;
	m_StaBaseHead.SetWindowText ( GameDataSetQuery()->GetStr ( 127004 ) ) ;
	m_StaTotalTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 140607 ) ) ;

	m_StaLev.Init ( rect.left, rect.top ) ;
	m_StaAddition.Init ( rect.left, rect.top ) ;
	m_StaHoles.Init ( rect.left, rect.top ) ;
	m_StaTotal.Init ( rect.left, rect.top ) ;
	m_StaGem.Init ( rect.left, rect.top ) ;
	m_StaGemValue.Init ( rect.left, rect.top ) ;
	m_StaPetName1.Init ( rect.left, rect.top, 3 ) ;
	m_StaPetName2.Init ( rect.left, rect.top, 3 ) ;
	m_StaPetName3.Init ( rect.left, rect.top, 3 ) ;
	m_StaPetRank1.Init ( rect.left, rect.top ) ;
	m_StaPetRank2.Init ( rect.left, rect.top ) ;
	m_StaPetRank3.Init ( rect.left, rect.top ) ;
	m_StaPetPotencyTitle1.Init ( rect.left, rect.top, 3 ) ;
	m_StaPetPotencyTitle2.Init ( rect.left, rect.top, 3 ) ;
	m_StaPetPotencyTitle3.Init ( rect.left, rect.top, 3 ) ;
	m_StaLevPotency.Init ( rect.left, rect.top, 3 ) ;
	m_StaQualityPotency.Init ( rect.left, rect.top, 3 ) ;
	m_StaAdditionPotency.Init ( rect.left, rect.top, 3 ) ;
	m_StaHolesPotency.Init ( rect.left, rect.top, 3 ) ;

	m_StaPetPotencyTitle1.SetWindowText ( GameDataSetQuery()->GetStr ( 140608 ) ) ;
	m_StaPetPotencyTitle2.SetWindowText ( GameDataSetQuery()->GetStr ( 140608 ) ) ;
	m_StaPetPotencyTitle3.SetWindowText ( GameDataSetQuery()->GetStr ( 140608 ) ) ;
	m_StaLevPotency.SetWindowText ( GameDataSetQuery()->GetStr ( 110040 ) ) ;
	m_StaQualityPotency.SetWindowText ( GameDataSetQuery()->GetStr ( 140608 ) ) ;
	m_StaAdditionPotency.SetWindowText ( GameDataSetQuery()->GetStr ( 140608 ) ) ;
	m_StaHolesPotency.SetWindowText ( GameDataSetQuery()->GetStr ( 140608 ) ) ;

	m_StaDouble.Init ( rect.left, rect.top, 3 ) ;
	m_StaDouble.SetWindowText ( GameDataSetQuery()->GetStr ( 140608 ) ) ;
	m_StaSetCountValue.Init ( rect.left, rect.top ) ;
	m_StaSetCount.Init ( rect.left, rect.top ) ;

	m_StaPetPotency1.Init ( rect.left, rect.top ) ;
	m_StaPetPotency2.Init ( rect.left, rect.top ) ;
	m_StaPetPotency3.Init ( rect.left, rect.top ) ;
	m_StaLevValue.Init ( rect.left, rect.top ) ;
	m_StaQualityValue.Init ( rect.left, rect.top ) ;
	m_StaAdditionValue.Init ( rect.left, rect.top ) ;
	m_StaHolesValue.Init ( rect.left, rect.top ) ;
	m_StaTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 140600 ) ) ;

	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose" ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp" ) ;
	m_BtnOk.Init ( rect.left, rect.top, "PublicConfirm" ) ;

	m_StaOther.Init ( rect.left, rect.top, 3 ) ;
	m_StaOther.SetWindowText ( GameDataSetQuery()->GetStr ( 160056 ) ) ;
	m_StaOtherPotency.Init ( rect.left, rect.top, 3 ) ;
	m_StaOtherPotency.SetWindowText ( GameDataSetQuery()->GetStr ( 140608 ) ) ;
	m_StaOtherValue.Init ( rect.left, rect.top ) ;
	m_StaOtherValue.SetWindowText ( "" ) ;
	m_BtnDetail.Init ( rect.left, rect.top, "PetDetail" ) ;
	m_StaEquipBonus.Init ( rect.left, rect.top, 3 ) ;
	m_StaEquipBonus.SetWindowText ( GameDataSetQuery()->GetStr ( 140615 ) ) ;
	m_StaEquipBonus.SetStaticPosType ( 0 ) ;
	m_BtnSecret1.Init ( rect.left, rect.top, "bat_secretBtn" ) ;
	m_BtnSecret3.Init ( rect.left, rect.top, "bat_secretBtn" ) ;
	m_BtnSecret2.Init ( rect.left, rect.top, "bat_secretBtn" ) ;
	m_BtnSecret4.Init ( rect.left, rect.top, "bat_secretBtn" ) ;
	m_ImgBar1.Init ( rect.left, rect.top, "bat_bule", 2, -1, "NULL" ) ;
	m_ImgBar2.Init ( rect.left, rect.top, "bat_bule", 2, -1, "NULL" ) ;
	m_ImgBar3.Init ( rect.left, rect.top, "bat_bule", 2, -1, "NULL" ) ;
	m_ImgBar4.Init ( rect.left, rect.top, "bat_bule", 2, -1, "NULL" ) ;
	m_ImgBar5.Init ( rect.left, rect.top, "bat_bule", 2, -1, "NULL" ) ;

	CDlgQuery_RolePotency::ClearPotency () ;
	m_strBg = "BattleLevBg" ;

	return TRUE;
}

BOOL CDlgQuery_RolePotency::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, m_strBg.c_str (), EXIGENCE_IMMEDIATE ) ;
		if ( pShowAni == NULL )
			return false ;
		pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;

		m_ImgBar2.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgBar3.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgBar4.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaBonusHead.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaBonusLine.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaBaseLine.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaLevTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaQualityTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaAdditionTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaHolesTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaBaseHead.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTotalTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaLev.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaAddition.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaHoles.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTotal.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaGemValue.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaGemPotency.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaGem.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaGemTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaPetName1.GetWindowTextLength () )
		{
			m_StaPetName1.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_StaPetPotencyTitle1.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_StaPetRank1.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_StaPetPotency1.Show ( m_Pnt.x, m_Pnt.y ) ;
		}
		if ( m_StaPetName2.GetWindowTextLength () )
		{
			m_StaPetName2.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_StaPetPotencyTitle2.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_StaPetRank2.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_StaPetPotency2.Show ( m_Pnt.x, m_Pnt.y ) ;
		}
		if ( m_StaPetName3.GetWindowTextLength () )
		{
			m_StaPetName3.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_StaPetPotencyTitle3.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_StaPetRank3.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_StaPetPotency3.Show ( m_Pnt.x, m_Pnt.y ) ;
		}
		m_StaSuperGemTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaSuperGemValue.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaSuperGem.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaSuperGemPotency.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaSetLevel.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaSetCount.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaLevPotency.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaQualityPotency.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaAdditionPotency.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaHolesPotency.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaDouble.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaLevValue.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaQualityValue.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaAdditionValue.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaHolesValue.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaSetCountValue.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaOther.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaOtherPotency.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaOtherValue.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnDetail.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnOk.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaEquipBonus.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnSecret1.IsWindowEnabled () )
			m_BtnSecret1.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnSecret3.IsWindowEnabled () )
			m_BtnSecret3.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnSecret2.IsWindowEnabled () )
			m_BtnSecret2.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnSecret4.IsWindowEnabled () )
			m_BtnSecret4.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

void CDlgQuery_RolePotency::ClearPotency()
{
	m_StaLev.SetWindowText ( "" ) ;
	m_StaAddition.SetWindowText ( "" ) ;
	m_StaHoles.SetWindowText ( "" ) ;
	m_StaTotal.SetWindowText ( "" ) ;
	m_StaGem.SetWindowText ( "" ) ;
	m_StaGemValue.SetWindowText ( "" ) ;
	m_StaBaseLine.SetWindowText ( "" ) ;
	m_StaSuperGem.SetWindowText ( "" ) ;
	m_StaSuperGemValue.SetWindowText ( "" ) ;
	m_StaBonusLine.SetWindowText ( "" ) ;
	m_StaPetRank1.SetWindowText ( "" ) ;
	m_StaPetRank2.SetWindowText ( "" ) ;
	m_StaPetRank3.SetWindowText ( "" ) ;
	m_StaPetName1.SetWindowText ( "" ) ;
	m_StaPetName2.SetWindowText ( "" ) ;
	m_StaPetName3.SetWindowText ( "" ) ;
	m_StaPetPotency1.SetWindowText ( "" ) ;
	m_StaPetPotency2.SetWindowText ( "" ) ;
	m_StaPetPotency3.SetWindowText ( "" ) ;
	m_StaLevValue.SetWindowText ( "" ) ;
	m_StaQualityValue.SetWindowText ( "" ) ;
	m_StaAdditionValue.SetWindowText ( "" ) ;
	m_StaHolesValue.SetWindowText ( "" ) ;
	m_StaSetCountValue.SetWindowText ( "" ) ;
	m_BtnSecret1.EnableWindow ( false ) ;
	m_BtnSecret3.EnableWindow ( false ) ;
	m_BtnSecret2.EnableWindow ( false ) ;
	m_BtnSecret4.EnableWindow ( false ) ;
}

void CDlgQuery_RolePotency::SetPotency()
{
	CDlgQuery_RolePotency::ClearPotency () ;
	if ( m_dwOpenData != 0 )
	{
		m_BtnSecret1.EnableWindow ( true ) ;
		m_BtnSecret3.EnableWindow ( true ) ;
		m_BtnSecret2.EnableWindow ( true ) ;
		m_BtnSecret4.EnableWindow ( true ) ;

		int nAmount = g_objHero.GetItemAmount ( PACKAGE_PET ) ;
		int nRow = 0 ;
		int nPetPotency = 0 ;
		int nPotency = 0 ;
		for ( int i = 0; i < nAmount; i++ )
		{
			CItem* pItem = g_objHero.GetItemByIndex ( i, PACKAGE_PET ) ;
			OBJID idItem = pItem->GetID () ;
			if ( pItem == NULL )
				continue ;
			if ( g_objHero.GetPetByItemID ( idItem ) == NULL && !g_objHero.HasPetItem ( idItem ) )
				continue ;

			char* pszName = pItem->GetMonsterName () ;
			if ( ( int ) pItem->GetData2B0 () / 100 < 0 )
				nPotency = 0 ;
			else
				nPotency = ( int ) pItem->GetData2B0 () / 100 ;
			char szRank[256] = "" ;
			int nShow ;
			if ( pItem->IsMonsterDie () )
			{
				strcpy ( szRank, GameDataSetQuery()->GetStr ( 140609 ) ) ;
				if ( ( int ) pItem->GetData2B0 () / 100 - 2 < 0 )
					nShow = 0 ;
				else
				{
					nPotency = ( int ) pItem->GetData2B0 () / 100 - 2 ;
					nShow = nPotency ;
				}
			}
			else
			{
				strcpy ( szRank, pItem->GetRankName () ) ;
				nShow = nPotency ;
			}
			char szPotency[128] = "" ;
			sprintf ( szPotency, "+%d", nShow ) ;
			nPetPotency += nShow ;
			switch ( nRow )
			{
			case 0:
				m_StaPetName1.SetWindowText ( pszName ) ;
				m_StaPetRank1.SetWindowText ( szRank ) ;
				m_StaPetPotency1.SetWindowText ( szPotency ) ;
				break ;
			case 1:
				m_StaPetName2.SetWindowText ( pszName ) ;
				m_StaPetRank2.SetWindowText ( szRank ) ;
				m_StaPetPotency2.SetWindowText ( szPotency ) ;
				break ;
			case 2:
				m_StaPetName3.SetWindowText ( pszName ) ;
				m_StaPetRank3.SetWindowText ( szRank ) ;
				m_StaPetPotency3.SetWindowText ( szPotency ) ;
				break ;
			}
			nRow++ ;
		}

		char strText[256] = "" ;
		int nLev = g_objHero.GetLev () ;
		sprintf ( strText, GameDataSetQuery()->GetStr ( 10083 ), nLev ) ;
		m_StaLev.SetWindowText ( strText ) ;
		sprintf ( strText, "+%d", nLev ) ;
		m_StaLevValue.SetWindowText ( strText ) ;
		sprintf ( strText, GameDataSetQuery()->GetStr ( 127005 ), nLev ) ;
		m_StaBaseLine.SetWindowText ( strText ) ;

		int nQuality = 0, nLevelShort = 0, nAddition = 0, nGem = 0, nFull = 0 ;
		int nSetBonus = g_objHero.GetEquipSetBonus ( &nQuality, &nLevelShort, &nAddition, &nGem, &nFull ) ;
		memset ( strText, 0, sizeof ( strText ) ) ;
		sprintf ( strText, "+%d", nQuality ) ;
		m_StaQualityValue.SetWindowText ( strText ) ;
		memset ( strText, 0, sizeof ( strText ) ) ;
		sprintf ( strText, GameDataSetQuery()->GetStr ( 160230 ), nLevelShort ) ;
		m_StaSetCount.SetWindowText ( strText ) ;
		memset ( strText, 0, sizeof ( strText ) ) ;
		sprintf ( strText, "+%d", nLevelShort ) ;
		m_StaSetCountValue.SetWindowText ( strText ) ;
		if ( nFull == 0 )
		{
			strcpy ( strText, GameDataSetQuery()->GetStr ( 140611 ) ) ;
			m_StaAddition.SetWindowText ( strText ) ;
			strcpy ( strText, "+0" ) ;
			m_StaAdditionValue.SetWindowText ( strText ) ;
		}
		else
		{
			sprintf ( strText, "+%d", nAddition ) ;
			m_StaAddition.SetWindowText ( strText ) ;
			sprintf ( strText, "+%d", nAddition ) ;
			m_StaAdditionValue.SetWindowText ( strText ) ;
		}

		sprintf ( strText, GameDataSetQuery()->GetStr ( 140612 ), nGem ) ;
		m_StaHoles.SetWindowText ( strText ) ;
		sprintf ( strText, "+%d", nGem ) ;
		m_StaHolesValue.SetWindowText ( strText ) ;

		int nGemCount = 0, nSuper = 0, nLow = 0 ;
		int nPoint = g_objHero.GetEquipGemPoints ( &nGemCount, &nSuper, &nLow ) ;
		sprintf ( strText, GameDataSetQuery()->GetStr ( 127010 ), nLow ) ;
		m_StaGem.SetWindowText ( strText ) ;
		sprintf ( strText, "+%d", nPoint ) ;
		m_StaGemValue.SetWindowText ( strText ) ;
		sprintf ( strText, GameDataSetQuery()->GetStr ( 127010 ), nSuper ) ;
		m_StaSuperGem.SetWindowText ( strText ) ;
		sprintf ( strText, "+%d", nSuper ) ;
		m_StaSuperGemValue.SetWindowText ( strText ) ;

		int nDataA0 = 0 ;
		if ( FeatureHubQuery()->GetDataA0 () >= 0 )
			nDataA0 = FeatureHubQuery()->GetDataA0 () ;
		CPotencyShare* pShare = g_objHero.QueryPotencyShare () ;
		INobility* pNobility = g_objHero.QueryNobility () ;
		CCounsellor* pCounsellor = CounsellorQuery () ;
		IFeatureHub* pFeatureHub = FeatureHubQuery () ;
		int nOther = pCounsellor->GetPotency () ;
		nOther += ( int ) pNobility->GetData08 () ;
		nOther += ( int ) pFeatureHub->GetData1B8 () ;
		nOther += ( int ) pShare->GetPotency () ;
		nOther += g_objHero.GetPetRankBonus () ;
		nOther += ( int ) g_objHero.GetData5E28 () ;
		nOther += g_objHero.GetRealmEffectValue () ;
		int nPenalty = g_objHero.GetNobilityPenalty () ;
		nOther = g_objHero.GetSynTotemBonus () + ( nPenalty + nDataA0 + nOther ) ;
		if ( nOther >= 0 )
			sprintf ( strText, "+%d", nOther ) ;
		else
			sprintf ( strText, "%d", nOther ) ;
		m_StaOtherValue.SetWindowText ( strText ) ;

		sprintf ( strText, GameDataSetQuery()->GetStr ( 127007 ), nOther + nPoint + nSuper + nSetBonus + nPetPotency ) ;
		m_StaBonusLine.SetWindowText ( strText ) ;
		sprintf ( strText, "%d", g_objHero.GetLevTotal () ) ;
		m_StaTotal.SetWindowText ( strText ) ;
		return ;
	}

	HeroInfo63F0& info63F0 = g_objHero.m_objInfo63F0 ;
	char szRank[256] = "" ;
	int nPetPotency = 0 ;
	int nCount = ( int ) info63F0.setInfo0.size () ;
	for ( int i = 0; i < nCount; i++ )
	{
		HeroInfo63F0::Info0& info = info63F0.setInfo0[i] ;
		int nShow = 0 ;
		if ( info.wData14 == 0 )
		{
			strcpy ( szRank, GameDataSetQuery()->GetStr ( 140609 ) ) ;
			nPetPotency += ( int ) info.dwData18 ;
			nShow = ( int ) info.dwData18 ;
		}
		else if ( info.wData16 == 0 )
		{
			strcpy ( szRank, GameDataSetQuery()->GetStr ( 140001 ) ) ;
		}
		else
		{
			sprintf ( szRank, GameDataSetQuery()->GetStr ( 120107 ), info.dwData10 ) ;
			nPetPotency += ( int ) info.dwData18 ;
			nShow = ( int ) info.dwData18 ;
		}
		char szPotency[128] = "" ;
		sprintf ( szPotency, "+%d", nShow ) ;
		const char* pszName = info.strName.c_str () ;
		switch ( i )
		{
		case 0:
			m_StaPetName1.SetWindowText ( pszName ) ;
			m_StaPetRank1.SetWindowText ( szRank ) ;
			m_StaPetPotency1.SetWindowText ( szPotency ) ;
			break ;
		case 1:
			m_StaPetName2.SetWindowText ( pszName ) ;
			m_StaPetRank2.SetWindowText ( szRank ) ;
			m_StaPetPotency2.SetWindowText ( szPotency ) ;
			break ;
		case 2:
			m_StaPetName3.SetWindowText ( pszName ) ;
			m_StaPetRank3.SetWindowText ( szRank ) ;
			m_StaPetPotency3.SetWindowText ( szPotency ) ;
			break ;
		}
	}

	const BYTE* pData = ( const BYTE* ) info63F0.dwData10 ;
	char strText[256] = "" ;
	sprintf ( strText, GameDataSetQuery()->GetStr ( 10083 ), pData[0] ) ;
	m_StaLev.SetWindowText ( strText ) ;
	sprintf ( strText, "+%d", pData[1] ) ;
	m_StaLevValue.SetWindowText ( strText ) ;
	sprintf ( strText, GameDataSetQuery()->GetStr ( 127005 ), pData[1] ) ;
	m_StaBaseLine.SetWindowText ( strText ) ;
	int nTotal = pData[1] + ( ( *( const short* )&pData[14] + nPetPotency ) +
		( pData[2] + pData[4] + pData[6] + pData[8] + pData[10] + pData[12] ) ) ;
	BOOL bFull = true ;
	int nPosition[6] = { 1, 2, 3, 4, 7, 8 } ;
	for ( UINT j = 0; j < 6; j++ )
	{
		if ( g_objHero.m_objPlayerDummy.GetEquipment ( nPosition[j] ) == NULL )
		{
			bFull = false ;
			break ;
		}
	}
	memset ( strText, 0, sizeof ( strText ) ) ;
	sprintf ( strText, "+%d", pData[2] ) ;
	m_StaQualityValue.SetWindowText ( strText ) ;
	memset ( strText, 0, sizeof ( strText ) ) ;
	sprintf ( strText, GameDataSetQuery()->GetStr ( 160230 ), pData[3] ) ;
	m_StaSetCount.SetWindowText ( strText ) ;
	memset ( strText, 0, sizeof ( strText ) ) ;
	sprintf ( strText, "+%d", pData[4] ) ;
	m_StaSetCountValue.SetWindowText ( strText ) ;
	if ( !bFull )
	{
		strcpy ( strText, GameDataSetQuery()->GetStr ( 140611 ) ) ;
		m_StaAddition.SetWindowText ( strText ) ;
		strcpy ( strText, "+0" ) ;
		m_StaAdditionValue.SetWindowText ( strText ) ;
	}
	else
	{
		sprintf ( strText, "+%d", pData[5] ) ;
		m_StaAddition.SetWindowText ( strText ) ;
		sprintf ( strText, "+%d", pData[6] ) ;
		m_StaAdditionValue.SetWindowText ( strText ) ;
	}
	sprintf ( strText, GameDataSetQuery()->GetStr ( 140612 ), pData[7] ) ;
	m_StaHoles.SetWindowText ( strText ) ;
	sprintf ( strText, "+%d", pData[8] ) ;
	m_StaHolesValue.SetWindowText ( strText ) ;
	sprintf ( strText, GameDataSetQuery()->GetStr ( 127010 ), pData[9] ) ;
	m_StaGem.SetWindowText ( strText ) ;
	sprintf ( strText, "+%d", pData[10] ) ;
	m_StaGemValue.SetWindowText ( strText ) ;
	sprintf ( strText, GameDataSetQuery()->GetStr ( 127010 ), pData[11] ) ;
	m_StaSuperGem.SetWindowText ( strText ) ;
	sprintf ( strText, "+%d", pData[12] ) ;
	m_StaSuperGemValue.SetWindowText ( strText ) ;
	short sOther = *( const short* )&pData[14] ;
	if ( sOther >= 0 )
		sprintf ( strText, "+%d", sOther ) ;
	else
		sprintf ( strText, "%d", sOther ) ;
	m_StaOtherValue.SetWindowText ( strText ) ;
	sprintf ( strText, GameDataSetQuery()->GetStr ( 127007 ), nTotal - pData[1] ) ;
	m_StaBonusLine.SetWindowText ( strText ) ;
	g_objHero.GetLevTotal () ;
	sprintf ( strText, "%d", nTotal ) ;
	m_StaTotal.SetWindowText ( strText ) ;
}

void CDlgQuery_RolePotency::OpenPotency(DWORD dwData)
{
	m_dwOpenData = dwData ;
	EnableWindow ( true ) ;
	CDlgQuery_RolePotency::SetPotency () ;
}

void CDlgQuery_RolePotency::OnBtnDetail()
{
	if ( m_dwOpenData != 0 )
		CDlgQuery_RolePotency::GetParent ()->PostMessage ( WM_MY_MESSAGE, QRP_MSG_11F, ( WORD ) m_dwOpenData | 0x10000 ) ;
	else
		g_objHero.SendName122 () ;
}

void CDlgQuery_RolePotency::OnBtnSecret1()
{
	CDlgQuery_RolePotency::GetParent ()->PostMessage ( WM_MY_MESSAGE, QRP_MSG_28C, 0 ) ;
}

void CDlgQuery_RolePotency::OnBtnSecret2()
{
	CDlgQuery_RolePotency::GetParent ()->PostMessage ( WM_MY_MESSAGE, QRP_MSG_28C, 0x10001 ) ;
}

void CDlgQuery_RolePotency::OnBtnSecret3()
{
	CDlgQuery_RolePotency::GetParent ()->PostMessage ( WM_MY_MESSAGE, QRP_MSG_28C, 1 ) ;
}

void CDlgQuery_RolePotency::OnBtnSecret4()
{
	CDlgQuery_RolePotency::GetParent ()->PostMessage ( WM_MY_MESSAGE, QRP_MSG_28C, 0x90001 ) ;
}

void CDlgQuery_RolePotency::OnBtnHelp()
{
}

void CDlgQuery_RolePotency::OnBtnClose()
{
	EnableWindow ( false ) ;
}

void CDlgQuery_RolePotency::OnBtnOk()
{
	EnableWindow ( false ) ;
}
