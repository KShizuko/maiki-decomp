#include "stdafx.h"
#include "myshell.h"
#include "DlgNpcBooth.h"

#include "Hero.h"
#include "Item.h"
#include "Shop.h"
#include "GameDataSetProvisional.h"
#include "3DRoleDataEx.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	NBT_NPCBOOTH_CLOSE		= 0x61 ;
const int	NBT_MSG_EMONEYBUY		= 0x1B ;
const int	NBT_MSG_BUY				= 0xF3 ;
const int	NBT_MSG_BANISH			= 0xF9 ;
const int	NBT_DLG_NPCBOOTH		= 0x26 ;
const int	NBT_MSG_PRICEWARN		= 0x199 ;
const int	NBT_MSG_STOLENWARN		= 0x19A ;
const int	NBT_MSG_LISTEDBUY		= 0x1DF ;
const int	NBT_MSG_PETAUTHEN		= 0x20C ;
const int	NBT_MSG_MYSTALL			= 0x20F ;

CDlgNpcBooth::CDlgNpcBooth(CWnd* pParent )
	: CMyDialog(CDlgNpcBooth::IDD, pParent)
{
	m_idBuyItem = 0 ;
	m_bBuyListed = 0 ;
	m_nCurBase = 0 ;
	m_nCurPage = 0 ;
	m_bStolenWarned = 0 ;
}


void CDlgNpcBooth::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1297, m_BtnMyStall);
	DDX_Control(pDX, 1610, m_ImgBoothNo);
	DDX_Control(pDX, 1124, m_BtnPetAuthen);
	DDX_Control(pDX, 2297, m_BtnBanish);
	DDX_Control(pDX, 1323, m_StaStolen1);
	DDX_Control(pDX, 1324, m_StaStolen2);
	DDX_Control(pDX, 1325, m_StaStolen3);
	DDX_Control(pDX, 1326, m_StaStolen4);
	DDX_Control(pDX, 2287, m_StaSign);
	DDX_Control(pDX, 2288, m_StaSignName);
	DDX_Control(pDX, 2289, m_StaSignKind);
	DDX_Control(pDX, 1118, m_BtnBuy);
	DDX_Control(pDX, 2028, m_StaPage);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 1315, m_StaName);
	DDX_Control(pDX, 1294, m_ImgMoney4);
	DDX_Control(pDX, 1293, m_ImgMoney3);
	DDX_Control(pDX, 1292, m_ImgMoney2);
	DDX_Control(pDX, 1290, m_ImgMoney1);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1322, m_StaPrice1);
	DDX_Control(pDX, 1317, m_StaPrice2);
	DDX_Control(pDX, 1318, m_StaPrice3);
	DDX_Control(pDX, 1319, m_StaPrice4);
	DDX_Control(pDX, 1311, m_NpcBoothImaGood1);
	DDX_Control(pDX, 1312, m_NpcBoothImaGood2);
	DDX_Control(pDX, 1313, m_NpcBoothImaGood3);
	DDX_Control(pDX, 1314, m_NpcBoothImaGood4);
	DDX_Control(pDX, 1123, m_NpcBoothBtnClose);
	DDX_Control(pDX, 1121, m_NpcBoothBtnUp);
	DDX_Control(pDX, 1122, m_NpcBoothBtnDown);
	DDX_Control(pDX, 1114, m_BtnBuy1);
	DDX_Control(pDX, 1115, m_BtnBuy2);
	DDX_Control(pDX, 1116, m_BtnBuy3);
	DDX_Control(pDX, 1117, m_BtnBuy4);
}

BEGIN_MESSAGE_MAP(CDlgNpcBooth, CMyDialog)
	ON_BN_CLICKED(1123, OnNpcboothBtnClose)
	ON_BN_CLICKED(1121, OnNpcboothBtnUp)
	ON_BN_CLICKED(1122, OnNpcboothBtnDown)
	ON_BN_CLICKED(1114, OnNpcboothBtnBuy1)
	ON_BN_CLICKED(1115, OnNpcboothBtnBuy2)
	ON_BN_CLICKED(1116, OnNpcboothBtnBuy3)
	ON_BN_CLICKED(1117, OnNpcboothBtnBuy4)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(1118, OnBtnBuy)
	ON_BN_CLICKED(2297, OnBtnBanish)
	ON_BN_CLICKED(1124, OnBtnPetAuthen)
	ON_BN_CLICKED(1297, OnBtnMyStall)
END_MESSAGE_MAP()

LRESULT CDlgNpcBooth::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_ENABLE:
		if ( wParam )
		{
			m_nCurPage = 0 ;
			m_nCurBase = 0 ;
			m_idBuyItem = 0 ;
			m_StaName.SetWindowText ( g_objHero.m_objBooth.GetName () ) ;
			m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 61065 ) ) ;
			m_bStolenWarned = 0 ;
			m_BtnPetAuthen.EnableWindow ( false ) ;
		}
		break ;
	case WM_COMMAND:
		if ( wParam == 1 )
		{
			return true ;
		}
		else if ( wParam == 2 )
		{
			CDlgNpcBooth::OnNpcboothBtnClose();
			return true ;
		}
		break ;
	}

	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgNpcBooth::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	m_nSlideFrom = 1 ;
	CRect rect ;
	CDlgNpcBooth::GetDlgRect ( rect ) ;

	m_BtnBuy1.Init ( rect.left, rect.top, "PublicBtnBuy" ) ;
	m_BtnBuy2.Init ( rect.left, rect.top, "PublicBtnBuy" ) ;
	m_BtnBuy3.Init ( rect.left, rect.top, "PublicBtnBuy" ) ;
	m_BtnBuy4.Init ( rect.left, rect.top, "PublicBtnBuy" ) ;
	m_NpcBoothBtnUp.Init ( rect.left, rect.top, "PublicBtnPageL" ) ;
	m_NpcBoothBtnDown.Init ( rect.left, rect.top, "PublicBtnPageR" ) ;
	m_NpcBoothBtnClose.Init ( rect.left, rect.top, "PublicBtnClose" ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp" ) ;
	m_BtnPetAuthen.Init ( rect.left, rect.top, "petauthen" ) ;

	m_NpcBoothImaGood1.Init ( rect.left, rect.top , NULL, BOOTHITEM_IMAGE, -1, "PublicSash32" ) ;
	m_NpcBoothImaGood1.SetItemPos(NBT_DLG_NPCBOOTH) ;
	m_NpcBoothImaGood2.Init ( rect.left, rect.top , NULL, BOOTHITEM_IMAGE, -1, "PublicSash32" ) ;
	m_NpcBoothImaGood2.SetItemPos(NBT_DLG_NPCBOOTH) ;
	m_NpcBoothImaGood3.Init ( rect.left, rect.top , NULL, BOOTHITEM_IMAGE, -1, "PublicSash32" ) ;
	m_NpcBoothImaGood3.SetItemPos(NBT_DLG_NPCBOOTH) ;
	m_NpcBoothImaGood4.Init ( rect.left, rect.top , NULL, BOOTHITEM_IMAGE, -1, "PublicSash32" ) ;
	m_NpcBoothImaGood4.SetItemPos(NBT_DLG_NPCBOOTH) ;
	m_ImgMoney4.Init ( rect.left, rect.top, "PublicBtnMoney01", BG_IMAGE ) ;
	m_ImgMoney3.Init ( rect.left, rect.top, "PublicBtnMoney01", BG_IMAGE ) ;
	m_ImgMoney2.Init ( rect.left, rect.top, "PublicBtnMoney01", BG_IMAGE ) ;
	m_ImgMoney1.Init ( rect.left, rect.top, "PublicBtnMoney01", BG_IMAGE ) ;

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
	m_StaPage.Init ( rect.left, rect.top, 3 ) ;
	m_StaTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 61065 ) ) ;
	m_StaName.Init ( rect.left, rect.top, 3, NULL, "PublicSashName", 1 ) ;
	m_BtnMyStall.Init ( rect.left, rect.top, "mystall" ) ;
	m_BtnBanish.Init ( rect.left, rect.top, "BanishBoother" ) ;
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
	m_ImgBoothNo.Init ( rect.left, rect.top, "", BG_IMAGE, -1, "NULL" ) ;
	m_strBg = "PublicBG01" ;

	return TRUE;
}

BOOL CDlgNpcBooth::Show()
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

		m_BtnBuy1.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnBuy2.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnBuy3.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnBuy4.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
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

		m_NpcBoothBtnUp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_NpcBoothBtnDown.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_NpcBoothBtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;

		m_NpcBoothImaGood1.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_NpcBoothImaGood2.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_NpcBoothImaGood3.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_NpcBoothImaGood4.Show ( m_Pnt.x, m_Pnt.y ) ;

		if ( m_BtnPetAuthen.IsWindowEnabled () )
			m_BtnPetAuthen.Show ( m_Pnt.x, m_Pnt.y ) ;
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
		if ( m_BtnBanish.IsWindowEnabled () )
			m_BtnBanish.Show ( m_Pnt.x, m_Pnt.y ) ;
		int nPageAmount = 1 ;
		if ( g_objHero.m_objBooth.GetItemAmount () > 0 )
			nPageAmount = ( g_objHero.m_objBooth.GetItemAmount () - 1 ) / 4 + 1 ;
		char szPage[16] ;
		sprintf ( szPage, "%d/%d", ( m_nCurPage < nPageAmount ) ? m_nCurPage + 1 : nPageAmount, nPageAmount ) ;
		m_StaPage.SetWindowText ( szPage ) ;
		m_StaPage.Show ( m_Pnt.x, m_Pnt.y ) ;

		CRect rcNo ;
		::GetWindowRect ( m_ImgBoothNo.m_hWnd, rcNo ) ;
		CPoint ptNo ( rcNo.left, rcNo.top ) ;
		::ScreenToClient ( CDlgNpcBooth::GetSafeHwnd (), &ptNo ) ;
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

static void NbtFillSlot ( CMyImage& imgGood, CMyStatic& staPrice, CMyStatic& staStolen, CMyImage& imgMoney, CItem* pItem, DWORD dwColor,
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

static DWORD CDlgNpcBooth_ReadPrice ( CItem* pItem, int nSlot, BYTE* pbEmoney, int* pnEmoney, char* strPrice, BOOL& bEmoney )
{
	int nEmoney = ( int )pItem->GetBoothSellEmoneyPrice () ;
	bEmoney = false ;
	if ( nEmoney > 0 )
	{
		itoa ( nEmoney, strPrice, 10 ) ;
		bEmoney = true ;
		pbEmoney[nSlot] = bEmoney ;
		pnEmoney[nSlot] = nEmoney ;
	}
	else
	{
		itoa ( pItem->GetBoothSellPrice (), strPrice, 10 ) ;
		pbEmoney[nSlot] = 0 ;
	}
	DWORD dwColor = CDlgNpcBooth::GetPriceColor ( nEmoney ) ;
	InsertComma ( strPrice ) ;
	return dwColor ;
}

void CDlgNpcBooth::SetNpcBooth()
{
	CDlgNpcBooth::ClearNpcBooth () ;
	int nAmount = g_objHero.m_objBooth.GetItemAmount () ;
	BOOL bEudemon = false ;
	for ( int j = 0; j < nAmount; j++ )
	{
		CItem* pEudemon = g_objHero.m_objBooth.GetItemByIndex ( j ) ;
		if ( pEudemon && ( pEudemon->GetTypeID () % 10000000 ) / 10000 == 107 )
		{
			bEudemon = true ;
			break ;
		}
	}
	m_BtnPetAuthen.EnableWindow ( bEudemon ) ;
	nAmount = ( nAmount > m_nCurBase + 4 ) ? m_nCurBase + 4 : nAmount ;
	for ( int i = m_nCurBase; i < nAmount; i++ )
	{
		CItem* pItem = g_objHero.m_objBooth.GetItemByIndex ( i ) ;
		if ( pItem )
		{
			char strName[32] ;
			char strPrice[32] ;
			sprintf ( strName, "Item%u", pItem->GetTypeID () ) ;
			BOOL bEmoney ;
			DWORD dwColor = CDlgNpcBooth_ReadPrice ( pItem, i - m_nCurBase, m_bEmoney, m_nEmoney, strPrice, bEmoney ) ;

			switch ( i - m_nCurBase )
			{
			case 0:
				NbtFillSlot ( m_NpcBoothImaGood1, m_StaPrice1, m_StaStolen1, m_ImgMoney1, pItem, dwColor, bEmoney, strName, strPrice ) ;
				break ;
			case 1:
				NbtFillSlot ( m_NpcBoothImaGood2, m_StaPrice2, m_StaStolen2, m_ImgMoney2, pItem, dwColor, bEmoney, strName, strPrice ) ;
				break ;
			case 2:
				NbtFillSlot ( m_NpcBoothImaGood3, m_StaPrice3, m_StaStolen3, m_ImgMoney3, pItem, dwColor, bEmoney, strName, strPrice ) ;
				break ;
			case 3:
				NbtFillSlot ( m_NpcBoothImaGood4, m_StaPrice4, m_StaStolen4, m_ImgMoney4, pItem, dwColor, bEmoney, strName, strPrice ) ;
				break ;
			}
		}
	}
}

void CDlgNpcBooth::ClearNpcBooth()
{
	m_NpcBoothImaGood1.RemoveImage () ;
	m_NpcBoothImaGood2.RemoveImage () ;
	m_NpcBoothImaGood3.RemoveImage () ;
	m_NpcBoothImaGood4.RemoveImage () ;
	m_StaPrice1.SetWindowText ( NULL ) ;
	m_StaPrice2.SetWindowText ( NULL ) ;
	m_StaPrice3.SetWindowText ( NULL ) ;
	m_StaPrice4.SetWindowText ( NULL ) ;
	m_StaStolen1.EnableWindow ( false ) ;
	m_StaStolen2.EnableWindow ( false ) ;
	m_StaStolen3.EnableWindow ( false ) ;
	m_StaStolen4.EnableWindow ( false ) ;
	m_StaPrice1.SetFontColor ( 0xc69608 ) ;
	m_StaPrice2.SetFontColor ( 0xc69608 ) ;
	m_StaPrice3.SetFontColor ( 0xc69608 ) ;
	m_StaPrice4.SetFontColor ( 0xc69608 ) ;
	m_ImgMoney1.InsertImage ( "PublicBtnMoney01", 0, BG_IMAGE, false ) ;
	m_ImgMoney2.InsertImage ( "PublicBtnMoney01", 0, BG_IMAGE, false ) ;
	m_ImgMoney3.InsertImage ( "PublicBtnMoney01", 0, BG_IMAGE, false ) ;
	m_ImgMoney4.InsertImage ( "PublicBtnMoney01", 0, BG_IMAGE, false ) ;
	for ( int i = 0; i < 4; i++ )
	{
		m_bEmoney[i] = 0 ;
		m_nEmoney[i] = 0 ;
	}
}

void CDlgNpcBooth::OnNpcboothBtnClose()
{
	CDlgNpcBooth::EnableWindow(false) ;
	CDlgNpcBooth::GetParent ()->PostMessage ( WM_MY_MESSAGE, NBT_NPCBOOTH_CLOSE ) ;
}

void CDlgNpcBooth::OnNpcboothBtnUp()
{
	if ( m_nCurBase > 0 )
	{
		m_nCurPage-- ;
		CDlgNpcBooth::ClearNpcBooth () ;
		m_nCurBase -= 4 ;
		for ( int i = m_nCurBase; i < m_nCurBase + 4; i++ )
		{
			CItem* pItem = g_objHero.m_objBooth.GetItemByIndex ( i ) ;
			if ( pItem )
			{
				char strName[32] ;
				char strPrice[32] ;
				sprintf ( strName, "Item%u", pItem->GetTypeID () ) ;
				BOOL bEmoney ;
				DWORD dwColor = CDlgNpcBooth_ReadPrice ( pItem, i - m_nCurBase, m_bEmoney, m_nEmoney, strPrice, bEmoney ) ;
				switch ( i - m_nCurBase )
				{
				case 0:
					NbtFillSlot ( m_NpcBoothImaGood1, m_StaPrice1, m_StaStolen1, m_ImgMoney1, pItem, dwColor, bEmoney, strName, strPrice ) ;
					break ;
				case 1:
					NbtFillSlot ( m_NpcBoothImaGood2, m_StaPrice2, m_StaStolen2, m_ImgMoney2, pItem, dwColor, bEmoney, strName, strPrice ) ;
					break ;
				case 2:
					NbtFillSlot ( m_NpcBoothImaGood3, m_StaPrice3, m_StaStolen3, m_ImgMoney3, pItem, dwColor, bEmoney, strName, strPrice ) ;
					break ;
				case 3:
					NbtFillSlot ( m_NpcBoothImaGood4, m_StaPrice4, m_StaStolen4, m_ImgMoney4, pItem, dwColor, bEmoney, strName, strPrice ) ;
					break ;
				}
			}
		}
	}
}

void CDlgNpcBooth::OnNpcboothBtnDown()
{
	int nAmount = g_objHero.m_objBooth.GetItemAmount () ;
	if ( nAmount > m_nCurBase + 4 )
	{
		m_nCurPage++ ;
		CDlgNpcBooth::ClearNpcBooth () ;
		m_nCurBase += 4 ;
		nAmount = ( nAmount > m_nCurBase + 4 ) ? m_nCurBase + 4 : nAmount ;
		for ( int i = m_nCurBase; i < nAmount; i++ )
		{
			CItem* pItem = g_objHero.m_objBooth.GetItemByIndex ( i ) ;
			if ( pItem )
			{
				char strName[32] ;
				char strPrice[32] ;
				sprintf ( strName, "Item%u", pItem->GetTypeID () ) ;
				BOOL bEmoney ;
				DWORD dwColor = CDlgNpcBooth_ReadPrice ( pItem, i - m_nCurBase, m_bEmoney, m_nEmoney, strPrice, bEmoney ) ;
				switch ( i - m_nCurBase )
				{
				case 0:
					NbtFillSlot ( m_NpcBoothImaGood1, m_StaPrice1, m_StaStolen1, m_ImgMoney1, pItem, dwColor, bEmoney, strName, strPrice ) ;
					break ;
				case 1:
					NbtFillSlot ( m_NpcBoothImaGood2, m_StaPrice2, m_StaStolen2, m_ImgMoney2, pItem, dwColor, bEmoney, strName, strPrice ) ;
					break ;
				case 2:
					NbtFillSlot ( m_NpcBoothImaGood3, m_StaPrice3, m_StaStolen3, m_ImgMoney3, pItem, dwColor, bEmoney, strName, strPrice ) ;
					break ;
				case 3:
					NbtFillSlot ( m_NpcBoothImaGood4, m_StaPrice4, m_StaStolen4, m_ImgMoney4, pItem, dwColor, bEmoney, strName, strPrice ) ;
					break ;
				}
			}
		}
	}
}

BOOL CDlgNpcBooth::CheckStolen ( CItem* pItem )
{
	if ( pItem && pItem->TestStatus ( 0x40 ) && !m_bStolenWarned )
	{
		m_bStolenWarned = 1 ;
		CDlgNpcBooth::GetParent ()->PostMessage ( WM_MY_MESSAGE, NBT_MSG_STOLENWARN ) ;
		return false ;
	}
	return true ;
}

void CDlgNpcBooth::SetBuyItemID ( OBJID idItem )
{
	if ( m_idBuyItem != idItem )
		m_bStolenWarned = 0 ;
	m_idBuyItem = idItem ;
}

void CDlgNpcBooth::BuyItemByIndex ( int nIndex )
{
	CItem* pItem = g_objHero.m_objBooth.GetItemByIndex ( nIndex ) ;
	if ( pItem )
	{
		CDlgNpcBooth::SetBuyItemID ( pItem->GetID () ) ;
		if ( CDlgNpcBooth::CheckStolen ( pItem ) && CDlgNpcBooth::CheckPrice ( pItem ) )
		{
			if ( pItem->IsListedType () )
				CDlgNpcBooth::GetParent ()->PostMessage ( WM_MY_MESSAGE, NBT_MSG_LISTEDBUY ) ;
			else
				g_objHero.m_objBooth.BuyItem ( pItem->GetID (), 0 ) ;
		}
	}
}

void CDlgNpcBooth::OnNpcboothBtnBuy1()
{
	if ( m_bEmoney[0] )
	{
		m_dwBuyEmoney = m_nEmoney[0] ;
		m_nBuyIndex = m_nCurBase ;
		CItem* pItem = g_objHero.m_objBooth.GetItemByIndex ( m_nBuyIndex ) ;
		if ( !pItem )
		{
			m_idBuyItem = 0 ;
			return ;
		}
		CDlgNpcBooth::SetBuyItemID ( pItem->GetID () ) ;
		m_bBuyListed = pItem->IsListedType () ? 1 : 0 ;
		CDlgNpcBooth::GetParent ()->PostMessage ( WM_MY_MESSAGE, NBT_MSG_EMONEYBUY, 1 ) ;
	}
	else
		CDlgNpcBooth::BuyItemByIndex ( m_nCurBase ) ;
}

void CDlgNpcBooth::OnNpcboothBtnBuy2()
{
	if ( m_bEmoney[1] )
	{
		m_dwBuyEmoney = m_nEmoney[1] ;
		m_nBuyIndex = m_nCurBase + 1 ;
		CItem* pItem = g_objHero.m_objBooth.GetItemByIndex ( m_nBuyIndex ) ;
		if ( !pItem )
		{
			m_idBuyItem = 0 ;
			return ;
		}
		CDlgNpcBooth::SetBuyItemID ( pItem->GetID () ) ;
		m_bBuyListed = pItem->IsListedType () ? 1 : 0 ;
		CDlgNpcBooth::GetParent ()->PostMessage ( WM_MY_MESSAGE, NBT_MSG_EMONEYBUY, 1 ) ;
	}
	else
		CDlgNpcBooth::BuyItemByIndex ( m_nCurBase + 1 ) ;
}

void CDlgNpcBooth::OnNpcboothBtnBuy3()
{
	if ( m_bEmoney[2] )
	{
		m_dwBuyEmoney = m_nEmoney[2] ;
		m_nBuyIndex = m_nCurBase + 2 ;
		CItem* pItem = g_objHero.m_objBooth.GetItemByIndex ( m_nBuyIndex ) ;
		if ( !pItem )
		{
			m_idBuyItem = 0 ;
			return ;
		}
		CDlgNpcBooth::SetBuyItemID ( pItem->GetID () ) ;
		m_bBuyListed = pItem->IsListedType () ? 1 : 0 ;
		CDlgNpcBooth::GetParent ()->PostMessage ( WM_MY_MESSAGE, NBT_MSG_EMONEYBUY, 1 ) ;
	}
	else
		CDlgNpcBooth::BuyItemByIndex ( m_nCurBase + 2 ) ;
}

void CDlgNpcBooth::OnNpcboothBtnBuy4()
{
	if ( m_bEmoney[3] )
	{
		m_dwBuyEmoney = m_nEmoney[3] ;
		m_nBuyIndex = m_nCurBase + 3 ;
		CItem* pItem = g_objHero.m_objBooth.GetItemByIndex ( m_nBuyIndex ) ;
		if ( !pItem )
		{
			m_idBuyItem = 0 ;
			return ;
		}
		CDlgNpcBooth::SetBuyItemID ( pItem->GetID () ) ;
		m_bBuyListed = pItem->IsListedType () ? 1 : 0 ;
		CDlgNpcBooth::GetParent ()->PostMessage ( WM_MY_MESSAGE, NBT_MSG_EMONEYBUY, 1 ) ;
	}
	else
		CDlgNpcBooth::BuyItemByIndex ( m_nCurBase + 3 ) ;
}

DWORD CDlgNpcBooth::GetBuyEmoney()
{
	return m_dwBuyEmoney ;
}

BOOL CDlgNpcBooth::CheckPrice ( CItem* pItem )
{
	if ( pItem )
	{
		int nValue = pItem->GetPriceValue () ;
		if ( nValue >= 1000 )
		{
			int nPrice = ( int )pItem->GetBoothSellEmoneyPrice () ;
			if ( nPrice <= 0 )
				nPrice = ( int )RoleDataQueryEx()->GetItemPrice4 ( ( unsigned __int64 )( __int64 )( int )pItem->GetBoothSellPrice () ) ;
			if ( nValue > nPrice * 5 )
			{
				CDlgNpcBooth::GetParent ()->PostMessage ( WM_MY_MESSAGE, NBT_MSG_PRICEWARN ) ;
				return false ;
			}
		}
	}
	return true ;
}

void CDlgNpcBooth::BuyCurItem()
{
	if ( m_idBuyItem )
	{
		CItem* pItem = g_objHero.m_objBooth.GetItem ( m_idBuyItem ) ;
		if ( CDlgNpcBooth::CheckStolen ( pItem ) && CDlgNpcBooth::CheckPrice ( pItem ) )
			g_objHero.m_objBooth.BuyItem ( m_idBuyItem, 0 ) ;
	}
}

int CDlgNpcBooth::GetMouseMoveIndex()
{
	if ( m_NpcBoothImaGood1.m_bMouseMove )
		return m_nCurBase ;
	if ( m_NpcBoothImaGood2.m_bMouseMove )
		return m_nCurBase + 1;
	if ( m_NpcBoothImaGood3.m_bMouseMove )
		return m_nCurBase + 2;
	if ( m_NpcBoothImaGood4.m_bMouseMove )
		return m_nCurBase + 3;

	return -1 ;
}

void CDlgNpcBooth::OnBtnHelp()
{
}

void CDlgNpcBooth::OnBtnBuy()
{
	CDlgNpcBooth::GetParent ()->PostMessage ( WM_MY_MESSAGE, NBT_MSG_BUY ) ;
}

void CDlgNpcBooth::OnBtnBanish()
{
	CDlgNpcBooth::GetParent ()->PostMessage ( WM_MY_MESSAGE, NBT_MSG_BANISH ) ;
}

void CDlgNpcBooth::OnBtnPetAuthen()
{
	CDlgNpcBooth::GetParent ()->PostMessage ( WM_MY_MESSAGE, NBT_MSG_PETAUTHEN ) ;
}

void CDlgNpcBooth::OnBtnMyStall()
{
	CDlgNpcBooth::GetParent ()->PostMessage ( WM_MY_MESSAGE, NBT_MSG_MYSTALL ) ;
}

void CDlgNpcBooth::OpenBooth()
{
	EnableWindow ( true ) ;
	m_StaSign.EnableWindow ( false ) ;
	m_StaSignName.EnableWindow ( false ) ;
	m_StaSignKind.EnableWindow ( false ) ;
	m_BtnBuy.EnableWindow ( false ) ;
	m_BtnBanish.EnableWindow ( false ) ;
	m_StaName.EnableWindow ( true ) ;
}

void CDlgNpcBooth::OpenSignBooth()
{
	m_StaSign.EnableWindow ( false ) ;
	m_StaSignName.EnableWindow ( false ) ;
	m_StaSignKind.EnableWindow ( false ) ;
	m_BtnBuy.EnableWindow ( false ) ;
	m_StaName.EnableWindow ( false ) ;
	m_BtnBanish.EnableWindow ( false ) ;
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
	if ( g_objHero.m_dwData5314 )
		m_BtnBanish.EnableWindow ( true ) ;
	else if ( g_objHero.m_wData5310 == 2 && g_objHero.GetSyndicateRank () >= 880 && g_objHero.GetSyndicateRank () <= 1000 )
		m_BtnBanish.EnableWindow ( true ) ;
	char szTitle[255] = "" ;
	sprintf ( szTitle, GameDataSetQuery()->GetStr ( 141749 ), g_objHero.m_objBooth.GetName () ) ;
	m_StaTitle.SetWindowText ( szTitle ) ;
	EnableWindow ( true ) ;
}
