#include "stdafx.h"
#include "myshell.h"
#include "DlgStoneShop.h"

#include "Hero.h"
#include "3DGameMap.h"
#include "Item.h"
#include "Shop.h"
#include "ShopData.h"
#include "3DRoleDataEx.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"
#include <stdio.h>
#include <string.h>
#include <vector>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgStoneShop::CDlgStoneShop(CWnd* pParent )
	: CMyDialog(CDlgStoneShop::IDD, pParent)
{
	m_nPageAmount = 0 ;
	m_nCurPage = 0 ;
	m_pBuyItem = NULL ;
	m_nBuyAmount = 0 ;
	m_nPageEnd = 48 ;
	m_nPageKind = -1 ;
	m_dwData164A8 = 0 ;
	m_pStaRecommend[0] = NULL ;
	m_pStaRecommend[1] = NULL ;
	m_pStaRecommend[2] = NULL ;
	m_pChkPage[0] = NULL ;
	m_pChkPage[1] = NULL ;
	m_pChkPage[2] = NULL ;
	m_pChkPage[3] = NULL ;
}


void CDlgStoneShop::DoDataExchange(CDataExchange* pDX)
{
	DDX_Control(pDX, 2422, m_BtnAuctionDepot);
	DDX_Control(pDX, 2421, m_BtnWantedInfo);
	DDX_Control(pDX, 2420, m_BtnSalePet);
	DDX_Control(pDX, 2419, m_BtnRecruit);
	DDX_Control(pDX, 2418, m_BtnBar4);
	DDX_Control(pDX, 2417, m_BtnBar3);
	DDX_Control(pDX, 2416, m_BtnBar2);
	DDX_Control(pDX, 2400, m_BtnBar1);
	DDX_Control(pDX, 2406, m_GriRecommend3);
	DDX_Control(pDX, 2405, m_GriRecommend2);
	DDX_Control(pDX, 2404, m_GriRecommend1);
	DDX_Control(pDX, 2403, m_StaRecommend3);
	DDX_Control(pDX, 2402, m_StaRecommend2);
	DDX_Control(pDX, 2401, m_StaRecommend1);
	DDX_Control(pDX, 1621, m_StaPage);
	DDX_Control(pDX, 2408, m_GriGoods);
	DDX_Control(pDX, 2414, m_ChkItem);
	DDX_Control(pDX, 2412, m_ChkEquipment);
	DDX_Control(pDX, 2413, m_ChkEgg);
	DDX_Control(pDX, 2415, m_ChkAll);
	DDX_Control(pDX, 2411, m_BtnPageRight);
	DDX_Control(pDX, 2410, m_BtnPageLeft);
	DDX_Control(pDX, 2407, m_BtnShopBar);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 2409, m_BtnBuyPet);
	DDX_Control(pDX, 1180, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgStoneShop, CMyDialog)
	ON_BN_CLICKED(2414, OnChkItem)
	ON_BN_CLICKED(2413, OnChkEgg)
	ON_BN_CLICKED(2412, OnChkEquipment)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(2409, OnBtnBuyPet)
	ON_BN_CLICKED(2410, OnBtnPageLeft)
	ON_BN_CLICKED(2411, OnBtnPageRight)
	ON_WM_RBUTTONDOWN()
	ON_BN_CLICKED(2415, OnChkAll)
	ON_BN_CLICKED(2419, OnBtnRecruit)
	ON_BN_CLICKED(2420, OnBtnSalePet)
	ON_BN_CLICKED(2421, OnBtnWantedInfo)
	ON_BN_CLICKED(2422, OnBtnAuctionDepot)
END_MESSAGE_MAP()

LRESULT CDlgStoneShop::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE && !wParam )
	{
		m_pBuyItem = NULL ;
		CDlgStoneShop::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x138, 0 ) ;
	}
	return CMyDialog::WindowProc ( message, wParam, lParam ) ;
}

BOOL CDlgStoneShop::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	CRect rect ;
	this->GetDlgRect ( rect ) ;
	m_nSlideFrom = 1 ;
	m_BtnBar1.Init ( rect.left, rect.top, "", 0, 0, "NULL", 0 ) ;
	m_BtnBar2.Init ( rect.left, rect.top, "", 0, 0, "NULL", 0 ) ;
	m_BtnBar3.Init ( rect.left, rect.top, "", 0, 0, "NULL", 0 ) ;
	m_BtnBar4.Init ( rect.left, rect.top, "", 0, 0, "NULL", 0 ) ;
	m_BtnShopBar.Init ( rect.left, rect.top, "", 0, 0, "NULL", 0 ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "stoneshophelpbtn", 0, 0, "NULL", 0 ) ;
	m_BtnClose.Init ( rect.left, rect.top, "stoneshopclosebtn", 0, 0, "NULL", 0 ) ;
	m_GriRecommend1.Init ( rect.left, rect.top, 1, 1, 0x8A ) ;
	m_GriRecommend2.Init ( rect.left, rect.top, 1, 1, 0x8B ) ;
	m_GriRecommend3.Init ( rect.left, rect.top, 1, 1, 0x8C ) ;
	m_pGriRecommend[2] = &m_GriRecommend3 ;
	m_pGriRecommend[1] = &m_GriRecommend2 ;
	m_pGriRecommend[0] = &m_GriRecommend1 ;
	for ( int i = 0 ; i < 3 ; i++ )
		m_pGriRecommend[i]->SetWndSize ( true ) ;
	m_StaRecommend1.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_StaRecommend2.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_StaRecommend3.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_StaRecommend1.SetFontName ( 1 ) ;
	m_StaRecommend2.SetFontName ( 1 ) ;
	m_StaRecommend3.SetFontName ( 1 ) ;
	m_pStaRecommend[1] = &m_StaRecommend2 ;
	m_pStaRecommend[2] = &m_StaRecommend3 ;
	m_pStaRecommend[0] = &m_StaRecommend1 ;
	for ( int j = 0 ; j < 3 ; j++ )
	{
		m_pStaRecommend[j]->SetFontColor ( 0xC69608 ) ;
		m_pStaRecommend[j]->EnableWindow ( false ) ;
	}
	m_GriGoods.Init ( rect.left, rect.top, 8, 6, 0x89 ) ;
	m_GriGoods.ReSetGridSpace ( 5, 5 ) ;
	m_BtnPageLeft.Init ( rect.left, rect.top, "goodstrunupbtn", 0, 0, "NULL", 0 ) ;
	m_BtnPageRight.Init ( rect.left, rect.top, "goodstrundownbtn", 0, 0, "NULL", 0 ) ;
	m_StaPage.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaPage.SetFontName ( 1 ) ;
	m_ChkAll.Init ( rect.left, rect.top, "allgoodsbtn", 2, "NULL" ) ;
	m_ChkItem.Init ( rect.left, rect.top, "itemgoodsbtn", 2, "NULL" ) ;
	m_ChkEgg.Init ( rect.left, rect.top, "egggoodsbtn", 2, "NULL" ) ;
	m_ChkEquipment.Init ( rect.left, rect.top, "equipmentgoodsbtn", 2, "NULL" ) ;
	m_pChkPage[0] = &m_ChkEquipment ;
	m_pChkPage[1] = &m_ChkEgg ;
	m_pChkPage[2] = &m_ChkItem ;
	m_pChkPage[3] = &m_ChkAll ;
	m_BtnBuyPet.Init ( rect.left, rect.top, "ssbuypet", 0, 0, "NULL", 0 ) ;
	m_BtnSalePet.Init ( rect.left, rect.top, "sssalepet", 0, 0, "NULL", 0 ) ;
	m_BtnWantedInfo.Init ( rect.left, rect.top, "ssissueinfo", 0, 0, "NULL", 0 ) ;
	m_BtnAuctionDepot.Init ( rect.left, rect.top, "ssroupdepot", 0, 0, "NULL", 0 ) ;
	m_BtnRecruit.Init ( rect.left, rect.top, "EmoneyRecruit", 0, 0, "NULL", 0 ) ;
	m_strBg = "recommendBG" ;
	return TRUE ;
}

BOOL CDlgStoneShop::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_NORMAL ) ;
		if ( pShowAni == NULL )
			return false ;
		CRect rect ;
		::GetWindowRect ( m_BtnBar1.m_hWnd, rect ) ;
		this->ScreenToClient ( rect ) ;
		pShowAni->Show ( 0, m_Pnt.x + rect.left, m_Pnt.y + rect.top ) ;
		::GetWindowRect ( m_BtnBar2.m_hWnd, rect ) ;
		this->ScreenToClient ( rect ) ;
		pShowAni->Show ( 1, m_Pnt.x + rect.left, m_Pnt.y + rect.top ) ;
		::GetWindowRect ( m_BtnBar3.m_hWnd, rect ) ;
		this->ScreenToClient ( rect ) ;
		pShowAni->Show ( 2, m_Pnt.x + rect.left, m_Pnt.y + rect.top ) ;
		::GetWindowRect ( m_BtnBar4.m_hWnd, rect ) ;
		this->ScreenToClient ( rect ) ;
		pShowAni->Show ( 3, m_Pnt.x + rect.left, m_Pnt.y + rect.top ) ;

		pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			"stoneshopBG",
			EXIGENCE_NORMAL ) ;
		if ( pShowAni == NULL )
			return false ;
		::GetWindowRect ( m_BtnShopBar.m_hWnd, rect ) ;
		this->ScreenToClient ( rect ) ;
		pShowAni->Show ( 0, m_Pnt.x + rect.left, m_Pnt.y + rect.top ) ;

		m_BtnBar1.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnBar2.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnBar3.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnBar4.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaRecommend1.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaRecommend2.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaRecommend3.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_GriGoods.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_GriRecommend1.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_GriRecommend2.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_GriRecommend3.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ChkAll.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ChkEgg.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ChkEquipment.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ChkItem.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaPage.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnPageLeft.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnPageRight.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnBuyPet.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnAuctionDepot.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnWantedInfo.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnSalePet.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnRecruit.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

void CDlgStoneShop::OpenShop( OBJID idNpc )
{
	if ( g_objShop.Open ( idNpc ) )
	{
		this->SetPageKind ( 3 ) ;
		this->ShowFirstPage ( 3 ) ;
		this->ShowRecommend () ;
	}
}

void CDlgStoneShop::OnChkAll()
{
	this->SetPageKind ( 3 ) ;
	this->ShowFirstPage ( 3 ) ;
}

void CDlgStoneShop::OnChkItem()
{
	this->SetPageKind ( 2 ) ;
	this->ShowFirstPage ( 2 ) ;
}

void CDlgStoneShop::OnChkEgg()
{
	this->SetPageKind ( 1 ) ;
	this->ShowFirstPage ( 1 ) ;
}

void CDlgStoneShop::OnChkEquipment()
{
	this->SetPageKind ( 0 ) ;
	this->ShowFirstPage ( 0 ) ;
}

void CDlgStoneShop::SetPageKind( int nKind )
{
	if ( nKind > 3 )
		return ;
	for ( int i = 0 ; i < 4 ; i++ )
		m_pChkPage[i]->SetCheckValue ( 0 ) ;
	m_pChkPage[nKind]->SetCheckValue ( 1 ) ;
	m_nPageKind = nKind ;
	m_nPageEnd = 48 ;
	m_nCurPage = 0 ;
	m_nPageAmount = g_objShopData.GetRecommendAmount ( nKind ) / 48 + 1 ;
	if ( g_objShopData.GetRecommendAmount ( nKind ) % 48 == 0 )
		m_nPageAmount-- ;
	this->ShowPage ( 0 ) ;
}

void CDlgStoneShop::OnBtnClose()
{
	this->CloseShop () ;
	CDlgStoneShop::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x150, 0 ) ;
	CMyDialog::EnableWindow ( false ) ;
}

void CDlgStoneShop::OnBtnHelp()
{
}

void CDlgStoneShop::OnBtnBuyPet()
{
	CDlgStoneShop::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x152, 0 ) ;
}

void CDlgStoneShop::OnBtnPageLeft()
{
	switch ( m_nPageKind )
	{
	case 0:
		this->TurnPage ( 0, 1 ) ;
		break ;
	case 1:
		this->TurnPage ( 1, 1 ) ;
		break ;
	case 2:
		this->TurnPage ( 2, 1 ) ;
		break ;
	case 3:
		this->TurnPage ( 3, 1 ) ;
		break ;
	}
}

void CDlgStoneShop::OnBtnPageRight()
{
	switch ( m_nPageKind )
	{
	case 0:
		this->TurnPage ( 0, 0 ) ;
		break ;
	case 1:
		this->TurnPage ( 1, 0 ) ;
		break ;
	case 2:
		this->TurnPage ( 2, 0 ) ;
		break ;
	case 3:
		this->TurnPage ( 3, 0 ) ;
		break ;
	}
}

void CDlgStoneShop::OnRButtonDown(UINT nFlags, CPoint point)
{
	if ( g_bPickUp )
		CDlgStoneShop::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x13, 0x3A ) ;
	CMyDialog::OnRButtonDown ( nFlags, point ) ;
}

void CDlgStoneShop::ShowGoods( int nKind, int nBegin, int nEnd )
{
	std::vector<ShopRecommendInfo*> setInfo ;
	std::vector<CItem*> setItem ;
	DWORD dwAmount = g_objShop.GetItemAmount () ;
	for ( DWORD i = 0 ; i < dwAmount ; i++ )
	{
		CItem* pItem = g_objShop.GetItem ( i ) ;
		ShopRecommendInfo* pInfo = g_objShopData.GetRecommendInfo ( i ) ;
		if ( pItem == NULL || pInfo == NULL )
			continue ;
		if ( _stricmp ( pInfo->szType, "recommend" ) == 0 )
			continue ;
		switch ( nKind )
		{
		case 0:
			if ( _stricmp ( pInfo->szType, "equipment" ) == 0 )
			{
				setInfo.push_back ( pInfo ) ;
				setItem.push_back ( pItem ) ;
			}
			break ;
		case 1:
			if ( _stricmp ( pInfo->szType, "egg" ) == 0 )
			{
				setInfo.push_back ( pInfo ) ;
				setItem.push_back ( pItem ) ;
			}
			break ;
		case 2:
			if ( _stricmp ( pInfo->szType, "item" ) == 0 )
			{
				setInfo.push_back ( pInfo ) ;
				setItem.push_back ( pItem ) ;
			}
			break ;
		case 3:
			setInfo.push_back ( pInfo ) ;
			setItem.push_back ( pItem ) ;
			break ;
		}
	}
	m_GriGoods.RemoveIcon ( 0, 0, true ) ;
	UINT uSize = setInfo.size () ;
	int nFrom = ( ( UINT )nBegin < uSize ) ? nBegin : uSize ;
	int nTo = ( ( UINT )nEnd < uSize ) ? nEnd : uSize ;
	for ( int n = nFrom ; n < nTo ; n++ )
	{
		ShopRecommendInfo* pInfo = setInfo[n] ;
		CItem* pItem = setItem[n] ;
		if ( pInfo == NULL || pItem == NULL )
			continue ;
		int nIndex = m_GriGoods.InsertIcon ( 1, 1, pItem->GetTypeID (), n, ICON_TYPE_SHOP, true ) ;
		if ( _stricmp ( pInfo->szData44, "hot" ) == 0 )
			m_GriGoods.AddIconEffectByIndex ( nIndex, "hotsale" ) ;
		if ( _stricmp ( pInfo->szData84, "new" ) == 0 )
			m_GriGoods.AddIconEffectByIndex ( nIndex, "newsale" ) ;
	}
}

void CDlgStoneShop::ShowRecommend()
{
	for ( int i = 0 ; i < 3 ; i++ )
		m_pGriRecommend[i]->RemoveIcon ( 0, 0, true ) ;
	DWORD dwAmount = g_objShop.GetItemAmount () ;
	int nPlace = -1 ;
	for ( DWORD j = 0 ; j < dwAmount ; j++ )
	{
		CItem* pItem = g_objShop.GetItem ( j ) ;
		ShopRecommendInfo* pInfo = g_objShopData.GetRecommendInfo ( j ) ;
		if ( pItem == NULL || pInfo == NULL )
			continue ;
		if ( _stricmp ( pInfo->szType, "recommend" ) != 0 )
			continue ;
		nPlace++ ;
		if ( nPlace < 0 || nPlace > 2 )
			return ;
		int nIndex = m_pGriRecommend[nPlace]->InsertIcon ( 1, 1, pItem->GetTypeID (), j, ICON_TYPE_SHOP, true ) ;
		m_pGriRecommend[nPlace]->SetIconRealID ( nIndex, pItem->GetID () ) ;
		if ( _stricmp ( pInfo->szDataC4, "null" ) != 0 )
		{
			if ( strcmp ( GameDataSetQuery()->GetVersionInfo (), "English" ) == 0 )
				::ReplaceString ( pInfo->szDataC4, '~', ' ' ) ;
			m_pStaRecommend[nPlace]->SetWindowText ( pInfo->szDataC4 ) ;
			m_pStaRecommend[nPlace]->EnableWindow ( true ) ;
		}
	}
}

void CDlgStoneShop::CloseShop()
{
	g_objShop.Close () ;
	m_GriGoods.RemoveIcon ( 0, 0, true ) ;
	for ( int i = 0 ; i < 3 ; i++ )
		m_pGriRecommend[i]->RemoveIcon ( 0, 0, true ) ;
	m_nPageEnd = 48 ;
}

BOOL CDlgStoneShop::GetMouseGrid( int* pIndex )
{
	CPoint pt ;
	::GetCursorPos ( &pt ) ;
	::ScreenToClient ( m_hWnd, &pt ) ;
	for ( int i = 0 ; i < 3 ; i++ )
	{
		CRect rect ;
		::GetWindowRect ( m_pGriRecommend[i]->m_hWnd, rect ) ;
		this->ScreenToClient ( rect ) ;
		if ( ::PtInRect ( rect, pt ) )
		{
			*pIndex = i ;
			return true ;
		}
	}
	return false ;
}

void CDlgStoneShop::TurnPage( int nKind, int nDir )
{
	if ( nDir == 0 )
	{
		int nAmount = g_objShopData.GetRecommendAmount ( nKind ) ;
		if ( ( UINT )nAmount > ( UINT )m_nPageEnd )
		{
			m_nPageEnd += 48 ;
			int nEnd = ( ( UINT )nAmount > ( UINT )m_nPageEnd ) ? m_nPageEnd : nAmount ;
			this->ShowGoods ( nKind, m_nPageEnd - 48, nEnd ) ;
			this->ShowPage ( 0 ) ;
		}
	}
	else if ( nDir == 1 )
	{
		if ( m_nPageEnd > 48 )
		{
			m_nPageEnd -= 48 ;
			this->ShowGoods ( nKind, m_nPageEnd - 48, m_nPageEnd ) ;
			this->ShowPage ( 1 ) ;
		}
	}
}

void CDlgStoneShop::ShowPage( int nDir )
{
	char szPage[256] = "" ;
	if ( nDir == 0 || nDir == 1 )
	{
		IGameDataSet* pDataSetLast = GameDataSetQuery () ;
		IGameDataSet* pDataSetFirst = GameDataSetQuery () ;
		if ( nDir == 0 )
			m_nCurPage++ ;
		else
			m_nCurPage-- ;
		const char* pszLast = pDataSetLast->GetStr ( 160162 ) ;
		const char* pszFirst = pDataSetFirst->GetStr ( 160162 ) ;
		sprintf ( szPage, "%d%s/%d%s", m_nCurPage, pszFirst, m_nPageAmount, pszLast ) ;
	}
	m_StaPage.SetWindowText ( szPage ) ;
}

void CDlgStoneShop::ShowFirstPage( int nKind )
{
	int nAmount = g_objShopData.GetRecommendAmount ( nKind ) ;
	if ( ( UINT )nAmount > 48 )
		nAmount = 48 ;
	this->ShowGoods ( nKind, 0, nAmount ) ;
}

void CDlgStoneShop::RefreshGoods( int nKind )
{
	int nAmount = g_objShopData.GetRecommendAmount ( nKind ) ;
	if ( ( UINT )nAmount > ( UINT )m_nPageEnd )
		nAmount = m_nPageEnd ;
	this->ShowGoods ( nKind, m_nPageEnd - 48, nAmount ) ;
}

void CDlgStoneShop::OnBtnRecruit()
{
	CDlgStoneShop::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x197, 0 ) ;
}

void CDlgStoneShop::OnBtnSalePet()
{
	CDlgStoneShop::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x154, 0 ) ;
}

void CDlgStoneShop::OnBtnWantedInfo()
{
	CDlgStoneShop::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x153, 0 ) ;
}

void CDlgStoneShop::OnBtnAuctionDepot()
{
	if ( g_objGameMap.GetType () & 0x100000 )
	{
		::PostCmd ( CMD_NORMAL + 197, 161656 ) ;
		return ;
	}
	DWORD idVip = RoleDataQueryEx()->GetVip ( 9 ) ;
	if ( idVip )
	{
		g_objHero.SetData1C60 ( idVip, 0 ) ;
		CDlgStoneShop::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x16A, 0 ) ;
	}
}
