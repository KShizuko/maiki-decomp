#include "stdafx.h"
#include "myshell.h"
#include "DlgEggExchange.h"
#include "MyShellDlg.h"

#include "Hero.h"
#include "Item.h"
#include "Shop.h"
#include "ShopData.h"
#include "BitIdSet.h"
#include "FeatureHub.h"
#include "3DRoleData.h"
#include "ND_Bitmap.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CMyShellDlg* gpDlgShell ;

CDlgEggExchange::CDlgEggExchange(CWnd* pParent )
	: CMyDialog(CDlgEggExchange::IDD, pParent)
{
	m_bShowEggList = false ;
	m_bShowChoiceList = false ;
	m_idEgg = 0 ;
}


void CDlgEggExchange::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2365, m_StaLine);
	DDX_Control(pDX, 1458, m_StaChoose);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 2234, m_BtnOk);
	DDX_Control(pDX, 1258, m_BtnCancel);
	DDX_Control(pDX, 1183, m_BtnLocate2);
	DDX_Control(pDX, 1182, m_BtnLocate1);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1180, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgEggExchange, CMyDialog)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(2234, OnBtnOk)
	ON_BN_CLICKED(1258, OnBtnCancel)
END_MESSAGE_MAP()

BOOL CDlgEggExchange::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return false ;
	IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
		"DialogListBg",
		EXIGENCE_IMMEDIATE );
	if ( pShowAni == NULL )
		return false ;
	CMyBitmap* pBmp = pShowAni->GetFrame ( 0 ) ;
	if ( pBmp != NULL )
	{
		int nHeight = pBmp->GetHeight () ;
		int nWidth = pBmp->GetWidth () ;
		CRect rcSrc ( 0, 0, nWidth, nHeight ) ;
		pShowAni->ShowEx ( 0, m_Pnt.x, m_Pnt.y, &rcSrc, m_nDlgWidth, m_nDlgHeight ) ;
	}
	m_BtnLocate1.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnLocate2.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaLine.IsWindowEnabled () )
		CMyBitmap::ShowLine ( m_rcEggList.left, m_rcEggList.bottom + 5, m_rcEggList.right, m_rcEggList.bottom + 5, 0xFFC69608 ) ;
	if ( m_StaChoose.IsWindowEnabled () )
		m_StaChoose.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnOk.IsWindowEnabled () )
		m_BtnOk.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnCancel.IsWindowEnabled () )
		m_BtnCancel.Show ( m_Pnt.x, m_Pnt.y ) ;

	if ( m_bShowEggList )
	{
		IAni* pListAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "DialogListBg", EXIGENCE_IMMEDIATE ) ;
		if ( pListAni != NULL )
		{
			CMyBitmap* pListBmp = pListAni->GetFrame ( 0 ) ;
			if ( pListBmp != NULL )
			{
				pListBmp->GetHeight () ;
				pListBmp->GetWidth () ;
			}
		}
		IAni* pHsp = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "hsp_bs", EXIGENCE_IMMEDIATE ) ;
		this->TestEggList ( false ) ;
		CMySize sizeFont ;
		CMyBitmap::GetFontSize ( sizeFont ) ;
		int nX = m_rcEggList.left + 2 ;
		int nAmount = FeatureHubQuery ()->GetEntry1F4Amount () ;
		int nRows = ( nAmount % 3 == 0 ) ? nAmount / 3 : nAmount / 3 + 1 ;
		for ( int i = 0 ; i < nRows ; i++ )
		{
			for ( int j = 0 ; j < 3 ; j++ )
			{
				int nIndex = i * 3 + j ;
				if ( nIndex + 1 > nAmount )
					break ;
				CItem* pItem = g_objHero.GetPackageItem ( FeatureHubQuery ()->GetEntry1F4ByIndex ( nIndex ) ) ;
				if ( pItem )
				{
					if ( pHsp )
						pHsp->Show ( 0, nX, m_rcEggList.top + i * 16 + 4 ) ;
					if ( m_idEgg == pItem->GetTypeID () )
						CMyBitmap::ShowString ( nX + 16, m_rcEggList.top + i * 16 + 4, 0xFFFFFF00, pItem->GetName () ) ;
					else
						CMyBitmap::ShowString ( nX + 16, m_rcEggList.top + i * 16 + 4, 0xFFFFFFFF, pItem->GetName () ) ;
					nX += sizeFont.iHeight / 2 * 20 + 4 ;
				}
			}
			nX = m_rcEggList.left + 2 ;
		}
	}

	if ( m_bShowChoiceList )
	{
		IAni* pListAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "DialogListBg", EXIGENCE_IMMEDIATE ) ;
		if ( pListAni != NULL )
		{
			CMyBitmap* pListBmp = pListAni->GetFrame ( 0 ) ;
			if ( pListBmp != NULL )
			{
				pListBmp->GetHeight () ;
				pListBmp->GetWidth () ;
			}
		}
		IAni* pHsp = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "hsp_bs", EXIGENCE_IMMEDIATE ) ;
		this->TestChoiceList ( false ) ;
		CMySize sizeFont ;
		CMyBitmap::GetFontSize ( sizeFont ) ;
		int nX = m_rcChoiceList.left + 2 ;
		const char* pszHead[3] = { "hsp_zspet", "hsp_fspet", "hsp_tspet" } ;
		for ( int j = 0 ; j < 3 ; j++ )
		{
			IAni* pHead = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, pszHead[j], EXIGENCE_IMMEDIATE ) ;
			if ( pHead != NULL )
				pHead->Show ( 0, nX, m_rcChoiceList.top + 4 ) ;
			int nY = 0 ;
			for ( UINT i = 0 ; i < m_setChoice[j].size () ; i++ )
			{
				if ( pHsp )
					pHsp->Show ( 0, nX, m_rcChoiceList.top + nY + 28 ) ;
				DWORD dwKind = m_idEgg % 1000 / 10 ;
				if ( dwKind == 70 || dwKind == 71 || dwKind == 72 || dwKind == 73 || dwKind == 8 || dwKind == 9 )
				{
					if ( m_setChoice[j][i].idType == m_idChoiceType )
						CMyBitmap::ShowString ( nX + 16, m_rcChoiceList.top + nY + 28, 0xFFFFFF00,
							GameDataSetQuery()->GetStr ( m_setChoice[j][i].dwData ) ) ;
					else
						CMyBitmap::ShowString ( nX + 16, m_rcChoiceList.top + nY + 28, 0xFFFFFFFF,
							GameDataSetQuery()->GetStr ( m_setChoice[j][i].dwData ) ) ;
				}
				else
				{
					CItem* pItem = g_objShop.GetItemByTypeID ( m_setChoice[j][i].idType ) ;
					if ( pItem )
					{
						if ( pItem->GetTypeID () == m_idChoiceType )
							CMyBitmap::ShowString ( nX + 16, m_rcChoiceList.top + nY + 28, 0xFFFFFF00, pItem->GetName () ) ;
						else
							CMyBitmap::ShowString ( nX + 16, m_rcChoiceList.top + nY + 28, 0xFFFFFFFF, pItem->GetName () ) ;
					}
				}
				nY += 16 ;
			}
			nX += sizeFont.iHeight / 2 * 20 + 3 ;
		}
	}
	return false ;
}

BOOL CDlgEggExchange::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose" ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp" ) ;
	m_BtnLocate1.Init ( rect.left, rect.top, "" ) ;
	m_BtnLocate2.Init ( rect.left, rect.top, "" ) ;
	m_StaLine.Init ( rect.left, rect.top, 3 ) ;
	m_StaLine.SetWindowText ( GameDataSetQuery()->GetStr ( 161412 ) ) ;
	m_StaTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 161411 ) ) ;
	m_StaChoose.Init ( rect.left, rect.top, 3 ) ;
	m_StaChoose.SetWindowText ( GameDataSetQuery()->GetStr ( 161410 ) ) ;
	m_StaChoose.SetFontType ( 2 ) ;
	m_BtnOk.Init ( rect.left, rect.top, "PublicConfirm" ) ;
	m_BtnCancel.Init ( rect.left, rect.top, "PublicCancel" ) ;

	m_DlgDrag1.Register ( 2329, CDlgEggExchange::GetParent (), 2, 0 ) ;
	m_DlgDrag1.ShowWindow ( SW_SHOW ) ;
	m_DlgDrag1.EnableWindow ( false ) ;
	m_DlgDrag1.m_hNotifyWnd = this->GetSafeHwnd () ;
	m_DlgDrag2.Register ( 2329, CDlgEggExchange::GetParent (), 2, 0 ) ;
	m_DlgDrag2.ShowWindow ( SW_SHOW ) ;
	m_DlgDrag2.EnableWindow ( false ) ;
	m_DlgDrag2.m_hNotifyWnd = this->GetSafeHwnd () ;

	this->Reset () ;
	this->ResetChoice () ;

	m_strBg = "eud_tap_BG";
	return TRUE;
}

LRESULT CDlgEggExchange::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
		CMyDialog::ArrangeTop () ;
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgEggExchange::PreTranslateMessage(MSG* pMsg)
{
	if ( pMsg->message == WM_LBUTTONDOWN )
	{
		CPoint pt ;
		::GetCursorPos ( &pt ) ;
		::ScreenToClient ( CDlgEggExchange::GetParent ()->GetSafeHwnd (), &pt ) ;
		if ( ::PtInRect ( &m_rcEggList, pt ) )
			this->TestEggList ( true ) ;
		if ( ::PtInRect ( &m_rcChoiceList, pt ) )
			this->TestChoiceList ( true ) ;
	}
	return CMyDialog::PreTranslateMessage(pMsg);
}

void CDlgEggExchange::OnBtnClose()
{
	this->EnableWindow(false);
}

void CDlgEggExchange::OnBtnCancel()
{
	this->EnableWindow(false);
}

void CDlgEggExchange::OnBtnOk()
{
	if ( m_idEgg == 0 || m_dwChoiceData == 0 || m_idChoiceType == 0 )
		return ;
	DWORD dwCost = FeatureHubQuery ()->GetEntry1F4Count ( m_idEgg ) * m_dwChangeCost ;
	m_dwEggCount = FeatureHubQuery ()->GetEntry1F4Count ( m_idEgg ) ;
	m_dwCost = dwCost ;
	if ( g_objHero.GetEmoney () < dwCost )
	{
		::PostMessage ( CDlgEggExchange::GetParent ()->m_hWnd, WM_MY_MESSAGE, 661, 1 ) ;
		return ;
	}
	if ( m_nMode == 0 )
		::PostMessage ( CDlgEggExchange::GetParent ()->m_hWnd, WM_MY_MESSAGE, 661, 2 ) ;
	else
		::PostMessage ( CDlgEggExchange::GetParent ()->m_hWnd, WM_MY_MESSAGE, 661, 3 ) ;
}

void CDlgEggExchange::Reset()
{
	m_nDlgWidth = 0 ;
	m_nDlgHeight = 0 ;
	m_rcChoiceList.left = 0 ;
	m_rcChoiceList.top = 0 ;
	m_rcChoiceList.right = 0 ;
	m_rcChoiceList.bottom = 0 ;
	m_rcEggList.left = 0 ;
	m_rcEggList.top = 0 ;
	m_rcEggList.right = 0 ;
	m_rcEggList.bottom = 0 ;
	m_idEgg = 0 ;
	m_bShowEggList = false ;
	m_bShowChoiceList = false ;
	m_nEggCol = 0 ;
	m_nEggRow = 0 ;
	for ( int i = 0 ; i < 3 ; i++ )
		m_setChoice[i].clear () ;
	m_StaChoose.EnableWindow ( false ) ;
	m_BtnOk.EnableWindow ( false ) ;
	m_BtnCancel.EnableWindow ( false ) ;
	m_StaLine.EnableWindow ( false ) ;
	m_BtnClose.SetCurFrame ( 0 ) ;
	m_BtnHelp.SetCurFrame ( 0 ) ;
	m_nMode = -1 ;
}

bool CDlgEggExchange::TestChoiceList( bool bPick )
{
	if ( !m_bShowChoiceList )
		return false ;
	CPoint pt ;
	::GetCursorPos ( &pt ) ;
	::ScreenToClient ( CDlgEggExchange::GetParent ()->GetSafeHwnd (), &pt ) ;
	CMySize sizeFont ;
	CMyBitmap::GetFontSize ( sizeFont ) ;
	for ( int j = 0 ; j < 3 ; j++ )
	{
		int nY = 0 ;
		for ( UINT i = 0 ; i < m_setChoice[j].size () ; i++ )
		{
			int nWidth = sizeFont.iHeight / 2 * 20 ;
			CRect rect ;
			rect.left = ( nWidth + 3 ) * j + m_rcChoiceList.left + 2 ;
			rect.top = m_rcChoiceList.top + nY + 28 ;
			rect.right = nWidth + rect.left ;
			rect.bottom = rect.top + 16 ;
			if ( ::PtInRect ( &rect, pt ) )
			{
				if ( bPick )
				{
					DWORD dwKey ;
					DWORD dwKind = m_idEgg % 1000 / 10 ;
					if ( dwKind == 70 || dwKind == 71 || dwKind == 72 || dwKind == 73 || dwKind == 8 || dwKind == 9 )
					{
						dwKey = m_idEgg % 10000 + 1070000 ;
						m_dwChoiceData = dwKey ;
						m_idChoiceType = dwKey ;
					}
					else
					{
						CItem* pItem = g_objShop.GetItemByTypeID ( m_setChoice[j][i].idType ) ;
						if ( !pItem )
						{
							m_nChoiceCol = j ;
							m_nChoiceRow = i ;
							return true ;
						}
						m_dwChoiceData = pItem->GetHitarte () ;
						m_idChoiceType = pItem->GetTypeID () ;
						dwKey = m_idEgg % 10000 + 1070000 ;
					}
					m_dwChangeCost = RoleDataQuery ()->GetChangeEgg ( dwKey ) ;
				}
				m_nChoiceCol = j ;
				m_nChoiceRow = i ;
				return true ;
			}
			nY += 16 ;
		}
	}
	return false ;
}

bool CDlgEggExchange::TestEggList( bool bPick )
{
	if ( !m_bShowEggList )
		return false ;
	CPoint pt ;
	::GetCursorPos ( &pt ) ;
	::ScreenToClient ( CDlgEggExchange::GetParent ()->GetSafeHwnd (), &pt ) ;
	CMySize sizeFont ;
	CMyBitmap::GetFontSize ( sizeFont ) ;
	int nAmount = FeatureHubQuery ()->GetEntry1F4Amount () ;
	int nRows = ( nAmount % 3 == 0 ) ? nAmount / 3 : nAmount / 3 + 1 ;
	for ( int i = 0 ; i < nRows ; i++ )
	{
		for ( int j = 0 ; j < 3 ; j++ )
		{
			if ( i * 3 + j + 1 > nAmount )
				break ;
			int nWidth = sizeFont.iHeight / 2 * 20 ;
			CRect rect ;
			rect.left = ( nWidth + 4 ) * j + m_rcEggList.left + 2 ;
			rect.top = m_rcEggList.top + i * 16 + 4 ;
			rect.right = nWidth + rect.left ;
			rect.bottom = rect.top + 16 ;
			if ( ::PtInRect ( &rect, pt ) )
			{
				if ( bPick )
				{
					CItem* pItem = g_objHero.GetPackageItem ( FeatureHubQuery ()->GetEntry1F4ByIndex ( i * 3 + j ) ) ;
					if ( pItem )
					{
						m_idEgg = pItem->GetTypeID () ;
						this->BuildChoiceList () ;
					}
				}
				m_nEggCol = j ;
				m_nEggRow = i ;
				return true ;
			}
		}
	}
	return false ;
}

void CDlgEggExchange::ResetChoice()
{
	m_nChoiceRows = 0 ;
	m_nChoiceCol = 0 ;
	m_nChoiceRow = 0 ;
	m_dwChoiceData = 0 ;
	m_dwChangeCost = 0 ;
	m_idChoiceType = 0 ;
}

void CDlgEggExchange::BuildChoiceList()
{
	this->ResetChoice () ;
	if ( m_idEgg == 0 )
		return ;
	if ( !g_objShop.Open ( ID_SHOP_RECOMMEND ) )
		return ;
	int nCount[3] = { 0, 0, 0 } ;
	const char* pszTitle[3] = { NULL, NULL, NULL } ;
	for ( int j = 0 ; j < 3 ; j++ )
	{
		m_setChoice[j].clear () ;
		pszTitle[j] = g_objBitIdSet.GetMonsterPlantSortTitle ( j ) ;
	}

	DWORD idKey = m_idEgg % 10000 + 1080000 ;
	CItem* pRecommend = NULL ;
	for ( DWORD i = 0 ; i < g_objShop.GetItemAmount () ; i++ )
	{
		pRecommend = g_objShop.GetItem ( i ) ;
		ShopRecommendInfo* pInfo = g_objShopData.GetRecommendInfo ( i ) ;
		if ( pRecommend && pInfo && pRecommend->GetHitarte () == ( int )idKey
			&& _stricmp ( pInfo->szType, "recommend" ) != 0 )
			break ;
	}
	if ( !pRecommend )
		return ;

	DWORD dwEggKind = m_idEgg % 1000 / 10 ;
	if ( dwEggKind == 70 || dwEggKind == 71 || dwEggKind == 72 || dwEggKind == 73 )
	{
		EGG_CHOICE info = { 161390 + dwEggKind, m_idEgg } ;
		m_setChoice[2].push_back ( info ) ;
		nCount[2]++ ;
	}
	else if ( dwEggKind == 8 || dwEggKind == 9 )
	{
		EGG_CHOICE info = { ( DWORD )( 161464 + ( dwEggKind != 8 ) ), m_idEgg } ;
		m_setChoice[0].push_back ( info ) ;
		nCount[0]++ ;
	}
	else
	{
		for ( DWORD i = 0 ; i < g_objShop.GetItemAmount () ; i++ )
		{
			CItem* pGoods = g_objShop.GetItem ( i ) ;
			ShopRecommendInfo* pInfo = g_objShopData.GetRecommendInfo ( i ) ;
			if ( !pGoods || !pInfo )
				continue ;
			if ( pGoods->GetHitarte () / 10000 != 108 )
				continue ;
			if ( _stricmp ( pInfo->szType, "recommend" ) == 0 )
				continue ;
			int nKind = pGoods->GetHitarte () % 1000 / 10 ;
			if ( nKind == 98 || nKind == 99 )
			{
				if ( ( DWORD )nKind != m_idEgg % 1000 / 10 )
					continue ;
			}
			for ( int j = 0 ; j < 3 ; j++ )
			{
				int nAmount = g_objBitIdSet.GetMonsterPlantAmount ( pszTitle[j] ) ;
				int k ;
				for ( k = 0 ; k < nAmount ; k++ )
				{
					OBJID idPlant = ( OBJID )g_objBitIdSet.GetMonsterPlantId ( pszTitle[j], k ) ;
					if ( idPlant == 0 )
						continue ;
					if ( ( DWORD )( pGoods->GetHitarte () % 10000 ) != idPlant % 10000 )
						continue ;
					if ( pGoods->m_infoType.dwData188 > pRecommend->m_infoType.dwData188 )
						continue ;
					if ( ( int )RoleDataQuery ()->GetChangeEgg ( pGoods->GetHitarte () % 10000 + 1070000 ) <= 0 )
						break ;
					DWORD dwKind = m_idEgg % 1000 / 10 ;
					if ( dwKind == 41 || dwKind == 40 || dwKind == 50 || dwKind == 51 || dwKind == 8 || dwKind == 9
						|| dwKind == 70 || dwKind == 71 || dwKind == 72 || dwKind == 73 || dwKind == 98 || dwKind == 99 )
					{
						if ( ( DWORD )( pGoods->GetHitarte () % 1000 / 10 ) == dwKind )
						{
							EGG_CHOICE info = { i, pGoods->GetTypeID () } ;
							m_setChoice[j].push_back ( info ) ;
							nCount[j]++ ;
							break ;
						}
					}
					else
					{
						EGG_CHOICE info = { i, pGoods->GetTypeID () } ;
						m_setChoice[j].push_back ( info ) ;
						nCount[j]++ ;
						break ;
					}
				}
				if ( k != nAmount )
					break ;
			}
		}
	}
	for ( int n = 0 ; n < 3 ; n++ )
	{
		if ( nCount[n] > m_nChoiceRows )
			m_nChoiceRows = nCount[n] ;
	}

	CMySize sizeFont ;
	CMyBitmap::GetFontSize ( sizeFont ) ;
	CRect rcLocate ;
	m_BtnLocate2.GetWindowRect ( rcLocate ) ;
	CPoint pt ( rcLocate.left, rcLocate.bottom ) ;
	::MapWindowPoints ( NULL, gpDlgShell->m_hWnd, &pt, 1 ) ;
	m_rcChoiceList.top = pt.y - 2 ;
	m_rcChoiceList.left = pt.x ;
	m_rcChoiceList.right = pt.x + sizeFont.iHeight / 2 * 60 + 9 ;
	m_rcChoiceList.bottom = m_nChoiceRows * 16 + m_rcChoiceList.top + 28 ;
	m_DlgDrag2.MoveWindow ( &m_rcChoiceList, TRUE ) ;
	m_nDlgWidth = ( m_rcChoiceList.Width () > m_rcEggList.Width () ? m_rcChoiceList.Width () : m_rcEggList.Width () ) + 20 ;
	m_nDlgHeight = m_rcEggList.Height () + m_rcChoiceList.Height () + 140 ;
	MoveWindow ( m_Pnt.x, m_Pnt.y, m_nDlgWidth, m_nDlgHeight, TRUE ) ;

	CRect rcEgg = m_rcEggList ;
	::MapWindowPoints ( gpDlgShell->m_hWnd, m_hWnd, ( LPPOINT )&rcEgg, 1 ) ;
	CRect rcWnd ;
	m_StaChoose.GetWindowRect ( rcWnd ) ;
	m_StaChoose.MoveWindow ( ( m_nDlgWidth - rcWnd.Width () ) / 2, m_rcEggList.Height () + 65, rcWnd.Width (), rcWnd.Height (), TRUE ) ;
	m_StaLine.GetWindowRect ( rcWnd ) ;
	m_StaLine.MoveWindow ( rcEgg.left, m_rcEggList.Height () + 45, rcEgg.Width (), rcWnd.Height (), TRUE ) ;
	CRect rcChoice = m_rcChoiceList ;
	::MapWindowPoints ( gpDlgShell->m_hWnd, m_hWnd, ( LPPOINT )&rcChoice, 1 ) ;
	m_BtnOk.GetWindowRect ( rcWnd ) ;
	CDlgEggExchange::ScreenToClient ( rcWnd ) ;
	m_BtnOk.MoveWindow ( rcWnd.left, m_rcChoiceList.Height () + m_rcEggList.Height () + 95, rcWnd.Width (), rcWnd.Height (), TRUE ) ;
	m_BtnCancel.GetWindowRect ( rcWnd ) ;
	CDlgEggExchange::ScreenToClient ( rcWnd ) ;
	m_BtnCancel.MoveWindow ( rcWnd.left, m_rcChoiceList.Height () + m_rcEggList.Height () + 95, rcWnd.Width (), rcWnd.Height (), TRUE ) ;
	m_StaLine.EnableWindow ( true ) ;
	m_StaChoose.EnableWindow ( true ) ;
	m_StaLine.EnableWindow ( true ) ;
	m_BtnOk.EnableWindow ( true ) ;
	m_BtnCancel.EnableWindow ( true ) ;
	m_bShowChoiceList = true ;
}
