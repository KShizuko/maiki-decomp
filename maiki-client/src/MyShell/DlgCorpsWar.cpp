#include "stdafx.h"
#include "myshell.h"
#include "DlgCorpsWar.h"

#include "Hero.h"
#include "CorpsWar.h"
#include "MyGameDataImp.h"
#include "3DGameMap.h"
#include "Shop.h"
#include "MyShellDlg.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	CORPSWAR_PAGE_LINES	= 5 ;

CDlgCorpsWar::CDlgCorpsWar(CWnd* pParent )
	: CMyDialog(CDlgCorpsWar::IDD, pParent)
{
	m_pChkTab[CORPSWAR_TAB_GUIDE] = &m_ChkGuide ;
	m_pChkTab[CORPSWAR_TAB_CHANNEL] = &m_ChkChannel ;
	m_pChkTab[CORPSWAR_TAB_PK] = &m_ChkPk ;
	m_pChkTab[CORPSWAR_TAB_CONTRIBUTE] = &m_ChkContribute ;
	m_pChkTab[CORPSWAR_TAB_ATTENDEE] = &m_ChkAttendee ;
	m_pChkTab[CORPSWAR_TAB_EXIT] = &m_ChkExit ;
	m_pStaDef[0] = &m_StaDef1 ;
	m_pStaDef[1] = &m_StaDef2 ;
	m_pStaDef[2] = &m_StaDef3 ;
	m_pStaDef[3] = &m_StaDef4 ;
	m_pStaAtk[0] = &m_StaAtk1 ;
	m_pStaAtk[1] = &m_StaAtk2 ;
	m_pStaAtk[2] = &m_StaAtk3 ;
	m_pStaAtk[3] = &m_StaAtk4 ;
	m_dwColorAtk = 0 ;
	m_dwColorDef = 0 ;
	m_dwColorText = 0 ;
	m_nMapX = 0 ;
	m_nMapY = 0 ;
	m_nMapWidth = 0 ;
	m_nMapHeight = 0 ;
	m_nPage = 0 ;
	m_pStaAtk[4] = &m_StaAtk5 ;
	m_nTab = CORPSWAR_TAB_CHANNEL ;
	m_pStaDef[4] = &m_StaDef5 ;
}


void CDlgCorpsWar::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2609, m_SliGuide);
	DDX_Control(pDX, 3068, m_LstGuide);
	DDX_Control(pDX, 1093, m_EditChannel);
	DDX_Control(pDX, 2608, m_SliChannel);
	DDX_Control(pDX, 1477, m_BtnChannelUp);
	DDX_Control(pDX, 1478, m_BtnChannelDown);
	DDX_Control(pDX, 3069, m_BtnNextTime);
	DDX_Control(pDX, 3067, m_StaResult);
	DDX_Control(pDX, 3060, m_StaDefTitle);
	DDX_Control(pDX, 3065, m_StaDef5);
	DDX_Control(pDX, 3064, m_StaDef4);
	DDX_Control(pDX, 3063, m_StaDef3);
	DDX_Control(pDX, 3062, m_StaDef2);
	DDX_Control(pDX, 3061, m_StaDef1);
	DDX_Control(pDX, 3052, m_StaDefender);
	DDX_Control(pDX, 3047, m_StaAttendee);
	DDX_Control(pDX, 3053, m_StaAtkTitle);
	DDX_Control(pDX, 3059, m_StaAtk5);
	DDX_Control(pDX, 3057, m_StaAtk4);
	DDX_Control(pDX, 3056, m_StaAtk3);
	DDX_Control(pDX, 3055, m_StaAtk2);
	DDX_Control(pDX, 3054, m_StaAtk1);
	DDX_Control(pDX, 3051, m_StaInvader);
	DDX_Control(pDX, 3066, m_BtnPageUp);
	DDX_Control(pDX, 3058, m_BtnPageDown);
	DDX_Control(pDX, 2607, m_SliRank);
	DDX_Control(pDX, 3046, m_StaListTitle);
	DDX_Control(pDX, 3044, m_LstRank);
	DDX_Control(pDX, 1186, m_ChkExit);
	DDX_Control(pDX, 3045, m_ChkGuide);
	DDX_Control(pDX, 1182, m_ChkChannel);
	DDX_Control(pDX, 1184, m_ChkContribute);
	DDX_Control(pDX, 1183, m_ChkPk);
	DDX_Control(pDX, 1185, m_ChkAttendee);
	DDX_Control(pDX, 1180, m_BtnClose);
	DDX_Control(pDX, 3050, m_StaShieldInfo);
	DDX_Control(pDX, 3048, m_StaPoleInfo);
	DDX_Control(pDX, 2229, m_StaKillUnit);
	DDX_Control(pDX, 3049, m_StaPotency);
	DDX_Control(pDX, 3029, m_StaCountDown);
	DDX_Control(pDX, 3031, m_StaLand);
	DDX_Control(pDX, 3030, m_StaLandLabel);
	DDX_Control(pDX, 3035, m_StaLeader);
	DDX_Control(pDX, 3034, m_StaLeaderLabel);
	DDX_Control(pDX, 3033, m_StaPole);
	DDX_Control(pDX, 3032, m_StaPoleLabel);
	DDX_Control(pDX, 3043, m_StaMinor);
	DDX_Control(pDX, 3042, m_StaMain);
	DDX_Control(pDX, 2226, m_StaKill);
	DDX_Control(pDX, 2225, m_StaKillLabel);
	DDX_Control(pDX, 2228, m_StaGold);
	DDX_Control(pDX, 2227, m_StaGoldLabel);
	DDX_Control(pDX, 3041, m_StaPerson);
	DDX_Control(pDX, 3039, m_StaDefLabel);
	DDX_Control(pDX, 3037, m_StaAtkLabel);
	DDX_Control(pDX, 3040, m_StaDefAmount);
	DDX_Control(pDX, 3038, m_StaAtkAmount);
	DDX_Control(pDX, 3036, m_StaAttendeeLabel);
	DDX_Control(pDX, 1524, m_PrgShield);
	DDX_Control(pDX, 1523, m_PrgPole);
}


BEGIN_MESSAGE_MAP(CDlgCorpsWar, CMyDialog)
	ON_BN_CLICKED(1185, OnChkAttendee)
	ON_BN_CLICKED(1183, OnChkPk)
	ON_BN_CLICKED(1184, OnChkContribute)
	ON_BN_CLICKED(1182, OnChkChannel)
	ON_BN_CLICKED(3045, OnChkGuide)
	ON_BN_CLICKED(1186, OnChkExit)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(3058, OnBtnPageDown)
	ON_BN_CLICKED(3066, OnBtnPageUp)
END_MESSAGE_MAP()

BOOL CDlgCorpsWar::Show()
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

	m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaLandLabel.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaLand.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaPoleLabel.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaPole.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaLeaderLabel.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaLeader.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaPotency.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaKillLabel.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaKill.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaKillUnit.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaGoldLabel.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaGold.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaAttendeeLabel.IsWindowEnabled () )
		m_StaAttendeeLabel.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaAtkLabel.IsWindowEnabled () )
		m_StaAtkLabel.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaAtkAmount.IsWindowEnabled () )
		m_StaAtkAmount.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaDefLabel.IsWindowEnabled () )
		m_StaDefLabel.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaDefAmount.IsWindowEnabled () )
		m_StaDefAmount.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaPerson.IsWindowEnabled () )
		m_StaPerson.Show ( m_Pnt.x, m_Pnt.y ) ;

	if ( CorpsWarQuery ()->GetState () == 0 )
	{
		DWORD dwCountDown = CorpsWarQuery ()->GetCountDown () ;
		if ( dwCountDown )
		{
			char szMsg[256] = "" ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160999 ), dwCountDown / 3600, dwCountDown % 3600 / 60, dwCountDown % 3600 % 60 ) ;
			m_StaCountDown.SetWindowText ( szMsg ) ;
		}
	}
	else if ( CorpsWarQuery ()->GetState () == 1 )
	{
		m_StaCountDown.SetWindowText ( GameDataSetQuery()->GetStr ( 161004 ) ) ;
	}
	m_StaCountDown.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaResult.IsWindowEnabled () )
		m_StaResult.Show ( m_Pnt.x, m_Pnt.y ) ;

	CMyPos posMap ;
	posMap.x = m_Pnt.x + m_nMapX ;
	posMap.y = m_Pnt.y + m_nMapY ;
	CMySize sizeMap ;
	sizeMap.iWidth = m_nMapWidth ;
	sizeMap.iHeight = m_nMapHeight ;
	g_objGameMap.m_objRadar.ShowBigMap ( posMap, g_objGameMap.GetIDDoc (), sizeMap ) ;

	if ( m_StaListTitle.IsWindowEnabled () )
		m_StaListTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_LstRank.IsWindowEnabled () )
		m_LstRank.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_ChkGuide.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_ChkChannel.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_ChkPk.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_ChkContribute.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_ChkAttendee.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_ChkExit.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_SliGuide.IsWindowEnabled () )
		m_SliGuide.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_LstGuide.IsWindowEnabled () )
		m_LstGuide.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaAttendee.IsWindowEnabled () )
		m_StaAttendee.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaDefTitle.IsWindowEnabled () )
		m_StaDefTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaAtkTitle.IsWindowEnabled () )
		m_StaAtkTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnPageDown.IsWindowEnabled () )
		m_BtnPageDown.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnPageUp.IsWindowEnabled () )
		m_BtnPageUp.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaInvader.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaDefender.Show ( m_Pnt.x, m_Pnt.y ) ;
	int i;
	for ( i = 0; i < CORPSWAR_PAGE_LINES; i++ )
	{
		m_pStaAtk[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		m_pStaDef[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	if ( m_BtnNextTime.IsWindowEnabled () )
		m_BtnNextTime.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnNextTime.IsWindowEnabled () && m_BtnNextTime.IsMouseFocus () )
	{
		m_pNextTime = ServerTimeAfter ( 604800 ) ;
		char szMsg[256] = "" ;
		sprintf ( szMsg, GameDataSetQuery()->GetStr ( 161041 ), m_pNextTime->tm_year + 1900, m_pNextTime->tm_mon + 1, m_pNextTime->tm_mday ) ;
		CRect rect ;
		::GetWindowRect ( m_BtnNextTime.m_hWnd, rect ) ;
		CDlgCorpsWar::ScreenToClient ( rect ) ;
		ShowTipText ( szMsg, m_Pnt.x + rect.left, m_Pnt.y + rect.top, 20, 0xFFFFFF, 0 ) ;
	}
	m_EditChannel.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnChannelUp.IsWindowEnabled () )
		m_BtnChannelUp.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnChannelDown.IsWindowEnabled () )
		m_BtnChannelDown.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_SliChannel.IsWindowEnabled () )
		m_SliChannel.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_SliRank.IsWindowEnabled () )
		m_SliRank.Show ( m_Pnt.x, m_Pnt.y ) ;

	if ( CorpsWarQuery ()->GetPoleName () )
	{
		DWORD dwData = 0, dwMax = 0 ;
		CorpsWarQuery ()->GetDataE8 ( &dwData, &dwMax ) ;
		char szMsg[256] = "" ;
		m_PrgPole.ResetValue ( 0, dwMax ) ;
		m_PrgPole.Show ( m_Pnt.x, m_Pnt.y, dwData, dwData, 255, false ) ;
		sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160966 ), CorpsWarQuery ()->GetPoleName (), dwData, dwMax ) ;
		m_StaPoleInfo.SetWindowText ( szMsg ) ;

		DWORD dwShield = 0, dwShieldMax = 0 ;
		CorpsWarQuery ()->GetDataEC ( &dwShield, &dwShieldMax ) ;
		m_PrgShield.ResetValue ( 0, dwShieldMax ) ;
		m_PrgShield.Show ( m_Pnt.x, m_Pnt.y, dwShield, dwShield, 255, false ) ;
		sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160967 ), CorpsWarQuery ()->GetLandName (), dwShield, dwShieldMax ) ;
		m_StaShieldInfo.SetWindowText ( szMsg ) ;
		m_StaPoleInfo.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaShieldInfo.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaMain.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaMinor.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

BOOL CDlgCorpsWar::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_dwColorAtk = strtol ( GameDataSetQuery()->GetStr ( 160962 ), NULL, 16 ) ;
	if ( !m_dwColorAtk )
		m_dwColorAtk = 0xFE5968 ;
	m_dwColorDef = strtol ( GameDataSetQuery()->GetStr ( 160963 ), NULL, 16 ) ;
	if ( !m_dwColorDef )
		m_dwColorDef = 0x7D7DFE ;
	m_dwColorText = strtol ( GameDataSetQuery()->GetStr ( 160964 ), NULL, 16 ) ;
	if ( !m_dwColorText )
		m_dwColorText = 0xFFA304 ;
	m_nMapX = strtol ( GameDataSetQuery()->GetStr ( 160968 ), NULL, 10 ) ;
	if ( !m_nMapX )
		m_nMapX = 260 ;
	m_nMapY = strtol ( GameDataSetQuery()->GetStr ( 160969 ), NULL, 10 ) ;
	if ( !m_nMapY )
		m_nMapY = 160 ;
	m_nMapWidth = strtol ( GameDataSetQuery()->GetStr ( 161092 ), NULL, 10 ) ;
	if ( !m_nMapWidth )
		m_nMapWidth = 500 ;
	m_nMapHeight = strtol ( GameDataSetQuery()->GetStr ( 161093 ), NULL, 10 ) ;
	if ( !m_nMapHeight )
		m_nMapHeight = 290 ;

	m_BtnClose.Init ( rect.left, rect.top, "CorpsW_gb", 0, 0, "NULL", 0 ) ;
	m_StaLandLabel.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaLandLabel.SetWindowText ( GameDataSetQuery()->GetStr ( 160951 ) ) ;
	m_StaLand.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaLand.SetFontColor ( m_dwColorText ) ;
	m_StaPoleLabel.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaPoleLabel.SetWindowText ( GameDataSetQuery()->GetStr ( 160952 ) ) ;
	m_StaPole.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaPole.SetFontColor ( m_dwColorText ) ;
	m_StaLeaderLabel.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaLeaderLabel.SetWindowText ( GameDataSetQuery()->GetStr ( 160953 ) ) ;
	m_StaLeader.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaLeader.SetFontColor ( m_dwColorText ) ;
	m_StaPotency.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaKillLabel.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaKillLabel.SetWindowText ( GameDataSetQuery()->GetStr ( 160954 ) ) ;
	m_StaKill.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaKill.SetFontColor ( m_dwColorText ) ;
	m_StaKillUnit.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaKillUnit.SetWindowText ( GameDataSetQuery()->GetStr ( 160958 ) ) ;
	m_StaAttendeeLabel.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaAttendeeLabel.SetWindowText ( GameDataSetQuery()->GetStr ( 160955 ) ) ;
	m_StaAtkLabel.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaAtkLabel.SetWindowText ( GameDataSetQuery()->GetStr ( 160956 ) ) ;
	m_StaAtkAmount.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaAtkAmount.SetFontColor ( m_dwColorAtk ) ;
	m_StaDefLabel.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaDefLabel.SetWindowText ( GameDataSetQuery()->GetStr ( 160957 ) ) ;
	m_StaDefAmount.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaDefAmount.SetFontColor ( m_dwColorDef ) ;
	m_StaPerson.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaPerson.SetWindowText ( GameDataSetQuery()->GetStr ( 160958 ) ) ;
	m_PrgPole.Init ( rect.left, rect.top, "CorpsW_hx", 0, 100, 10 ) ;
	m_PrgShield.Init ( rect.left, rect.top, "CorpsW_lm", 0, 100, 10 ) ;
	m_StaPoleInfo.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaShieldInfo.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaMain.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaMain.SetWindowText ( GameDataSetQuery()->GetStr ( 160993 ) ) ;
	m_StaMain.SetFontColor ( m_dwColorAtk ) ;
	m_StaMinor.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaMinor.SetWindowText ( GameDataSetQuery()->GetStr ( 160994 ) ) ;
	m_StaMinor.SetFontColor ( m_dwColorDef ) ;
	m_StaCountDown.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaResult.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaGoldLabel.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaGoldLabel.SetWindowText ( GameDataSetQuery()->GetStr ( 160959 ) ) ;
	m_StaGold.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaGold.SetFontColor ( m_dwColorText ) ;
	m_BtnNextTime.Init ( rect.left, rect.top, "CorpsW_xcsj", 0, 0, "NULL", 0 ) ;
	m_StaListTitle.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_ChkGuide.Init ( rect.left, rect.top, "CorpsW_jtzgl", 2, "NULL" ) ;
	m_ChkGuide.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 160977 ), 0xFFFFFF ) ;
	m_ChkChannel.Init ( rect.left, rect.top, "CorpsW_zcpd", 2, "NULL" ) ;
	m_ChkChannel.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 160978 ), 0xFFFFFF ) ;
	m_ChkPk.Init ( rect.left, rect.top, "CorpsW_sdph", 2, "NULL" ) ;
	m_ChkPk.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 160981 ), 0xFFFFFF ) ;
	m_ChkContribute.Init ( rect.left, rect.top, "CorpsW_jtzjph", 2, "NULL" ) ;
	m_ChkContribute.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 160980 ), 0xFFFFFF ) ;
	m_ChkAttendee.Init ( rect.left, rect.top, "CorpsW_czjt", 2, "NULL" ) ;
	m_ChkAttendee.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 160979 ), 0xFFFFFF ) ;
	m_ChkExit.Init ( rect.left, rect.top, "CorpsW_tcjtz", 2, "NULL" ) ;

	m_SliGuide.Init ( rect.left, rect.top, "PublicBtnDrag", 1, "NULL" ) ;
	m_LstGuide.Init ( rect.left, rect.top, NULL, 2, 0, 1, &m_SliGuide, 1 ) ;
	m_LstGuide.SetListLine ( 1 ) ;
	m_LstGuide.SetParentCob ( this ) ;
	m_SliGuide.SetParentWnd ( &m_LstGuide ) ;
	m_SliGuide.SetOffset ( -5, 0 ) ;
	m_SliGuide.SetThumbSize ( 16 ) ;
	m_SliRank.Init ( rect.left, rect.top, "PublicBtnDrag", 1, "NULL" ) ;
	m_LstRank.Init ( rect.left, rect.top, NULL, 2, 0, 1, &m_SliRank, 1 ) ;
	m_LstRank.SetListLine ( 3 ) ;
	m_LstRank.SetParentCob ( this ) ;
	m_SliRank.SetParentWnd ( &m_LstRank ) ;
	m_SliRank.SetOffset ( -5, 0 ) ;
	m_SliRank.SetThumbSize ( 16 ) ;
	char szCol0[256] = "" ;
	char szCol1[256] = "" ;
	char szCol2[256] = "" ;
	strcpy ( szCol0, GameDataSetQuery()->GetStr ( 161062 ) ) ;
	strcpy ( szCol1, GameDataSetQuery()->GetStr ( 161063 ) ) ;
	strcpy ( szCol2, GameDataSetQuery()->GetStr ( 161064 ) ) ;
	m_LstRank.SetColumn ( atoi ( szCol0 ), atoi ( szCol1 ), atoi ( szCol2 ), 30 ) ;
	CMyDialog::AddKeyDlg ( this ) ;

	m_EditChannel.Init ( rect.left, rect.top, 1, NULL, 0, 0xFFFFFF ) ;
	DWORD dwColor = strtol ( GameDataSetQuery()->GetStr ( 161049 ), NULL, 16 ) ;
	if ( !dwColor )
		dwColor = 0xC69608 ;
	m_EditChannel.SetFontColor ( dwColor ) ;
	::SendMessage ( m_EditChannel.m_hWnd, EM_LIMITTEXT, 5120, 0 ) ;
	m_BtnChannelUp.Init ( &m_EditChannel, 0, rect.left, rect.top ) ;
	m_BtnChannelUp.Load ( "PublicBtnPageU" ) ;
	m_BtnChannelDown.Init ( &m_EditChannel, 1, rect.left, rect.top ) ;
	m_BtnChannelDown.Load ( "PublicBtnPageD" ) ;
	m_SliChannel.Init ( rect.left, rect.top, "PublicBtnDrag", 1, "NULL" ) ;
	m_SliChannel.SetParentWnd ( &m_EditChannel ) ;
	m_SliChannel.SetOffset ( -5, 0 ) ;
	m_SliChannel.SetThumbSize ( 16 ) ;
	m_EditChannel.SetScroll ( &m_BtnChannelUp, &m_BtnChannelDown, &m_SliChannel ) ;

	m_StaAttendee.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaAttendee.SetWindowText ( GameDataSetQuery()->GetStr ( 160970 ) ) ;
	m_StaInvader.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaInvader.SetFontColor ( m_dwColorAtk ) ;
	m_StaDefender.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaDefender.SetFontColor ( m_dwColorDef ) ;
	m_StaDefTitle.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaAtkTitle.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_BtnPageDown.Init ( rect.left, rect.top, "kni_but_y", 0, 0, "NULL", 2 ) ;
	m_BtnPageUp.Init ( rect.left, rect.top, "kni_but_z", 0, 0, "NULL", 2 ) ;
	int i;
	for ( i = 0; i < CORPSWAR_PAGE_LINES; i++ )
	{
		m_pStaDef[i]->Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
		m_pStaAtk[i]->Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	}
	m_strBg = "CorpsW_jtzBG" ;
	return TRUE;
}

void CDlgCorpsWar::ClearInfo()
{
	if ( !m_bCreated )
		return ;
	m_StaLand.SetWindowText ( NULL ) ;
	m_StaPole.SetWindowText ( NULL ) ;
	m_StaLeader.SetWindowText ( NULL ) ;
	m_StaPotency.SetWindowText ( NULL ) ;
	m_StaKill.SetWindowText ( NULL ) ;
	m_StaAtkAmount.SetWindowText ( NULL ) ;
	m_StaDefAmount.SetWindowText ( NULL ) ;
	m_StaPoleInfo.SetWindowText ( NULL ) ;
	m_StaShieldInfo.SetWindowText ( NULL ) ;
	m_StaCountDown.SetWindowText ( NULL ) ;
	m_StaResult.SetWindowText ( NULL ) ;
	m_StaGold.SetWindowText ( NULL ) ;
	m_BtnNextTime.EnableWindow ( false ) ;
}

void CDlgCorpsWar::Refresh()
{
	this->RefreshInfo () ;
	this->FillList () ;
}

void CDlgCorpsWar::RefreshInfo()
{
	this->ClearInfo () ;
	if ( CorpsWarQuery ()->GetState () == 0 )
	{
		m_StaAttendeeLabel.EnableWindow ( true ) ;
		m_StaAtkLabel.EnableWindow ( true ) ;
		m_StaAtkAmount.EnableWindow ( true ) ;
		m_StaDefLabel.EnableWindow ( true ) ;
		m_StaDefAmount.EnableWindow ( true ) ;
		m_StaPerson.EnableWindow ( true ) ;
		m_StaResult.EnableWindow ( false ) ;
	}
	else if ( CorpsWarQuery ()->GetState () == 1 )
	{
		m_StaAttendeeLabel.EnableWindow ( false ) ;
		m_StaAtkLabel.EnableWindow ( false ) ;
		m_StaAtkAmount.EnableWindow ( false ) ;
		m_StaDefLabel.EnableWindow ( false ) ;
		m_StaDefAmount.EnableWindow ( false ) ;
		m_StaPerson.EnableWindow ( false ) ;
		m_StaResult.EnableWindow ( true ) ;
	}
	m_StaLand.SetWindowText ( CorpsWarQuery ()->GetLandName () ) ;
	m_StaPole.SetWindowText ( CorpsWarQuery ()->GetPoleName () ) ;
	char szMsg[256] = "" ;
	if ( CorpsWarQuery ()->GetText154 () )
	{
		if ( strcmp ( CorpsWarQuery ()->GetText154 (), GameDataSetQuery()->GetStr ( 10840 ) ) == 0 )
		{
			m_StaPotency.EnableWindow ( false ) ;
		}
		else
		{
			m_StaPotency.EnableWindow ( true ) ;
			if ( CorpsWarQuery ()->GetData164 () == 0 )
				strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160992 ) ) ;
			else
				sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160965 ), CorpsWarQuery ()->GetData164 () ) ;
			m_StaPotency.SetWindowText ( szMsg ) ;
		}
		m_StaLeader.SetWindowText ( CorpsWarQuery ()->GetText154 () ) ;
	}
	sprintf ( szMsg, "%d", CorpsWarQuery ()->GetKill () ) ;
	m_StaKill.SetWindowText ( szMsg ) ;
	DWORD dwAtk = 0, dwDef = 0 ;
	CorpsWarQuery ()->GetData170 ( &dwAtk, &dwDef ) ;
	sprintf ( szMsg, "%d", dwAtk ) ;
	m_StaAtkAmount.SetWindowText ( szMsg ) ;
	sprintf ( szMsg, "%d", dwDef ) ;
	m_StaDefAmount.SetWindowText ( szMsg ) ;
	sprintf ( szMsg, "%d", CorpsWarQuery ()->GetGold16C () ) ;
	InsertComma ( szMsg ) ;
	m_StaGold.SetWindowText ( szMsg ) ;
	if ( CorpsWarQuery ()->GetState () == 1 )
	{
		if ( CorpsWarQuery ()->GetResult () == 1 )
			m_StaResult.SetWindowText ( GameDataSetQuery()->GetStr ( 161002 ) ) ;
		else
			m_StaResult.SetWindowText ( GameDataSetQuery()->GetStr ( 161003 ) ) ;
		m_BtnNextTime.EnableWindow ( true ) ;
	}
}

void CDlgCorpsWar::FillList()
{
	this->ClearPage () ;
	switch ( m_nTab )
	{
	case CORPSWAR_TAB_ATTENDEE:
		{
			DWORD dwAtk = 0, dwDef = 0 ;
			CorpsWarQuery ()->GetData170 ( &dwAtk, &dwDef ) ;
			char szMsg[256] = "" ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160971 ), dwAtk ) ;
			m_StaInvader.SetWindowText ( szMsg ) ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160972 ), dwDef ) ;
			m_StaDefender.SetWindowText ( szMsg ) ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160973 ), CorpsWarQuery ()->GetData198 () ) ;
			m_StaAtkTitle.SetWindowText ( szMsg ) ;
			if ( CorpsWarQuery ()->GetLandId () == 0 )
				sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160975 ), 0 ) ;
			else
				sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160975 ), CorpsWarQuery ()->GetName188Amount () ) ;
			m_StaDefTitle.SetWindowText ( szMsg ) ;
			int nAmount = CorpsWarQuery ()->GetName188Amount () ;
			int i;
			for ( i = 0; i < CORPSWAR_PAGE_LINES && i < nAmount; i++ )
			{
				const char* pszName = CorpsWarQuery ()->GetName188 ( i ) ;
				if ( pszName )
				{
					if ( CorpsWarQuery ()->GetLandId () == 0 )
						strcpy ( szMsg, pszName ) ;
					else
						sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160974 ), pszName ) ;
					m_pStaDef[i]->SetWindowText ( szMsg ) ;
				}
			}
			int nEnd = CorpsWarQuery ()->GetData198 () ;
			int nBegin = m_nPage * CORPSWAR_PAGE_LINES ;
			if ( nEnd - nBegin > CORPSWAR_PAGE_LINES )
				nEnd = nBegin + CORPSWAR_PAGE_LINES ;
			for ( i = nBegin; i < nEnd; i++ )
			{
				const char* pszName = CorpsWarQuery ()->GetName178 ( i ) ;
				if ( pszName )
				{
					sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160974 ), pszName ) ;
					m_pStaAtk[i % CORPSWAR_PAGE_LINES]->SetWindowText ( szMsg ) ;
				}
			}
			m_BtnPageDown.EnableWindow ( ( int )CorpsWarQuery ()->GetData198 () > ( m_nPage + 1 ) * CORPSWAR_PAGE_LINES ? 1 : 0 ) ;
			if ( m_nPage == 0 )
				m_BtnPageUp.EnableWindow ( false ) ;
			else
				m_BtnPageUp.EnableWindow ( true ) ;
		}
		break ;
	case CORPSWAR_TAB_CONTRIBUTE:
		{
			m_StaListTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 160983 ) ) ;
			char szLine[256] = "" ;
			sprintf ( szLine, "%-6s%-10s%12s",
				GameDataSetQuery()->GetStr ( 160984 ),
				GameDataSetQuery()->GetStr ( 160985 ),
				GameDataSetQuery()->GetStr ( 160986 ) ) ;
			int nIndex = ::SendMessage ( m_LstRank.m_hWnd, LB_ADDSTRING, 0, ( LPARAM )szLine ) ;
			m_LstRank.SetListRealIndex ( nIndex, 7 ) ;
			char szNo[256] = "" ;
			char szName[256] = "" ;
			char szData[256] = "" ;
			if ( g_objHero.GetSydicateID () )
			{
				int nRank = 0 ;
				CORPSWAR_RANK* pRank = CorpsWarQuery ()->GetHeroSynRank ( &nRank ) ;
				if ( pRank )
				{
					sprintf ( szNo, GameDataSetQuery()->GetStr ( 160987 ), nRank + 1 ) ;
					strncpy ( szName, pRank->strName.c_str (), strlen ( pRank->strName.c_str () ) ) ;
					szName[strlen ( pRank->strName.c_str () )] = 0 ;
					sprintf ( szData, "%u", pRank->dwData ) ;
					InsertComma ( szData ) ;
					sprintf ( szLine, "%-6s%-16s%14s", szNo, szName, szData ) ;
				}
				else
				{
					strncpy ( szName, g_objHero.GetSyndicate (), strlen ( g_objHero.GetSyndicate () ) ) ;
					szName[strlen ( g_objHero.GetSyndicate () )] = 0 ;
					sprintf ( szData, "%u", CorpsWarQuery ()->GetData1DC () ) ;
					InsertComma ( szData ) ;
					sprintf ( szLine, "%-7s%-16s%14s", GameDataSetQuery()->GetStr ( 161065 ), szName, szData ) ;
				}
				nIndex = ::SendMessage ( m_LstRank.m_hWnd, LB_ADDSTRING, 0, ( LPARAM )szLine ) ;
				m_LstRank.SetListRealIndex ( nIndex, 3 ) ;
			}
			int i;
			for ( i = 0; i < 3; i++ )
			{
				CORPSWAR_RANK* pRank = CorpsWarQuery ()->GetSynRank ( i ) ;
				if ( pRank && pRank->strName.size () > 0 )
				{
					sprintf ( szNo, GameDataSetQuery()->GetStr ( 160987 ), i + 1 ) ;
					strncpy ( szName, pRank->strName.c_str (), strlen ( pRank->strName.c_str () ) ) ;
					szName[strlen ( pRank->strName.c_str () )] = 0 ;
					sprintf ( szData, "%u", pRank->dwData ) ;
					InsertComma ( szData ) ;
					sprintf ( szLine, "%-6s%-16s%14s", szNo, szName, szData ) ;
					nIndex = ::SendMessage ( m_LstRank.m_hWnd, LB_ADDSTRING, 0, ( LPARAM )szLine ) ;
					m_LstRank.SetListRealIndex ( nIndex, 1 ) ;
				}
			}
		}
		break ;
	case CORPSWAR_TAB_PK:
		{
			m_StaListTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 160988 ) ) ;
			char szLine[256] = "" ;
			sprintf ( szLine, "%-6s%-10s%12s",
				GameDataSetQuery()->GetStr ( 160984 ),
				GameDataSetQuery()->GetStr ( 160989 ),
				GameDataSetQuery()->GetStr ( 160990 ) ) ;
			int nIndex = ::SendMessage ( m_LstRank.m_hWnd, LB_ADDSTRING, 0, ( LPARAM )szLine ) ;
			m_LstRank.SetListRealIndex ( nIndex, 7 ) ;
			char szNo[256] = "" ;
			char szKill[256] = "" ;
			int nRank = 0 ;
			CORPSWAR_RANK* pRank = CorpsWarQuery ()->GetHeroPlayerRank ( &nRank ) ;
			if ( pRank )
			{
				sprintf ( szNo, GameDataSetQuery()->GetStr ( 160987 ), nRank + 1 ) ;
				char szData[256] = "" ;
				sprintf ( szData, "%d", pRank->dwData ) ;
				InsertComma ( szData ) ;
				sprintf ( szKill, GameDataSetQuery()->GetStr ( 160998 ), szData ) ;
				sprintf ( szLine, "%-6s%-16s%14s", szNo, pRank->strName.c_str (), szKill ) ;
			}
			else
			{
				char szData[256] = "" ;
				sprintf ( szData, "%d", CorpsWarQuery ()->GetKill () ) ;
				InsertComma ( szData ) ;
				sprintf ( szKill, GameDataSetQuery()->GetStr ( 160998 ), szData ) ;
				sprintf ( szLine, "%-7s%-16s%14s", GameDataSetQuery()->GetStr ( 161065 ), g_objHero.GetName (), szKill ) ;
			}
			nIndex = ::SendMessage ( m_LstRank.m_hWnd, LB_ADDSTRING, 0, ( LPARAM )szLine ) ;
			m_LstRank.SetListRealIndex ( nIndex, 3 ) ;
			int i;
			for ( i = 0; i < 5; i++ )
			{
				pRank = CorpsWarQuery ()->GetPlayerRank ( i ) ;
				if ( pRank && pRank->strName.size () > 0 )
				{
					sprintf ( szNo, GameDataSetQuery()->GetStr ( 160987 ), i + 1 ) ;
					char szData[256] = "" ;
					sprintf ( szData, "%d", pRank->dwData ) ;
					InsertComma ( szData ) ;
					sprintf ( szKill, GameDataSetQuery()->GetStr ( 160998 ), szData ) ;
					sprintf ( szLine, "%-6s%-16s%14s", szNo, pRank->strName.c_str (), szKill ) ;
					nIndex = ::SendMessage ( m_LstRank.m_hWnd, LB_ADDSTRING, 0, ( LPARAM )szLine ) ;
					m_LstRank.SetListRealIndex ( nIndex, 1 ) ;
				}
			}
		}
		break ;
	case CORPSWAR_TAB_GUIDE:
		{
			int nAmount = MyGameDataImpQuery ()->GetSynWarTutorialAmount () ;
			int i;
			for ( i = 0; i < nAmount; i++ )
			{
				SYNWARTUTORIAL_INFO* pInfo = MyGameDataImpQuery ()->GetSynWarTutorialByIndex ( i ) ;
				if ( pInfo )
				{
					char szTitle[256] = "" ;
					sprintf ( szTitle, GameDataSetQuery()->GetStr ( 160991 ), pInfo->strTitle.c_str () ) ;
					int nIndex = ::SendMessage ( m_LstGuide.m_hWnd, LB_ADDSTRING, 0, ( LPARAM )szTitle ) ;
					m_LstGuide.SetListRealIndex ( nIndex, 7 ) ;
					UINT j;
					for ( j = 0; j < pInfo->setDesc.size (); j++ )
					{
						std::string strDesc = pInfo->setDesc[j] ;
						nIndex = ::SendMessage ( m_LstGuide.m_hWnd, LB_ADDSTRING, 0, ( LPARAM )strDesc.c_str () ) ;
						m_LstGuide.SetListRealIndex ( nIndex, 1 ) ;
					}
				}
			}
		}
		break ;
	case CORPSWAR_TAB_CHANNEL:
		{
			m_EditChannel.SetWindowText ( "" ) ;
			std::string strText ;
			DEQUE_CORPSWARSTRING* pSetTip = CorpsWarQuery ()->GetTipSet () ;
			DEQUE_CORPSWARSTRING::reverse_iterator it ;
			for ( it = pSetTip->rbegin (); it != pSetTip->rend (); it++ )
			{
				char szLine[256] = "" ;
				sprintf ( szLine, GameDataSetQuery()->GetStr ( 161046 ), ( *it ).c_str () ) ;
				CMyShellApp::StringChange ( szLine, 0 ) ;
				if ( strlen ( szLine ) + strText.size () < 0x400 )
					strText += szLine ;
			}
			m_EditChannel.SetWindowText ( strText.c_str () ) ;
		}
		break ;
	default:
		break ;
	}
}

void CDlgCorpsWar::ClearPage()
{
	if ( !m_bCreated )
		return ;
	m_StaListTitle.SetWindowText ( NULL ) ;
	m_StaInvader.SetWindowText ( NULL ) ;
	m_StaDefender.SetWindowText ( NULL ) ;
	int i;
	for ( i = 0; i < CORPSWAR_PAGE_LINES; i++ )
	{
		m_pStaAtk[i]->SetWindowText ( NULL ) ;
		m_pStaDef[i]->SetWindowText ( NULL ) ;
	}
	m_EditChannel.SetWindowText ( "" ) ;
	m_EditChannel.EnableWindow ( false ) ;
	m_BtnChannelUp.EnableWindow ( false ) ;
	m_BtnChannelDown.EnableWindow ( false ) ;
	m_SliChannel.EnableWindow ( false ) ;
	m_StaAttendee.EnableWindow ( false ) ;
	m_StaDefTitle.EnableWindow ( false ) ;
	m_StaAtkTitle.EnableWindow ( false ) ;
	m_StaListTitle.EnableWindow ( false ) ;
	m_LstRank.EnableWindow ( false ) ;
	m_SliRank.EnableWindow ( false ) ;
	m_LstGuide.EnableWindow ( false ) ;
	m_SliGuide.EnableWindow ( false ) ;
	m_BtnPageDown.EnableWindow ( false ) ;
	m_BtnPageUp.EnableWindow ( false ) ;
	switch ( m_nTab )
	{
	case CORPSWAR_TAB_GUIDE:
		::SendMessage ( m_LstGuide.m_hWnd, LB_RESETCONTENT, 0, 0 ) ;
		m_LstGuide.EnableWindow ( true ) ;
		m_SliGuide.EnableWindow ( true ) ;
		break ;
	case CORPSWAR_TAB_CHANNEL:
		m_BtnChannelUp.EnableWindow ( true ) ;
		m_BtnChannelDown.EnableWindow ( true ) ;
		m_SliChannel.EnableWindow ( true ) ;
		break ;
	case CORPSWAR_TAB_PK:
	case CORPSWAR_TAB_CONTRIBUTE:
		::SendMessage ( m_LstRank.m_hWnd, LB_RESETCONTENT, 0, 0 ) ;
		m_LstRank.EnableWindow ( true ) ;
		m_StaListTitle.EnableWindow ( true ) ;
		break ;
	case CORPSWAR_TAB_ATTENDEE:
		m_StaAttendee.EnableWindow ( true ) ;
		m_StaDefTitle.EnableWindow ( true ) ;
		m_StaAtkTitle.EnableWindow ( true ) ;
		break ;
	default:
		break ;
	}
	if ( CorpsWarQuery ()->GetState () == -1 )
	{
		m_ChkChannel.ChangeImage ( "CorpsW_zcpd_gray" ) ;
		m_ChkPk.ChangeImage ( "CorpsW_sdph_gray" ) ;
		m_ChkContribute.ChangeImage ( "CorpsW_jtzjph_gray" ) ;
		m_ChkAttendee.ChangeImage ( "CorpsW_czjt_gray" ) ;
	}
	else
	{
		m_ChkChannel.ChangeImage ( "CorpsW_zcpd" ) ;
		m_ChkPk.ChangeImage ( "CorpsW_sdph" ) ;
		m_ChkContribute.ChangeImage ( "CorpsW_jtzjph" ) ;
		m_ChkAttendee.ChangeImage ( "CorpsW_czjt" ) ;
	}
}

void CDlgCorpsWar::SetTab(int nTab)
{
	if ( nTab < 0 || nTab >= CORPSWAR_TAB_AMOUNT )
		return ;
	int i;
	for ( i = 0; i < CORPSWAR_TAB_AMOUNT; i++ )
		m_pChkTab[i]->SetCheckValue ( 0 ) ;
	m_pChkTab[nTab]->SetCheckValue ( 1 ) ;
	int nTabSet[CORPSWAR_TAB_AMOUNT] = { CORPSWAR_TAB_GUIDE, CORPSWAR_TAB_CHANNEL, CORPSWAR_TAB_PK, CORPSWAR_TAB_CONTRIBUTE,
		CORPSWAR_TAB_ATTENDEE, CORPSWAR_TAB_EXIT } ;
	m_nTab = nTabSet[nTab] ;
}

LRESULT CDlgCorpsWar::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE && wParam )
	{
		if ( CorpsWarQuery ()->GetState () == -1 )
		{
			this->SetTab ( CORPSWAR_TAB_GUIDE ) ;
			m_nTab = CORPSWAR_TAB_GUIDE ;
		}
		else
		{
			this->SetTab ( CORPSWAR_TAB_CHANNEL ) ;
			m_nTab = CORPSWAR_TAB_CHANNEL ;
		}
		m_nPage = 0 ;
		if ( CorpsWarQuery ()->GetState () == -1 )
			CorpsWarQuery ()->SendMsgNameC8 () ;
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

void CDlgCorpsWar::OnChkAttendee()
{
	if ( CorpsWarQuery ()->GetState () == -1 )
	{
		this->SetTab ( CORPSWAR_TAB_GUIDE ) ;
		return ;
	}
	if ( CorpsWarQuery ()->GetState () != 1 )
	{
		if ( CorpsWarQuery ()->GetLandId () == 0 )
		{
			CorpsWarQuery ()->ClearName188 () ;
			CorpsWarQuery ()->AddName188 ( GameDataSetQuery()->GetStr ( 10840 ) ) ;
		}
		else
		{
			CorpsWarQuery ()->QueryName188 () ;
		}
		CorpsWarQuery ()->QueryName178 ( 0 ) ;
	}
	this->SetTab ( CORPSWAR_TAB_ATTENDEE ) ;
	this->FillList () ;
}

void CDlgCorpsWar::OnChkPk()
{
	if ( CorpsWarQuery ()->GetState () == -1 )
	{
		this->SetTab ( CORPSWAR_TAB_GUIDE ) ;
		return ;
	}
	this->SetTab ( CORPSWAR_TAB_PK ) ;
	this->FillList () ;
}

void CDlgCorpsWar::OnChkContribute()
{
	if ( CorpsWarQuery ()->GetState () == -1 )
	{
		this->SetTab ( CORPSWAR_TAB_GUIDE ) ;
		return ;
	}
	CorpsWarQuery ()->SendAction0F () ;
	this->SetTab ( CORPSWAR_TAB_CONTRIBUTE ) ;
	this->FillList () ;
}

void CDlgCorpsWar::OnChkChannel()
{
	if ( CorpsWarQuery ()->GetState () == -1 )
	{
		this->SetTab ( CORPSWAR_TAB_GUIDE ) ;
		return ;
	}
	this->SetTab ( CORPSWAR_TAB_CHANNEL ) ;
	this->FillList () ;
}

void CDlgCorpsWar::OnChkGuide()
{
	this->SetTab ( CORPSWAR_TAB_GUIDE ) ;
	this->FillList () ;
}

void CDlgCorpsWar::OnChkExit()
{
	if ( g_objHero.IsDead () || g_objHero.IsGhost () )
		return ;
	this->SetTab ( CORPSWAR_TAB_EXIT ) ;
	::PostCmd ( CMD_NORMAL + 878, 0 ) ;
}

void CDlgCorpsWar::OnBtnClose()
{
	this->EnableWindow(false);
}

void CDlgCorpsWar::OnBtnPageDown()
{
	if ( ( int )CorpsWarQuery ()->GetData198 () > CorpsWarQuery ()->GetName178Amount () )
	{
		m_nPage++ ;
		CorpsWarQuery ()->QueryName178 ( m_nPage ) ;
	}
	else
	{
		m_nPage++ ;
		this->FillList () ;
	}
}

void CDlgCorpsWar::OnBtnPageUp()
{
	if ( m_nPage )
	{
		m_nPage-- ;
		this->FillList () ;
	}
}

void CDlgCorpsWar::AfterCreate()
{
	if ( g_pGameFont )
		m_EditChannel.SetFont ( g_pGameFont ) ;
}

BOOL CDlgCorpsWar::IsCaptureKey()
{
	if ( m_bShow && CWnd::GetFocus () == &m_EditChannel )
		return true ;
	return false ;
}
