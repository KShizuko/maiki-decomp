#include "stdafx.h"
#include "myshell.h"
#include "DlgCastleBuildingInfo.h"

#include "CastleManager.h"
#include "Hero.h"
#include "3DGameMap.h"
#include "GameMsg.h"
#include "Shop.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const DWORD	CASTLEBUILDINGINFO_COLOR_DEFAULT	= 0xC69608 ;
const DWORD	CASTLEBUILDINGINFO_COLOR_WHITE		= 0xFFFFFF ;
const DWORD	CASTLEBUILDINGINFO_COLOR_GREEN		= 0xFF00 ;
const DWORD	CASTLEBUILDINGINFO_COLOR_RED		= 0xFF0000 ;

CDlgCastleBuildingInfo::CDlgCastleBuildingInfo(CWnd* pParent )
	: CMyDialog(CDlgCastleBuildingInfo::IDD, pParent)
{
	m_dwColorName = CASTLEBUILDINGINFO_COLOR_DEFAULT ;
	m_dwColorText = CASTLEBUILDINGINFO_COLOR_DEFAULT ;
	m_dwColorChild = CASTLEBUILDINGINFO_COLOR_WHITE ;
	m_dwColorLevel = CASTLEBUILDINGINFO_COLOR_WHITE ;
	m_nSel = 1 ;
	m_bKeepSel = false ;
	m_idObj = 0 ;
	m_dwColorKind = 0 ;
	m_dwColorAmount = CASTLEBUILDINGINFO_COLOR_GREEN ;
	m_idNextType = 0 ;
	m_idType = 0 ;
}


void CDlgCastleBuildingInfo::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2611, m_BtnUse);
	DDX_Control(pDX, 2609, m_StaEffectAdd);
	DDX_Control(pDX, 1626, m_ImgLine);
	DDX_Control(pDX, 2597, m_StaRequire);
	DDX_Control(pDX, 2607, m_SliList);
	DDX_Control(pDX, 1598, m_LstBuilding);
	DDX_Control(pDX, 2605, m_StaLogsText);
	DDX_Control(pDX, 2596, m_StaLogs);
	DDX_Control(pDX, 2587, m_StaDetails);
	DDX_Control(pDX, 2604, m_StaStoneText);
	DDX_Control(pDX, 2595, m_StaStone);
	DDX_Control(pDX, 2601, m_StaOthersText);
	DDX_Control(pDX, 2592, m_StaOthers);
	DDX_Control(pDX, 2602, m_StaGoldText);
	DDX_Control(pDX, 2593, m_StaGold);
	DDX_Control(pDX, 2603, m_StaEmoneyText);
	DDX_Control(pDX, 2594, m_StaEmoney);
	DDX_Control(pDX, 2600, m_StaCastleLevText);
	DDX_Control(pDX, 2591, m_StaCastleLev);
	DDX_Control(pDX, 2584, m_StaTypeText);
	DDX_Control(pDX, 2581, m_StaType);
	DDX_Control(pDX, 2598, m_StaNextLevText);
	DDX_Control(pDX, 2589, m_StaNextLev);
	DDX_Control(pDX, 2599, m_StaNextEffectText);
	DDX_Control(pDX, 2590, m_StaNextEffect);
	DDX_Control(pDX, 2586, m_StaEffectText);
	DDX_Control(pDX, 2583, m_StaEffect);
	DDX_Control(pDX, 2585, m_StaLevText);
	DDX_Control(pDX, 2582, m_StaLev);
	DDX_Control(pDX, 2588, m_StaUpgradable);
	DDX_Control(pDX, 2580, m_StaName);
	DDX_Control(pDX, 2579, m_ImgNext);
	DDX_Control(pDX, 2578, m_ImgBuilding);
	DDX_Control(pDX, 2606, m_BtnUpgrade);
	DDX_Control(pDX, 1625, m_BtnGo);
	DDX_Control(pDX, 2608, m_BtnEnter);
}


BEGIN_MESSAGE_MAP(CDlgCastleBuildingInfo, CMyDialog)
	ON_BN_CLICKED(2608, OnBtnEnter)
	ON_BN_CLICKED(1625, OnBtnGo)
	ON_BN_CLICKED(2606, OnBtnUpgrade)
	ON_BN_CLICKED(2611, OnBtnUse)
END_MESSAGE_MAP()

void CDlgCastleBuildingInfo::Show(int x, int y)
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return ;
	if ( m_ImgBuilding.IsWindowEnabled () )
		m_ImgBuilding.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( m_ImgNext.IsWindowEnabled () )
		m_ImgNext.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( m_StaName.IsWindowEnabled () )
		m_StaName.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( m_StaType.IsWindowEnabled () )
		m_StaType.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( m_StaTypeText.IsWindowEnabled () )
		m_StaTypeText.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( m_StaLev.IsWindowEnabled () )
		m_StaLev.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( m_StaLevText.IsWindowEnabled () )
		m_StaLevText.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( m_StaEffect.IsWindowEnabled () )
		m_StaEffect.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( m_StaEffectText.IsWindowEnabled () )
		m_StaEffectText.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( m_StaEffectAdd.IsWindowEnabled () )
		m_StaEffectAdd.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( m_StaDetails.IsWindowEnabled () )
		m_StaDetails.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( m_StaUpgradable.IsWindowEnabled () )
		m_StaUpgradable.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( m_StaNextLev.IsWindowEnabled () )
		m_StaNextLev.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( m_StaNextLevText.IsWindowEnabled () )
		m_StaNextLevText.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( m_StaNextEffect.IsWindowEnabled () )
		m_StaNextEffect.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( m_StaNextEffectText.IsWindowEnabled () )
		m_StaNextEffectText.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( m_StaCastleLev.IsWindowEnabled () )
		m_StaCastleLev.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( m_StaCastleLevText.IsWindowEnabled () )
		m_StaCastleLevText.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( m_StaOthers.IsWindowEnabled () )
		m_StaOthers.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( m_StaOthersText.IsWindowEnabled () )
		m_StaOthersText.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( m_StaGold.IsWindowEnabled () )
		m_StaGold.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( m_StaGoldText.IsWindowEnabled () )
		m_StaGoldText.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( m_StaEmoney.IsWindowEnabled () )
		m_StaEmoney.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( m_StaNextEffectText.IsWindowEnabled () )
		m_StaNextEffectText.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( m_StaCastleLev.IsWindowEnabled () )
		m_StaCastleLev.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( m_StaCastleLevText.IsWindowEnabled () )
		m_StaCastleLevText.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( m_StaOthers.IsWindowEnabled () )
		m_StaOthers.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( m_StaOthersText.IsWindowEnabled () )
		m_StaOthersText.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( m_StaGold.IsWindowEnabled () )
		m_StaGold.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( m_StaGoldText.IsWindowEnabled () )
		m_StaGoldText.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( m_StaEmoney.IsWindowEnabled () )
		m_StaEmoney.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( m_StaEmoneyText.IsWindowEnabled () )
		m_StaEmoneyText.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( m_StaLogs.IsWindowEnabled () )
		m_StaLogs.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( m_StaLogsText.IsWindowEnabled () )
		m_StaLogsText.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( m_BtnGo.IsWindowEnabled () )
		m_BtnGo.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( m_BtnEnter.IsWindowEnabled () )
		m_BtnEnter.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( m_BtnUse.IsWindowEnabled () )
		m_BtnUse.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( m_BtnUpgrade.IsWindowEnabled () )
		m_BtnUpgrade.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( m_ImgLine.IsWindowEnabled () )
		m_ImgLine.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( m_LstBuilding.IsWindowEnabled () )
		m_LstBuilding.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	if ( m_SliList.IsWindowEnabled () )
		m_SliList.Show ( x + m_Pnt.x, y + m_Pnt.y ) ;
	CRect rect ;
	if ( m_idType != 0 )
	{
		IAni* pAni = CastleManagerQuery ()->LoadAni ( m_idType ) ;
		if ( pAni != NULL )
		{
			::GetWindowRect ( m_ImgBuilding.m_hWnd, rect ) ;
			ScreenToClient ( rect ) ;
			int nFrame = 0 ;
			if ( pAni->GetFrameAmount () > 1 )
				nFrame = ::TimeGet () / 100 % pAni->GetFrameAmount () ;
			if ( pAni->GetFrame ( nFrame ) )
				pAni->Show ( nFrame, m_Pnt.x + rect.left + x, m_Pnt.y + rect.top + y, 0, 0 ) ;
		}
	}
	if ( m_idNextType != 0 )
	{
		IAni* pAni = CastleManagerQuery ()->LoadAni ( m_idNextType ) ;
		if ( pAni != NULL )
		{
			::GetWindowRect ( m_ImgNext.m_hWnd, rect ) ;
			ScreenToClient ( rect ) ;
			int nFrame = 0 ;
			if ( pAni->GetFrameAmount () > 1 )
				nFrame = ::TimeGet () / 100 % pAni->GetFrameAmount () ;
			if ( pAni->GetFrame ( nFrame ) )
				pAni->Show ( nFrame, m_Pnt.x + rect.left + x, m_Pnt.y + rect.top + y, 0, 0 ) ;
		}
	}
	CRect rectEffect ;
	::GetWindowRect ( m_StaTypeText.m_hWnd, rectEffect ) ;
	ScreenToClient ( rectEffect ) ;
	int nWorldX, nWorldY ;
	g_objGameMap.Screen2World ( m_Pnt.x + rectEffect.left + x, m_Pnt.y + rectEffect.top + y, nWorldX, nWorldY ) ;
	int nBgX, nBgY ;
	g_objGameMap.World2Bg ( nWorldX, nWorldY, nBgX, nBgY ) ;
	m_objEffect.Process () ;
	m_objEffect.Show ( nBgX, nBgY, NULL ) ;
}

BOOL CDlgCastleBuildingInfo::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_dwColorName = strtol ( GameDataSetQuery()->GetStr ( 160867 ), NULL, 16 ) ;
	m_dwColorText = strtol ( GameDataSetQuery()->GetStr ( 160868 ), NULL, 16 ) ;
	m_dwColorKind = strtol ( GameDataSetQuery()->GetStr ( 160862 ), NULL, 16 ) ;
	m_dwColorAmount = strtol ( GameDataSetQuery()->GetStr ( 160863 ), NULL, 16 ) ;
	m_dwColorChild = strtol ( GameDataSetQuery()->GetStr ( 160864 ), NULL, 16 ) ;
	m_dwColorLevel = strtol ( GameDataSetQuery()->GetStr ( 160865 ), NULL, 16 ) ;

	m_ImgBuilding.Init ( rect.left, rect.top, NULL, 2, -1, "alc_mapk" ) ;
	m_ImgNext.Init ( rect.left, rect.top, NULL, 2, -1, "alc_mapk" ) ;
	m_StaName.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaName.SetFontColor ( m_dwColorName ) ;
	m_StaName.SetFontName ( 1 ) ;
	m_StaName.SetFontColor ( CASTLEBUILDINGINFO_COLOR_WHITE ) ;
	m_StaType.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaType.SetWindowText ( GameDataSetQuery()->GetStr ( 160793 ) ) ;
	m_StaType.SetFontColor ( m_dwColorText ) ;
	m_StaType.SetFontName ( 1 ) ;
	m_StaTypeText.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaTypeText.SetFontColor ( m_dwColorText ) ;
	m_StaTypeText.SetFontName ( 1 ) ;
	m_StaLev.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaLev.SetWindowText ( GameDataSetQuery()->GetStr ( 160794 ) ) ;
	m_StaLev.SetFontColor ( m_dwColorText ) ;
	m_StaLev.SetFontName ( 1 ) ;
	m_StaLevText.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaLevText.SetFontColor ( m_dwColorText ) ;
	m_StaLevText.SetFontName ( 1 ) ;
	m_StaEffect.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaEffect.SetWindowText ( GameDataSetQuery()->GetStr ( 160795 ) ) ;
	m_StaEffect.SetFontColor ( m_dwColorText ) ;
	m_StaEffect.SetFontName ( 1 ) ;
	m_StaEffectText.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaEffectText.SetFontColor ( m_dwColorText ) ;
	m_StaEffectText.SetFontName ( 1 ) ;
	m_StaEffectAdd.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaEffectAdd.SetFontColor ( m_dwColorText ) ;
	m_StaEffectAdd.SetFontName ( 1 ) ;
	m_StaDetails.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaDetails.SetWindowText ( GameDataSetQuery()->GetStr ( 160796 ) ) ;
	m_StaDetails.SetFontColor ( CASTLEBUILDINGINFO_COLOR_WHITE ) ;
	m_StaDetails.SetFontName ( 1 ) ;
	m_StaUpgradable.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaUpgradable.SetWindowText ( GameDataSetQuery()->GetStr ( 160797 ) ) ;
	m_StaUpgradable.SetFontColor ( m_dwColorText ) ;
	m_StaUpgradable.SetFontName ( 1 ) ;
	m_StaNextLev.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaNextLev.SetWindowText ( GameDataSetQuery()->GetStr ( 160798 ) ) ;
	m_StaNextLev.SetFontColor ( m_dwColorText ) ;
	m_StaNextLev.SetFontName ( 1 ) ;
	m_StaNextLevText.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaNextLevText.SetFontColor ( m_dwColorText ) ;
	m_StaNextLevText.SetFontName ( 1 ) ;
	m_StaNextEffect.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaNextEffect.SetWindowText ( GameDataSetQuery()->GetStr ( 160799 ) ) ;
	m_StaNextEffect.SetFontColor ( m_dwColorText ) ;
	m_StaNextEffect.SetFontName ( 1 ) ;
	m_StaNextEffectText.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaNextEffectText.SetFontColor ( m_dwColorText ) ;
	m_StaNextEffectText.SetFontName ( 1 ) ;
	m_StaCastleLev.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaCastleLev.SetWindowText ( GameDataSetQuery()->GetStr ( 160800 ) ) ;
	m_StaCastleLev.SetFontColor ( m_dwColorText ) ;
	m_StaCastleLev.SetFontName ( 1 ) ;
	m_StaCastleLevText.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaCastleLevText.SetFontColor ( m_dwColorText ) ;
	m_StaCastleLevText.SetFontName ( 1 ) ;
	m_StaOthers.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaOthers.SetWindowText ( GameDataSetQuery()->GetStr ( 160801 ) ) ;
	m_StaOthers.SetFontColor ( m_dwColorText ) ;
	m_StaOthers.SetFontName ( 1 ) ;
	m_StaOthersText.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaOthersText.SetFontColor ( m_dwColorText ) ;
	m_StaOthersText.SetFontName ( 1 ) ;
	m_StaGold.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaGold.SetWindowText ( GameDataSetQuery()->GetStr ( 160802 ) ) ;
	m_StaGold.SetFontColor ( m_dwColorText ) ;
	m_StaGold.SetFontName ( 1 ) ;
	m_StaGoldText.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaGoldText.SetFontColor ( m_dwColorText ) ;
	m_StaGoldText.SetFontName ( 1 ) ;
	m_StaEmoney.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaEmoney.SetWindowText ( GameDataSetQuery()->GetStr ( 160803 ) ) ;
	m_StaEmoney.SetFontColor ( m_dwColorText ) ;
	m_StaEmoney.SetFontName ( 1 ) ;
	m_StaEmoneyText.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaEmoneyText.SetFontColor ( m_dwColorText ) ;
	m_StaEmoneyText.SetFontName ( 1 ) ;
	m_StaStone.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaStone.SetWindowText ( GameDataSetQuery()->GetStr ( 160804 ) ) ;
	m_StaStone.SetFontColor ( m_dwColorText ) ;
	m_StaStone.SetFontName ( 1 ) ;
	m_StaStoneText.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaStoneText.SetFontColor ( m_dwColorText ) ;
	m_StaStoneText.SetFontName ( 1 ) ;
	m_StaLogs.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaLogs.SetWindowText ( GameDataSetQuery()->GetStr ( 160805 ) ) ;
	m_StaLogs.SetFontColor ( m_dwColorText ) ;
	m_StaLogs.SetFontName ( 1 ) ;
	m_StaLogsText.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaLogsText.SetFontColor ( m_dwColorText ) ;
	m_StaLogsText.SetFontName ( 1 ) ;
	m_StaRequire.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaRequire.SetWindowText ( GameDataSetQuery()->GetStr ( 160829 ) ) ;
	m_StaRequire.SetFontColor ( m_dwColorText ) ;
	m_StaRequire.SetFontName ( 1 ) ;
	m_ImgLine.Init ( rect.left, rect.top, "alc_division3", 2, -1, "NULL" ) ;
	m_BtnGo.Init ( rect.left, rect.top, "alc_but_qw", 0, 0, "NULL", 2 ) ;
	m_BtnUpgrade.Init ( rect.left, rect.top, "alc_but_sj", 0, 0, "NULL", 2 ) ;
	m_BtnEnter.Init ( rect.left, rect.top, "alc_but_jr", 0, 0, "NULL", 2 ) ;
	m_BtnUse.Init ( rect.left, rect.top, "alc_use", 0, 0, "NULL", 2 ) ;
	m_SliList.Init ( rect.left, rect.top, "PublicBtnDrag", 1, "NULL" ) ;
	m_LstBuilding.Init ( rect.left, rect.top, "alc_info2", 1, &m_SliList ) ;
	m_LstBuilding.SetOffset ( CPoint ( -5, -10 ) ) ;
	m_LstBuilding.SetParentCob ( this ) ;
	m_SliList.SetSliderValue ( 0, TRUE ) ;
	m_SliList.SetParentWnd ( &m_LstBuilding ) ;
	m_SliList.SetOffset ( -5, 0 ) ;
	m_SliList.SetThumbSize ( 0x10 ) ;
	ClearInfo () ;

	return TRUE;
}

void CDlgCastleBuildingInfo::ClearInfo()
{
	if ( !m_bCreated )
		return ;
	m_StaName.SetWindowText ( NULL ) ;
	m_StaTypeText.SetWindowText ( NULL ) ;
	m_StaLevText.SetWindowText ( NULL ) ;
	m_StaEffectText.SetWindowText ( NULL ) ;
	m_StaEffectAdd.SetWindowText ( NULL ) ;
	m_StaUpgradable.SetWindowText ( NULL ) ;
	m_StaNextLevText.SetWindowText ( NULL ) ;
	m_StaNextEffectText.SetWindowText ( NULL ) ;
	m_StaCastleLevText.SetWindowText ( NULL ) ;
	m_StaOthersText.SetWindowText ( NULL ) ;
	m_StaGoldText.SetWindowText ( NULL ) ;
	m_StaEmoneyText.SetWindowText ( NULL ) ;
	m_StaStoneText.SetWindowText ( NULL ) ;
	m_StaLogsText.SetWindowText ( NULL ) ;
	m_LstBuilding.ClearItems () ;
	m_idNextType = 0 ;
	m_idType = 0 ;
	m_idObj = 0 ;
	EnableMode ( 0, false ) ;
	EnableMode ( 1, false ) ;
}

void CDlgCastleBuildingInfo::Refresh()
{
	ClearInfo () ;
	ShowList () ;
}

void CDlgCastleBuildingInfo::ShowList()
{
	BuildMap () ;
	EnableMode ( 0, true ) ;
	m_LstBuilding.RefreshList () ;
	if ( m_mapObj.size () == 0 )
	{
		EnableMode ( 1, true ) ;
		return ;
	}
	m_LstBuilding.ClearItems () ;
	for ( MAP_CASTLEBUILDING::iterator it = m_mapObj.begin (); it != m_mapObj.end (); it++ )
	{
		VECTOR_CASTLEOBJ* pSet = &( it->second ) ;
		int nItem = 0 ;
		if ( ( *pSet->begin () )->pszStr1 != NULL )
			nItem = m_LstBuilding.AddItem ( ( *pSet->begin () )->pszStr1, m_dwColorKind, "alc_but_+-", NULL, 1, 0 ) ;
		char szText[256] ;
		memset ( szText, 0L, sizeof ( szText ) ) ;
		sprintf ( szText, GameDataSetQuery()->GetStr ( 160808 ), pSet->size () ) ;
		m_LstBuilding.AddItemText ( nItem, szText, m_dwColorAmount, 0 ) ;
		int j = 0 ;
		for ( VECTOR_CASTLEOBJ::iterator iter = pSet->begin (); iter != pSet->end (); iter++, j++ )
		{
			int nResult ;
			int nChild ;
			if ( CastleManagerQuery ()->TestUpgrade ( ( *iter )->id, &nResult ) )
				nChild = m_LstBuilding.AddChild ( nItem, ( *iter )->pszStr2, m_dwColorChild, "alc_jiantou", NULL, 0 ) ;
			else
				nChild = m_LstBuilding.AddChild ( nItem, ( *iter )->pszStr2, m_dwColorChild, NULL, NULL, 0 ) ;
			m_LstBuilding.SetItemData ( nItem, nChild, ( DWORD )( *pSet )[j] ) ;
			sprintf ( szText, GameDataSetQuery()->GetStr ( 160809 ), ( *iter )->ucData29 ) ;
			m_LstBuilding.AddChildText ( nItem, nChild, szText, m_dwColorLevel, 0 ) ;
		}
	}
	m_LstBuilding.RefreshList () ;
	if ( m_bKeepSel )
		m_nSel = FindLine ( m_idKeepObj ) ;
	::SendMessage ( m_LstBuilding.m_hWnd, LB_SETCURSEL, m_nSel, 0 ) ;
	SelectItem ( NULL ) ;
}

void CDlgCastleBuildingInfo::SelectItem(CastleObj* pObj)
{
	if ( pObj == NULL )
	{
		int nItem = 0 ;
		int nChild = 0 ;
		m_LstBuilding.GetLineItem ( m_nSel, &nItem, &nChild ) ;
		pObj = ( CastleObj* )m_LstBuilding.GetItemData ( nItem, nChild ) ;
		if ( pObj == NULL )
			return ;
	}
	m_idNextType = 0 ;
	m_idType = 0 ;
	EnableMode ( 1, true ) ;
	m_idObj = pObj->id ;
	m_idType = pObj->idType ;
	char szText[256] ;
	memset ( szText, 0L, sizeof ( szText ) ) ;
	m_StaName.SetWindowText ( pObj->pszStr0 ) ;
	if ( pObj->pszStr1 != NULL )
		m_StaTypeText.SetWindowText ( pObj->pszStr1 ) ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( 160816 ), pObj->ucData29 ) ;
	m_StaLevText.SetWindowText ( szText ) ;
	if ( pObj->pszStr3 != NULL )
	{
		strcpy ( szText, pObj->pszStr3 ) ;
		m_StaEffectText.SetWindowText ( szText ) ;
	}
	sprintf ( szText, GameDataSetQuery()->GetStr ( 160923 ), pObj->dwData24 ) ;
	m_StaEffectAdd.SetWindowText ( szText ) ;
	m_BtnEnter.EnableWindow ( ( pObj->ucData28 & 1 ) && CastleManagerQuery ()->IsState0 () ) ;
	m_BtnUse.EnableWindow ( pObj->ucData2A != 0 && CastleManagerQuery ()->IsState0 () ) ;
	CastleObj objNext ;
	if ( !CastleManagerQuery ()->GetNextLevelObj ( pObj->idType, &objNext ) )
	{
		m_StaUpgradable.SetWindowText ( GameDataSetQuery()->GetStr ( 160931 ) ) ;
		m_StaUpgradable.SetFontColor ( CASTLEBUILDINGINFO_COLOR_GREEN ) ;
		EnableMode ( 1, false ) ;
		m_StaNextLev.EnableWindow ( false ) ;
		m_StaNextEffect.EnableWindow ( false ) ;
		m_StaCastleLev.EnableWindow ( false ) ;
		m_StaOthers.EnableWindow ( false ) ;
		m_StaGold.EnableWindow ( false ) ;
		m_StaEmoney.EnableWindow ( false ) ;
		m_StaStone.EnableWindow ( false ) ;
		m_StaLogs.EnableWindow ( false ) ;
		m_BtnGo.EnableWindow ( true ) ;
		return ;
	}
	m_idNextType = objNext.idType ;
	m_StaUpgradable.SetWindowText ( GameDataSetQuery()->GetStr ( 160797 ) ) ;
	m_StaUpgradable.SetFontColor ( CASTLEBUILDINGINFO_COLOR_GREEN ) ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( 160816 ), objNext.ucData29 ) ;
	m_StaNextLevText.SetWindowText ( szText ) ;
	if ( objNext.pszStr3 != NULL )
	{
		sprintf ( szText, GameDataSetQuery()->GetStr ( 160823 ), objNext.pszStr3, objNext.dwData24 ) ;
		m_StaNextEffectText.SetWindowText ( szText ) ;
	}
	sprintf ( szText, GameDataSetQuery()->GetStr ( 160810 ), objNext.ucData2B ) ;
	m_StaCastleLevText.SetWindowText ( szText ) ;
	if ( CastleManagerQuery ()->GetCastleData ( 3 ) < objNext.ucData2B )
		m_StaCastleLevText.SetFontColor ( CASTLEBUILDINGINFO_COLOR_RED ) ;
	else
		m_StaCastleLevText.SetFontColor ( m_dwColorText ) ;
	CastleObj objOther ;
	if ( CastleManagerQuery ()->GetObjInfo ( pObj->dwData3C, &objOther ) )
	{
		sprintf ( szText, GameDataSetQuery()->GetStr ( 160824 ), objOther.pszStr2, objOther.ucData29 ) ;
		m_StaOthersText.SetWindowText ( szText ) ;
		if ( CastleManagerQuery ()->GetObjByLevel ( objOther.idType, objOther.ucData29 ) == NULL )
			m_StaOthersText.SetFontColor ( CASTLEBUILDINGINFO_COLOR_RED ) ;
		else
			m_StaOthersText.SetFontColor ( m_dwColorText ) ;
	}
	else
		m_StaOthersText.SetWindowText ( GameDataSetQuery()->GetStr ( 10075 ) ) ;
	_i64toa ( objNext.dwData30, szText, 10 ) ;
	InsertComma ( szText ) ;
	m_StaGoldText.SetWindowText ( szText ) ;
	if ( g_objHero.GetMoney () < objNext.dwData30 )
		m_StaGoldText.SetFontColor ( CASTLEBUILDINGINFO_COLOR_RED ) ;
	else
		m_StaGoldText.SetFontColor ( m_dwColorText ) ;
	_itoa ( objNext.dwData34, szText, 10 ) ;
	InsertComma ( szText ) ;
	m_StaEmoneyText.SetWindowText ( szText ) ;
	if ( !g_objHero.TestEmoney ( objNext.dwData34, true ) )
		m_StaEmoneyText.SetFontColor ( CASTLEBUILDINGINFO_COLOR_RED ) ;
	else
		m_StaEmoneyText.SetFontColor ( m_dwColorText ) ;
	_itoa ( objNext.dwData38, szText, 10 ) ;
	InsertComma ( szText ) ;
	m_StaLogsText.SetWindowText ( szText ) ;
	if ( ( DWORD )g_objHero.m_dataData664C.GetValue () < objNext.dwData38 )
		m_StaLogsText.SetFontColor ( CASTLEBUILDINGINFO_COLOR_RED ) ;
	else
		m_StaLogsText.SetFontColor ( m_dwColorText ) ;
	int nResult ;
	if ( !CastleManagerQuery ()->TestUpgrade ( pObj->id, &nResult ) )
	{
		m_StaUpgradable.SetWindowText ( GameDataSetQuery()->GetStr ( 160822 ) ) ;
		m_StaUpgradable.SetFontColor ( CASTLEBUILDINGINFO_COLOR_RED ) ;
		m_BtnUpgrade.EnableWindow ( false ) ;
	}
}

void CDlgCastleBuildingInfo::ClearMap()
{
	for ( MAP_CASTLEBUILDING::iterator it = m_mapObj.begin (); it != m_mapObj.end (); it++ )
		it->second.clear () ;
	m_mapObj.clear () ;
}

void CDlgCastleBuildingInfo::BuildMap()
{
	ClearMap () ;
	int nAmount = ( WORD )CastleManagerQuery ()->GetObjAmount () ;
	for ( int i = 0; i < nAmount; i++ )
	{
		CastleObj* pObj = CastleManagerQuery ()->GetObjByIndex ( i ) ;
		if ( pObj == NULL )
			continue ;
		MAP_CASTLEBUILDING::iterator it = m_mapObj.find ( std::string ( pObj->pszStr1 ) ) ;
		if ( it != m_mapObj.end () )
		{
			it->second.push_back ( pObj ) ;
		}
		else
		{
			VECTOR_CASTLEOBJ setObj ;
			setObj.push_back ( pObj ) ;
			std::string strKind = pObj->pszStr1 ;
			m_mapObj.insert ( MAP_CASTLEBUILDING::value_type ( strKind, setObj ) ) ;
		}
	}
}

void CDlgCastleBuildingInfo::OnBtnEnter()
{
	if ( !CastleManagerQuery ()->IsState0 () )
		return ;
	CastleObj* pObj = CastleManagerQuery ()->GetObj ( m_idObj ) ;
	if ( pObj == NULL || !( pObj->ucData28 & 1 ) )
		return ;
	CastleManagerQuery ()->SendCmd41 ( pObj->idType, pObj->dwData20 ) ;
}

void CDlgCastleBuildingInfo::OnBtnGo()
{
	if ( CastleManagerQuery ()->IsState0 () || CastleManagerQuery ()->IsState1 () )
	{
		CastleObj* pObj = CastleManagerQuery ()->GetObj ( m_idObj ) ;
		if ( pObj == NULL )
			return ;
		if ( !CastleManagerQuery ()->GoTo ( pObj->pszStr0, *( CMyPos* )&pObj->nPosX ) )
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 160872 ), 0x7D5, CASTLEBUILDINGINFO_COLOR_RED, 0, false, false ) ;
	}
}

void CDlgCastleBuildingInfo::OnBtnUpgrade()
{
	if ( !CastleManagerQuery ()->IsState0 () )
		return ;
	CastleObj* pObj = CastleManagerQuery ()->GetObj ( m_idObj ) ;
	if ( pObj == NULL )
		return ;
	if ( CastleManagerQuery ()->GoTo ( pObj->pszStr0, *( CMyPos* )&pObj->nPosX ) )
		CastleManagerQuery ()->AddPair ( 4, pObj->id ) ;
	else
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 160872 ), 0x7D5, CASTLEBUILDINGINFO_COLOR_RED, 0, false, false ) ;
}

LRESULT CDlgCastleBuildingInfo::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == CB_GETITEMDATA )
	{
		m_bKeepSel = false ;
		m_nSel = lParam ;
		if ( lParam != -1 )
		{
			int nItem = 0 ;
			int nChild = 0 ;
			m_LstBuilding.GetLineItem ( lParam, &nItem, &nChild ) ;
			DWORD dwData = m_LstBuilding.GetItemData ( nItem, nChild ) ;
			if ( dwData )
				SelectItem ( ( CastleObj* )dwData ) ;
		}
	}
	else if ( message == WM_ENABLE )
	{
		m_bKeepSel = false ;
	}
	return CMyDialog::WindowProc ( message, wParam, lParam ) ;
}

void CDlgCastleBuildingInfo::EnableMode(int nMode, bool bEnable)
{
	if ( nMode == 0 )
	{
		m_ImgBuilding.RemoveImage () ;
		m_SliList.EnableWindow ( bEnable ) ;
		m_LstBuilding.EnableWindow ( bEnable ) ;
		m_ImgBuilding.EnableWindow ( bEnable ) ;
		m_StaName.EnableWindow ( bEnable ) ;
		m_StaTypeText.EnableWindow ( bEnable ) ;
		m_StaLevText.EnableWindow ( bEnable ) ;
		m_StaEffectText.EnableWindow ( bEnable ) ;
		m_StaDetails.EnableWindow ( bEnable ) ;
		m_StaUpgradable.EnableWindow ( bEnable ) ;
	}
	else if ( nMode == 1 )
	{
		m_ImgNext.RemoveImage () ;
		m_ImgNext.EnableWindow ( bEnable ) ;
		m_StaNextLevText.EnableWindow ( bEnable ) ;
		m_StaNextEffectText.EnableWindow ( bEnable ) ;
		m_StaCastleLevText.EnableWindow ( bEnable ) ;
		m_StaOthersText.EnableWindow ( bEnable ) ;
		m_StaEmoneyText.EnableWindow ( bEnable ) ;
		m_StaGoldText.EnableWindow ( bEnable ) ;
		m_StaStoneText.EnableWindow ( bEnable ) ;
		m_StaLogsText.EnableWindow ( bEnable ) ;
		m_BtnGo.EnableWindow ( bEnable ) ;
		m_BtnUpgrade.EnableWindow ( bEnable ) ;
		if ( bEnable && CastleManagerQuery ()->IsState1 () )
			m_BtnUpgrade.EnableWindow ( false ) ;
		m_StaNextLev.EnableWindow ( bEnable ) ;
		m_StaNextEffect.EnableWindow ( bEnable ) ;
		m_StaCastleLev.EnableWindow ( bEnable ) ;
		m_StaOthers.EnableWindow ( bEnable ) ;
		m_StaGold.EnableWindow ( bEnable ) ;
		m_StaEmoney.EnableWindow ( bEnable ) ;
		m_StaStone.EnableWindow ( bEnable ) ;
		m_StaLogs.EnableWindow ( bEnable ) ;
	}
}

void CDlgCastleBuildingInfo::SelectObj(OBJID idObj)
{
	m_bKeepSel = true ;
	m_idKeepObj = idObj ;
	Refresh () ;
}

bool CDlgCastleBuildingInfo::TestObj(OBJID idObj)
{
	if ( CastleManagerQuery ()->IsState0 () || CastleManagerQuery ()->IsState1 () )
	{
		if ( CastleManagerQuery ()->GetObj ( idObj ) != NULL )
			return true ;
	}
	return false ;
}

int CDlgCastleBuildingInfo::FindLine(OBJID idObj)
{
	int nLine = 0 ;
	for ( MAP_CASTLEBUILDING::iterator it = m_mapObj.begin (); it != m_mapObj.end (); it++ )
	{
		nLine++ ;
		for ( VECTOR_CASTLEOBJ::iterator iter = it->second.begin (); iter != it->second.end (); iter++ )
		{
			CastleObj* pObj = *iter ;
			if ( pObj != NULL && idObj == pObj->id )
				return nLine ;
			nLine++ ;
		}
	}
	return nLine ;
}

void CDlgCastleBuildingInfo::OnBtnUse()
{
	CastleObj* pObj = CastleManagerQuery ()->GetObj ( m_idObj ) ;
	if ( pObj == NULL || pObj->ucData2A == 0 )
		return ;
	CMyPos posObj = { pObj->nPosX, pObj->nPosY } ;
	CMyPos posHero ;
	g_objHero.GetPos ( posHero.x, posHero.y ) ;
	if ( g_objGameMap.Outof9Block ( posObj, posHero ) )
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 145910 ), 0x7D5, CASTLEBUILDINGINFO_COLOR_RED, 0, false, false ) ;
	else
		CastleManagerQuery ()->SendCmd42 ( pObj->idType ) ;
	CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->EnableWindow ( false ) ;
}

void CDlgCastleBuildingInfo::AddEffect(const char* pszEffect)
{
	if ( pszEffect != NULL && strlen ( pszEffect ) != 0 )
		m_objEffect.Add ( pszEffect, false, 0, 0, false ) ;
}
