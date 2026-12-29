#include "stdafx.h"
#include "MyShell.h"
#include "DlgTrade.h"
#include "gameplayerset.h"

#include "Hero.h"
#include "GameMsg.h"
#include "Shop.h"
#include "3DRoleData.h"
#include "GameDataSetProvisional.h"
#include "3DRoleDataEx.h"
#include "Nobility.h"
#include "Friend.h"
#include "ND_Bitmap.h"
#include "MyGameDataImp.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	TRD_TRADE_CLOSE		= 0x21 ;
const int	TRD_TRADE_UNSURE	= 0x23 ;
const int	TRD_ICON_DROP		= 0x13 ;
const int	TRD_DLG_ALL			= 0x3A ;
const BYTE	TRD_DLG_TRADENPC	= 0x17 ;
const BYTE	TRD_DLG_TRADEMPC	= 0x18 ;
const int	TRD_PAGE_AMOUNT		= 12 ;
const int	TRD_PAGE_MAX		= 4 ;
const int	TRD_ITEM_MAX		= 48 ;
const DWORD	TRD_AMOUNT_MAX		= 2000000000 ;
const int	TRD_PETAUTHEN		= 0x20D ;
const DWORD	TRD_BLINK_COLOR		= 0x80FF0000 ;
const int	TRD_CHECK_MAX		= 30 ;
const int	TRD_FRIEND_PARTNER	= 1 ;
const OBJID	TRD_EUDEMON_SORT	= 107 ;

static int	s_nTradeCheck		= 0 ;

class CMyShellDlg ;
extern CMyShellDlg* gpDlgShell ;
extern CFont*	g_pGameFont ;

static void TrdPlayLayoutSound(CWnd* pWnd, int nID, const char* pszKey)
{
	const char* pszSound = g_objFontScale.GetString ( pWnd, nID, pszKey ) ;
	if ( pszSound && pszSound[0] != 0 )
		RoleDataQuery()->PlaySound ( pszSound, 0, 0, 0, 0, 100 ) ;
}

static void TrdPlaySoundEvent(int nEvent)
{
	IRoleData* pRoleData = RoleDataQuery();
	IRoleData* pRoleData2 = RoleDataQuery();
	pRoleData2->PlaySound(pRoleData->GetSoundEvent(nEvent), 0, 0, 0, 0, 100);
}

CDlgTrade::CDlgTrade(CWnd* pParent )
	: CMyDialog(CDlgTrade::IDD, pParent)
{
	m_bMoneyAdd = false ;
	m_bEmoneyAdd = false ;
	m_nEdtAmount[0] = 0 ;
	m_nEdtAmount[1] = 0 ;
	m_nEdtChange[0] = 0 ;
	m_nEdtChange[1] = 0 ;
	m_bTradeOk = false ;
}


void CDlgTrade::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 3067, m_ImgNpcChaw);
	DDX_Control(pDX, 3068, m_ImgMpcChaw);
	DDX_Control(pDX, 1153, m_BtnPetAuthen);
	DDX_Control(pDX, 1152, m_BtnPartner);
	DDX_Control(pDX, 1458, m_StaPartner);
	DDX_Control(pDX, 1144, m_TradeBtnCancel);
	DDX_Control(pDX, 1151, m_EmoneyNpcOkChk);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 1906, m_TradeStaNpcLevel);
	DDX_Control(pDX, 1905, m_TradeStaNpcLev);
	DDX_Control(pDX, 1908, m_TradeStaMpcLevel);
	DDX_Control(pDX, 1907, m_TradeStaMpcLev);
	DDX_Control(pDX, 1143, m_TradeStaNpcEmoney);
	DDX_Control(pDX, 1909, m_ImgNpcEmoney);
	DDX_Control(pDX, 1910, m_ImgMpcEmoney);
	DDX_Control(pDX, 1095, m_TradeEdtMpcEmoney);
	DDX_Control(pDX, 1147, m_EmoneyMpcOkChk);
	DDX_Control(pDX, 1259, m_BtnHelp);
	DDX_Control(pDX, 1903, m_ImgNpcMoney);
	DDX_Control(pDX, 1904, m_ImgMpcMoney);
	DDX_Control(pDX, 1902, m_ImgMpcFace);
	DDX_Control(pDX, 1901, m_ImgNpcFace);
	DDX_Control(pDX, 1150, m_NpcAgreeChk);
	DDX_Control(pDX, 1148, m_TradeStaMpcName);
	DDX_Control(pDX, 1139, m_MpcAgreeChk);
	DDX_Control(pDX, 1149, m_MoneyNpcOkChk);
	DDX_Control(pDX, 1145, m_MoneyMpcOkChk);
	DDX_Control(pDX, 1258, m_TradeCloseB);
	DDX_Control(pDX, 1140, m_TradeGriNpc);
	DDX_Control(pDX, 1141, m_TradeGriMpc);
	DDX_Control(pDX, 1146, m_TradeStaNpcName);
	DDX_Control(pDX, 1142, m_TradeStaNpcMoney);
	DDX_Control(pDX, 1094, m_TradeEdtMpcMoney);
	DDX_Control(pDX, 2204, m_SliNpc);
	DDX_Control(pDX, 2207, m_SliMpc);
	DDX_Control(pDX, 2202, m_TradeBtnNpcU);
	DDX_Control(pDX, 2203, m_TradeBtnNpcD);
	DDX_Control(pDX, 2205, m_TradeBtnMpcU);
	DDX_Control(pDX, 2206, m_TradeBtnMpcD);
	DDX_Control(pDX, 2208, m_TradeStaNpcPage);
	DDX_Control(pDX, 2209, m_TradeStaMpcPage);
}


BEGIN_MESSAGE_MAP(CDlgTrade, CMyDialog)
	ON_BN_CLICKED(1153, OnBtnPetAuthen)
	ON_BN_CLICKED(1138, OnTradeBtnClose)
	ON_BN_CLICKED(1139, OnTradeBtnMpcagree)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(1258, OnTradeCloseb)
	ON_BN_CLICKED(1149, OnTradeBtnMoneynpcok)
	ON_BN_CLICKED(1145, OnTradeBtnMoneympcok)
	ON_WM_RBUTTONDOWN()
	ON_BN_CLICKED(1259, OnBtnHelp)
	ON_EN_CHANGE(1094, OnChangeTradeEdtMpcmoney)
	ON_EN_CHANGE(1095, OnChangeTradeEdtMpcemoney)
	ON_BN_CLICKED(1144, OnTradeCloseb)
	ON_BN_CLICKED(1147, OnTradeBtnEmoneympcok)
	ON_BN_CLICKED(1151, OnTradeBtnEmoneynpcok)
	ON_BN_CLICKED(2202, OnTradeBtnNpcU)
	ON_BN_CLICKED(2203, OnTradeBtnNpcD)
	ON_BN_CLICKED(2205, OnTradeBtnMpcU)
	ON_BN_CLICKED(2206, OnTradeBtnMpcD)
	ON_BN_CLICKED(1152, OnBtnPartner)
END_MESSAGE_MAP()

LRESULT CDlgTrade::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam == false )
		{
			this->ResetTrade () ;
			CDlgTrade::GetParent ()->PostMessage ( WM_MY_MESSAGE, TRD_TRADE_CLOSE ) ;
			CDlgTrade::OnTradeBtnClose () ;
		}
		else
		{
			TrdPlayLayoutSound ( this, CDlgTrade::IDD, "SoundOpen" ) ;
			m_nEdtAmount[0] = 0 ;
			m_nEdtAmount[1] = 0 ;
			m_nEdtChange[0] = 0 ;
			m_nEdtChange[1] = 0 ;
			char strName[32] = "" ;
			m_TradeGriNpc.SetShowFrame ( 0 ) ;
			m_TradeGriMpc.SetShowFrame ( 0 ) ;
			m_bTradeOk = false ;
			m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 61025 ) ) ;
			m_TradeStaNpcName.SetBlink ( 0, TRD_BLINK_COLOR ) ;
			m_TradeStaNpcLevel.SetBlink ( 0, TRD_BLINK_COLOR ) ;
			strcpy ( strName, g_objHero.GetPlayerTradeName () ) ;
			int nBlink = 0 ;
			if ( strlen ( strName ) != 0 )
			{
				char szChar[32] = "" ;
				memset ( szChar, 0, sizeof ( szChar ) ) ;
				szChar[0] = strName[0] ;
				char szFont[32] = "" ;
				strcpy ( szFont, GameDataSetQuery()->GetStr ( 50000 ) ) ;
				if ( ( szChar[0] & 0x80 ) == 0 && !CMyBitmap::CheckStringPixels ( szChar, 5, szFont, 14 ) )
					nBlink = 1 ;
				szChar[0] = strName[strlen ( strName ) - 1] ;
				if ( ( szChar[0] & 0x80 ) == 0 && !CMyBitmap::CheckStringPixels ( szChar, 5, szFont, 14 ) )
					nBlink |= 2 ;
				if ( nBlink )
					m_TradeStaNpcName.SetBlink ( 1, TRD_BLINK_COLOR ) ;
			}
			m_TradeStaNpcName.SetWindowText( strName ) ;

			m_TradeStaNpcLev.SetWindowText ( GameDataSetQuery()->GetStr ( 61015 ) ) ;
			CPlayer* pPlayer = g_objPlayerSet.GetPlayer ( g_objHero.m_objTrade.GetLastApplyPlayerId (), false ) ;
			m_TradeStaNpcLevel.SetWindowText ( "" ) ;
			m_BtnPartner.EnableWindow ( false ) ;
			m_ImgNpcChaw.EnableWindow ( false ) ;
			m_ImgMpcChaw.EnableWindow ( false ) ;
			if ( pPlayer )
			{
				if ( nBlink )
					m_TradeStaNpcLevel.SetBlink ( 2, TRD_BLINK_COLOR ) ;
				m_ImgNpcFace.InsertImage ( NULL, pPlayer->GetFace (), pPlayer->GetLook (), true ) ;
				sprintf ( strName, "%d", pPlayer->GetLev () ) ;
				m_TradeStaNpcLevel.SetWindowText ( strName ) ;
				CFriend* pFriend = g_objHero.GetFriend ( pPlayer->GetID (), TRD_FRIEND_PARTNER ) ;
				if ( pFriend == NULL )
					m_BtnPartner.EnableWindow ( true ) ;
				else if ( pFriend->GetData08 () > 0 )
					m_StaPartner.SetWindowText ( GameDataSetQuery()->GetStr ( 129911 ) ) ;
				else
					m_StaPartner.SetWindowText ( GameDataSetQuery()->GetStr ( 129904 ) ) ;
				if ( (int)pPlayer->GetNobilityRank () > 0 )
				{
					const ChawDetailInfo* pInfo = RoleDataQueryEx()->GetChawDetail ( pPlayer->GetNobilityRank () ) ;
					if ( pInfo )
					{
						m_ImgNpcChaw.InsertImage ( ( char* )pInfo->strText2[1].c_str (), 0, 0, false ) ;
						m_ImgNpcChaw.EnableWindow ( true ) ;
						m_strChaw = pInfo->strText[0] ;
					}
				}
				NobilityInfo* pNobility = g_objHero.QueryNobility ()->GetInfo () ;
				if ( pNobility )
				{
					const ChawDetailInfo* pInfo = RoleDataQueryEx()->GetChawDetail ( pNobility->nTitle ) ;
					if ( pInfo )
					{
						m_ImgMpcChaw.InsertImage ( ( char* )pInfo->strText2[1].c_str (), 0, 0, false ) ;
						m_ImgMpcChaw.EnableWindow ( true ) ;
						m_strChaw = pInfo->strText[0] ;
					}
				}
			}
			else
			{
				CDlgTrade::OnTradeBtnClose () ;
				g_objHero.CloseTrade ( false ) ;
			}

			m_TradeStaMpcName.SetWindowText(g_objHero.GetName());
			m_ImgMpcFace.InsertImage ( NULL, g_objHero.GetFace (), g_objHero.GetLook (), true ) ;
			m_TradeStaMpcLev.SetWindowText ( GameDataSetQuery()->GetStr ( 61015 ) ) ;
			sprintf ( strName, "%d", g_objHero.GetLev () ) ;
			m_TradeStaMpcLevel.SetWindowText ( strName ) ;
			m_nNpcPage = 0 ;
			m_nMpcPage = 0 ;
			m_nChange = 0 ;
			m_TradeStaNpcPage.SetWindowText ( "" ) ;
			m_TradeStaMpcPage.SetWindowText ( "" ) ;
			m_BtnPetAuthen.EnableWindow ( false ) ;
		}
	}

	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgTrade::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	m_nSlideFrom = 1 ;
	CMyDialog::AddKeyDlg ( this ) ;

	CRect rect ;
	CDlgTrade::GetDlgRect ( rect ) ;

	m_TradeGriNpc.Init ( rect.left, rect.top, 2, 6, TRD_DLG_TRADENPC );
	m_TradeGriNpc.SetShowType ( 1 ) ;
	m_TradeGriNpc.SetEnable ( false ) ;
	m_TradeGriMpc.Init ( rect.left, rect.top, 2, 6, TRD_DLG_TRADEMPC );
	m_TradeGriMpc.SetShowType ( 1 ) ;
	m_TradeGriMpc.SetPickEnable ( false ) ;

	m_ImgNpcFace.Init ( rect.left, rect.top, NULL, FACE_IMAGE, -1, "TradeIcon" ) ;
	m_ImgNpcFace.SetBkOffset ( 7, 7 ) ;
	m_ImgMpcFace.Init ( rect.left, rect.top, NULL, FACE_IMAGE, -1, "TradeIcon" ) ;
	m_ImgMpcFace.SetBkOffset ( 7, 7 ) ;
	m_ImgMpcMoney.Init ( rect.left, rect.top, "PublicBtnMoney01", BG_IMAGE, -1, "NULL" ) ;
	m_ImgNpcMoney.Init ( rect.left, rect.top, "PublicBtnMoney01", BG_IMAGE, -1, "NULL" ) ;
	m_ImgNpcEmoney.Init ( rect.left, rect.top, "PublicBtnMoney04", BG_IMAGE, -1, "NULL" ) ;
	m_ImgMpcEmoney.Init ( rect.left, rect.top, "PublicBtnMoney04", BG_IMAGE, -1, "NULL" ) ;

	m_TradeEdtMpcMoney.Init ( rect.left, rect.top, false, "PublicSashName", 0x000000, 0xffffff );
	m_TradeEdtMpcMoney.SetOffset ( CPoint ( 1, 0 ) ) ;
	m_TradeEdtMpcMoney.SetLimitText ( 13 ) ;
	m_TradeEdtMpcMoney.SetWindowText ( "0" ) ;
	m_TradeEdtMpcEmoney.Init ( rect.left, rect.top, false, "PublicSashName", 0x000000, 0xffffff );
	m_TradeEdtMpcEmoney.SetOffset ( CPoint ( 1, 0 ) ) ;
	m_TradeEdtMpcEmoney.SetLimitText ( 10 ) ;
	m_TradeEdtMpcEmoney.SetWindowText ( "0" ) ;

	m_StaTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaPartner.Init ( rect.left, rect.top, 3 ) ;
	m_StaPartner.SetFontColor ( 0x00ff00 ) ;
	m_StaPartner.SetWindowText ( GameDataSetQuery()->GetStr ( 129904 ) ) ;
	m_TradeStaNpcLevel.Init ( rect.left, rect.top, 0, NULL, "PublicSashName1", 0 ) ;
	m_TradeStaNpcLevel.SetFontColor ( 0xffffff ) ;
	m_TradeStaNpcLev.Init ( rect.left, rect.top, 0, NULL, "PublicSashName", 1 ) ;
	m_TradeStaNpcLev.SetFontColor ( 0xffff00 ) ;
	m_TradeStaMpcLevel.Init ( rect.left, rect.top, 0, NULL, "PublicSashName1", 0 ) ;
	m_TradeStaMpcLevel.SetFontColor ( 0xffffff ) ;
	m_TradeStaMpcLev.Init ( rect.left, rect.top, 0, NULL, "PublicSashName", 1 ) ;
	m_TradeStaMpcLev.SetFontColor ( 0xffff00 ) ;
	m_TradeStaNpcEmoney.Init ( rect.left, rect.top, 0, NULL, "PublicSashName" ) ;
	m_TradeStaNpcEmoney.SetFontColor ( 0xffffff ) ;
	m_TradeStaNpcName.Init ( rect.left, rect.top, 0, NULL, "PublicSashName" );
	m_TradeStaNpcName.SetFontColor ( 0xffffff ) ;
	m_TradeStaNpcMoney.Init ( rect.left, rect.top, 0, NULL, "PublicSashName" );
	m_TradeStaNpcMoney.SetFontColor ( 0xffffff ) ;
	m_TradeStaMpcName.Init(rect.left, rect.top, 0, NULL, "PublicSashName");
	m_EmoneyMpcOkChk.Init ( rect.left, rect.top, "PublicBtnChecked", BG_IMAGE, -1, "SelectSashBg01" ) ;
	m_EmoneyNpcOkChk.Init ( rect.left, rect.top, "PublicBtnChecked", 2, "SelectSashBg01" ) ;
	m_MoneyMpcOkChk.Init(rect.left,rect.top,"PublicBtnChecked",BG_IMAGE,-1,"SelectSashBg01");
	m_MoneyNpcOkChk.Init(rect.left,rect.top,"PublicBtnChecked",2,"SelectSashBg01");
	m_MpcAgreeChk.Init ( rect.left, rect.top, "TradeBtn",BG_IMAGE );
	m_NpcAgreeChk.Init ( rect.left, rect.top, "TradeBtn",2 );
	m_NpcAgreeChk.EnableWindow(false);
	m_TradeCloseB.Init ( rect.left, rect.top, "PublicBtnClose" );
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp" ) ;
	m_TradeBtnCancel.Init ( rect.left, rect.top, "PublicCancel" ) ;
	m_BtnPartner.Init ( rect.left, rect.top, "TradePartner" ) ;
	m_BtnPetAuthen.Init ( rect.left, rect.top, "petauthen" ) ;
	m_SliNpc.Init ( rect.left, rect.top, "PublicBtnDrag", true, "BlackNameSash" ) ;
	m_SliNpc.SetOffset ( 3, 12 ) ;
	m_SliNpc.SetSliderWidth ( 143 ) ;
	m_SliNpc.SetMaxValue ( 100 ) ;
	m_SliMpc.Init ( rect.left, rect.top, "PublicBtnDrag", true, "BlackNameSash" ) ;
	m_SliMpc.SetOffset ( 3, 12 ) ;
	m_SliMpc.SetSliderWidth ( 143 ) ;
	m_SliMpc.SetMaxValue ( 100 ) ;
	m_TradeBtnNpcU.Init ( rect.left, rect.top, "PublicBtnPageU" ) ;
	m_TradeBtnNpcD.Init ( rect.left, rect.top, "PublicBtnPageD" ) ;
	m_TradeBtnMpcU.Init ( rect.left, rect.top, "PublicBtnPageU" ) ;
	m_TradeBtnMpcD.Init ( rect.left, rect.top, "PublicBtnPageD" ) ;
	m_TradeStaNpcPage.Init ( rect.left, rect.top ) ;
	m_TradeStaMpcPage.Init ( rect.left, rect.top ) ;
	m_TradeStaNpcPage.SetWindowText ( "" ) ;
	m_TradeStaMpcPage.SetWindowText ( "" ) ;
	m_ImgMpcChaw.Init ( rect.left, rect.top, NULL, BG_IMAGE, -1, "NULL" ) ;
	m_ImgNpcChaw.Init ( rect.left, rect.top, NULL, BG_IMAGE, -1, "NULL" ) ;
	m_strBg = "TradeBG" ;
	this->ResetTrade () ;

	return TRUE;
}

BOOL CDlgTrade::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		s_nTradeCheck = 0 ;
	if ( !m_bShow )
		return true ;
	if ( !m_TradeBtnCancel.IsWindowEnabled () || !m_TradeCloseB.IsWindowEnabled () || s_nTradeCheck > TRD_CHECK_MAX )
	{
		CDlgTrade::OnTradeBtnClose () ;
		g_objHero.CloseTrade ( false ) ;
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 110083 ), 0x7D5, 0xFF0000, 0, 0, 0 ) ;
		s_nTradeCheck = 0 ;
		return true ;
	}
	DWORD dwNpcEmoney = g_objHero.GetPlayerTradeEmoney () ;
	DWORD dwNpcMoney = g_objHero.GetPlayerTradeMoney () ;
	CString strEmoney, strMoney ;
	m_TradeStaNpcEmoney.GetWindowText ( strEmoney ) ;
	strEmoney.Remove ( ',' ) ;
	m_TradeStaNpcMoney.GetWindowText ( strMoney ) ;
	strMoney.Remove ( ',' ) ;
	long nShownMoney = atol ( strMoney ) ;
	long nShownEmoney = atol ( strEmoney ) ;
	if ( dwNpcEmoney == (DWORD)nShownEmoney && dwNpcMoney == (DWORD)nShownMoney )
		s_nTradeCheck = 0 ;
	else
		s_nTradeCheck++ ;
	IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
												  m_strBg.c_str (),
												  EXIGENCE_IMMEDIATE ) ;
	if ( ShowAni != NULL )
	{
		ShowAni->Show( 0,
					   m_Pnt.x,
					   m_Pnt.y );
	}
	else
	{
		s_nTradeCheck = 0 ;
		return false ;
	}

	m_TradeGriNpc.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_TradeGriMpc.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnPetAuthen.IsWindowEnabled () )
		m_BtnPetAuthen.Show ( m_Pnt.x, m_Pnt.y ) ;

	m_ImgNpcFace.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_ImgMpcFace.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_ImgMpcMoney.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_ImgNpcMoney.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_ImgNpcEmoney.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_ImgMpcEmoney.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnPartner.IsWindowEnabled () )
		m_BtnPartner.Show ( m_Pnt.x, m_Pnt.y ) ;
	else
		m_StaPartner.Show ( m_Pnt.x, m_Pnt.y ) ;

	char szMoney[64];
	m_TradeEdtMpcMoney.GetWindowText(szMoney,64);
	if ( strlen ( szMoney ) != 0 && atoi ( szMoney ) != 0 && !m_bMoneyAdd )
		m_MoneyMpcOkChk.AddImageEffect ( "TradeCheck", false, false ) ;
	else
		m_MoneyMpcOkChk.DelImageEffect ( "TradeCheck" ) ;
	m_TradeEdtMpcMoney.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_TradeEdtMpcEmoney.GetWindowText(szMoney,12);
	if (strlen(szMoney)>1 && szMoney[0] == '0')
	{
		int nMoney = atoi(szMoney);
		char szNowMoney[12]="";
		sprintf(szNowMoney,"%d",nMoney);
		m_TradeEdtMpcEmoney.SetWindowText(szNowMoney);
		int nLen = strlen(szNowMoney);
		m_TradeEdtMpcEmoney.SetSel(nLen,nLen);
	}
	if ( strlen ( szMoney ) != 0 && atoi ( szMoney ) != 0 && !m_bEmoneyAdd )
		m_EmoneyMpcOkChk.AddImageEffect ( "TradeCheck", false, false ) ;
	else
		m_EmoneyMpcOkChk.DelImageEffect ( "TradeCheck" ) ;
	m_TradeEdtMpcEmoney.Show ( m_Pnt.x, m_Pnt.y ) ;

	m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_TradeStaNpcName.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_TradeStaNpcMoney.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_TradeStaMpcName.Show(m_Pnt.x, m_Pnt.y);
	m_TradeStaNpcLevel.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_TradeStaNpcLev.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_TradeStaMpcLevel.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_TradeStaMpcLev.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_TradeStaNpcEmoney.Show ( m_Pnt.x, m_Pnt.y ) ;

	m_EmoneyMpcOkChk.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_EmoneyNpcOkChk.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_MpcAgreeChk.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_NpcAgreeChk.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_MoneyMpcOkChk.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_MoneyNpcOkChk.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_TradeCloseB.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_TradeBtnCancel.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_SliNpc.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_SliMpc.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_TradeBtnNpcU.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_TradeBtnNpcD.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_TradeBtnMpcU.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_TradeBtnMpcD.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_TradeStaNpcPage.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_TradeStaMpcPage.Show ( m_Pnt.x, m_Pnt.y ) ;

	CRect rectBtn ;
	::GetWindowRect ( m_BtnPartner.m_hWnd, rectBtn ) ;
	CPoint pt ;
	::GetCursorPos ( &pt ) ;
	if ( m_BtnPartner.IsWindowEnabled () && ::PtInRect ( rectBtn, pt ) )
	{
		pt.x = rectBtn.left ;
		pt.y = rectBtn.top ;
		CWnd* pParent = CDlgTrade::GetParent () ;
		::ScreenToClient ( pParent ? pParent->m_hWnd : NULL, &pt ) ;
		ShowTipText ( GameDataSetQuery()->GetStr ( 127203 ), pt.x, pt.y - 10, 18, 0xFFFFFF, 0 ) ;
	}
	if ( m_ImgMpcChaw.IsWindowEnabled () )
		m_ImgMpcChaw.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_ImgNpcChaw.IsWindowEnabled () )
		m_ImgNpcChaw.Show ( m_Pnt.x, m_Pnt.y ) ;
	return true ;
}

void CDlgTrade::OnTradeBtnClose()
{
	TrdPlayLayoutSound ( this, CDlgTrade::IDD, "SoundClose" ) ;
	g_objHero.QuitTrade () ;
	if ( !g_objHero.IsTradeActive () )
		g_objHero.CloseTrade ( false ) ;
}

void CDlgTrade::SetMpcGridContain()
{
	int nAmount = g_objHero.GetHeroTradeItemAmount () ;
	if ( nAmount >= TRD_ITEM_MAX )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10390 ), 0x7D5, 0xFF0000, 0, 0 ) ;
		m_TradeGriMpc.SetEnable ( false ) ;
	}
	this->ShowMpcPage () ;
}

void CDlgTrade::SetNpcGridContain()
{
	this->ShowNpcPage () ;
}

void CDlgTrade::ShowMpcPage()
{
	m_TradeGriMpc.RemoveIcon ( 0, 0 , true ) ;
	int nAmount = g_objHero.GetHeroTradeItemAmount () ;
	for ( int i = m_nMpcPage * TRD_PAGE_AMOUNT; i < nAmount && i < ( m_nMpcPage + 1 ) * TRD_PAGE_AMOUNT; i++ )
	{
		CItem* pItem = g_objHero.GetHeroTradeItemByIndex ( i ) ;
		if ( pItem )
		{
			OBJID ItemTypeId = pItem->GetTypeID () ;
			m_TradeGriMpc.InsertIcon ( 1, 1, ItemTypeId, i, ICON_TYPE_TRADE ) ;
		}
	}
	if ( m_nMpcPage <= 0 && nAmount < ( m_nMpcPage + 1 ) * TRD_PAGE_AMOUNT )
		m_TradeStaMpcPage.SetWindowText ( "" ) ;
	else
	{
		char szPage[100] ;
		sprintf ( szPage, "%d/%d", m_nMpcPage + 1, TRD_PAGE_MAX ) ;
		m_TradeStaMpcPage.SetWindowText ( szPage ) ;
	}
}

void CDlgTrade::ShowNpcPage()
{
	m_TradeGriNpc.RemoveIcon ( 0, 0 , true ) ;
	int nAmount = g_objHero.GetPlayerTradeItemAmount () ;
	BOOL bEudemon = false ;
	for ( int i = m_nNpcPage * TRD_PAGE_AMOUNT; i < nAmount && i < ( m_nNpcPage + 1 ) * TRD_PAGE_AMOUNT; i++ )
	{
		CItem* pItem = g_objHero.GetPlayerTradeItemByIndex ( i ) ;
		if ( pItem )
		{
			OBJID ItemTypeId = pItem->GetTypeID () ;
			if ( ( ItemTypeId % 10000000 ) / 10000 == TRD_EUDEMON_SORT )
				bEudemon = true ;
			m_TradeGriNpc.InsertIcon ( 1, 1, ItemTypeId, i, ICON_TYPE_TRADE ) ;
		}
	}
	if ( m_nNpcPage <= 0 && nAmount < ( m_nNpcPage + 1 ) * TRD_PAGE_AMOUNT )
		m_TradeStaNpcPage.SetWindowText ( "" ) ;
	else
	{
		char szPage[100] ;
		sprintf ( szPage, "%d/%d", m_nNpcPage + 1, TRD_PAGE_MAX ) ;
		m_TradeStaNpcPage.SetWindowText ( szPage ) ;
	}
	m_BtnPetAuthen.EnableWindow ( bEudemon ) ;
}

void CDlgTrade::SetNpcMoney()
{
	if (m_MoneyNpcOkChk.GetCheckValue()==0)
	{
		m_MoneyNpcOkChk.SetCheckValue(1);
	}
	int nNpcMoney = g_objHero.GetPlayerTradeMoney ( ) ;
	char strMoney[64] = "" ;
	sprintf ( strMoney, "%d", nNpcMoney ) ;
	InsertComma ( strMoney ) ;
	m_TradeStaNpcMoney.SetWindowText ( strMoney ) ;
}

void CDlgTrade::SetNpcEmoney()
{
	if (m_EmoneyNpcOkChk.GetCheckValue()==0)
	{
		m_EmoneyNpcOkChk.SetCheckValue(1);
	}
	int nNpcEmoney = g_objHero.GetPlayerTradeEmoney ( ) ;
	CString strMoney ;
	strMoney.Format ( "%d", nNpcEmoney ) ;
	int nLen = strMoney.GetLength () ;
	if ( nLen > 3 && nLen < 7 )
		strMoney.Insert ( nLen - 3, ',' ) ;
	else if ( nLen >= 7 )
	{
		strMoney.Insert ( nLen - 6, ',' ) ;
		strMoney.Insert ( nLen - 2, ',' ) ;
	}
	m_TradeStaNpcEmoney.SetWindowText ( strMoney ) ;
}

void CDlgTrade::SetNpcAgree()
{
	if ( gpDlgShell )
		TrdPlaySoundEvent ( 0x2730 ) ;
	m_TradeGriNpc.SetShowFrame ( 1 ) ;
	m_NpcAgreeChk.SetCheckValue ( 1 ) ;
}

void CDlgTrade::OnTradeBtnMpcagree()
{
	char strMoney[64];
	m_TradeEdtMpcMoney.GetWindowText(strMoney,64);
	RemoveChar ( strMoney, ',' ) ;
	DWORD dwMpcMoney = atoi(strMoney);
	int nUnsure = 0 ;
	if ( !m_bMoneyAdd && dwMpcMoney > 0)
		nUnsure = 1 ;
	if ( !m_bEmoneyAdd && m_nEdtAmount[1] > 0 )
		nUnsure = ( nUnsure == 1 ) ? 3 : 2 ;
	if ( nUnsure > 0 )
	{
		CDlgTrade::GetParent ()->PostMessage ( WM_MY_MESSAGE, TRD_TRADE_UNSURE, nUnsure ) ;
		return ;
	}
	this->SetMpcAgree () ;
}

void CDlgTrade::SetMpcAgree()
{
	m_TradeGriMpc.SetShowFrame ( 1 ) ;
	g_objHero.AgreeTrade () ;
	m_MpcAgreeChk.SetCurFrame(1);
	m_MpcAgreeChk.EnableWindow(false);
	m_TradeGriMpc.SetEnable( false ) ;
	m_TradeEdtMpcMoney.EnableWindow ( false ) ;
	m_TradeEdtMpcEmoney.EnableWindow ( false ) ;
}

void CDlgTrade::ResetMpcAgree()
{
	m_TradeGriMpc.SetShowFrame ( 0 ) ;
	m_MpcAgreeChk.SetCurFrame ( 0 ) ;
	m_MpcAgreeChk.EnableWindow ( true ) ;
}

void CDlgTrade::ResetTrade()
{
	m_TradeGriNpc.RemoveIcon ( 0, 0,true ) ;
	m_TradeGriMpc.RemoveIcon ( 0, 0,true ) ;


	m_TradeGriMpc.SetEnable( true ) ;

	m_MpcAgreeChk.EnableWindow(true);
	m_MpcAgreeChk.SetCurFrame(0);

	m_EmoneyNpcOkChk.EnableWindow(false);
	m_EmoneyNpcOkChk.SetCheckValue(0) ;

	m_NpcAgreeChk.EnableWindow(false);
	m_NpcAgreeChk.SetCheckValue(0) ;

	m_MoneyMpcOkChk.EnableWindow(true);
	m_MoneyMpcOkChk.SetCurFrame(0);

	m_EmoneyMpcOkChk.EnableWindow(true);
	m_EmoneyMpcOkChk.SetCurFrame(0);

	m_MoneyNpcOkChk.SetCheckValue(0);
	m_MoneyNpcOkChk.EnableWindow(false);

	m_TradeEdtMpcMoney.EnableWindow(true) ;

	m_TradeEdtMpcMoney.SetWindowText("0");
	m_TradeStaNpcMoney.SetWindowText ("") ;

	m_TradeEdtMpcEmoney.EnableWindow(true) ;
	m_TradeEdtMpcEmoney.SetWindowText("0");
	m_TradeStaNpcEmoney.SetWindowText ("") ;

	m_bMoneyAdd = false ;
	m_bEmoneyAdd = false ;
}

void CDlgTrade::ResetMoney()
{
	char szMoney[128] = "" ;
	m_TradeEdtMpcMoney.GetWindowText ( szMoney, 127 ) ;
	RemoveChar ( szMoney, ',' ) ;
	__int64 i64Money = _atoi64 ( szMoney ) ;
	g_objHero.SetMoney ( g_objHero.GetMoney () + (DWORD)i64Money ) ;
	m_TradeEdtMpcMoney.SetWindowText ( "0" ) ;
	m_TradeEdtMpcMoney.EnableWindow ( true ) ;
	m_TradeEdtMpcMoney.SetFocus () ;
	m_MoneyMpcOkChk.SetCurFrame ( 0 ) ;
	m_MoneyMpcOkChk.EnableWindow ( true ) ;
	m_nChange = 0 ;
	m_bMoneyAdd = false ;
}

void CDlgTrade::OnTradeCloseb()
{
	CDlgTrade::OnTradeBtnClose () ;
}

void CDlgTrade::OnBtnHelp ()
{
}

void CDlgTrade::OnTradeBtnMoneynpcok()
{
}

void CDlgTrade::OnTradeBtnEmoneynpcok()
{
}

void CDlgTrade::OnTradeBtnMoneympcok()
{
	char strMpcMoney[64] ;
	m_TradeEdtMpcMoney.GetWindowText ( strMpcMoney, 64 ) ;
	RemoveChar ( strMpcMoney, ',' ) ;
	__int64 i64MpcMoney = _atoi64 ( strMpcMoney ) ;
	if ( i64MpcMoney < 0 )
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10028 ), 0x7D5, 0xFF0000, 0, 0 ) ;
	else if ( i64MpcMoney > TRD_AMOUNT_MAX )
		g_objGameMsg.AddMsg ( _TXTATR_SYSTEM, GameDataSetQuery()->GetStr ( 120161 ) ) ;
	else if ( i64MpcMoney > (__int64)g_objHero.GetMoney () )
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10045 ), 0x7D5, 0xFF0000, 0, 0 ) ;
	else if ( i64MpcMoney <= (__int64)g_objHero.GetMoney () )
	{
		m_TradeEdtMpcMoney.EnableWindow ( false ) ;
		m_MoneyMpcOkChk.SetCurFrame(1);
		m_MoneyMpcOkChk.EnableWindow(false);
		g_objHero.AddHeroTradeMoney ( (DWORD)i64MpcMoney ) ;
		m_bMoneyAdd = TRUE ;
		m_MoneyMpcOkChk.DelImageEffect ( "TradeCheck" ) ;
	}
}

void CDlgTrade::OnTradeBtnEmoneympcok()
{
	if ( m_nEdtAmount[1] < 0 )
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10028 ), 0x7D5, 0xFF0000, 0, 0 ) ;
	else if ( (DWORD)m_nEdtAmount[1] > TRD_AMOUNT_MAX )
		g_objGameMsg.AddMsg ( _TXTATR_SYSTEM, GameDataSetQuery()->GetStr ( 120161 ) ) ;
	else if ( (DWORD)m_nEdtAmount[1] > g_objHero.GetEmoney () )
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 140501 ), 0x7D5, 0xFF0000, 0, 0 ) ;
	else if ( m_nEdtAmount[1] >= 0 && (DWORD)m_nEdtAmount[1] <= g_objHero.GetEmoney () )
	{
		m_TradeEdtMpcEmoney.EnableWindow ( false ) ;
		m_EmoneyMpcOkChk.SetCurFrame ( 1 ) ;
		m_EmoneyMpcOkChk.EnableWindow ( false ) ;
		g_objHero.AddHeroTradeEmoney ( m_nEdtAmount[1] ) ;
		m_bEmoneyAdd = true ;
		m_EmoneyMpcOkChk.DelImageEffect ( "TradeCheck" ) ;
	}
}

void CDlgTrade::OnChangeTradeEdtMpcemoney()
{
	this->OnChangeEdit ( 1 ) ;
}

void CDlgTrade::OnChangeTradeEdtMpcmoney()
{
	char szMoney[64] ;
	m_TradeEdtMpcMoney.GetWindowText ( szMoney, 64 ) ;
	if ( m_TradeEdtMpcMoney.GetWindowTextLength () > 0 )
	{
		if ( szMoney[0] == '0' && strlen ( szMoney ) > 1 )
		{
			m_TradeEdtMpcMoney.SetWindowText ( szMoney + 1 ) ;
			return ;
		}
		if ( ++m_nChange % 2 == 0 )
			return ;
		RemoveChar ( szMoney, ',' ) ;
		InsertComma ( szMoney ) ;
		m_TradeEdtMpcMoney.SetWindowText ( szMoney ) ;
		m_TradeEdtMpcMoney.SetSel ( m_TradeEdtMpcMoney.GetWindowTextLength (), m_TradeEdtMpcMoney.GetWindowTextLength () ) ;
	}
}

void CDlgTrade::OnChangeEdit(int nIndex)
{
	char szText[12] ;
	char szNum[12] ;
	char szCopy[20] ;
	char* szTemp = szCopy + 8 ;
	if ( nIndex == 1 )
	{
		m_TradeEdtMpcEmoney.GetWindowText ( szText, 12 ) ;
		char* pszDst = szCopy ;
		for ( char* p = szText ; *p ; p++ )
		{
			if ( *p != ',' )
			{
				*pszDst = *p ;
				pszDst++ ;
				if ( *( p + 1 ) == 0 )
					*pszDst = 0 ;
			}
		}
		int nAmount = atoi ( szCopy ) ;
		DWORD dwColor ;
		if ( nAmount <= 100 )
			dwColor = 0xFFFFFFFF ;
		else if ( nAmount <= 1000 )
			dwColor = 0xFF00F0FF ;
		else if ( nAmount <= 10000 )
			dwColor = 0xFFFFCC00 ;
		else
			dwColor = 0xFFFF2626 ;
		m_TradeEdtMpcEmoney.SetFontColor ( dwColor ) ;
	}
	if ( strcmp ( szText, "0" ) == 0 )
	{
		m_nEdtAmount[nIndex] = 0 ;
		return ;
	}
	if ( ++m_nEdtChange[nIndex] % 2 == 0 )
		return ;
	int nLen = nIndex ;
	if ( nIndex == 1 )
		nLen = m_TradeEdtMpcEmoney.GetWindowTextLength () ;
	if ( nLen < 3 )
	{
		m_nEdtChange[nIndex] = 0 ;
		m_nEdtAmount[nIndex] = atoi ( szText ) ;
		return ;
	}
	char* pComma = strchr ( szText, ',' ) ;
	if ( pComma )
	{
		int nPos = pComma - szText ;
		strncpy ( szNum, szText, nPos ) ;
		szNum[nPos] = 0 ;
		strcat ( szNum, pComma + 1 ) ;
		char* pComma2 = strchr ( szNum, ',' ) ;
		if ( pComma2 )
		{
			int nPos2 = pComma2 - szNum ;
			strncpy ( szText, szNum, nPos2 ) ;
			szText[nPos2] = 0 ;
			strcat ( szText, pComma2 + 1 ) ;
			strcpy ( szTemp, szText ) ;
		}
		else
			strcpy ( szTemp, szNum ) ;
		m_nEdtAmount[nIndex] = atoi ( szTemp ) ;
		int nTempLen = strlen ( szTemp ) ;
		CString str ( szTemp ) ;
		if ( nTempLen > 3 && nTempLen < 7 )
			str.Insert ( nTempLen - 3, ',' ) ;
		else if ( nTempLen >= 7 )
		{
			str.Insert ( nTempLen - 6, ',' ) ;
			str.Insert ( nTempLen - 2, ',' ) ;
		}
		if ( nIndex == 1 )
		{
			m_TradeEdtMpcEmoney.SetWindowText ( str ) ;
			m_TradeEdtMpcEmoney.SetSel ( 12, 12 ) ;
		}
		return ;
	}
	if ( strlen ( szText ) == 4 )
	{
		m_nEdtAmount[nIndex] = atoi ( szText ) ;
		CString str ( szText ) ;
		str.Insert ( 1, ',' ) ;
		if ( nIndex == 1 )
		{
			m_TradeEdtMpcEmoney.SetWindowText ( str ) ;
			m_TradeEdtMpcEmoney.SetSel ( 5, 5 ) ;
		}
	}
	else
	{
		m_nEdtAmount[nIndex] = atoi ( szText ) ;
		m_nEdtChange[nIndex]++ ;
	}
}

void CDlgTrade::OnTradeBtnNpcU()
{
	if ( m_nNpcPage > 0 )
	{
		m_nNpcPage-- ;
		this->ShowNpcPage () ;
	}
}

void CDlgTrade::OnTradeBtnNpcD()
{
	int nAmount = g_objHero.GetPlayerTradeItemAmount () ;
	if ( nAmount < TRD_ITEM_MAX && nAmount >= ( m_nNpcPage + 1 ) * TRD_PAGE_AMOUNT )
	{
		m_nNpcPage++ ;
		this->ShowNpcPage () ;
	}
}

void CDlgTrade::OnTradeBtnMpcU()
{
	if ( m_nMpcPage > 0 )
	{
		m_nMpcPage-- ;
		this->ShowMpcPage () ;
	}
}

void CDlgTrade::OnTradeBtnMpcD()
{
	int nAmount = g_objHero.GetHeroTradeItemAmount () ;
	if ( nAmount < TRD_ITEM_MAX && nAmount >= ( m_nMpcPage + 1 ) * TRD_PAGE_AMOUNT )
	{
		m_nMpcPage++ ;
		this->ShowMpcPage () ;
	}
}

void CDlgTrade::OnRButtonDown(UINT nFlags, CPoint point)
{
	if (g_bPickUp)
		CDlgTrade::GetParent()->PostMessage(WM_MY_MESSAGE,TRD_ICON_DROP,TRD_DLG_ALL);

	CMyDialog::OnRButtonDown(nFlags, point);
}

void CDlgTrade::AfterCreate()
{
	if ( g_pGameFont )
	{
		m_TradeEdtMpcMoney.SetFont ( g_pGameFont ) ;
		m_TradeEdtMpcEmoney.SetFont ( g_pGameFont ) ;
	}
}

BOOL CDlgTrade::IsCaptureKey()
{
	if ( m_bShow )
	{
		if ( CWnd::GetFocus () == &m_TradeEdtMpcMoney || CWnd::GetFocus () == &m_TradeEdtMpcEmoney )
			return true ;
	}
	return false ;
}

void CDlgTrade::OnBtnPartner()
{
	g_objHero.MakeFriend ( g_objHero.m_objTrade.GetLastApplyPlayerId (), TRD_FRIEND_PARTNER ) ;
}

void CDlgTrade::OnBtnPetAuthen()
{
	CDlgTrade::GetParent ()->PostMessage ( WM_MY_MESSAGE, TRD_PETAUTHEN, 0 ) ;
}
