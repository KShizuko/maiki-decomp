#include "stdafx.h"
#include "myshell.h"
#include "DlgNpcHair.h"

#include "Role.h"
#include "Hero.h"
#include "Shop.h"
#include "GameMsg.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

static BOOL NhrIsHair ( CItem* pItem, int nSex )
{
	return ( pItem->GetSexRequried () == nSex || pItem->GetSexRequried () == SEX_NONE ) && pItem->GetTypeID () % 10 == 0 ;
}

CDlgNpcHair::CDlgNpcHair(CWnd* pParent )
	: CMyDialog(CDlgNpcHair::IDD, pParent)
{
	m_idShopNpc = 0 ;
	m_nMaleHairAmount = 0 ;
	m_nFemaleHairAmount = 0 ;
	m_nCurrentAmount = 0 ;
	m_usFocusHair = 0 ;
	m_nColor = 0 ;
	m_nRotate = 30 ;
	m_nTurn = 0 ;
}


void CDlgNpcHair::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1951, m_ChkColor8);
	DDX_Control(pDX, 1950, m_ChkColor7);
	DDX_Control(pDX, 1949, m_ChkColor6);
	DDX_Control(pDX, 1948, m_ChkColor5);
	DDX_Control(pDX, 1947, m_ChkColor4);
	DDX_Control(pDX, 1946, m_ChkColor3);
	DDX_Control(pDX, 1945, m_ChkColor2);
	DDX_Control(pDX, 1944, m_ChkColor1);
	DDX_Control(pDX, IDC_BTN_RIGHT, m_BtnRight);
	DDX_Control(pDX, IDC_BTN_LEFT, m_BtnLeft);
	DDX_Control(pDX, 1942, m_ImgHair8);
	DDX_Control(pDX, 1941, m_ImgHair7);
	DDX_Control(pDX, 1940, m_ImgHair6);
	DDX_Control(pDX, 1939, m_ImgHair5);
	DDX_Control(pDX, 1938, m_ImgHair4);
	DDX_Control(pDX, 1937, m_ImgHair3);
	DDX_Control(pDX, 1936, m_ImgHair2);
	DDX_Control(pDX, 1935, m_ImgHair1);
	DDX_Control(pDX, 1933, m_Sta1933);
	DDX_Control(pDX, IDC_STA_TITLE, m_StaTitle);
	DDX_Control(pDX, 1932, m_StaPrice);
	DDX_Control(pDX, 1931, m_ImgBg);
	DDX_Control(pDX, IDC_BTN_UP, m_BtnUp);
	DDX_Control(pDX, 1114, m_BtnOk);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, IDC_BTN_DOWN, m_BtnDown);
	DDX_Control(pDX, IDC_BTN_CLOSE, m_BtnClose);
}

BEGIN_MESSAGE_MAP(CDlgNpcHair, CMyDialog)
	ON_BN_CLICKED(IDC_BTN_CLOSE, OnBtnClose)
	ON_BN_CLICKED(IDC_BTN_DOWN, OnBtnDown)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(1114, OnBtnOk)
	ON_BN_CLICKED(IDC_BTN_UP, OnBtnUp)
	ON_BN_CLICKED(1935, OnImgHair1)
	ON_BN_CLICKED(1936, OnImgHair2)
	ON_BN_CLICKED(1937, OnImgHair3)
	ON_BN_CLICKED(1938, OnImgHair4)
	ON_BN_CLICKED(1939, OnImgHair5)
	ON_BN_CLICKED(1940, OnImgHair6)
	ON_BN_CLICKED(1941, OnImgHair7)
	ON_BN_CLICKED(1942, OnImgHair8)
	ON_BN_CLICKED(1944, OnChkColor1)
	ON_BN_CLICKED(1945, OnChkColor2)
	ON_BN_CLICKED(1946, OnChkColor3)
	ON_BN_CLICKED(1947, OnChkColor4)
	ON_BN_CLICKED(1948, OnChkColor5)
	ON_BN_CLICKED(1949, OnChkColor6)
	ON_BN_CLICKED(1950, OnChkColor7)
	ON_BN_CLICKED(1951, OnChkColor8)
END_MESSAGE_MAP()

void CDlgNpcHair::OnBtnDown()
{
	if ( m_nMaleHairAmount != 0 && m_nMaleHairAmount > m_nCurrentAmount + 6 )
	{
		CDlgNpcHair::ClearHair () ;
		m_nCurrentAmount += 8 ;
		int nHair = 0 ;
		for ( DWORD i = 0; i < g_objShop.GetItemAmount (); i++ )
		{
			CItem* pItem = g_objShop.GetItem ( i ) ;
			if ( pItem && NhrIsHair ( pItem, SEX_MALE ) )
			{
				if ( nHair >= m_nCurrentAmount && nHair < m_nCurrentAmount + 6 )
					CDlgNpcHair::InsertHair ( nHair - m_nCurrentAmount + 1, i ) ;
				nHair++ ;
			}
		}
		m_usFocusHair = 0 ;
	}
	else if ( m_nFemaleHairAmount != 0 && m_nFemaleHairAmount > m_nCurrentAmount + 6 )
	{
		CDlgNpcHair::ClearHair () ;
		m_nCurrentAmount += 8 ;
		int nHair = 0 ;
		for ( DWORD i = 0; i < g_objShop.GetItemAmount (); i++ )
		{
			CItem* pItem = g_objShop.GetItem ( i ) ;
			if ( pItem && NhrIsHair ( pItem, SEX_FEMALE ) )
			{
				if ( nHair >= m_nCurrentAmount && nHair < m_nCurrentAmount + 6 )
					CDlgNpcHair::InsertHair ( nHair - m_nCurrentAmount + 1, i ) ;
				nHair++ ;
			}
		}
		m_usFocusHair = 0 ;
	}
}

void CDlgNpcHair::OnBtnOk()
{
	if ( m_usFocusHair > 0 )
	{
		DWORD dwIndex = 0 ;
		switch ( m_usFocusHair )
		{
		case 1:	dwIndex = m_ImgHair1.GetImageRealID () ;	break ;
		case 2:	dwIndex = m_ImgHair2.GetImageRealID () ;	break ;
		case 3:	dwIndex = m_ImgHair3.GetImageRealID () ;	break ;
		case 4:	dwIndex = m_ImgHair4.GetImageRealID () ;	break ;
		case 5:	dwIndex = m_ImgHair5.GetImageRealID () ;	break ;
		case 6:	dwIndex = m_ImgHair6.GetImageRealID () ;	break ;
		case 7:	dwIndex = m_ImgHair7.GetImageRealID () ;	break ;
		case 8:	dwIndex = m_ImgHair8.GetImageRealID () ;	break ;
		}
		CItem* pItem = g_objShop.GetItem ( m_nColor + dwIndex - 1 ) ;
		if ( pItem == NULL )
			return ;
		if ( pItem->GetPrice () <= g_objHero.GetMoney () )
		{
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10024 ), 0x7D5, 0xFF0000, 0, 0, 0 ) ;
			return ;
		}
		g_objHero.m_objEffect.Add ( "ChangeHair" ) ;
		g_objHero.BuyItem ( pItem->GetTypeID () ) ;
	}
}

void CDlgNpcHair::OnBtnUp()
{
	if ( m_nCurrentAmount > 0 )
	{
		m_nCurrentAmount -= 8 ;
		if ( m_nMaleHairAmount != 0 )
		{
			CDlgNpcHair::ClearHair () ;
			int nHair = 0 ;
			for ( DWORD i = 0; i < g_objShop.GetItemAmount (); i++ )
			{
				CItem* pItem = g_objShop.GetItem ( i ) ;
				if ( pItem && NhrIsHair ( pItem, SEX_MALE ) )
				{
					if ( nHair >= m_nCurrentAmount && nHair < m_nCurrentAmount + 8 )
						CDlgNpcHair::InsertHair ( nHair - m_nCurrentAmount + 1, i ) ;
					nHair++ ;
				}
			}
			m_usFocusHair = 0 ;
		}
		else if ( m_nFemaleHairAmount != 0 )
		{
			CDlgNpcHair::ClearHair () ;
			int nHair = 0 ;
			for ( DWORD i = 0; i < g_objShop.GetItemAmount (); i++ )
			{
				CItem* pItem = g_objShop.GetItem ( i ) ;
				if ( pItem && NhrIsHair ( pItem, SEX_FEMALE ) )
				{
					if ( nHair >= m_nCurrentAmount && nHair < m_nCurrentAmount + 8 )
						CDlgNpcHair::InsertHair ( nHair - m_nCurrentAmount + 1, i ) ;
					nHair++ ;
				}
			}
			m_usFocusHair = 0 ;
		}
	}
}

LRESULT CDlgNpcHair::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_ENABLE:
		m_nRotate = 30 ;
		if ( wParam )
			g_objHero.m_objDummy.LockDummy ( 0, 0, 0 ) ;
		break ;
	case WM_COMMAND:
		if ( wParam == 1 )
		{
			return true ;
		}
		else if ( wParam == 2 )
		{
			return true ;
		}
		break ;
	}

	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgNpcHair::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CDlgNpcHair::GetDlgRect ( rect ) ;
	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose" ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp" ) ;
	m_BtnOk.Init ( rect.left, rect.top, "PublicConfirm" ) ;
	m_ImgBg.Init ( rect.left, rect.top, "RoleVrBG", 2 ) ;
	m_StaTitle.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1933.Init ( rect.left, rect.top, 3 ) ;
	m_StaPrice.Init ( rect.left, rect.top, 2, NULL, "NULL", 1 ) ;
	m_StaPrice.SetFontColor ( 0xC69608 ) ;
	m_BtnLeft.Init ( rect.left, rect.top, "PublicTurnL" ) ;
	m_BtnRight.Init ( rect.left, rect.top, "PublicTurnR" ) ;
	m_BtnDown.Init ( rect.left, rect.top, "PublicBtnPageD" ) ;
	m_BtnUp.Init ( rect.left, rect.top, "PublicBtnPageU" ) ;
	m_ImgHair1.Init ( rect.left, rect.top, NULL, SHOPITEM_IMAGE, -1, "PublicSash50" ) ;
	m_ImgHair2.Init ( rect.left, rect.top, NULL, SHOPITEM_IMAGE, -1, "PublicSash50" ) ;
	m_ImgHair3.Init ( rect.left, rect.top, NULL, SHOPITEM_IMAGE, -1, "PublicSash50" ) ;
	m_ImgHair4.Init ( rect.left, rect.top, NULL, SHOPITEM_IMAGE, -1, "PublicSash50" ) ;
	m_ImgHair5.Init ( rect.left, rect.top, NULL, SHOPITEM_IMAGE, -1, "PublicSash50" ) ;
	m_ImgHair6.Init ( rect.left, rect.top, NULL, SHOPITEM_IMAGE, -1, "PublicSash50" ) ;
	m_ImgHair7.Init ( rect.left, rect.top, NULL, SHOPITEM_IMAGE, -1, "PublicSash50" ) ;
	m_ImgHair8.Init ( rect.left, rect.top, NULL, SHOPITEM_IMAGE, -1, "PublicSash50" ) ;
	m_ChkColor1.Init ( rect.left, rect.top, "ColorSelect1", 2 ) ;
	m_ChkColor2.Init ( rect.left, rect.top, "ColorSelect2", 2 ) ;
	m_ChkColor3.Init ( rect.left, rect.top, "ColorSelect3", 2 ) ;
	m_ChkColor4.Init ( rect.left, rect.top, "ColorSelect4", 2 ) ;
	m_ChkColor5.Init ( rect.left, rect.top, "ColorSelect5", 2 ) ;
	m_ChkColor6.Init ( rect.left, rect.top, "ColorSelect6", 2 ) ;
	m_ChkColor7.Init ( rect.left, rect.top, "ColorSelect7", 2 ) ;
	m_ChkColor8.Init ( rect.left, rect.top, "ColorSelect8", 2 ) ;

	m_strBg = "RoleLookBG" ;

	return TRUE;
}

BOOL CDlgNpcHair::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
														  m_strBg.c_str (),
														  EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni == NULL )
			return false ;
		ShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;

		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnDown.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnUp.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_usFocusHair > 0 )
		{
			m_BtnOk.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_StaPrice.Show ( m_Pnt.x, m_Pnt.y ) ;
		}
		m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_Sta1933.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgBg.Show ( m_Pnt.x, m_Pnt.y ) ;

		if ( m_nTurn == 1 )
			m_nRotate = ( m_nRotate - 10 ) % 360 ;
		else if ( m_nTurn == 2 )
			m_nRotate = ( m_nRotate + 10 ) % 360 ;
		CMyPos RolePos ;
		RolePos.x = 110 ;
		RolePos.y = 370 ;
		g_objHero.m_objDummy.ShowDummy ( RolePos, 130, 0, m_nRotate ) ;

		m_BtnLeft.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnRight.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgHair1.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgHair2.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgHair3.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgHair4.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgHair5.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgHair6.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgHair7.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgHair8.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ChkColor1.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ChkColor2.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ChkColor3.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ChkColor4.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ChkColor5.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ChkColor6.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ChkColor7.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ChkColor8.Show ( m_Pnt.x, m_Pnt.y ) ;

		switch ( m_usFocusHair )
		{
		case 1:	m_ImgHair1.ShowFocus () ;	break ;
		case 2:	m_ImgHair2.ShowFocus () ;	break ;
		case 3:	m_ImgHair3.ShowFocus () ;	break ;
		case 4:	m_ImgHair4.ShowFocus () ;	break ;
		case 5:	m_ImgHair5.ShowFocus () ;	break ;
		case 6:	m_ImgHair6.ShowFocus () ;	break ;
		case 7:	m_ImgHair7.ShowFocus () ;	break ;
		case 8:	m_ImgHair8.ShowFocus () ;	break ;
		}
	}
	return true ;
}

BOOL CDlgNpcHair::PreTranslateMessage(MSG* pMsg)
{
	CRect rect ;
	CPoint pt ;
	switch ( pMsg->message )
	{
	case WM_LBUTTONDOWN:
		::GetWindowRect ( m_BtnLeft.m_hWnd, rect ) ;
		::GetCursorPos ( &pt ) ;
		if ( ::PtInRect ( rect, pt ) )
		{
			m_nTurn = 1 ;
			return CMyDialog::PreTranslateMessage(pMsg);
		}
		::GetWindowRect ( m_BtnRight.m_hWnd, rect ) ;
		if ( ::PtInRect ( rect, pt ) )
			m_nTurn = 2 ;
		break ;
	case WM_LBUTTONUP:
		::GetWindowRect ( m_BtnLeft.m_hWnd, rect ) ;
		::GetCursorPos ( &pt ) ;
		if ( ::PtInRect ( rect, pt ) )
		{
			m_nTurn = 0 ;
			return CMyDialog::PreTranslateMessage(pMsg);
		}
		::GetWindowRect ( m_BtnRight.m_hWnd, rect ) ;
		if ( ::PtInRect ( rect, pt ) )
			m_nTurn = 0 ;
		break ;
	}
	return CMyDialog::PreTranslateMessage(pMsg);
}

BOOL CDlgNpcHair::OpenHairShop(OBJID idNpc)
{
	if ( !g_objShop.Open ( idNpc ) )
		return false ;
	m_idShopNpc = idNpc ;
	m_StaTitle.SetWindowText ( g_objShop.GetShopName () ) ;
	return true ;
}

void CDlgNpcHair::InitHair(int nSex)
{
	m_nMaleHairAmount = 0 ;
	m_nFemaleHairAmount = 0 ;
	m_nCurrentAmount = 0 ;
	m_usFocusHair = 0 ;
	CDlgNpcHair::ClearHair () ;
	switch ( nSex )
	{
	case SEX_MALE:
		{
			for ( DWORD i = 0; i < g_objShop.GetItemAmount (); i++ )
			{
				CItem* pItem = g_objShop.GetItem ( i ) ;
				if ( pItem && NhrIsHair ( pItem, SEX_MALE ) )
				{
					if ( m_nMaleHairAmount >= m_nCurrentAmount && m_nMaleHairAmount < m_nCurrentAmount + 8 )
						CDlgNpcHair::InsertHair ( m_nMaleHairAmount + 1, i ) ;
					m_nMaleHairAmount++ ;
				}
			}
		}
		break ;
	case SEX_FEMALE:
		{
			for ( DWORD i = 0; i < g_objShop.GetItemAmount (); i++ )
			{
				CItem* pItem = g_objShop.GetItem ( i ) ;
				if ( pItem && NhrIsHair ( pItem, SEX_FEMALE ) )
				{
					if ( m_nFemaleHairAmount >= m_nCurrentAmount && m_nFemaleHairAmount < m_nCurrentAmount + 8 )
						CDlgNpcHair::InsertHair ( m_nFemaleHairAmount + 1, i ) ;
					m_nFemaleHairAmount++ ;
				}
			}
		}
		break ;
	}
}

void CDlgNpcHair::InsertHair(int nImgIndex, int nHairIndex)
{
	CItem* pItem = g_objShop.GetItem ( nHairIndex ) ;
	if ( pItem == NULL )
		return ;
	switch ( nImgIndex )
	{
	case 1:	m_ImgHair1.InsertImage ( NULL, nHairIndex, pItem->GetTypeID (), true ) ;	break ;
	case 2:	m_ImgHair2.InsertImage ( NULL, nHairIndex, pItem->GetTypeID (), true ) ;	break ;
	case 3:	m_ImgHair3.InsertImage ( NULL, nHairIndex, pItem->GetTypeID (), true ) ;	break ;
	case 4:	m_ImgHair4.InsertImage ( NULL, nHairIndex, pItem->GetTypeID (), true ) ;	break ;
	case 5:	m_ImgHair5.InsertImage ( NULL, nHairIndex, pItem->GetTypeID (), true ) ;	break ;
	case 6:	m_ImgHair6.InsertImage ( NULL, nHairIndex, pItem->GetTypeID (), true ) ;	break ;
	case 7:	m_ImgHair7.InsertImage ( NULL, nHairIndex, pItem->GetTypeID (), true ) ;	break ;
	case 8:	m_ImgHair8.InsertImage ( NULL, nHairIndex, pItem->GetTypeID (), true ) ;	break ;
	}
}

void CDlgNpcHair::ClearHair()
{
	m_ImgHair1.RemoveImage () ;
	m_ImgHair2.RemoveImage () ;
	m_ImgHair3.RemoveImage () ;
	m_ImgHair4.RemoveImage () ;
	m_ImgHair5.RemoveImage () ;
	m_ImgHair6.RemoveImage () ;
	m_ImgHair7.RemoveImage () ;
	m_ImgHair8.RemoveImage () ;
}

void CDlgNpcHair::OnImgHair1()
{
	if ( m_ImgHair1.GetImageLoadState () )
	{
		m_usFocusHair = 1 ;
		if ( m_nColor == 0 )
		{
			m_ChkColor1.SetCheckValue ( 1 ) ;
			m_nColor = 1 ;
		}
		CDlgNpcHair::ShowHair () ;
	}
}

void CDlgNpcHair::OnImgHair2()
{
	if ( m_ImgHair2.GetImageLoadState () )
	{
		m_usFocusHair = 2 ;
		if ( m_nColor == 0 )
		{
			m_ChkColor1.SetCheckValue ( 1 ) ;
			m_nColor = 1 ;
		}
		CDlgNpcHair::ShowHair () ;
	}
}

void CDlgNpcHair::OnImgHair3()
{
	if ( m_ImgHair3.GetImageLoadState () )
	{
		m_usFocusHair = 3 ;
		if ( m_nColor == 0 )
		{
			m_ChkColor1.SetCheckValue ( 1 ) ;
			m_nColor = 1 ;
		}
		CDlgNpcHair::ShowHair () ;
	}
}

void CDlgNpcHair::OnImgHair4()
{
	if ( m_ImgHair4.GetImageLoadState () )
	{
		m_usFocusHair = 4 ;
		if ( m_nColor == 0 )
		{
			m_ChkColor1.SetCheckValue ( 1 ) ;
			m_nColor = 1 ;
		}
		CDlgNpcHair::ShowHair () ;
	}
}

void CDlgNpcHair::OnImgHair5()
{
	if ( m_ImgHair5.GetImageLoadState () )
	{
		m_usFocusHair = 5 ;
		if ( m_nColor == 0 )
		{
			m_ChkColor1.SetCheckValue ( 1 ) ;
			m_nColor = 1 ;
		}
		CDlgNpcHair::ShowHair () ;
	}
}

void CDlgNpcHair::OnImgHair6()
{
	if ( m_ImgHair6.GetImageLoadState () )
	{
		m_usFocusHair = 6 ;
		if ( m_nColor == 0 )
		{
			m_ChkColor1.SetCheckValue ( 1 ) ;
			m_nColor = 1 ;
		}
		CDlgNpcHair::ShowHair () ;
	}
}

void CDlgNpcHair::OnImgHair7()
{
	if ( m_ImgHair7.GetImageLoadState () )
	{
		m_usFocusHair = 7 ;
		if ( m_nColor == 0 )
		{
			m_ChkColor1.SetCheckValue ( 1 ) ;
			m_nColor = 1 ;
		}
		CDlgNpcHair::ShowHair () ;
	}
}

void CDlgNpcHair::OnImgHair8()
{
	if ( m_ImgHair8.GetImageLoadState () )
	{
		m_usFocusHair = 8 ;
		if ( m_nColor == 0 )
		{
			m_ChkColor1.SetCheckValue ( 1 ) ;
			m_nColor = 1 ;
		}
		CDlgNpcHair::ShowHair () ;
	}
}

void CDlgNpcHair::ShowHair()
{
	if ( m_usFocusHair > 0 )
	{
		DWORD dwIndex = 0 ;
		switch ( m_usFocusHair )
		{
		case 1:	dwIndex = m_ImgHair1.GetImageRealID () ;	break ;
		case 2:	dwIndex = m_ImgHair2.GetImageRealID () ;	break ;
		case 3:	dwIndex = m_ImgHair3.GetImageRealID () ;	break ;
		case 4:	dwIndex = m_ImgHair4.GetImageRealID () ;	break ;
		case 5:	dwIndex = m_ImgHair5.GetImageRealID () ;	break ;
		case 6:	dwIndex = m_ImgHair6.GetImageRealID () ;	break ;
		case 7:	dwIndex = m_ImgHair7.GetImageRealID () ;	break ;
		case 8:	dwIndex = m_ImgHair8.GetImageRealID () ;	break ;
		}
		CItem* pItem = g_objShop.GetItem ( m_nColor + dwIndex - 1 ) ;
		if ( pItem != NULL )
		{
			char szPrice[256] = "" ;
			sprintf ( szPrice, GameDataSetQuery()->GetStr ( 61070 ), pItem->GetPrice () ) ;
			m_StaPrice.SetWindowText ( szPrice ) ;
			g_objHero.m_objDummy.LockDummy ( g_objHero.GetID (), pItem->GetMagic2 (), 0 ) ;
		}
	}
}

void CDlgNpcHair::OnChkColor1()
{
	CDlgNpcHair::SelectColor ( 1 ) ;
}

void CDlgNpcHair::OnChkColor2()
{
	CDlgNpcHair::SelectColor ( 2 ) ;
}

void CDlgNpcHair::OnChkColor3()
{
	CDlgNpcHair::SelectColor ( 3 ) ;
}

void CDlgNpcHair::OnChkColor4()
{
	CDlgNpcHair::SelectColor ( 4 ) ;
}

void CDlgNpcHair::OnChkColor5()
{
	CDlgNpcHair::SelectColor ( 5 ) ;
}

void CDlgNpcHair::OnChkColor6()
{
	CDlgNpcHair::SelectColor ( 6 ) ;
}

void CDlgNpcHair::OnChkColor7()
{
	CDlgNpcHair::SelectColor ( 7 ) ;
}

void CDlgNpcHair::OnChkColor8()
{
	CDlgNpcHair::SelectColor ( 8 ) ;
}

void CDlgNpcHair::SelectColor(int nColor)
{
	if ( nColor != 1 )
		m_ChkColor1.SetCheckValue ( 0 ) ;
	if ( nColor != 2 )
		m_ChkColor2.SetCheckValue ( 0 ) ;
	if ( nColor != 3 )
		m_ChkColor3.SetCheckValue ( 0 ) ;
	if ( nColor != 4 )
		m_ChkColor4.SetCheckValue ( 0 ) ;
	if ( nColor != 5 )
		m_ChkColor5.SetCheckValue ( 0 ) ;
	if ( nColor != 6 )
		m_ChkColor6.SetCheckValue ( 0 ) ;
	if ( nColor != 7 )
		m_ChkColor7.SetCheckValue ( 0 ) ;
	if ( nColor != 8 )
		m_ChkColor8.SetCheckValue ( 0 ) ;
	m_nColor = nColor ;
	CDlgNpcHair::ShowHair () ;
}

void CDlgNpcHair::OnBtnClose()
{
	CDlgNpcHair::EnableWindow ( false ) ;
}

void CDlgNpcHair::OnBtnHelp()
{
}
