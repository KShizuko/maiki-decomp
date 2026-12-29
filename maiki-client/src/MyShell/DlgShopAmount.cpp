#include "stdafx.h"
#include "myshell.h"
#include "DlgShopAmount.h"

#include "Hero.h"
#include "Item.h"
#include "Shop.h"
#include "GameMsg.h"
#include "3DRoleData.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgShopAmount::CDlgShopAmount(CWnd* pParent )
	: CMyDialog(CDlgShopAmount::IDD, pParent)
{
	m_dwCount = 0 ;
	m_dwState = 0 ;
	m_bGift = 0 ;
	m_dwPayMode = 2 ;
	strcpy ( m_szName, "" ) ;
	CMyDialog::AddTopDlg ( this ) ;
}


void CDlgShopAmount::DoDataExchange(CDataExchange* pDX)
{
	DDX_Control(pDX, 1181, m_BtnCancel2);
	DDX_Control(pDX, 3245, m_BtnEmoney);
	DDX_Control(pDX, 3244, m_BtnGift);
	DDX_Control(pDX, 2347, m_StaBuyTip);
	DDX_Control(pDX, 2352, m_StaTip5);
	DDX_Control(pDX, 2350, m_BtnName);
	DDX_Control(pDX, 2339, m_BtnIcon);
	DDX_Control(pDX, 1258, m_BtnCancel);
	DDX_Control(pDX, 2234, m_BtnOK);
	DDX_Control(pDX, 2346, m_StaTip4);
	DDX_Control(pDX, 2345, m_StaTip3);
	DDX_Control(pDX, 2344, m_StaTip2);
	DDX_Control(pDX, 2343, m_StaTip1);
	DDX_Control(pDX, 1093, m_EdtAmount);
	DDX_Control(pDX, 2342, m_BtnMax);
	DDX_Control(pDX, 2341, m_Btn10);
	DDX_Control(pDX, 2340, m_Btn5);
	DDX_Control(pDX, 2349, m_Btn2);
}


BEGIN_MESSAGE_MAP(CDlgShopAmount, CMyDialog)
	ON_BN_CLICKED(2349, OnBtn2)
	ON_BN_CLICKED(2340, OnBtn5)
	ON_BN_CLICKED(2341, OnBtn10)
	ON_BN_CLICKED(2342, OnBtnMax)
	ON_BN_CLICKED(2234, OnBtnOK)
	ON_BN_CLICKED(1258, OnBtnCancel)
	ON_BN_CLICKED(3244, OnBtnGift)
	ON_BN_CLICKED(1181, OnBtnCancel2)
	ON_BN_CLICKED(3245, OnBtnEmoney)
END_MESSAGE_MAP()

LRESULT CDlgShopAmount::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( !wParam )
			m_bGift = 0 ;
	}
	else if ( message == WM_COMMAND )
	{
		if ( wParam == 1 || wParam == 2 )
			return 1 ;
	}
	return CMyDialog::WindowProc ( message, wParam, lParam ) ;
}

BOOL CDlgShopAmount::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return TRUE ;
	IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, m_strBg.c_str (), EXIGENCE_IMMEDIATE ) ;
	if ( !pShowAni )
		return FALSE ;
	pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y, 0, 0 ) ;
	CRect rc ;
	::GetWindowRect ( m_BtnIcon.m_hWnd, rc ) ;
	ScreenToClient ( rc ) ;
	IAni* pIcon = RoleDataQuery()->GetItemMinIcon ( m_idType, 0 ) ;
	if ( pIcon )
	{
		CMyBitmap* pBmp = pIcon->GetFrame ( 0 ) ;
		if ( pBmp )
			pBmp->ShowEx ( m_Pnt.x + rc.left, m_Pnt.y + rc.top, NULL, 64, 64, 0, 0, 0 ) ;
	}
	::GetWindowRect ( m_BtnName.m_hWnd, rc ) ;
	ScreenToClient ( rc ) ;
	IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "PublicSashMoney01", EXIGENCE_IMMEDIATE ) ;
	if ( pAni )
	{
		int x = m_Pnt.x + rc.left ;
		int y = m_Pnt.y + rc.top ;
		pAni->Show ( 0, x, y, 0, 0 ) ;
		CMyBitmap::ShowString ( x + 2, y + 2, 0xFFFF00, m_szName, GameDataSetQuery()->GetStr ( 50000 ), 12, 0 ) ;
	}
	if ( m_BtnOK.IsWindowEnabled () )
		m_BtnOK.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnCancel.IsWindowEnabled () )
		m_BtnCancel.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnGift.IsWindowEnabled () )
		m_BtnGift.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnEmoney.IsWindowEnabled () )
		m_BtnEmoney.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnCancel2.IsWindowEnabled () )
		m_BtnCancel2.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaTip1.IsWindowEnabled () )
		m_StaTip1.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaTip2.IsWindowEnabled () )
		m_StaTip2.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaTip3.IsWindowEnabled () )
		m_StaTip3.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaTip4.IsWindowEnabled () )
		m_StaTip4.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaTip5.IsWindowEnabled () )
		m_StaTip5.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_Btn2.IsWindowEnabled () )
		m_Btn2.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_Btn5.IsWindowEnabled () )
		m_Btn5.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_Btn10.IsWindowEnabled () )
		m_Btn10.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnMax.IsWindowEnabled () )
		m_BtnMax.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_EdtAmount.IsWindowEnabled () )
		m_EdtAmount.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaBuyTip.IsWindowEnabled () )
		m_StaBuyTip.Show ( m_Pnt.x, m_Pnt.y ) ;
	return TRUE ;
}

BOOL CDlgShopAmount::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);
	CMyDialog::AddKeyDlg ( this ) ;
	m_BtnOK.Init ( rect.left, rect.top, "PublicConfirm", 0, 0, "NULL", 0 ) ;
	m_BtnCancel.Init ( rect.left, rect.top, "PublicCancel", 0, 0, "NULL", 0 ) ;
	m_BtnGift.Init ( rect.left, rect.top, "UELargessBtn1", 0, 0, "NULL", 0 ) ;
	m_BtnEmoney.Init ( rect.left, rect.top, "UseEmoneyBtn1", 0, 0, "NULL", 0 ) ;
	m_BtnCancel2.Init ( rect.left, rect.top, "PublicCancel", 0, 0, "NULL", 0 ) ;
	m_Btn2.Init ( rect.left, rect.top, "NO02", 0, 0, "NULL", 0 ) ;
	m_Btn5.Init ( rect.left, rect.top, "NO05", 0, 0, "NULL", 0 ) ;
	m_Btn10.Init ( rect.left, rect.top, "NO10", 0, 0, "NULL", 0 ) ;
	m_BtnMax.Init ( rect.left, rect.top, "NOMax", 0, 0, "NULL", 0 ) ;
	m_StaTip1.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaTip1.SetWindowText ( GameDataSetQuery()->GetStr ( 141501 ) ) ;
	m_StaTip2.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaTip2.SetWindowText ( GameDataSetQuery()->GetStr ( 141502 ) ) ;
	m_StaTip3.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaTip3.SetWindowText ( GameDataSetQuery()->GetStr ( 141503 ) ) ;
	m_StaTip4.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaTip4.SetFontColor ( 0xFFFFFF ) ;
	m_StaTip5.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaTip5.SetFontColor ( 0xFFFFFF ) ;
	m_StaTip5.SetWindowText ( GameDataSetQuery()->GetStr ( 160115 ) ) ;
	m_StaBuyTip.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_StaBuyTip.SetFontColor ( 0xFFFF00 ) ;
	m_StaBuyTip.SetFontName ( 0 ) ;
	m_StaBuyTip.SetFontSize ( 8, 16 ) ;
	m_StaBuyTip.SetWindowText ( "" ) ;
	m_BtnIcon.Init ( rect.left, rect.top, "", 0, 0, "NULL", 0 ) ;
	m_BtnName.Init ( rect.left, rect.top, "", 0, 0, "NULL", 0 ) ;
	m_EdtAmount.Init ( rect.left, rect.top, 0, NULL, 0, 0xFFFFFF ) ;
	::SendMessage ( m_EdtAmount.m_hWnd, EM_LIMITTEXT, 3, 0 ) ;
	m_EdtAmount.SetEditBkID ( "PublicSashName" ) ;
	m_EdtAmount.SetNumber ( true ) ;
	m_EdtAmount.SetZeroFirst ( false ) ;
	m_strBg = "PublicInfoBG03" ;
	return TRUE;
}

void CDlgShopAmount::OnBtn2()
{
	this->SetAmount ( 2 ) ;
}

void CDlgShopAmount::OnBtn5()
{
	this->SetAmount ( 5 ) ;
}

void CDlgShopAmount::OnBtn10()
{
	this->SetAmount ( 10 ) ;
}

void CDlgShopAmount::OnBtnMax()
{
	DWORD dwMost = 0 ;
	DWORD dwAmount = g_objShop.GetItemAmount () ;
	for ( DWORD i = 0 ; i < dwAmount ; i++ )
	{
		CItem* pItem = g_objShop.GetItem ( i ) ;
		if ( pItem && pItem->GetTypeID () == m_idType )
		{
			dwMost = g_objHero.GetEmoneyEx ( 1 ) / pItem->m_infoType.dwData188 ;
			break ;
		}
	}
	int nRoom ;
	if ( m_uType == 0x197 )
	{
		nRoom = g_objHero.GetPackageMaxItemAmount () ;
		nRoom -= g_objHero.GetPackageItemAmount () ;
	}
	else
	{
		nRoom = g_objHero.GetPackageLimit ( 0 ) ;
		nRoom -= g_objHero.GetItemAmount ( 0 ) ;
	}
	if ( ( int )dwMost < nRoom )
		nRoom = dwMost ;
	this->SetAmount ( nRoom ) ;
}

void CDlgShopAmount::Reset()
{
	this->EnableWindow ( true ) ;
	m_dwState = 0 ;
	m_dwPayMode = 2 ;
	m_strBg = "PublicInfoBG03" ;
	m_Btn2.EnableWindow ( true ) ;
	m_Btn5.EnableWindow ( true ) ;
	m_Btn10.EnableWindow ( true ) ;
	m_BtnMax.EnableWindow ( true ) ;
	m_StaTip1.EnableWindow ( true ) ;
	m_StaTip2.EnableWindow ( true ) ;
	m_StaTip3.EnableWindow ( true ) ;
	m_StaTip4.EnableWindow ( true ) ;
	m_StaTip5.EnableWindow ( true ) ;
	m_EdtAmount.EnableWindow ( true ) ;
	m_StaBuyTip.EnableWindow ( false ) ;
	m_EdtAmount.SetWindowText ( "1" ) ;
	m_EdtAmount.SetFocus () ;
	if ( HIWORD ( m_dwData ) == 3 )
	{
		if ( m_uType == 0x197 )
			m_StaTip2.SetWindowText ( GameDataSetQuery()->GetStr ( 129224 ) ) ;
		else
			m_StaTip2.SetWindowText ( GameDataSetQuery()->GetStr ( 141502 ) ) ;
	}
	else
		m_StaTip2.SetWindowText ( GameDataSetQuery()->GetStr ( 141505 ) ) ;
	char szText[256] = { 0 } ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( 141504 ), LOWORD ( m_dwData ), m_szText ) ;
	m_StaTip4.SetWindowText ( szText ) ;
	m_BtnGift.EnableWindow ( false ) ;
	m_BtnEmoney.EnableWindow ( false ) ;
	m_BtnCancel2.EnableWindow ( false ) ;
	m_BtnOK.EnableWindow ( true ) ;
	m_BtnCancel.EnableWindow ( true ) ;
}

void CDlgShopAmount::SetItemType(OBJID idType)
{
	m_idType = idType ;
}

BOOL CDlgShopAmount::SetConfirm(UINT uType, const char* pszName, DWORD dwData)
{
	m_uType = uType ;
	m_dwData = dwData ;
	if ( pszName )
	{
		strcpy ( m_szText, pszName ) ;
		strcpy ( m_szName, pszName ) ;
	}
	this->Reset () ;
	return TRUE ;
}

void CDlgShopAmount::OnBtnOK()
{
	m_dwPayMode = 2 ;
	if ( m_dwState == 0 )
	{
		m_EdtAmount.GetWindowText ( m_szText, 16 ) ;
		if ( atoi ( m_szText ) != 0 )
			::PostMessage ( CDlgShopAmount::GetParent ()->m_hWnd, WM_MY_MESSAGE, 0x1B, -( int )HIWORD ( m_dwData ) ) ;
	}
	else if ( m_dwState == 1 )
	{
		::PostMessage ( CDlgShopAmount::GetParent ()->m_hWnd, WM_MY_MESSAGE, 0x1B, -2 ) ;
		this->EnableWindow ( false ) ;
	}
}

void CDlgShopAmount::OnBtnCancel()
{
	if ( m_dwState == 0 )
	{
		::PostMessage ( CDlgShopAmount::GetParent ()->m_hWnd, WM_MY_MESSAGE, 0x1B, HIWORD ( m_dwData ) + 100 ) ;
		this->EnableWindow ( false ) ;
	}
	else if ( m_dwState == 1 )
		this->EnableWindow ( false ) ;
}

void CDlgShopAmount::SetAmount(int nAmount)
{
	if ( !m_bCreated )
		return ;
	if ( !nAmount )
		return ;
	if ( m_uType == 0x197 )
	{
		int nCount = g_objHero.GetPackageItemAmount () ;
		if ( nCount >= g_objHero.GetPackageMaxItemAmount () )
		{
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 129254 ), 0x7D5, 0xFF0000, 0, false, false ) ;
			return ;
		}
	}
	else
	{
		int nCount = g_objHero.GetItemAmount ( 0 ) ;
		if ( nCount >= g_objHero.GetPackageLimit ( 0 ) )
		{
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 141500 ), 0x7D5, 0xFF0000, 0, false, false ) ;
			return ;
		}
	}
	DWORD dwAmount = g_objShop.GetItemAmount () ;
	for ( DWORD i = 0 ; i < dwAmount ; i++ )
	{
		CItem* pItem = g_objShop.GetItem ( i ) ;
		if ( pItem && pItem->GetTypeID () == m_idType )
		{
			g_objHero.GetEmoneyEx ( 1 ) ;
			break ;
		}
	}
	char szAmount[32] = "" ;
	_itoa ( nAmount, szAmount, 10 ) ;
	m_EdtAmount.SetWindowText ( szAmount ) ;
	this->OnBtnOK () ;
}

BOOL CDlgShopAmount::PreTranslateMessage(MSG* pMsg)
{
	if ( pMsg->message == WM_KEYDOWN && ( ::GetKeyState ( VK_RETURN ) & 0xFF80 ) )
		this->OnBtnOK () ;
	return CMyDialog::PreTranslateMessage ( pMsg ) ;
}

BOOL CDlgShopAmount::IsCaptureKey()
{
	if ( m_bShow && CWnd::GetFocus () == &m_EdtAmount )
		return true ;
	return false ;
}

void CDlgShopAmount::Open()
{
	if ( !m_bCreated )
		return ;
	m_dwState = 1 ;
	if ( m_bGift )
	{
		m_BtnGift.EnableWindow ( true ) ;
		m_BtnEmoney.EnableWindow ( true ) ;
		m_BtnCancel2.EnableWindow ( true ) ;
		m_BtnOK.EnableWindow ( false ) ;
		m_BtnCancel.EnableWindow ( false ) ;
		m_strBg = "SpecialBG1" ;
	}
	else
	{
		m_BtnGift.EnableWindow ( false ) ;
		m_BtnEmoney.EnableWindow ( false ) ;
		m_BtnCancel2.EnableWindow ( false ) ;
		m_BtnOK.EnableWindow ( true ) ;
		m_BtnCancel.EnableWindow ( true ) ;
		m_strBg = "PublicInfoBG03" ;
	}
	m_Btn2.EnableWindow ( false ) ;
	m_Btn5.EnableWindow ( false ) ;
	m_Btn10.EnableWindow ( false ) ;
	m_BtnMax.EnableWindow ( false ) ;
	m_StaTip1.EnableWindow ( false ) ;
	m_StaTip2.EnableWindow ( false ) ;
	m_StaTip3.EnableWindow ( false ) ;
	m_StaTip4.EnableWindow ( false ) ;
	m_StaTip5.EnableWindow ( false ) ;
	m_EdtAmount.EnableWindow ( false ) ;
	m_StaBuyTip.EnableWindow ( true ) ;
	char szText[255] = "" ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( 160164 ), m_dwCount, m_szName ) ;
	m_StaBuyTip.SetWindowText ( szText ) ;
}

void CDlgShopAmount::SetCount(DWORD dwCount)
{
	m_dwCount = dwCount ;
}

void CDlgShopAmount::OnBtnGift()
{
	m_dwPayMode = 1 ;
	if ( m_dwState != 1 )
		return ;
	::PostMessage ( CDlgShopAmount::GetParent ()->m_hWnd, WM_MY_MESSAGE, 0x1B, -2 ) ;
	this->EnableWindow ( false ) ;
}

void CDlgShopAmount::OnBtnEmoney()
{
	m_dwPayMode = 2 ;
	if ( m_dwState != 1 )
		return ;
	::PostMessage ( CDlgShopAmount::GetParent ()->m_hWnd, WM_MY_MESSAGE, 0x1B, -2 ) ;
	this->EnableWindow ( false ) ;
}

DWORD CDlgShopAmount::GetPayMode()
{
	return m_dwPayMode ;
}

void CDlgShopAmount::SetGift(BOOL bGift)
{
	m_bGift = bGift ;
}

void CDlgShopAmount::OnBtnCancel2()
{
	this->EnableWindow(false);
}
