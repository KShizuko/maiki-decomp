#include "stdafx.h"
#include "myshell.h"
#include "DlgMpcBooth.h"
#include "DlgNpcBooth.h"

#include "Item.h"
#include "Hero.h"
#include "Shop.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	BTH_ICON_DROP			= 0x13 ;
const int	BTH_DLG_ALL				= 0x3A ;
const int	BTH_MPCBOOTH_ADDITEM	= 0x5A ;
const int	BTH_MPCBOOTH_HIDE		= 0x5D ;
const int	BTH_MPCBOOTH_HAWK		= 0x60 ;
const int	BTH_MSG_BUY				= 0xF3 ;
const int	BTH_DLG_MPCBOOTH		= 0x25 ;
const int	BTH_CMD_FLASHITEM		= 0x3EB ;
const int	BTH_MSG_RECKONING		= 0x201 ;
const int	BTH_MSG_REMOTE			= 0x210 ;
const int	BTH_MSG_MYSTALL			= 0x20F ;
const int	BTH_MSG_COSTCLOSE		= 0x273 ;

CDlgMpcBooth::CDlgMpcBooth(CWnd* pParent )
	: CMyDialog(CDlgMpcBooth::IDD, pParent)
{
	m_bPickUp = false ;
	m_nIconRealID = 0 ;
	m_nCurPage = 0 ;
	m_nCurBase = 0 ;
	m_nCurRealID = 0 ;
	m_nCurChangeIndex = 0 ;
}


void CDlgMpcBooth::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1297, m_BtnMyStall);
	DDX_Control(pDX, 1612, m_ImgBoothIcon);
	DDX_Control(pDX, 1721, m_StaRemoteTime);
	DDX_Control(pDX, 2503, m_StaRemoteOff);
	DDX_Control(pDX, 2504, m_StaRemoteOn);
	DDX_Control(pDX, 1611, m_BtnRemote);
	DDX_Control(pDX, 1610, m_ImgBoothNo);
	DDX_Control(pDX, 1296, m_BtnReckoning);
	DDX_Control(pDX, 1323, m_StaStolen1);
	DDX_Control(pDX, 1324, m_StaStolen2);
	DDX_Control(pDX, 1325, m_StaStolen3);
	DDX_Control(pDX, 1326, m_StaStolen4);
	DDX_Control(pDX, 2287, m_StaSign);
	DDX_Control(pDX, 2288, m_StaSignName);
	DDX_Control(pDX, 2289, m_StaSignKind);
	DDX_Control(pDX, 1116, m_BtnBuy);
	DDX_Control(pDX, 1295, m_BtnClose);
	DDX_Control(pDX, 2028, m_StaPage);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 1315, m_StaName);
	DDX_Control(pDX, 1294, m_ImgMoney4);
	DDX_Control(pDX, 1293, m_ImgMoney3);
	DDX_Control(pDX, 1292, m_ImgMoney2);
	DDX_Control(pDX, 1290, m_ImgMoney1);
	DDX_Control(pDX, 1609, m_BtnCloseBooth);
	DDX_Control(pDX, 1310, m_StaPrice1);
	DDX_Control(pDX, 1311, m_StaPrice2);
	DDX_Control(pDX, 1312, m_StaPrice3);
	DDX_Control(pDX, 1313, m_StaPrice4);
	DDX_Control(pDX, 1304, m_MpcBoothImaGood1);
	DDX_Control(pDX, 1305, m_MpcBoothImaGood2);
	DDX_Control(pDX, 1306, m_MpcBoothImaGood3);
	DDX_Control(pDX, 1307, m_MpcBoothImaGood4);
	DDX_Control(pDX, 1115, m_BtnGetBack1);
	DDX_Control(pDX, 1117, m_BtnGetBack2);
	DDX_Control(pDX, 1119, m_BtnGetBack3);
	DDX_Control(pDX, 1121, m_BtnGetBack4);
	DDX_Control(pDX, 1288, m_MpcBoothBtnUp);
	DDX_Control(pDX, 1291, m_MpcBoothBtnHawk);
	DDX_Control(pDX, 1289, m_MpcBoothBtnDown);
	DDX_Control(pDX, 1286, m_MpcBoothBtnCloseS);
}

BEGIN_MESSAGE_MAP(CDlgMpcBooth, CMyDialog)
	ON_BN_CLICKED(1286, OnMpcboothBtnCloses)
	ON_BN_CLICKED(1288, OnMpcboothBtnUp)
	ON_BN_CLICKED(1289, OnMpcboothBtnDown)
	ON_BN_CLICKED(1291, OnMpcboothBtnHawk)
	ON_BN_CLICKED(1115, OnMpcboothBtnGetback1)
	ON_BN_CLICKED(1117, OnMpcboothBtnGetback2)
	ON_BN_CLICKED(1119, OnMpcboothBtnGetback3)
	ON_BN_CLICKED(1121, OnMpcboothBtnGetback4)
	ON_BN_CLICKED(1304, OnMpcboothImaGood1)
	ON_BN_CLICKED(1305, OnMpcboothImaGood2)
	ON_BN_CLICKED(1306, OnMpcboothImaGood3)
	ON_BN_CLICKED(1307, OnMpcboothImaGood4)
	ON_BN_CLICKED(1116, OnBtnBuy)
	ON_BN_CLICKED(1609, OnBtnClosebooth)
	ON_WM_LBUTTONDOWN()
	ON_BN_CLICKED(1295, OnMpcboothBtnCloses)
	ON_BN_CLICKED(1296, OnBtnReckoning)
	ON_BN_CLICKED(1611, OnBtnRemote)
	ON_BN_CLICKED(1297, OnBtnMyStall)
END_MESSAGE_MAP()

LRESULT CDlgMpcBooth::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_ENABLE:
		if ( wParam )
		{
			m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 61065 ) ) ;
			m_StaName.SetWindowText ( g_objHero.GetName () ) ;
			m_nCurPage = 0 ;
			m_nCurBase = 0 ;
			CDlgMpcBooth::SetMpcBooth () ;
			m_BtnRemote.EnableWindow ( true ) ;
		}
		break ;
	case WM_COMMAND:
		if ( wParam == 1 )
		{
			return true ;
		}
		else if ( wParam == 2 )
		{
			CDlgMpcBooth::OnMpcboothBtnCloses () ;
			return true ;
		}
		break ;

	}

	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgMpcBooth::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	m_nSlideFrom = 1 ;
	CRect rect ;
	CDlgMpcBooth::GetDlgRect ( rect ) ;

	m_MpcBoothBtnHawk.Init ( rect.left, rect.top, "BoothSetAd" ) ;
	m_MpcBoothBtnUp.Init ( rect.left, rect.top, "PublicBtnPageL" ) ;
	m_MpcBoothBtnDown.Init ( rect.left, rect.top, "PublicBtnPageR" ) ;
	m_MpcBoothBtnCloseS.Init ( rect.left, rect.top, "PublicBtnClose" ) ;
	m_BtnCloseBooth.Init(rect.left, rect.top, "PublicBtnHelp");
	m_BtnReckoning.Init ( rect.left, rect.top, "Booth_ReckoningBtn" ) ;

	m_BtnGetBack1.Init ( rect.left, rect.top, "PublicGetBack" ) ;
	m_BtnGetBack2.Init ( rect.left, rect.top, "PublicGetBack" ) ;
	m_BtnGetBack3.Init ( rect.left, rect.top, "PublicGetBack" ) ;
	m_BtnGetBack4.Init ( rect.left, rect.top, "PublicGetBack" ) ;

	m_MpcBoothImaGood1.Init ( rect.left, rect.top,  NULL, BOOTHITEM_IMAGE, -1, "PublicSash32" ) ;
	m_MpcBoothImaGood1.SetItemPos(BTH_DLG_MPCBOOTH);
	m_MpcBoothImaGood2.Init ( rect.left, rect.top,  NULL, BOOTHITEM_IMAGE, -1, "PublicSash32" ) ;
	m_MpcBoothImaGood2.SetItemPos(BTH_DLG_MPCBOOTH);
	m_MpcBoothImaGood3.Init ( rect.left, rect.top,  NULL, BOOTHITEM_IMAGE, -1, "PublicSash32" ) ;
	m_MpcBoothImaGood3.SetItemPos(BTH_DLG_MPCBOOTH);
	m_MpcBoothImaGood4.Init ( rect.left, rect.top,  NULL, BOOTHITEM_IMAGE, -1, "PublicSash32" ) ;
	m_MpcBoothImaGood4.SetItemPos(BTH_DLG_MPCBOOTH);
	m_ImgMoney1.Init ( rect.left, rect.top, "PublicBtnMoney01", BG_IMAGE ) ;
	m_ImgMoney2.Init ( rect.left, rect.top, "PublicBtnMoney01", BG_IMAGE ) ;
	m_ImgMoney3.Init ( rect.left, rect.top, "PublicBtnMoney01", BG_IMAGE ) ;
	m_ImgMoney4.Init ( rect.left, rect.top, "PublicBtnMoney01", BG_IMAGE ) ;

	m_StaPrice1.Init ( rect.left, rect.top, 3, NULL, "PublicSashName" ) ;
	m_StaPrice2.Init ( rect.left, rect.top, 3, NULL, "PublicSashName" ) ;
	m_StaPrice3.Init ( rect.left, rect.top, 3, NULL, "PublicSashName" ) ;
	m_StaPrice4.Init ( rect.left, rect.top, 3, NULL, "PublicSashName" ) ;
	m_StaStolen1.Init ( rect.left, rect.top ) ;
	m_StaStolen2.Init ( rect.left, rect.top ) ;
	m_StaStolen3.Init ( rect.left, rect.top ) ;
	m_StaStolen4.Init ( rect.left, rect.top ) ;
	m_StaStolen1.SetFontColor ( 0xff0000 ) ;
	m_StaStolen2.SetFontColor ( 0xff0000 ) ;
	m_StaStolen3.SetFontColor ( 0xff0000 ) ;
	m_StaStolen4.SetFontColor ( 0xff0000 ) ;
	m_StaStolen1.SetWindowText ( GameDataSetQuery()->GetStr ( 143305 ) ) ;
	m_StaStolen2.SetWindowText ( GameDataSetQuery()->GetStr ( 143305 ) ) ;
	m_StaStolen3.SetWindowText ( GameDataSetQuery()->GetStr ( 143305 ) ) ;
	m_StaStolen4.SetWindowText ( GameDataSetQuery()->GetStr ( 143305 ) ) ;
	m_StaStolen1.EnableWindow ( false ) ;
	m_StaStolen2.EnableWindow ( false ) ;
	m_StaStolen3.EnableWindow ( false ) ;
	m_StaStolen4.EnableWindow ( false ) ;
	m_StaTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaPage.Init ( rect.left, rect.top, 3 ) ;
	m_StaName.Init ( rect.left, rect.top, 3, NULL, "PublicSashName", 1 ) ;
	m_BtnClose.Init ( rect.left, rect.top, "PublicClose" ) ;
	m_BtnMyStall.Init ( rect.left, rect.top, "mystall" ) ;
	m_StaSign.Init ( rect.left, rect.top, 3, NULL, "BoothOwnerSign" ) ;
	m_StaSignName.Init ( rect.left, rect.top, 3 ) ;
	m_StaSignKind.Init ( rect.left, rect.top, 3 ) ;
	m_BtnBuy.Init ( rect.left, rect.top, "BoothBuy" ) ;
	m_BtnBuy.SetImageOffset ( 0, -21 ) ;
	m_StaSignName.SetFontType ( 1 ) ;
	m_StaSignName.SetStaticPosType ( 0 ) ;
	m_StaSignKind.SetStaticPosType ( 0 ) ;
	m_StaSignName.SetFontColor ( 0 ) ;
	m_StaSignKind.SetFontColor ( 0 ) ;
	m_StaSign.SetWindowText ( NULL ) ;
	m_StaRemoteOff.Init ( rect.left, rect.top, 2 ) ;
	m_StaRemoteOff.SetFontName ( 1 ) ;
	m_StaRemoteOff.SetWindowText ( GameDataSetQuery()->GetStr ( 127252 ) ) ;
	m_StaRemoteOff.SetFontColor ( 0xc69608 ) ;
	m_StaRemoteOff.SetFontSize ( 7, 14 ) ;
	m_StaRemoteOn.Init ( rect.left, rect.top, 2 ) ;
	m_StaRemoteOn.SetFontName ( 1 ) ;
	char szText[256] = "" ;
	strcpy ( szText, GameDataSetQuery()->GetStr ( 127253 ) ) ;
	CMyShellApp::StringChange ( szText, 0 ) ;
	m_StaRemoteOn.SetWindowText ( szText ) ;
	m_StaRemoteOn.SetFontColor ( 0xc69608 ) ;
	m_StaRemoteOn.SetFontSize ( 7, 14 ) ;
	m_StaRemoteTime.Init ( rect.left, rect.top, 3 ) ;
	m_StaRemoteTime.SetFontColor ( 0xffffff ) ;
	m_ImgBoothNo.Init ( rect.left, rect.top, "", BG_IMAGE, -1, "NULL" ) ;
	m_ImgBoothIcon.Init ( rect.left, rect.top, "ta", BG_IMAGE, -1, "NULL" ) ;
	m_BtnRemote.Init ( rect.left, rect.top, "kqycll" ) ;
	m_strBg = "dk" ;
	return TRUE;
}

BOOL CDlgMpcBooth::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
														  m_strBg.c_str (),
														  EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
		{
			ShowAni->Show( 0,
				m_Pnt.x ,
				m_Pnt.y  );
		}
		else
			return false ;

		m_MpcBoothBtnUp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_MpcBoothBtnHawk.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_MpcBoothBtnDown.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_MpcBoothBtnCloseS.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnReckoning.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnCloseBooth.Show(m_Pnt.x, m_Pnt.y);
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;

		if ( m_MpcBoothImaGood1.GetImageLoadState () )
			m_BtnGetBack1.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_MpcBoothImaGood2.GetImageLoadState () )
			m_BtnGetBack2.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_MpcBoothImaGood3.GetImageLoadState () )
			m_BtnGetBack3.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_MpcBoothImaGood4.GetImageLoadState () )
			m_BtnGetBack4.Show ( m_Pnt.x, m_Pnt.y ) ;

		m_MpcBoothImaGood1.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_MpcBoothImaGood2.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_MpcBoothImaGood3.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_MpcBoothImaGood4.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgMoney1.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgMoney2.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgMoney3.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgMoney4.Show ( m_Pnt.x, m_Pnt.y ) ;

		m_StaPrice1.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaPrice2.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaPrice3.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaPrice4.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnMyStall.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaStolen1.IsWindowEnabled () )
			m_StaStolen1.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaStolen2.IsWindowEnabled () )
			m_StaStolen2.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaStolen3.IsWindowEnabled () )
			m_StaStolen3.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaStolen4.IsWindowEnabled () )
			m_StaStolen4.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaSign.IsWindowEnabled () )
			m_StaSign.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaSignName.IsWindowEnabled () )
			m_StaSignName.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaSignKind.IsWindowEnabled () )
			m_StaSignKind.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnBuy.IsWindowEnabled () )
			m_BtnBuy.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaName.IsWindowEnabled () )
			m_StaName.Show ( m_Pnt.x, m_Pnt.y ) ;
		int nPageAmount = g_objHero.m_objBoothManager.GetItemAmount () / 4 + 1 ;
		char szPage[16] ;
		sprintf ( szPage, "%d/%d", ( m_nCurPage < nPageAmount ) ? m_nCurPage + 1 : nPageAmount, nPageAmount ) ;
		m_StaPage.SetWindowText ( szPage ) ;
		m_StaPage.Show ( m_Pnt.x, m_Pnt.y ) ;

		DWORD dwPass = ::TimeGet () / 1000 - g_objHero.m_dwData5FB8 ;
		DWORD dwRemote = g_objHero.m_dwData5FB4 ;
		if ( dwRemote > 0 && dwPass < dwRemote )
		{
			char szTime[128] = "" ;
			DWORD dwLeft = dwRemote - dwPass ;
			sprintf ( szTime, GameDataSetQuery()->GetStr ( 127255 ), dwLeft / 3600, dwLeft % 3600 / 60 ) ;
			m_StaRemoteTime.SetWindowText ( szTime ) ;
			m_StaRemoteTime.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_StaRemoteOn.Show ( m_Pnt.x, m_Pnt.y ) ;
		}
		else
		{
			if ( m_BtnRemote.IsWindowEnabled () )
				m_BtnRemote.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_StaRemoteOff.Show ( m_Pnt.x, m_Pnt.y ) ;
		}
		m_ImgBoothNo.Show ( m_Pnt.x, m_Pnt.y ) ;

		CRect rcNo ;
		::GetWindowRect ( m_ImgBoothNo.m_hWnd, rcNo ) ;
		CPoint ptNo ( rcNo.left, rcNo.top ) ;
		::ScreenToClient ( CDlgMpcBooth::GetSafeHwnd (), &ptNo ) ;
		int nStep = strtol ( GameDataSetQuery()->GetStr ( 127266 ), NULL, 16 ) ;
		if ( nStep == 0 )
			nStep = 22 ;
		IAni* pNumAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "sz0", EXIGENCE_IMMEDIATE ) ;
		if ( pNumAni == NULL )
			return true ;
		char szNum[64] = "" ;
		sprintf ( szNum, "%u", g_objHero.m_wData5FAC ) ;
		int nOffset = 0 ;
		for ( unsigned int i = 0; i < strlen ( szNum ); i++ )
		{
			char szDigit[2] ;
			szDigit[1] = 0 ;
			szDigit[0] = szNum[i] ;
			int nFrame = atoi ( szDigit ) % pNumAni->GetFrameAmount () ;
			pNumAni->Show ( nFrame % pNumAni->GetFrameAmount (), nOffset + m_Pnt.x + ptNo.x, m_Pnt.y + ptNo.y ) ;
			nOffset += nStep ;
		}
	}
	return true ;
}

void CDlgMpcBooth::OnMpcboothBtnCloses()
{
	CDlgMpcBooth::GetParent ()->PostMessage ( WM_MY_MESSAGE, BTH_MPCBOOTH_HIDE ) ;
}

static void BthFillSlot ( CMyImage& imgGood, CMyStatic& staPrice, CMyStatic& staStolen, CMyImage& imgMoney, CItem* pItem, DWORD dwColor,
						  BOOL bEmoney, char* strName, char* strPrice )
{
	imgGood.InsertImage ( strName, pItem->GetID (), pItem->GetTypeID (), true ) ;
	staPrice.SetWindowText ( strPrice ) ;
	staStolen.EnableWindow ( pItem->TestStatus ( 0x40 ) ) ;
	if ( bEmoney )
	{
		imgMoney.InsertImage ( "PublicBtnMoney04", 0, BG_IMAGE, false ) ;
		staPrice.SetFontColor ( dwColor ) ;
	}
	else
		imgMoney.InsertImage ( "PublicBtnMoney01", 0, BG_IMAGE, false ) ;
}

static DWORD BthReadPrice ( CItem* pItem, char* strName, char* strPrice, BOOL& bEmoney )
{
	sprintf ( strName, "Item%u", pItem->GetTypeID () ) ;
	int nEmoney = ( int )pItem->GetBoothSellEmoneyPrice () ;
	bEmoney = false ;
	if ( nEmoney > 0 )
	{
		itoa ( nEmoney, strPrice, 10 ) ;
		bEmoney = true ;
	}
	else
		itoa ( pItem->GetBoothSellPrice (), strPrice, 10 ) ;
	DWORD dwColor = CDlgNpcBooth::GetPriceColor ( nEmoney ) ;
	InsertComma ( strPrice ) ;
	return dwColor ;
}

void CDlgMpcBooth::OnMpcboothBtnUp()
{
	if ( m_nCurBase > 0 )
	{
		CDlgMpcBooth::ClearMpcBooteh () ;
		m_nCurBase -= 4 ;
		m_nCurPage-- ;
		for ( int i = m_nCurBase; i < m_nCurBase + 4; i++ )
		{
			CItem* pItem = g_objHero.m_objBoothManager.GetItemByIndex ( i ) ;
			if ( pItem )
			{
				char strName[32] ;
				char strPrice[32] ;
				BOOL bEmoney ;
				DWORD dwColor = BthReadPrice ( pItem, strName, strPrice, bEmoney ) ;

				switch ( i - m_nCurBase )
				{
				case 0:
					BthFillSlot ( m_MpcBoothImaGood1, m_StaPrice1, m_StaStolen1, m_ImgMoney1, pItem, dwColor, bEmoney, strName, strPrice ) ;
					break ;
				case 1:
					BthFillSlot ( m_MpcBoothImaGood2, m_StaPrice2, m_StaStolen2, m_ImgMoney2, pItem, dwColor, bEmoney, strName, strPrice ) ;
					break ;
				case 2:
					BthFillSlot ( m_MpcBoothImaGood3, m_StaPrice3, m_StaStolen3, m_ImgMoney3, pItem, dwColor, bEmoney, strName, strPrice ) ;
					break ;
				case 3:
					BthFillSlot ( m_MpcBoothImaGood4, m_StaPrice4, m_StaStolen4, m_ImgMoney4, pItem, dwColor, bEmoney, strName, strPrice ) ;
					break ;
				}
			}
		}
	}
}

void CDlgMpcBooth::OnMpcboothBtnDown()
{
	int nAmount = g_objHero.m_objBoothManager.GetItemAmount () ;
	if ( nAmount >= m_nCurBase + 4 )
	{
		CDlgMpcBooth::ClearMpcBooteh () ;
		m_nCurBase += 4 ;
		m_nCurPage++ ;
		nAmount = ( nAmount > m_nCurBase + 4 ) ? m_nCurBase + 4 : nAmount ;
		for ( int i = m_nCurBase; i < nAmount; i++ )
		{
			CItem* pItem = g_objHero.m_objBoothManager.GetItemByIndex ( i ) ;
			if ( pItem )
			{
				char strName[32] ;
				char strPrice[32] ;
				BOOL bEmoney ;
				DWORD dwColor = BthReadPrice ( pItem, strName, strPrice, bEmoney ) ;

				switch ( i - m_nCurBase )
				{
				case 0:
					BthFillSlot ( m_MpcBoothImaGood1, m_StaPrice1, m_StaStolen1, m_ImgMoney1, pItem, dwColor, bEmoney, strName, strPrice ) ;
					break ;
				case 1:
					BthFillSlot ( m_MpcBoothImaGood2, m_StaPrice2, m_StaStolen2, m_ImgMoney2, pItem, dwColor, bEmoney, strName, strPrice ) ;
					break ;
				case 2:
					BthFillSlot ( m_MpcBoothImaGood3, m_StaPrice3, m_StaStolen3, m_ImgMoney3, pItem, dwColor, bEmoney, strName, strPrice ) ;
					break ;
				case 3:
					BthFillSlot ( m_MpcBoothImaGood4, m_StaPrice4, m_StaStolen4, m_ImgMoney4, pItem, dwColor, bEmoney, strName, strPrice ) ;
					break ;
				}
			}
		}
	}
}


void CDlgMpcBooth::OnMpcboothBtnHawk()
{
	CDlgMpcBooth::GetParent ()->PostMessage ( WM_MY_MESSAGE, BTH_MPCBOOTH_HAWK ) ;
}

void CDlgMpcBooth::OnMpcboothBtnGetback1()
{
	if ( m_MpcBoothImaGood1.GetImageLoadState () )
	{
		CItem* pItem = g_objHero.m_objBoothManager.GetItemByIndex ( m_nCurBase ) ;
		if ( pItem )
			g_objHero.m_objBoothManager.SendDelItem ( pItem->GetID (), false ) ;
	}
}

void CDlgMpcBooth::OnMpcboothBtnGetback2()
{
	if ( m_MpcBoothImaGood1.GetImageLoadState () )
	{
		CItem* pItem = g_objHero.m_objBoothManager.GetItemByIndex ( m_nCurBase + 1 ) ;
		if ( pItem )
			g_objHero.m_objBoothManager.SendDelItem ( pItem->GetID (), false ) ;
	}
}


void CDlgMpcBooth::OnMpcboothBtnGetback3()
{
	if ( m_MpcBoothImaGood1.GetImageLoadState () )
	{
		CItem* pItem = g_objHero.m_objBoothManager.GetItemByIndex ( m_nCurBase + 2 ) ;
		if ( pItem )
			g_objHero.m_objBoothManager.SendDelItem ( pItem->GetID (), false ) ;
	}
}


void CDlgMpcBooth::OnMpcboothBtnGetback4()
{
	if ( m_MpcBoothImaGood1.GetImageLoadState () )
	{
		CItem* pItem = g_objHero.m_objBoothManager.GetItemByIndex ( m_nCurBase + 3 ) ;
		if ( pItem )
			g_objHero.m_objBoothManager.SendDelItem ( pItem->GetID (), false ) ;
	}
}

void CDlgMpcBooth::OnMpcboothImaGood1()
{
	if ( g_bPickUp )
	{
		if ( m_MpcBoothImaGood1.GetImageLoadState () )
			CDlgMpcBooth::OnMpcboothBtnGetback1 () ;
		m_nCurRealID = m_nIconRealID ;
		CDlgMpcBooth::GetParent ()->PostMessage ( WM_MY_MESSAGE, BTH_MPCBOOTH_ADDITEM ) ;
		CDlgMpcBooth::GetParent ()->PostMessage ( WM_MY_MESSAGE, BTH_ICON_DROP,  BTH_DLG_ALL) ;
		CDlgMpcBooth::GetParent ()->PostMessage ( WM_MY_MESSAGE, BTH_CMD_FLASHITEM ) ;
	}
}

void CDlgMpcBooth::OnMpcboothImaGood2()
{
	if ( g_bPickUp )
	{
		if ( m_MpcBoothImaGood2.GetImageLoadState () )
			CDlgMpcBooth::OnMpcboothBtnGetback2 () ;
		m_nCurRealID = m_nIconRealID ;
		CDlgMpcBooth::GetParent ()->PostMessage ( WM_MY_MESSAGE, BTH_MPCBOOTH_ADDITEM ) ;
		CDlgMpcBooth::GetParent ()->PostMessage ( WM_MY_MESSAGE, BTH_ICON_DROP,  BTH_DLG_ALL) ;
		CDlgMpcBooth::GetParent ()->PostMessage ( WM_MY_MESSAGE, BTH_CMD_FLASHITEM ) ;
	}
}

void CDlgMpcBooth::OnMpcboothImaGood3()
{
	if ( g_bPickUp )
	{
		if ( m_MpcBoothImaGood3.GetImageLoadState () )
			CDlgMpcBooth::OnMpcboothBtnGetback3 () ;
		m_nCurRealID = m_nIconRealID ;
		CDlgMpcBooth::GetParent ()->PostMessage ( WM_MY_MESSAGE, BTH_MPCBOOTH_ADDITEM ) ;
		CDlgMpcBooth::GetParent ()->PostMessage ( WM_MY_MESSAGE, BTH_ICON_DROP,  BTH_DLG_ALL) ;
		CDlgMpcBooth::GetParent ()->PostMessage ( WM_MY_MESSAGE, BTH_CMD_FLASHITEM ) ;
	}
}

void CDlgMpcBooth::OnMpcboothImaGood4()
{
	if ( g_bPickUp )
	{
		if ( m_MpcBoothImaGood4.GetImageLoadState () )
			CDlgMpcBooth::OnMpcboothBtnGetback4 () ;
		m_nCurRealID = m_nIconRealID ;
		CDlgMpcBooth::GetParent ()->PostMessage ( WM_MY_MESSAGE, BTH_MPCBOOTH_ADDITEM ) ;
		CDlgMpcBooth::GetParent ()->PostMessage ( WM_MY_MESSAGE, BTH_ICON_DROP,  BTH_DLG_ALL) ;
		CDlgMpcBooth::GetParent ()->PostMessage ( WM_MY_MESSAGE, BTH_CMD_FLASHITEM ) ;
	}
}

void CDlgMpcBooth::SetPickUpState(BOOL bPickUp,OBJID nIconRealID)
{
	m_bPickUp = bPickUp;
	m_nIconRealID = nIconRealID;
}

void CDlgMpcBooth::SetMpcBooth()
{
	CDlgMpcBooth::ClearMpcBooteh () ;
	int nAmount = g_objHero.m_objBoothManager.GetItemAmount () ;
	nAmount = ( nAmount > m_nCurBase + 4 ) ? m_nCurBase + 4 : nAmount ;
	for ( int i = m_nCurBase; i < nAmount; i++ )
	{
		CItem* pItem = g_objHero.m_objBoothManager.GetItemByIndex ( i ) ;
		if ( pItem )
		{
			char strName[32] ;
			char strPrice[32] ;
			BOOL bEmoney ;
			DWORD dwColor = BthReadPrice ( pItem, strName, strPrice, bEmoney ) ;

			switch ( i - m_nCurBase )
			{
			case 0:
				BthFillSlot ( m_MpcBoothImaGood1, m_StaPrice1, m_StaStolen1, m_ImgMoney1, pItem, dwColor, bEmoney, strName, strPrice ) ;
				break ;
			case 1:
				BthFillSlot ( m_MpcBoothImaGood2, m_StaPrice2, m_StaStolen2, m_ImgMoney2, pItem, dwColor, bEmoney, strName, strPrice ) ;
				break ;
			case 2:
				BthFillSlot ( m_MpcBoothImaGood3, m_StaPrice3, m_StaStolen3, m_ImgMoney3, pItem, dwColor, bEmoney, strName, strPrice ) ;
				break ;
			case 3:
				BthFillSlot ( m_MpcBoothImaGood4, m_StaPrice4, m_StaStolen4, m_ImgMoney4, pItem, dwColor, bEmoney, strName, strPrice ) ;
				break ;
			}
		}
	}
}

void CDlgMpcBooth::ClearMpcBooteh()
{
	m_MpcBoothImaGood1.RemoveImage () ;
	m_MpcBoothImaGood2.RemoveImage () ;
	m_MpcBoothImaGood3.RemoveImage () ;
	m_MpcBoothImaGood4.RemoveImage () ;
	m_StaPrice1.SetWindowText ( NULL ) ;
	m_StaPrice2.SetWindowText ( NULL ) ;
	m_StaPrice3.SetWindowText ( NULL ) ;
	m_StaPrice4.SetWindowText ( NULL ) ;
	m_StaPrice1.SetFontColor ( 0xc69608 ) ;
	m_StaPrice2.SetFontColor ( 0xc69608 ) ;
	m_StaPrice3.SetFontColor ( 0xc69608 ) ;
	m_StaPrice4.SetFontColor ( 0xc69608 ) ;
	m_StaStolen1.EnableWindow ( false ) ;
	m_StaStolen2.EnableWindow ( false ) ;
	m_StaStolen3.EnableWindow ( false ) ;
	m_StaStolen4.EnableWindow ( false ) ;
	m_ImgMoney1.InsertImage ( "PublicBtnMoney01", 0, BG_IMAGE, false ) ;
	m_ImgMoney2.InsertImage ( "PublicBtnMoney01", 0, BG_IMAGE, false ) ;
	m_ImgMoney3.InsertImage ( "PublicBtnMoney01", 0, BG_IMAGE, false ) ;
	m_ImgMoney4.InsertImage ( "PublicBtnMoney01", 0, BG_IMAGE, false ) ;
}

void CDlgMpcBooth::OpenBooth()
{
	EnableWindow ( true ) ;
	m_StaSign.EnableWindow ( false ) ;
	m_StaSignName.EnableWindow ( false ) ;
	m_StaSignKind.EnableWindow ( false ) ;
	m_BtnBuy.EnableWindow ( false ) ;
	m_StaName.EnableWindow ( true ) ;
}

void CDlgMpcBooth::OpenSignBooth()
{
	m_StaSign.EnableWindow ( false ) ;
	m_StaSignName.EnableWindow ( false ) ;
	m_StaSignKind.EnableWindow ( false ) ;
	m_BtnBuy.EnableWindow ( false ) ;
	m_StaName.EnableWindow ( false ) ;
	switch ( g_objHero.m_wData5310 )
	{
	case 0:
	case 1:
	case 4:
		m_StaSign.EnableWindow ( true ) ;
		m_StaSignName.EnableWindow ( true ) ;
		m_StaSignKind.EnableWindow ( true ) ;
		m_BtnBuy.EnableWindow ( true ) ;
		m_StaSignName.SetWindowText ( g_objHero.m_str52E8.c_str () ) ;
		m_StaSignKind.SetWindowText ( GameDataSetQuery()->GetStr ( 141770 ) ) ;
		break ;
	case 2:
	case 3:
		m_StaSign.EnableWindow ( true ) ;
		m_StaSignName.EnableWindow ( true ) ;
		m_StaSignKind.EnableWindow ( true ) ;
		m_BtnBuy.EnableWindow ( true ) ;
		m_StaSignName.SetWindowText ( g_objHero.m_str52E8.c_str () ) ;
		m_StaSignKind.SetWindowText ( GameDataSetQuery()->GetStr ( 141771 ) ) ;
		break ;
	default:
		m_StaName.EnableWindow ( true ) ;
		break ;
	}
	char szTitle[255] = "" ;
	sprintf ( szTitle, GameDataSetQuery()->GetStr ( 141749 ), g_objHero.GetName () ) ;
	m_StaTitle.SetWindowText ( szTitle ) ;
	EnableWindow ( true ) ;
}

int CDlgMpcBooth::GetMouseMoveIndex()
{
	if ( m_MpcBoothImaGood1.m_bMouseMove )
		return m_nCurBase ;
	if ( m_MpcBoothImaGood2.m_bMouseMove )
		return m_nCurBase + 1;
	if ( m_MpcBoothImaGood3.m_bMouseMove )
		return m_nCurBase + 2;
	if ( m_MpcBoothImaGood4.m_bMouseMove )
		return m_nCurBase + 3;

	return -1 ;
}

void CDlgMpcBooth::OnBtnClosebooth()
{
}

void CDlgMpcBooth::OnLButtonDown(UINT nFlags, CPoint point)
{
	CMyDialog::OnLButtonDown(nFlags, point);
}

BOOL CDlgMpcBooth::PreTranslateMessage(MSG* pMsg)
{
	if (g_bPickUp && pMsg->message == WM_LBUTTONUP
		&&( !m_MpcBoothImaGood1.GetImageLoadState ()
		|| !m_MpcBoothImaGood2.GetImageLoadState ()
		|| !m_MpcBoothImaGood3.GetImageLoadState ()
		|| !m_MpcBoothImaGood4.GetImageLoadState ()))
	{
		if ( m_nCurRealID != m_nIconRealID )
			CDlgMpcBooth::GetParent ()->PostMessage ( WM_MY_MESSAGE, BTH_MSG_COSTCLOSE ) ;
		m_nCurRealID = m_nIconRealID ;
		CDlgMpcBooth::GetParent ()->PostMessage ( WM_MY_MESSAGE, BTH_MPCBOOTH_ADDITEM ) ;
		CDlgMpcBooth::GetParent ()->PostMessage ( WM_MY_MESSAGE, BTH_ICON_DROP,  BTH_DLG_ALL) ;
		CDlgMpcBooth::GetParent ()->PostMessage ( WM_MY_MESSAGE, BTH_CMD_FLASHITEM ) ;
	}
	return CMyDialog::PreTranslateMessage(pMsg);
}

void CDlgMpcBooth::OnBtnBuy()
{
	CDlgMpcBooth::GetParent ()->PostMessage ( WM_MY_MESSAGE, BTH_MSG_BUY ) ;
}

void CDlgMpcBooth::OnBtnReckoning()
{
	CDlgMpcBooth::GetParent ()->PostMessage ( WM_MY_MESSAGE, BTH_MSG_RECKONING, 1 ) ;
}

void CDlgMpcBooth::OnBtnRemote()
{
	CDlgMpcBooth::GetParent ()->PostMessage ( WM_MY_MESSAGE, BTH_MSG_REMOTE ) ;
}

void CDlgMpcBooth::OnBtnMyStall()
{
	CDlgMpcBooth::GetParent ()->PostMessage ( WM_MY_MESSAGE, BTH_MSG_MYSTALL ) ;
}

void CDlgMpcBooth::UpdateRemoteBtn()
{
	if ( g_objHero.m_dwData5FB4 > 0 )
		m_BtnRemote.EnableWindow ( false ) ;
	else
		m_BtnRemote.EnableWindow ( true ) ;
}
