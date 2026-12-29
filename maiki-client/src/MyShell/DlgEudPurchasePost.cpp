#include "stdafx.h"
#include "myshell.h"
#include "DlgEudPurchasePost.h"

#include "MyShellDlg.h"
#include "Hero.h"
#include "Item.h"
#include "BitIdSet.h"
#include "MyGameDataImp.h"
#include "ND_Bitmap.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const UINT		WM_DRAG_CHILD			= 0x7E8 ;

CDlgEudPurchasePost::CDlgEudPurchasePost(CWnd* pParent )
	: CMyDialog(CDlgEudPurchasePost::IDD, pParent)
{
	m_nHold = -1 ;
	m_nListCol = 0 ;
	m_nListRow = 0 ;
	m_rcList.left = 0 ;
	m_rcList.top = 0 ;
	m_rcList.right = 0 ;
	m_rcList.bottom = 0 ;
	m_nListMax = 0 ;
}


void CDlgEudPurchasePost::DoDataExchange(CDataExchange* pDX)
{
	DDX_Control(pDX, 2399, m_Img2399);
	DDX_Control(pDX, 2398, m_Sta2398);
	DDX_Control(pDX, 1448, m_Img1448);
	DDX_Control(pDX, 1438, m_Btn1438);
	DDX_Control(pDX, 1259, m_Btn1259);
	DDX_Control(pDX, 1260, m_Btn1260);
	DDX_Control(pDX, 2394, m_Sta2394);
	DDX_Control(pDX, 2395, m_Edt2395);
	DDX_Control(pDX, 2397, m_Btn2397);
	DDX_Control(pDX, 2396, m_Btn2396);
	DDX_Control(pDX, 1665, m_Btn1665);
	DDX_Control(pDX, 1664, m_Btn1664);
	DDX_Control(pDX, 2346, m_Sta2346);
	DDX_Control(pDX, 2345, m_Sta2345);
	DDX_Control(pDX, 2344, m_Sta2344);
	DDX_Control(pDX, 2343, m_Sta2343);
	DDX_Control(pDX, 2342, m_Sta2342);
	DDX_Control(pDX, 2341, m_Sta2341);
	DDX_Control(pDX, 2340, m_Sta2340);
	DDX_Control(pDX, 2339, m_Sta2339);
	DDX_Control(pDX, 2351, m_Sta2351);
	DDX_Control(pDX, 2350, m_Sta2350);
	DDX_Control(pDX, 2349, m_Sta2349);
	DDX_Control(pDX, 2348, m_Sta2348);
	DDX_Control(pDX, 2347, m_Sta2347);
	DDX_Control(pDX, 2338, m_Sta2338);
	DDX_Control(pDX, 2360, m_Edt2360);
	DDX_Control(pDX, 2359, m_Edt2359);
	DDX_Control(pDX, 2358, m_Edt2358);
	DDX_Control(pDX, 2357, m_Edt2357);
	DDX_Control(pDX, 2356, m_Edt2356);
	DDX_Control(pDX, 2355, m_Edt2355);
	DDX_Control(pDX, 2354, m_Edt2354);
	DDX_Control(pDX, 2353, m_Edt2353);
	DDX_Control(pDX, 2365, m_Edt2365);
	DDX_Control(pDX, 2364, m_Edt2364);
	DDX_Control(pDX, 2363, m_Edt2363);
	DDX_Control(pDX, 2362, m_Edt2362);
	DDX_Control(pDX, 2361, m_Edt2361);
	DDX_Control(pDX, 2352, m_Edt2352);
	DDX_Control(pDX, 2388, m_Btn2388);
	DDX_Control(pDX, 2387, m_Btn2387);
	DDX_Control(pDX, 2386, m_Btn2386);
	DDX_Control(pDX, 2385, m_Btn2385);
	DDX_Control(pDX, 2384, m_Btn2384);
	DDX_Control(pDX, 2383, m_Btn2383);
	DDX_Control(pDX, 2382, m_Btn2382);
	DDX_Control(pDX, 2381, m_Btn2381);
	DDX_Control(pDX, 2393, m_Btn2393);
	DDX_Control(pDX, 2392, m_Btn2392);
	DDX_Control(pDX, 2391, m_Btn2391);
	DDX_Control(pDX, 2390, m_Btn2390);
	DDX_Control(pDX, 2389, m_Btn2389);
	DDX_Control(pDX, 2380, m_Btn2380);
	DDX_Control(pDX, 2374, m_Btn2374);
	DDX_Control(pDX, 2373, m_Btn2373);
	DDX_Control(pDX, 2372, m_Btn2372);
	DDX_Control(pDX, 2371, m_Btn2371);
	DDX_Control(pDX, 2370, m_Btn2370);
	DDX_Control(pDX, 2369, m_Btn2369);
	DDX_Control(pDX, 2368, m_Btn2368);
	DDX_Control(pDX, 2367, m_Btn2367);
	DDX_Control(pDX, 2379, m_Btn2379);
	DDX_Control(pDX, 2378, m_Btn2378);
	DDX_Control(pDX, 2377, m_Btn2377);
	DDX_Control(pDX, 2376, m_Btn2376);
	DDX_Control(pDX, 2375, m_Btn2375);
	DDX_Control(pDX, 2366, m_Btn2366);
	DDX_Control(pDX, 1658, m_Btn1658);
	DDX_Control(pDX, 1657, m_Btn1657);
	DDX_Control(pDX, 1656, m_Btn1656);
	DDX_Control(pDX, 1655, m_Btn1655);
	DDX_Control(pDX, 1654, m_Btn1654);
	DDX_Control(pDX, 1653, m_Btn1653);
	DDX_Control(pDX, 1652, m_Btn1652);
	DDX_Control(pDX, 1651, m_Btn1651);
	DDX_Control(pDX, 1663, m_Btn1663);
	DDX_Control(pDX, 1662, m_Btn1662);
	DDX_Control(pDX, 1661, m_Btn1661);
	DDX_Control(pDX, 1660, m_Btn1660);
	DDX_Control(pDX, 1659, m_Btn1659);
	DDX_Control(pDX, 1650, m_Btn1650);
	DDX_Control(pDX, 1644, m_Btn1644);
	DDX_Control(pDX, 1643, m_Btn1643);
	DDX_Control(pDX, 1642, m_Btn1642);
	DDX_Control(pDX, 1641, m_Btn1641);
	DDX_Control(pDX, 1640, m_Btn1640);
	DDX_Control(pDX, 1639, m_Btn1639);
	DDX_Control(pDX, 1638, m_Btn1638);
	DDX_Control(pDX, 1637, m_Btn1637);
	DDX_Control(pDX, 1649, m_Btn1649);
	DDX_Control(pDX, 1648, m_Btn1648);
	DDX_Control(pDX, 1647, m_Btn1647);
	DDX_Control(pDX, 1646, m_Btn1646);
	DDX_Control(pDX, 1645, m_Btn1645);
	DDX_Control(pDX, 1636, m_Btn1636);
	DDX_Control(pDX, 1458, m_Sta1458);
	DDX_Control(pDX, 1457, m_Sta1457);
	DDX_Control(pDX, 1114, m_Btn1114);
	DDX_Control(pDX, 1115, m_Btn1115);
	DDX_Control(pDX, 1113, m_Btn1113);
	DDX_Control(pDX, 1180, m_Btn1180);
	DDX_Control(pDX, 1258, m_Btn1258);
}


BEGIN_MESSAGE_MAP(CDlgEudPurchasePost, CMyDialog)
	ON_BN_CLICKED(1115, OnBtnOk)
	ON_BN_CLICKED(1114, OnBtnOk)
	ON_BN_CLICKED(1258, OnBtnCancel)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(1259, OnBtnChoose)
	ON_BN_CLICKED(1260, OnBtnChoose)
	ON_BN_CLICKED(1438, OnBtnList)
	ON_BN_CLICKED(1448, OnBtnChoose)
END_MESSAGE_MAP()

void CDlgEudPurchasePost::OnBtnOk()
{
	::PostCmd ( CMD_NORMAL + 410, 0 ) ;
}

void CDlgEudPurchasePost::OnBtnCancel()
{
	this->OnBtnClose () ;
}

void CDlgEudPurchasePost::OnBtnClose()
{
	this->EnableWindow(false);
}

void CDlgEudPurchasePost::OnBtnHelp()
{
}

void CDlgEudPurchasePost::OnBtnChoose()
{
	::PostMessage ( CDlgEudPurchasePost::GetParent ()->m_hWnd, WM_MY_MESSAGE, 0x131, 0 ) ;
}

int CDlgEudPurchasePost::GetTypeIndex()
{
	return m_nType ;
}

OBJID CDlgEudPurchasePost::GetItemID()
{
	return m_idItem ;
}

char* CDlgEudPurchasePost::GetValueText(int nIndex)
{
	if ( m_bCreated && nIndex >= 0 && nIndex < ATTR_AMOUNT )
	{
		m_pEdtValue[nIndex]->GetWindowText ( m_szValue, 32 ) ;
		return m_szValue ;
	}
	return NULL ;
}

LRESULT CDlgEudPurchasePost::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE && !wParam )
		m_dlgList.EnableWindow ( false ) ;
	return CMyDialog::WindowProc(message, wParam, lParam);
}

void CDlgEudPurchasePost::AfterCreate()
{
	for ( int i = 0; i < ATTR_AMOUNT; i++ )
	{
		if ( m_pEdtValue[i] )
			m_pEdtValue[i]->SetFont ( g_pGameFont ) ;
	}
}

BOOL CDlgEudPurchasePost::IsCaptureKey()
{
	return m_bShow ;
}

BOOL CDlgEudPurchasePost::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	m_nSlideFrom = 0 ;
	CMyDialog::AddKeyDlg ( this ) ;
	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_Btn1115.Init ( rect.left, rect.top, "zd_compositor", 0, 0, "NULL", 0 ) ;
	m_Btn1258.Init ( rect.left, rect.top, "PublicClose", 0, 0, "NULL", 0 ) ;
	m_Btn1114.Init ( rect.left, rect.top, "return", 0, 0, "NULL", 0 ) ;
	m_Btn1113.Init ( rect.left, rect.top, "PublicBtnHelp", 0, 0, "NULL", 0 ) ;
	m_Btn1180.Init ( rect.left, rect.top, "PublicBtnClose", 0, 0, "NULL", 0 ) ;
	m_Sta1457.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_Sta1457.SetFontType ( 2 ) ;
	m_Sta1457.SetWindowText ( GameDataSetQuery()->GetStr ( 129081 ) ) ;
	m_Sta1458.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_Sta1458.SetFontType ( 1 ) ;
	m_Sta2398.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_Sta2398.SetFontType ( 1 ) ;
	m_Img1448.Init ( rect.left, rect.top, NULL, 9, -1, "NULL" ) ;
	m_Btn1438.Init ( rect.left, rect.top, "PublicBtnPageD", 0, 0, "SelectSashBg01", 0 ) ;
	m_Btn1438.SetBkOffset ( 3, -1 ) ;
	m_Btn1259.Init ( rect.left, rect.top, "wale", 0, 0, "NULL", 0 ) ;
	m_Btn1260.Init ( rect.left, rect.top, "reelect", 0, 0, "NULL", 0 ) ;

	m_pStaLimit[0] = &m_Sta2338 ;		m_pStaLimit[1] = &m_Sta2339 ;		m_pStaLimit[2] = &m_Sta2340 ;
	m_pStaLimit[3] = &m_Sta2341 ;		m_pStaLimit[4] = &m_Sta2342 ;		m_pStaLimit[5] = &m_Sta2343 ;
	m_pStaLimit[6] = &m_Sta2344 ;		m_pStaLimit[7] = &m_Sta2345 ;		m_pStaLimit[8] = &m_Sta2346 ;
	m_pStaLimit[9] = &m_Sta2347 ;		m_pStaLimit[10] = &m_Sta2348 ;		m_pStaLimit[11] = &m_Sta2349 ;
	m_pStaLimit[12] = &m_Sta2350 ;		m_pStaLimit[13] = &m_Sta2351 ;		m_pStaLimit[14] = &m_Sta2394 ;
	m_pEdtValue[0] = &m_Edt2352 ;		m_pEdtValue[1] = &m_Edt2353 ;		m_pEdtValue[2] = &m_Edt2354 ;
	m_pEdtValue[3] = &m_Edt2355 ;		m_pEdtValue[4] = &m_Edt2356 ;		m_pEdtValue[5] = &m_Edt2357 ;
	m_pEdtValue[6] = &m_Edt2358 ;		m_pEdtValue[7] = &m_Edt2359 ;		m_pEdtValue[8] = &m_Edt2360 ;
	m_pEdtValue[9] = &m_Edt2361 ;		m_pEdtValue[10] = &m_Edt2362 ;		m_pEdtValue[11] = &m_Edt2363 ;
	m_pEdtValue[12] = &m_Edt2364 ;		m_pEdtValue[13] = &m_Edt2365 ;		m_pEdtValue[14] = &m_Edt2395 ;
	m_pBtnAttr[0] = &m_Btn1636 ;		m_pBtnAttr[1] = &m_Btn1637 ;		m_pBtnAttr[2] = &m_Btn1638 ;
	m_pBtnAttr[3] = &m_Btn1639 ;		m_pBtnAttr[4] = &m_Btn1640 ;		m_pBtnAttr[5] = &m_Btn1641 ;
	m_pBtnAttr[6] = &m_Btn1642 ;		m_pBtnAttr[7] = &m_Btn1643 ;		m_pBtnAttr[8] = &m_Btn1644 ;
	m_pBtnAttr[9] = &m_Btn1645 ;		m_pBtnAttr[10] = &m_Btn1646 ;		m_pBtnAttr[11] = &m_Btn1647 ;
	m_pBtnAttr[12] = &m_Btn1648 ;		m_pBtnAttr[13] = &m_Btn1649 ;		m_pBtnAttr[14] = &m_Btn1664 ;
	m_pBtnAttr[15] = &m_Btn2366 ;		m_pBtnAttr[16] = &m_Btn2367 ;		m_pBtnAttr[17] = &m_Btn2368 ;
	m_pBtnAttr[18] = &m_Btn2369 ;		m_pBtnAttr[19] = &m_Btn2370 ;		m_pBtnAttr[20] = &m_Btn2371 ;
	m_pBtnAttr[21] = &m_Btn2372 ;		m_pBtnAttr[22] = &m_Btn2373 ;		m_pBtnAttr[23] = &m_Btn2374 ;
	m_pBtnAttr[24] = &m_Btn2375 ;		m_pBtnAttr[25] = &m_Btn2376 ;		m_pBtnAttr[26] = &m_Btn2377 ;
	m_pBtnAttr[27] = &m_Btn2378 ;		m_pBtnAttr[28] = &m_Btn2379 ;		m_pBtnAttr[29] = &m_Btn2396 ;
	m_pBtnAttr[30] = &m_Btn1650 ;		m_pBtnAttr[31] = &m_Btn1651 ;		m_pBtnAttr[32] = &m_Btn1652 ;
	m_pBtnAttr[33] = &m_Btn1653 ;		m_pBtnAttr[34] = &m_Btn1654 ;		m_pBtnAttr[35] = &m_Btn1655 ;
	m_pBtnAttr[36] = &m_Btn1656 ;		m_pBtnAttr[37] = &m_Btn1657 ;		m_pBtnAttr[38] = &m_Btn1658 ;
	m_pBtnAttr[39] = &m_Btn1659 ;		m_pBtnAttr[40] = &m_Btn1660 ;		m_pBtnAttr[41] = &m_Btn1661 ;
	m_pBtnAttr[42] = &m_Btn1662 ;		m_pBtnAttr[43] = &m_Btn1663 ;		m_pBtnAttr[44] = &m_Btn1665 ;
	m_pBtnAttr[45] = &m_Btn2380 ;		m_pBtnAttr[46] = &m_Btn2381 ;		m_pBtnAttr[47] = &m_Btn2382 ;
	m_pBtnAttr[48] = &m_Btn2383 ;		m_pBtnAttr[49] = &m_Btn2384 ;		m_pBtnAttr[50] = &m_Btn2385 ;
	m_pBtnAttr[51] = &m_Btn2386 ;		m_pBtnAttr[52] = &m_Btn2387 ;		m_pBtnAttr[53] = &m_Btn2388 ;
	m_pBtnAttr[54] = &m_Btn2389 ;		m_pBtnAttr[55] = &m_Btn2390 ;		m_pBtnAttr[56] = &m_Btn2391 ;
	m_pBtnAttr[57] = &m_Btn2392 ;		m_pBtnAttr[58] = &m_Btn2393 ;		m_pBtnAttr[59] = &m_Btn2397 ;

	int i ;
	for ( i = 0; i < ATTR_AMOUNT; i++ )
	{
		m_pStaLimit[i]->Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
		m_pEdtValue[i]->Init ( rect.left, rect.top, false, "sz_utmostBG", 0x000000, 0xFFFFFF ) ;
	}
	for ( i = 0; i < 4 * ATTR_AMOUNT; i++ )
	{
		if ( i < 15 )
			m_pBtnAttr[i]->Init ( rect.left, rect.top, "plus", 0, 0, "NULL", 0 ) ;
		else if ( i < 30 )
			m_pBtnAttr[i]->Init ( rect.left, rect.top, "reduce", 0, 0, "NULL", 0 ) ;
		else if ( i < 45 )
			m_pBtnAttr[i]->Init ( rect.left, rect.top, "issuance", 0, 0, "NULL", 0 ) ;
		else
			m_pBtnAttr[i]->Init ( rect.left, rect.top, "tl_info", 0, 0, "NULL", 0 ) ;
	}
	for ( i = 0; i < ATTR_AMOUNT; i++ )
	{
		if ( i < 8 )
			m_bDecimal[i] = false ;
		else
			m_bDecimal[i] = true ;
	}
	m_Img2399.Init ( rect.left, rect.top, "jx_attribute", 2, -1, "NULL" ) ;
	m_dlgList.Register ( 2329, CDlgEudPurchasePost::GetParent (), 2, 0 ) ;
	m_dlgList.ShowWindow ( SW_SHOW ) ;
	m_dlgList.EnableWindow ( false ) ;
	m_dlgList.m_hNotifyWnd = this->GetSafeHwnd () ;
	m_strBg = "begbuyBG01" ;
	return TRUE;
}

void CDlgEudPurchasePost::SetItem(OBJID idItem)
{
	if ( !m_bCreated )
		return ;
	int i ;
	for ( i = 0; i < ATTR_AMOUNT; i++ )
	{
		m_pStaLimit[i]->SetWindowText ( "" ) ;
		m_pStaLimit[i]->SetBkAni ( "NULL" ) ;
		m_pEdtValue[i]->SetWindowText ( "" ) ;
		m_pEdtValue[i]->EnableWindow ( false ) ;
		m_pEdtValue[i]->SetEditBkID ( "sz_utmostBG" ) ;
		m_fLimit[i] = 0 ;
	}
	for ( i = 0; i < 4 * ATTR_AMOUNT; i++ )
		m_pBtnAttr[i]->EnableWindow ( false ) ;
	if ( idItem )
	{
		m_Sta2398.EnableWindow ( false ) ;
		m_Sta1458.EnableWindow ( true ) ;
		m_Img2399.EnableWindow ( false ) ;
	}
	else
	{
		m_Sta2398.EnableWindow ( true ) ;
		m_Sta1458.EnableWindow ( false ) ;
		m_Img2399.EnableWindow ( true ) ;
	}
	m_Img1448.RemoveImage () ;
	m_Btn1115.EnableWindow ( false ) ;
	m_nType = -1 ;
	m_nEdit = -1 ;
	m_bUtmost = false ;
	m_idItem = idItem ;
	m_bShowList = false ;
	CItem* pItem = g_objHero.GetItem ( idItem, true ) ;
	if ( pItem )
	{
		for ( int nIndex = 0; nIndex < RoleDataQueryEx()->GetEudPurchaseTypeAmount ( 0 ); nIndex++ )
		{
			m_Sta1458.SetWindowText ( pItem->GetName () ) ;
			const EudPurchaseTypeInfo* pInfo = RoleDataQueryEx()->GetEudPurchaseTypeByIndex ( nIndex, 0 ) ;
			if ( pInfo && pInfo->dwData[0] == pItem->GetTypeID () / 10 * 10 )
			{
				m_nType = nIndex ;
				break ;
			}
		}
	}
	else
	{
		m_Sta1458.SetWindowText ( GameDataSetQuery()->GetStr ( 129084 ) ) ;
		m_Sta2398.SetWindowText ( GameDataSetQuery()->GetStr ( 129084 ) ) ;
	}
	m_Img1448.EnableWindow ( false ) ;
	m_Btn1438.EnableWindow ( false ) ;
	m_Btn1259.EnableWindow ( false ) ;
	m_Btn1260.EnableWindow ( false ) ;
	if ( m_idItem )
	{
		m_bItem = 1 ;
		m_Btn1115.EnableWindow ( false ) ;
		return ;
	}
	m_Btn1115.EnableWindow ( true ) ;
	m_Img1448.EnableWindow ( true ) ;
	m_Btn1438.EnableWindow ( true ) ;
	m_Btn1259.EnableWindow ( true ) ;
	m_Btn1260.EnableWindow ( true ) ;
	m_bItem = 0 ;
}

void CDlgEudPurchasePost::SelectType(WORD wIndex)
{
	if ( !m_bCreated )
		return ;
	this->SetItem ( m_idItem ) ;
	m_nType = wIndex ;
	const EudPurchaseTypeInfo* pType = RoleDataQueryEx()->GetEudPurchaseTypeByIndex ( m_nType, 0 ) ;
	if ( !pType )
		return ;
	m_Img1448.InsertImage ( NULL, 0, pType->dwData[0], true, 0xFF ) ;
	m_Sta1458.SetWindowText ( pType->szName + 2 ) ;
	m_Sta2398.SetWindowText ( pType->szName + 2 ) ;
	char szText[64] = "" ;
	const EudRbnTypeInfo* pRbn = RoleDataQueryEx()->GetEudRbnType ( pType->dwData[0], 0 ) ;
	if ( !pRbn )
		return ;
	for ( int i = 0; i < ATTR_AMOUNT; i++ )
	{
		DWORD dwLimit = pRbn->dwData[i + 1] ;
		bool bEnable = true ;
		if ( dwLimit == 0xFFFFFFFF )
		{
			m_pEdtValue[i]->SetEditBkID ( "z_attribute" ) ;
			m_pStaLimit[i]->SetBkAni ( "z_attribute" ) ;
			bEnable = false ;
		}
		else if ( dwLimit == 0 )
		{
			m_pEdtValue[i]->SetEditBkID ( "utmost" ) ;
			m_pStaLimit[i]->SetBkAni ( "utmost" ) ;
			bEnable = false ;
		}
		if ( i <= 7 )
			sprintf ( szText, "%d", dwLimit ) ;
		else if ( i == 8 )
			sprintf ( szText, "%0.3f", ( double )( __int64 )dwLimit * ( double )0.01f ) ;
		else
			sprintf ( szText, "%0.3f", ( double )( __int64 )dwLimit * ( double )0.001f ) ;
		if ( bEnable )
		{
			m_pStaLimit[i]->SetWindowText ( szText ) ;
			m_pEdtValue[i]->SetWindowText ( szText ) ;
			m_pEdtValue[i]->EnableWindow ( bEnable ) ;
			m_pBtnAttr[i]->EnableWindow ( bEnable ) ;
			m_pBtnAttr[ATTR_AMOUNT + i]->EnableWindow ( bEnable ) ;
			m_pBtnAttr[2 * ATTR_AMOUNT + i]->EnableWindow ( bEnable ) ;
			m_pBtnAttr[3 * ATTR_AMOUNT + i]->EnableWindow ( bEnable ) ;
		}
	}
}

void CDlgEudPurchasePost::FillUtmost()
{
	if ( !m_bCreated )
		return ;
	this->SetItem ( m_idItem ) ;
	CItem* pItem = g_objHero.GetItem ( m_idItem, true ) ;
	if ( !pItem )
		return ;
	m_bUtmost = true ;
	char szValue[64] = "" ;
	char szCur[64] = "" ;
	const EudRbnTypeInfo* pRbn = RoleDataQueryEx()->GetEudRbnType ( pItem->GetTypeID () / 10 * 10, 0 ) ;
	if ( !pRbn )
		return ;
	for ( int i = 0; i < ATTR_AMOUNT; i++ )
	{
		DWORD dwLimit = pRbn->dwData[i + 1] ;
		bool bEnable = true ;
		if ( dwLimit == 0xFFFFFFFF )
		{
			m_pEdtValue[i]->SetEditBkID ( "z_attribute" ) ;
			m_pStaLimit[i]->SetBkAni ( "z_attribute" ) ;
			bEnable = false ;
		}
		else if ( dwLimit == 0 )
		{
			m_pEdtValue[i]->SetEditBkID ( "utmost" ) ;
			m_pStaLimit[i]->SetBkAni ( "utmost" ) ;
			bEnable = false ;
		}
		if ( i <= 7 )
			m_fLimit[i] = ( float )( __int64 )dwLimit ;
		else if ( i == 8 )
			m_fLimit[8] = ( float )( ( __int64 )dwLimit * 0.01f ) ;
		else
			m_fLimit[i] = ( float )( ( __int64 )dwLimit * 0.001f ) ;
		DWORD dwCur ;
		switch ( i )
		{
		case 0:
			dwCur = pItem->GetData2C4 () ;
			sprintf ( szCur, "%d", dwCur ) ;
			if ( dwCur < dwLimit )
				dwCur++ ;
			sprintf ( szValue, "%d", dwCur ) ;
			break ;
		case 1:
			dwCur = pItem->GetData2B8 () / 100 % 100 ;
			sprintf ( szCur, "%d", dwCur ) ;
			if ( dwCur < dwLimit )
				dwCur++ ;
			sprintf ( szValue, "%d", dwCur ) ;
			break ;
		case 2:
			dwCur = pItem->GetData2B8 () % 100 ;
			sprintf ( szCur, "%d", dwCur ) ;
			if ( dwCur < dwLimit )
				dwCur++ ;
			sprintf ( szValue, "%d", dwCur ) ;
			break ;
		case 3:
			dwCur = pItem->GetData2BC () / 100 % 100 ;
			sprintf ( szCur, "%d", dwCur ) ;
			if ( dwCur < dwLimit )
				dwCur++ ;
			sprintf ( szValue, "%d", dwCur ) ;
			break ;
		case 4:
			dwCur = pItem->GetData2BC () % 100 ;
			sprintf ( szCur, "%d", dwCur ) ;
			if ( dwCur < dwLimit )
				dwCur++ ;
			sprintf ( szValue, "%d", dwCur ) ;
			break ;
		case 5:
			dwCur = pItem->GetData2C0 () / 100 % 100 ;
			sprintf ( szCur, "%d", dwCur ) ;
			if ( dwCur < dwLimit )
				dwCur++ ;
			sprintf ( szValue, "%d", dwCur ) ;
			break ;
		case 6:
			dwCur = pItem->GetData2C0 () % 100 ;
			sprintf ( szCur, "%d", dwCur ) ;
			if ( dwCur < dwLimit )
				dwCur++ ;
			sprintf ( szValue, "%d", dwCur ) ;
			break ;
		case 7:
			dwCur = pItem->GetTypeLuck () ;
			sprintf ( szCur, "%d", dwCur ) ;
			if ( dwCur < dwLimit )
				dwCur++ ;
			sprintf ( szValue, "%d", dwCur ) ;
			break ;
		case 8:
			dwCur = pItem->GetData2D6 ( 4 ) * 10 ;
			sprintf ( szCur, "%0.3f", ( double )( __int64 )dwCur * ( double )0.001f ) ;
			if ( dwCur < dwLimit * 10 )
				dwCur++ ;
			sprintf ( szValue, "%0.3f", ( double )( __int64 )dwCur * ( double )0.001f ) ;
			break ;
		case 9:
			dwCur = pItem->GetData2D6 ( 0 ) ;
			sprintf ( szCur, "%0.3f", ( double )( __int64 )dwCur * ( double )0.001f ) ;
			if ( dwCur < dwLimit )
				dwCur++ ;
			sprintf ( szValue, "%0.3f", ( double )( __int64 )dwCur * ( double )0.001f ) ;
			break ;
		case 10:
			dwCur = pItem->GetData2D6 ( 1 ) ;
			sprintf ( szCur, "%0.3f", ( double )( __int64 )dwCur * ( double )0.001f ) ;
			if ( dwCur < dwLimit )
				dwCur++ ;
			sprintf ( szValue, "%0.3f", ( double )( __int64 )dwCur * ( double )0.001f ) ;
			break ;
		case 11:
			dwCur = pItem->GetData2D6 ( 2 ) ;
			sprintf ( szCur, "%0.3f", ( double )( __int64 )dwCur * ( double )0.001f ) ;
			if ( dwCur < dwLimit )
				dwCur++ ;
			sprintf ( szValue, "%0.3f", ( double )( __int64 )dwCur * ( double )0.001f ) ;
			break ;
		case 12:
			dwCur = pItem->GetData2D6 ( 3 ) ;
			sprintf ( szCur, "%0.3f", ( double )( __int64 )dwCur * ( double )0.001f ) ;
			if ( dwCur < dwLimit )
				dwCur++ ;
			sprintf ( szValue, "%0.3f", ( double )( __int64 )dwCur * ( double )0.001f ) ;
			break ;
		case 13:
			dwCur = pItem->GetData2D6 ( 5 ) ;
			sprintf ( szCur, "%0.3f", ( double )( __int64 )dwCur * ( double )0.001f ) ;
			if ( dwCur < dwLimit )
				dwCur++ ;
			sprintf ( szValue, "%0.3f", ( double )( __int64 )dwCur * ( double )0.001f ) ;
			break ;
		case 14:
			dwCur = pItem->GetData2D6 ( 6 ) ;
			sprintf ( szCur, "%0.3f", ( double )( __int64 )dwCur * ( double )0.001f ) ;
			if ( dwCur < dwLimit )
				dwCur++ ;
			sprintf ( szValue, "%0.3f", ( double )( __int64 )dwCur * ( double )0.001f ) ;
			break ;
		}
		if ( bEnable )
		{
			m_pStaLimit[i]->SetWindowText ( szCur ) ;
			m_pEdtValue[i]->SetWindowText ( szValue ) ;
			m_pEdtValue[i]->EnableWindow ( bEnable ) ;
			m_pBtnAttr[i]->EnableWindow ( bEnable ) ;
			m_pBtnAttr[ATTR_AMOUNT + i]->EnableWindow ( bEnable ) ;
			m_pBtnAttr[2 * ATTR_AMOUNT + i]->EnableWindow ( bEnable ) ;
			m_pBtnAttr[3 * ATTR_AMOUNT + i]->EnableWindow ( bEnable ) ;
		}
	}
}

BOOL CDlgEudPurchasePost::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return true ;
	IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, m_strBg.c_str (), EXIGENCE_IMMEDIATE ) ;
	if ( pShowAni )
		pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y, 0, 0 ) ;
	char szTitle[64] = "" ;
	strcpy ( szTitle, m_bItem == 1 ? "SH_buyinfo" : "walebuyeud" ) ;
	IAni* pTitleAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, szTitle, EXIGENCE_IMMEDIATE ) ;
	if ( pTitleAni )
		pTitleAni->Show ( 0, m_Pnt.x + 14, m_Pnt.y + 33, 0, 0 ) ;
	IAni* pListAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "tabulation", EXIGENCE_IMMEDIATE ) ;
	if ( !pListAni )
		return false ;
	pListAni->Show ( 0, m_Pnt.x + 14, m_Pnt.y + 85, 0, 0 ) ;

	if ( m_Sta1458.IsWindowEnabled () )
		m_Sta1458.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_Sta2398.IsWindowEnabled () )
		m_Sta2398.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta1457.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Btn1114.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_Btn1115.IsWindowEnabled () )
		m_Btn1115.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Btn1113.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Btn1180.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Btn1258.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_Img2399.IsWindowEnabled () )
		m_Img2399.Show ( m_Pnt.x, m_Pnt.y ) ;

	for ( int i = 0; i < ATTR_AMOUNT; i++ )
	{
		m_pStaLimit[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_nEdit == i && m_nEdit != -1 )
		{
			char szText[64] ;
			m_pEdtValue[i]->GetWindowText ( szText, 64 ) ;
			if ( !m_bDecimal[i] )
			{
				char szLimit[64] = "" ;
				DWORD dwLimit ;
				if ( m_bItem == 0 )
				{
					m_pStaLimit[i]->GetWindowText ( szLimit, 64 ) ;
					dwLimit = atol ( szLimit ) ;
				}
				else
					dwLimit = ( int )m_fLimit[i] ;
				if ( dwLimit <= ( DWORD )atol ( szText ) )
				{
					_itoa ( dwLimit, szLimit, 10 ) ;
					m_pEdtValue[i]->SetWindowText ( szLimit ) ;
					int nEnd = m_pEdtValue[i]->GetWindowTextLength () ;
					int nStart = m_pEdtValue[i]->GetWindowTextLength () ;
					::SendMessage ( m_pEdtValue[i]->m_hWnd, EM_SETSEL, nStart, nEnd ) ;
					::SendMessage ( m_pEdtValue[i]->m_hWnd, EM_SCROLLCARET, 0, 0 ) ;
				}
			}
			else
			{
				char szLimit[64] = "" ;
				double dLimit ;
				if ( m_bItem == 0 )
				{
					m_pStaLimit[i]->GetWindowText ( szLimit, 64 ) ;
					dLimit = atof ( szLimit ) ;
				}
				else
					dLimit = m_fLimit[i] ;
				if ( !( dLimit - atof ( szText ) >= 0.001 ) )
				{
					sprintf ( szLimit, "%.3f", dLimit ) ;
					m_pEdtValue[i]->SetWindowText ( szLimit ) ;
					int nEnd = m_pEdtValue[i]->GetWindowTextLength () ;
					int nStart = m_pEdtValue[i]->GetWindowTextLength () ;
					::SendMessage ( m_pEdtValue[i]->m_hWnd, EM_SETSEL, nStart, nEnd ) ;
					::SendMessage ( m_pEdtValue[i]->m_hWnd, EM_SCROLLCARET, 0, 0 ) ;
				}
			}
			m_nEdit = -1 ;
		}
		m_pEdtValue[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	for ( i = 0; i < 4 * ATTR_AMOUNT; i++ )
	{
		if ( m_pBtnAttr[i]->IsWindowEnabled () )
			m_pBtnAttr[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	if ( !m_bItem )
	{
		if ( m_Img1448.IsWindowEnabled () )
			m_Img1448.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_Btn1438.IsWindowEnabled () )
			m_Btn1438.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_Btn1259.IsWindowEnabled () )
			m_Btn1259.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_Btn1260.IsWindowEnabled () )
			m_Btn1260.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_bShowList )
		{
			IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "DialogListBg", EXIGENCE_IMMEDIATE ) ;
			if ( pAni )
			{
				CMyBitmap* pBmp = pAni->GetFrame ( 0 ) ;
				if ( pBmp )
				{
					int nHeight = pBmp->GetHeight () ;
					int nWidth = pBmp->GetWidth () ;
					RECT rcSrc = { 0, 0, nWidth, nHeight } ;
					pAni->ShowEx ( 0, m_rcList.left, m_rcList.top, &rcSrc, m_rcList.right - m_rcList.left, m_rcList.bottom - m_rcList.top, 0, 0 ) ;
				}
			}
			IAni* pAniRow = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "hsp_bs", EXIGENCE_IMMEDIATE ) ;
			BOOL bHover = this->TestList ( false ) ;
			CMySize sizeFont ;
			CMyBitmap::GetFontSize ( sizeFont ) ;
			int x = m_rcList.left + 2 ;
			const char* pszTitle[3] = { "hsp_zspet", "hsp_fspet", "hsp_tspet" } ;
			for ( int nCol = 0; nCol < 3; nCol++ )
			{
				IAni* pAniTitle = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, pszTitle[nCol], EXIGENCE_IMMEDIATE ) ;
				if ( pAniTitle )
					pAniTitle->Show ( 0, x, m_rcList.top + 4, 0, 0 ) ;
				for ( UINT nRow = 0; nRow < m_setList[nCol].size (); nRow++ )
				{
					if ( pAniRow )
						pAniRow->Show ( 0, x, m_rcList.top + 28 + 16 * nRow, 0, 0 ) ;
					if ( bHover && nCol == m_nListCol && ( int )nRow == m_nListRow )
						CMyBitmap::ShowString ( x + 16, m_rcList.top + 28 + 16 * nRow, 0xFFFF0000, m_setList[nCol][nRow].pInfo->szName + 2, NULL, 0, 0 ) ;
					else
						CMyBitmap::ShowString ( x + 16, m_rcList.top + 28 + 16 * nRow, 0xFFFFFFFF, m_setList[nCol][nRow].pInfo->szName + 2, NULL, 0, 0 ) ;
				}
				x += ( sizeFont.iHeight / 2 ) * 20 + 4 ;
			}
		}
	}
	this->ProcessHold () ;
	return true ;
}

BOOL CDlgEudPurchasePost::TestList(BOOL bClick)
{
	if ( !m_bShowList )
		return false ;
	CPoint pt ;
	::GetCursorPos ( &pt ) ;
	::ScreenToClient ( CDlgEudPurchasePost::GetParent ()->GetSafeHwnd (), &pt ) ;
	CMySize sizeFont ;
	CMyBitmap::GetFontSize ( sizeFont ) ;
	for ( int nCol = 0; nCol < 3; nCol++ )
	{
		for ( UINT nRow = 0; nRow < m_setList[nCol].size (); nRow++ )
		{
			int nWidth = ( sizeFont.iHeight / 2 ) * 20 ;
			RECT rc ;
			rc.left = ( nWidth + 4 ) * nCol + m_rcList.left + 2 ;
			rc.top = m_rcList.top + 16 * nRow + 28 ;
			rc.right = rc.left + nWidth ;
			rc.bottom = rc.top + 16 ;
			if ( ::PtInRect ( &rc, pt ) )
			{
				if ( bClick )
				{
					this->SelectType ( ( WORD )m_setList[nCol][nRow].nIndex ) ;
					m_bShowList = false ;
					m_dlgList.EnableWindow ( false ) ;
				}
				m_nListCol = nCol ;
				m_nListRow = nRow ;
				return true ;
			}
		}
	}
	return false ;
}

void CDlgEudPurchasePost::ProcessHold()
{
	if ( m_nHold == -1 )
		return ;
	if ( !m_pBtnAttr[m_nHold]->IsWindowEnabled () )
	{
		m_nHold = -1 ;
		return ;
	}
	char szText[64] = "" ;
	float fLimit ;
	if ( m_bItem == 0 )
	{
		m_pStaLimit[m_nHold % 15]->GetWindowText ( szText, 64 ) ;
		fLimit = ( float )atof ( szText ) ;
	}
	else
		fLimit = m_fLimit[m_nHold % 15] ;
	m_pEdtValue[m_nHold % 15]->GetWindowText ( szText, 64 ) ;
	double dValue = atof ( szText ) ;
	if ( m_nHold < 15 )
	{
		if ( m_bDecimal[m_nHold % 15] )
			dValue += 0.01f ;
		else
			dValue += 1.0f ;
		if ( dValue >= fLimit )
			dValue = fLimit ;
	}
	else if ( m_nHold < 30 )
	{
		if ( m_bDecimal[m_nHold % 15] )
			dValue -= 0.01f ;
		else
			dValue -= 1.0f ;
		if ( !( dValue > 0.0f ) )
			dValue = 0.0f ;
	}
	if ( m_bDecimal[m_nHold % 15] )
		sprintf ( szText, "%0.3f", dValue ) ;
	else
		sprintf ( szText, "%d", ( int )dValue ) ;
	m_pEdtValue[m_nHold % 15]->SetWindowText ( szText ) ;
}

BOOL CDlgEudPurchasePost::PreTranslateMessage(MSG* pMsg)
{
	if ( pMsg->message == WM_LBUTTONDOWN )
	{
		CPoint pt ;
		::GetCursorPos ( &pt ) ;
		for ( int i = 0; i < 2 * ATTR_AMOUNT; i++ )
		{
			CRect rc ;
			::GetWindowRect ( m_pBtnAttr[i]->m_hWnd, rc ) ;
			if ( ::PtInRect ( rc, pt ) )
			{
				m_nHold = i ;
				return CMyDialog::PreTranslateMessage ( pMsg ) ;
			}
		}
		return CMyDialog::PreTranslateMessage ( pMsg ) ;
	}
	if ( pMsg->message == WM_LBUTTONUP )
	{
		m_nHold = -1 ;
		CPoint pt ;
		::GetCursorPos ( &pt ) ;
		for ( int i = 2 * ATTR_AMOUNT; i < 4 * ATTR_AMOUNT; i++ )
		{
			CRect rc ;
			::GetWindowRect ( m_pBtnAttr[i]->m_hWnd, rc ) ;
			if ( ::PtInRect ( rc, pt ) )
			{
				if ( m_pBtnAttr[i]->IsWindowEnabled () )
				{
					if ( i < 3 * ATTR_AMOUNT )
					{
						if ( m_nType != -1 || m_idItem != 0 )
							::PostMessage ( CDlgEudPurchasePost::GetParent ()->m_hWnd, WM_MY_MESSAGE, 0x130, i % 15 ) ;
					}
					else
					{
						DWORD idKind = 0 ;
						const EudPurchaseTypeInfo* pType = RoleDataQueryEx()->GetEudPurchaseTypeByIndex ( m_nType, 0 ) ;
						if ( pType )
							idKind = pType->idType ;
						const EudPurchaseTypeInfo* pAttr = RoleDataQueryEx()->GetEudPurchaseTypeByIndex ( i % 15, 1 ) ;
						if ( pAttr && idKind )
							g_objHero.QueryEudPurchase ( 1, pAttr->idType + idKind * 100, 1 ) ;
					}
				}
				return CMyDialog::PreTranslateMessage ( pMsg ) ;
			}
		}
		return CMyDialog::PreTranslateMessage ( pMsg ) ;
	}
	if ( pMsg->message == WM_KEYDOWN && ( pMsg->wParam == VK_DELETE || pMsg->wParam == VK_DECIMAL ) )
		return TRUE ;
	if ( pMsg->message == WM_CHAR )
	{
		int i ;
		for ( i = 0; i < ATTR_AMOUNT; i++ )
		{
			if ( CWnd::GetFocus ()->GetSafeHwnd () == m_pEdtValue[i]->GetSafeHwnd () )
				break ;
		}
		if ( i < ATTR_AMOUNT )
		{
			DWORD dwSel = ::SendMessage ( m_pEdtValue[i]->m_hWnd, EM_GETSEL, 0, 0 ) ;
			int nStart = dwSel & 0xFFFF ;
			int nEnd = dwSel >> 16 ;
			char szText[64] ;
			m_pEdtValue[i]->GetWindowText ( szText, 64 ) ;
			int nLen = strlen ( szText ) ;
			if ( pMsg->wParam == VK_BACK )
			{
				if ( nStart != nEnd || nStart != nLen )
					return TRUE ;
				return CMyDialog::PreTranslateMessage ( pMsg ) ;
			}
			if ( !m_bDecimal[i] )
			{
				if ( pMsg->wParam < '0' || pMsg->wParam > '9' )
					return TRUE ;
			}
			else
			{
				if ( ( pMsg->wParam < '0' || pMsg->wParam > '9' ) && pMsg->wParam != '.' )
					return TRUE ;
				char* pDot = strchr ( szText, '.' ) ;
				if ( pDot )
				{
					if ( pMsg->wParam == '.' )
						return TRUE ;
					if ( strlen ( pDot ) > 3 && nStart == nEnd && nStart >= nLen - 3 )
						return TRUE ;
				}
			}
			m_nEdit = i ;
		}
		return CMyDialog::PreTranslateMessage ( pMsg ) ;
	}
	if ( pMsg->message == WM_DRAG_CHILD )
		this->TestList ( true ) ;
	return CMyDialog::PreTranslateMessage ( pMsg ) ;
}

void CDlgEudPurchasePost::OnBtnList()
{
	m_bShowList = ( m_bShowList != true ) ;
	m_dlgList.EnableWindow ( m_bShowList ) ;
	m_nListMax = 0 ;
	if ( !m_bShowList )
		return ;
	int nCount[3] = { 0, 0, 0 } ;
	const char* pszTitle[3] ;
	for ( int j = 0; j < 3; j++ )
	{
		m_setList[j].erase ( m_setList[j].begin (), m_setList[j].end () ) ;
		pszTitle[j] = g_objBitIdSet.GetMonsterPlantSortTitle ( j ) ;
	}
	int nAmount = RoleDataQueryEx()->GetEudPurchaseTypeAmount ( 0 ) / 2 ;
	for ( int i = 0; i < nAmount; i++ )
	{
		const EudPurchaseTypeInfo* pInfo = RoleDataQueryEx()->GetEudPurchaseTypeByIndex ( i, 0 ) ;
		if ( !pInfo )
			continue ;
		for ( int nCol = 0; nCol < 3; nCol++ )
		{
			const char* pszSort = pszTitle[nCol] ;
			int nPlant = g_objBitIdSet.GetMonsterPlantAmount ( pszSort ) ;
			int k = 0 ;
			for ( k = 0; k < nPlant; k++ )
			{
				int idPlant = g_objBitIdSet.GetMonsterPlantId ( pszSort, k ) ;
				if ( idPlant && pInfo->idType % 10000 == ( UINT )idPlant % 10000 )
				{
					EUD_PURCHASE_LIST info ;
					info.nIndex = i ;
					info.pInfo = pInfo ;
					m_setList[nCol].push_back ( info ) ;
					nCount[nCol]++ ;
					break ;
				}
			}
			if ( k != nPlant )
				break ;
		}
	}
	for ( int n = 0; n < 3; n++ )
	{
		if ( m_nListMax < nCount[n] )
			m_nListMax = nCount[n] ;
	}
	CMySize sizeFont ;
	CMyBitmap::GetFontSize ( sizeFont ) ;
	CRect rc ;
	::GetWindowRect ( m_Sta2398.m_hWnd, rc ) ;
	CPoint pt ( rc.left, rc.bottom ) ;
	::ScreenToClient ( CDlgEudPurchasePost::GetParent ()->GetSafeHwnd (), &pt ) ;
	this->SetWindowPos ( &m_dlgList, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE ) ;
	m_rcList.left = pt.x ;
	m_rcList.top = pt.y - 2 ;
	m_rcList.right = pt.x + ( sizeFont.iHeight / 2 ) * 60 + 12 ;
	m_rcList.bottom = m_nListMax * 16 + m_rcList.top + 28 ;
	m_dlgList.MoveWindow ( &m_rcList, false ) ;
}
