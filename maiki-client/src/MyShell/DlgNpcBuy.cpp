#include "stdafx.h"
#include "MyShell.h"
#include "DlgNpcBuy.h"

#include "Hero.h"
#include "Shop.h"
#include "GamePlayerSet.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	NBY_NPCBUY_CLOSE	= 0x1A ;
const int	NBY_NPCBUY_FIX		= 0x1C ;
const int	NBY_DLG_NPCBUY		= 0x14 ;
const int	NBY_ICON_DROP		= 0x13 ;
const int	NBY_DLG_ALL			= 0x3A ;
const int	NBY_MSG_138			= 0x138 ;

CDlgNpcBuy::CDlgNpcBuy(CWnd* pParent )
	: CMyDialog(CDlgNpcBuy::IDD, pParent)
{
	m_nCurrentAmount = SHOP_AMOUNT ;
	m_IdShopNpc = 0;
	m_nCurPage = 0 ;
	m_pBuyItem = NULL ;
	m_nBuyAmount = 0 ;
}


void CDlgNpcBuy::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1859, m_StaRightLine);
	DDX_Control(pDX, 1861, m_StaTitle);
	DDX_Control(pDX, 1860, m_StaPage);
	DDX_Control(pDX, 1862, m_StaFix);
	DDX_Control(pDX, 1107, m_BtnHelp);
	DDX_Control(pDX, 1125, m_NpcBuySaleGri);
	DDX_Control(pDX, 1104, m_NpcBuyCloseBtn);
	DDX_Control(pDX, 1105, m_NpcBuyFixBtn);
	DDX_Control(pDX, 1114, m_NpcButUpBtn );
	DDX_Control(pDX, 1115,m_NpcButDownBtn ) ;
}

BEGIN_MESSAGE_MAP(CDlgNpcBuy, CMyDialog)
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(1104, OnNpcbuyBtnClose)
	ON_BN_DOUBLECLICKED(1125, OnDoubleclickedNpcbuyGriSale)
	ON_BN_CLICKED(1105, OnNpcbuyBtnFix)
	ON_BN_CLICKED(1114, OnNpcbuyBtnUp)
	ON_BN_CLICKED(1115, OnNpcbuyBtnDown)
	ON_BN_CLICKED(1107, OnBtnHelp)
	ON_WM_RBUTTONDOWN()
END_MESSAGE_MAP()

BOOL CDlgNpcBuy::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	m_nSlideFrom = 1 ;
	CRect rect ;
	CDlgNpcBuy::GetDlgRect ( rect ) ;

	m_NpcBuySaleGri.Init ( rect.left, rect.top, 4, 6, NBY_DLG_NPCBUY );
	m_NpcBuySaleGri.SetShowType ( 1 ) ;

	m_NpcBuyCloseBtn.Init ( rect.left, rect.top, "PublicBtnClose" );
	m_NpcBuyCloseBtn.SetEffectType ( 1 ) ;
	m_NpcBuyFixBtn.Init ( rect.left, rect.top, "ShopFix" );
	m_NpcButUpBtn.Init ( rect.left, rect.top, "PublicBtnPageU" );
	m_NpcButDownBtn.Init ( rect.left, rect.top, "PublicBtnPageD" ) ;
	m_BtnHelp.Init(rect.left,rect.top,"PublicBtnHelp");
	m_BtnHelp.SetEffectType ( 1 ) ;

	m_StaRightLine.Init ( rect.left, rect.top, 1, "ShopRightLine" ) ;
	m_StaRightLine.InsertImage () ;
	m_StaPage.Init ( rect.left, rect.top, 3 ) ;
	m_StaTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaFix.Init ( rect.left, rect.top, 3 ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 50001 ) ) ;
	m_StaFix.SetWindowText ( GameDataSetQuery()->GetStr ( 50002 ) ) ;

	m_strBg = "PublicBG02" ;

	return TRUE;
}

LRESULT CDlgNpcBuy::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if (wParam)
			m_nCurPage = 0 ;
		else
		{
			m_pBuyItem = NULL ;
			CDlgNpcBuy::GetParent ()->PostMessage ( WM_MY_MESSAGE, NBY_MSG_138 ) ;
		}
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgNpcBuy::Show()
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

		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_NpcBuyCloseBtn.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_NpcBuySaleGri.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaRightLine.Show ( m_Pnt.x, m_Pnt.y ) ;

		if(m_nCurrentAmount > SHOP_AMOUNT)
		    m_NpcButUpBtn.Show ( m_Pnt.x, m_Pnt.y ) ;
		if (g_objShop.GetItemAmount () > m_nCurrentAmount)
		    m_NpcButDownBtn.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		int nPageAmount = ( g_objShop.GetItemAmount () - 1 ) / SHOP_AMOUNT + 1 ;
		char szPage[16] ;
		sprintf ( szPage, "%d/%d", ( m_nCurPage < nPageAmount ) ? m_nCurPage + 1 : nPageAmount, nPageAmount ) ;
		m_StaPage.SetWindowText ( szPage ) ;
		m_StaPage.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_NpcBuyFixBtn.IsWindowEnabled () )
		{
			m_NpcBuyFixBtn.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_StaFix.Show ( m_Pnt.x, m_Pnt.y ) ;
		}
	}
	return true ;
}

void CDlgNpcBuy::OnNpcbuyBtnClose()
{
	CloseShop() ;
	CDlgNpcBuy::GetParent ()->PostMessage ( WM_MY_MESSAGE, NBY_NPCBUY_CLOSE ) ;
	CDlgNpcBuy::EnableWindow( false ) ;
}

int CDlgNpcBuy::OpenShop(OBJID idNpc)
{
	if ( !g_objShop.Open( idNpc ) )
		return 0 ;
	else
		m_IdShopNpc = idNpc;
	m_NpcBuyFixBtn.EnableWindow ( true ) ;
	if ( g_objShop.GetShopType () & 1 )
		m_NpcBuyFixBtn.EnableWindow ( false ) ;
	int nType=0;
	DWORD dwItemAmount = g_objShop.GetItemAmount () ;
	int nRealAmount = ( dwItemAmount > SHOP_AMOUNT ) ? SHOP_AMOUNT : dwItemAmount ;
	for ( int i = 0; i < nRealAmount; i++ )
	{
		CItem *pItem = g_objShop.GetItem( i ) ;
		if ( pItem != NULL )
		{
			OBJID ItemTypeID = pItem->GetTypeID() ;
			if (nType==0)
				nType = pItem->GetSubType()/10000;
			int nIndex = m_NpcBuySaleGri.InsertIcon ( 1, 1, ItemTypeID, i, ICON_TYPE_SHOP, true ) ;
			m_NpcBuySaleGri.SetIconRealID( nIndex, pItem->GetID() ) ;
		}
	}
	return nType ;
}

void CDlgNpcBuy::CloseShop()
{
	g_objShop.Close() ;
	m_NpcBuySaleGri.RemoveIcon ( 0, 0, true ) ;
	m_IdShopNpc = 0;
	m_nCurrentAmount = SHOP_AMOUNT ;
}

void CDlgNpcBuy::OnDoubleclickedNpcbuyGriSale()
{
}

void CDlgNpcBuy::OnNpcbuyBtnFix()
{
	if (g_objPlayerSet.GetPlayer(m_IdShopNpc) != NULL)
		CDlgNpcBuy::GetParent ()->PostMessage ( WM_MY_MESSAGE, NBY_NPCBUY_FIX ,NBY_DLG_NPCBUY) ;
}

void CDlgNpcBuy::OnNpcbuyBtnUp()
{
	if ( m_nCurrentAmount > SHOP_AMOUNT )
	{
		m_NpcBuySaleGri.RemoveIcon ( 0, 0, true ) ;
		m_nCurrentAmount -= SHOP_AMOUNT ;
		for ( int i = m_nCurrentAmount - SHOP_AMOUNT; i < m_nCurrentAmount; i++ )
		{
			CItem *pItem = g_objShop.GetItem( i ) ;
			if ( pItem != NULL )
			{
				OBJID ItemTypeID = pItem->GetTypeID() ;
				int nIndex = m_NpcBuySaleGri.InsertIcon ( 1, 1, ItemTypeID, i, ICON_TYPE_SHOP, true ) ;
				m_NpcBuySaleGri.SetIconRealID( nIndex, pItem->GetID() ) ;
			}
		}
		m_nCurPage-- ;
	}
}

void CDlgNpcBuy::OnNpcbuyBtnDown()
{
	DWORD dwAmount = g_objShop.GetItemAmount () ;
	if ( dwAmount > m_nCurrentAmount )
	{
		m_NpcBuySaleGri.RemoveIcon ( 0, 0, true ) ;
		m_nCurrentAmount += SHOP_AMOUNT ;
		int nNextAmount = ( dwAmount > m_nCurrentAmount ) ? m_nCurrentAmount : dwAmount ;
		for ( int i = m_nCurrentAmount - SHOP_AMOUNT; i < nNextAmount; i++ )
		{
			CItem *pItem = g_objShop.GetItem( i ) ;
			if ( pItem != NULL )
			{
				OBJID ItemTypeID = pItem->GetTypeID() ;
				int nIndex = m_NpcBuySaleGri.InsertIcon ( 1, 1, ItemTypeID, i, ICON_TYPE_SHOP, true ) ;
				m_NpcBuySaleGri.SetIconRealID( nIndex, pItem->GetID() ) ;
			}
		}
		m_nCurPage++ ;
	}
}

void CDlgNpcBuy::OnBtnHelp()
{
}

void CDlgNpcBuy::OnCloseB()
{
	CDlgNpcBuy::OnNpcbuyBtnClose();
}

void CDlgNpcBuy::OnRButtonDown(UINT nFlags, CPoint point)
{
	if (g_bPickUp)
		CDlgNpcBuy::GetParent()->PostMessage(WM_MY_MESSAGE,NBY_ICON_DROP,NBY_DLG_ALL);
	CMyDialog::OnRButtonDown(nFlags, point);
}

void CDlgNpcBuy::ReSetShop()
{
	m_nCurPage = 0 ;
	m_nCurrentAmount = SHOP_AMOUNT ;
	m_NpcBuySaleGri.RemoveIcon ( 0, 0, true ) ;
	DWORD dwItemAmount = g_objShop.GetItemAmount () ;
	int nRealAmount = ( dwItemAmount > SHOP_AMOUNT ) ? SHOP_AMOUNT : dwItemAmount ;
	for ( int i = 0; i < nRealAmount; i++ )
	{
		CItem *pItem = g_objShop.GetItem( i ) ;
		if ( pItem != NULL )
		{
			OBJID ItemTypeID = pItem->GetTypeID() ;
			int nIndex = m_NpcBuySaleGri.InsertIcon ( 1, 1, ItemTypeID, i, ICON_TYPE_SHOP, true ) ;
			m_NpcBuySaleGri.SetIconRealID( nIndex, pItem->GetID() ) ;
		}
	}
}

int CDlgNpcBuy::GetShopType4 ()
{
	return g_objShop.GetShopType () & 4 ;
}
