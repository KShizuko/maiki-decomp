#include "stdafx.h"
#include "myshell.h"
#include "DlgCoatTrade.h"
#include "Hero.h"
#include "Item.h"
#include "Shop.h"
#include "ShopData.h"
#include "GameMsg.h"
#include <algorithm>

#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	COAT_PAGE_AMOUNT	= 12 ;

CDlgCoatTrade::CDlgCoatTrade(CWnd* pParent )
	: CMyDialog(CDlgCoatTrade::IDD, pParent)
{
}


void CDlgCoatTrade::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2231, m_StaPage);
	DDX_Control(pDX, 2416, m_BtnClose);
	DDX_Control(pDX, 2415, m_BtnHelp);
	DDX_Control(pDX, 2230, m_StaCost);
	DDX_Control(pDX, 2229, m_StaOldPrice);
	DDX_Control(pDX, 2228, m_StaOldName);
	DDX_Control(pDX, 2227, m_StaInput);
	DDX_Control(pDX, 2226, m_StaNewPrice);
	DDX_Control(pDX, 2225, m_StaNewName);
	DDX_Control(pDX, 2414, m_BtnPageR);
	DDX_Control(pDX, 2413, m_BtnPageL);
	DDX_Control(pDX, 2405, m_ImgOld);
	DDX_Control(pDX, 2404, m_ImgNew);
	DDX_Control(pDX, 2408, m_GridCoat);
	DDX_Control(pDX, 2412, m_BtnTrade);
}


BEGIN_MESSAGE_MAP(CDlgCoatTrade, CMyDialog)
	ON_BN_CLICKED(2413, OnBtnPageL)
	ON_BN_CLICKED(2414, OnBtnPageR)
	ON_BN_CLICKED(2412, OnBtnTrade)
	ON_BN_CLICKED(2416, OnBtnClose)
END_MESSAGE_MAP()

BOOL CDlgCoatTrade::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_nSlideFrom = 1 ;
	m_GridCoat.Init(rect.left, rect.top, 4, 3, 0x9C);
	m_GridCoat.ReSetGridSpace(15, 22);

	m_ImgOld.Init(rect.left, rect.top, NULL, 0x0E, -1, "NULL");
	m_ImgOld.SetItemPos(0x9C);
	m_ImgNew.Init(rect.left, rect.top, NULL, 0x0B, -1, "NULL");
	m_ImgNew.SetItemPos(0x9C);

	m_BtnTrade.Init(rect.left, rect.top, "CoatTradeBtn");

	m_StaCost.Init(rect.left, rect.top, 3);
	m_StaCost.SetStaticPosType(0);
	m_StaOldPrice.Init(rect.left, rect.top, 3);
	m_StaOldPrice.SetStaticPosType(0);
	m_StaOldName.Init(rect.left, rect.top, 3);
	m_StaOldName.SetStaticPosType(0);
	m_StaInput.Init(rect.left, rect.top, 3);
	m_StaInput.SetStaticPosType(0);
	m_StaPage.Init(rect.left, rect.top, 3);
	m_StaPage.SetStaticPosType(0);
	m_StaInput.SetWindowText(GameDataSetQuery()->GetStr(129402));
	m_StaNewPrice.Init(rect.left, rect.top, 3);
	m_StaNewPrice.SetStaticPosType(0);
	m_StaNewName.Init(rect.left, rect.top, 3);
	m_StaNewName.SetStaticPosType(0);

	m_BtnPageR.Init(rect.left, rect.top, "CoatPageR");
	m_BtnPageL.Init(rect.left, rect.top, "CoatPageL");
	m_BtnClose.Init(rect.left, rect.top, "CoatClose");
	m_BtnHelp.Init(rect.left, rect.top, "CoatHelp");

	m_strBg = "CoatTradeBG";
	return TRUE;
}

BOOL CDlgCoatTrade::Show()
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
		m_BtnTrade.Show ( m_Pnt.x, m_Pnt.y ) ;

		if ( m_ImgNew.GetImageLoadState () && m_ImgOld.GetImageLoadState () )
		{
			CItem* pNew = NULL ;
			UINT i ;
			for ( i = 0 ; i < m_setItem.size () ; i++ )
			{
				pNew = m_setItem[i] ;
				if ( pNew && pNew->GetTypeID () == ( OBJID )m_ImgNew.GetImageTypeID () )
					break ;
			}
			CItem* pOld = g_objHero.GetItem ( m_ImgOld.GetImageRealID (), true ) ;
			if ( pNew && pOld && i != m_setItem.size () )
			{
				int nCost = pNew->m_infoType.dwData188 - pOld->m_infoType.dwData188 * 70 / 100 ;
				if ( nCost < 0 )
					nCost = 0 ;
				char szCost[256] ;
				sprintf ( szCost, GameDataSetQuery()->GetStr ( 129401 ), nCost ) ;
				m_StaCost.SetWindowText ( szCost ) ;
				m_StaCost.Show ( m_Pnt.x, m_Pnt.y ) ;
			}
		}
		m_StaOldPrice.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaOldName.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_ImgNew.GetImageLoadState () && !m_ImgOld.GetImageLoadState () )
			m_StaInput.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaNewPrice.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaNewName.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnPageR.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnPageL.Show ( m_Pnt.x, m_Pnt.y ) ;

		if ( m_ImgOld.GetImageLoadState () && !g_objHero.GetItem ( m_ImgOld.GetImageRealID (), true ) )
		{
			m_ImgOld.RemoveImage () ;
			m_StaCost.SetWindowText ( "" ) ;
			m_StaOldPrice.SetWindowText ( "" ) ;
			m_StaOldName.SetWindowText ( "" ) ;
			m_bEditable = 1 ;
			GetParent ()->PostMessage ( WM_MY_MESSAGE, 484, 0 ) ;
		}
		m_ImgOld.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgNew.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_GridCoat.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;

		char szPage[64] = "" ;
		sprintf ( szPage, "%d/%d", m_nPage + 1, m_setItem.size () / COAT_PAGE_AMOUNT + 1 ) ;
		m_StaPage.SetWindowText ( szPage ) ;
		m_StaPage.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

void CDlgCoatTrade::FillGrid ()
{
	for ( int i = m_nPage * COAT_PAGE_AMOUNT ; i < ( m_nPage + 1 ) * COAT_PAGE_AMOUNT ; i++ )
	{
		if ( ( UINT )i >= m_setItem.size () )
			break ;
		CItem* pItem = m_setItem[i] ;
		if ( pItem )
			m_GridCoat.InsertIcon ( 1, 1, pItem->GetTypeID (), i, 5, true ) ;
	}
}

bool CDlgCoatTrade::GreaterPrice ( CItem* pItem1, CItem* pItem2 )
{
	if ( pItem1 && pItem2 )
		return pItem2->m_infoType.dwData188 < pItem1->m_infoType.dwData188 ;
	return false ;
}

void CDlgCoatTrade::BuildList ()
{
	this->Clear () ;
	m_nPage = 0 ;
	m_idPending = 0 ;
	if ( !g_objShop.Open ( 1207 ) )
		return ;

	std::vector<ShopRecommendInfo*> setInfo ;
	UINT uAmount = g_objShop.GetItemAmount () ;
	for ( UINT i = 0 ; i < uAmount ; i++ )
	{
		CItem* pItem = g_objShop.GetItem ( i ) ;
		ShopRecommendInfo* pInfo = g_objShopData.GetRecommendInfo ( i ) ;
		if ( pItem && pInfo
			&& _stricmp ( pInfo->szType, "recommend" ) != 0
			&& _stricmp ( pInfo->szType, "equipment" ) == 0
			&& pItem->GetSort () == 14 )
		{
			setInfo.push_back ( pInfo ) ;
			m_setItem.push_back ( pItem ) ;
		}
	}

	std::sort ( m_setItem.begin (), m_setItem.end (), CDlgCoatTrade::GreaterPrice ) ;
	this->FillGrid () ;
}

void CDlgCoatTrade::Clear ()
{
	m_bEditable = 1 ;
	m_setItem.erase ( m_setItem.begin (), m_setItem.end () ) ;
	m_ImgOld.RemoveImage () ;
	m_ImgNew.RemoveImage () ;
	m_GridCoat.RemoveIcon ( 0, 0, true ) ;
	m_StaCost.SetWindowText ( "" ) ;
	m_StaOldPrice.SetWindowText ( "" ) ;
	m_StaOldName.SetWindowText ( "" ) ;
	m_StaNewPrice.SetWindowText ( "" ) ;
	m_StaNewName.SetWindowText ( "" ) ;
}

void CDlgCoatTrade::SetNewType ( OBJID idType )
{
	if ( !m_bEditable || !idType )
		return ;
	CItem* pNew = NULL ;
	UINT i ;
	for ( i = 0 ; i < m_setItem.size () ; i++ )
	{
		pNew = m_setItem[i] ;
		if ( pNew && pNew->GetTypeID () == idType )
			break ;
	}
	if ( i == m_setItem.size () )
		return ;
	m_StaNewName.SetWindowText ( pNew->GetName () ) ;
	char szPrice[256] = "" ;
	DWORD dwPrice = pNew->m_infoType.dwData188 ;
	sprintf ( szPrice, GameDataSetQuery()->GetStr ( 129400 ), dwPrice ) ;
	m_StaNewPrice.SetWindowText ( szPrice ) ;
	m_ImgNew.InsertImage ( NULL, pNew->GetID (), idType, true, 0xFF ) ;
}

void CDlgCoatTrade::SetOldItem ( OBJID idItem )
{
	if ( !m_bEditable || !idItem )
		return ;
	CItem* pItem = g_objHero.GetItem ( idItem, true ) ;
	if ( !pItem || pItem->GetSort () != 14 )
		return ;
	if ( pItem->TestStatus ( 0x40 ) )
	{
		::PostCmd ( CMD_NORMAL + 197, 127306 ) ;
		return ;
	}
	if ( pItem->TestData340 ( 2 ) || pItem->TestData340 ( 4 ) )
	{
		::PostCmd ( CMD_NORMAL + 197, 161476 ) ;
		return ;
	}
	if ( pItem->m_dwData390 != 0 )
	{
		::PostCmd ( CMD_NORMAL + 2003, pItem->GetID () ) ;
		return ;
	}
	m_ImgOld.InsertImage ( NULL, pItem->GetID (), pItem->GetTypeID (), false, 0xFF ) ;
	char szPrice[256] = "" ;
	DWORD dwPrice = pItem->m_infoType.dwData188 ;
	sprintf ( szPrice, GameDataSetQuery()->GetStr ( 129400 ), dwPrice ) ;
	m_StaOldPrice.SetWindowText ( szPrice ) ;
	m_StaOldName.SetWindowText ( pItem->GetName () ) ;
}

void CDlgCoatTrade::OnBtnPageL()
{
	if ( m_nPage > 0 )
	{
		m_nPage-- ;
		m_GridCoat.RemoveIcon ( 0, 0, true ) ;
		this->FillGrid () ;
	}
}

void CDlgCoatTrade::OnBtnPageR()
{
	if ( ( UINT )( ( m_nPage + 1 ) * COAT_PAGE_AMOUNT ) < m_setItem.size () )
	{
		m_nPage++ ;
		m_GridCoat.RemoveIcon ( 0, 0, true ) ;
		this->FillGrid () ;
	}
}

LRESULT CDlgCoatTrade::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_MY_MESSAGE && ( wParam == 0x206 || wParam == 0x201 ) && g_bPickUp && m_idPending )
	{
		this->SetOldItem ( m_idPending ) ;
		m_idPending = 0 ;
		g_bPickUp = FALSE ;
		::PostCmd ( CMD_NORMAL + 3, 0 ) ;
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

void CDlgCoatTrade::OnOK()
{
	if ( !m_bEditable )
		return ;
	if ( !m_ImgNew.GetImageLoadState () )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 129416 ), 0x7D5, 0xFF0000, 0, false, false ) ;
		return ;
	}
	if ( !m_ImgOld.GetImageLoadState () )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 129404 ), 0x7D5, 0xFF0000, 0, false, false ) ;
		return ;
	}

	CItem* pNew = NULL ;
	UINT i ;
	for ( i = 0 ; i < m_setItem.size () ; i++ )
	{
		pNew = m_setItem[i] ;
		if ( pNew && pNew->GetTypeID () == ( OBJID )m_ImgNew.GetImageTypeID () )
			break ;
	}
	CItem* pOld = g_objHero.GetItem ( m_ImgOld.GetImageRealID (), true ) ;
	if ( i == m_setItem.size () || !pNew || !pOld )
		return ;

	int nCost = pNew->m_infoType.dwData188 - pOld->m_infoType.dwData188 * 70 / 100 ;
	if ( nCost < 0 )
		nCost = 0 ;
	char szNew[64] = "" ;
	strcpy ( szNew, pNew->GetName () ) ;
	char szConfirm[256] ;
	IGameDataSet* pDataSet = GameDataSetQuery () ;
	char* pszOld = pOld->GetName () ;
	sprintf ( szConfirm, pDataSet->GetStr ( 129403 ), pszOld, nCost, szNew ) ;
	m_strConfirm = szConfirm ;
	this->SetEditable ( false ) ;
	GetParent ()->PostMessage ( WM_MY_MESSAGE, 453, 0 ) ;
}

int CDlgCoatTrade::GetCost ()
{
	CItem* pNew = NULL ;
	UINT i ;
	for ( i = 0 ; i < m_setItem.size () ; i++ )
	{
		pNew = m_setItem[i] ;
		if ( pNew && pNew->GetTypeID () == ( OBJID )m_ImgNew.GetImageTypeID () )
			break ;
	}
	CItem* pOld = g_objHero.GetItem ( m_ImgOld.GetImageRealID (), true ) ;
	if ( i == m_setItem.size () || !pNew || !pOld )
		return 0 ;
	int nCost = pNew->m_infoType.dwData188 - pOld->m_infoType.dwData188 * 70 / 100 ;
	if ( nCost < 0 )
		return 0 ;
	return nCost ;
}

void CDlgCoatTrade::Confirm ()
{
	int nCost = this->GetCost () ;
	if ( g_objHero.GetEmoney () < ( DWORD )nCost )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 129405 ), 0x7D5, 0xFF0000, 0, false, false ) ;
		EnableWindow ( false ) ;
		return ;
	}
	g_objHero.SendAction2677 ( m_ImgOld.GetImageRealID (), m_ImgNew.GetImageTypeID () ) ;
	EnableWindow ( false ) ;
}

void CDlgCoatTrade::SetEditable ( BOOL bEditable )
{
	m_bEditable = bEditable ;
}

void CDlgCoatTrade::OnBtnTrade()
{
	this->OnOK () ;
}

void CDlgCoatTrade::OnBtnClose()
{
	this->EnableWindow(false);
}
