#include "stdafx.h"
#include "MyShell.h"
#include "DlgInvestMoney.h"

#include "Hero.h"
#include "GameMsg.h"
#include "GameDataSetProvisional.h"
#include "Nobility.h"
#include "Shop.h"

extern CFont*	g_pGameFont ;

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	IVM_ON_PAY_EMONEY		= 0xF6 ;

CDlgInvestMoney::CDlgInvestMoney(CWnd* pParent )
	: CMyDialog(CDlgInvestMoney::IDD, pParent)
{
	m_nChangeCount = 0 ;
}


void CDlgInvestMoney::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2285, m_StaText3);
	DDX_Control(pDX, 2284, m_StaText2);
	DDX_Control(pDX, 2283, m_StaText1);
	DDX_Control(pDX, 1116, m_ImgMoney);
	DDX_Control(pDX, 2286, m_EdtMoney);
	DDX_Control(pDX, 1115, m_BtnDepot);
	DDX_Control(pDX, 1114, m_BtnOk);
	DDX_Control(pDX, 1258, m_BtnCancel);
}

BEGIN_MESSAGE_MAP(CDlgInvestMoney, CMyDialog)
	ON_BN_CLICKED(1258, OnBtnCancel)
	ON_BN_CLICKED(1114, OnBtnOk)
	ON_BN_CLICKED(1115, OnBtnDepot)
	ON_EN_CHANGE(2286, OnChangeEdtMoney)
END_MESSAGE_MAP()

void CDlgInvestMoney::OnBtnOk()
{
	char szMoney[255] = "" ;
	m_EdtMoney.GetWindowText ( szMoney, 20 ) ;
	::RemoveChar ( szMoney, ',' ) ;
	DWORD nMoney = ( DWORD )_atoi64 ( szMoney ) ;
	unsigned __int64 i64Income = 0, i64Deposit = 0 ;
	if ( m_nType == 305 )
	{
		NobilityInfo30* pInfo = g_objHero.QueryNobility ()->GetInfo30 () ;
		i64Deposit = ( ( unsigned __int64 ) pInfo->dwData0C << 32 ) | pInfo->dwData8 ;
	}
	else
		g_objHero.GetData5320 ( ( DWORD* )&i64Income, ( DWORD* )&i64Deposit ) ;

	switch ( m_nType )
	{
	case 301:
	case 302:
	case 305:
		if ( ( unsigned __int64 )nMoney > i64Deposit )
		{
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 141804 ) ) ;
			EnableWindow ( false ) ;
		}
		break ;
	}

	switch ( m_nType )
	{
	case 201:
		g_objHero.SendAction25EF ( 1, nMoney, 0 ) ;
		break ;
	case 202:
	case 205:
		CDlgInvestMoney::GetParent ()->PostMessage ( WM_MY_MESSAGE, IVM_ON_PAY_EMONEY, m_nType ) ;
		break ;
	case 301:
		g_objHero.SendAction25F0 ( 1, nMoney ) ;
		break ;
	case 302:
		g_objHero.SendAction25F0 ( 0, nMoney ) ;
		break ;
	case 305:
		g_objHero.QueryNobility ()->SendMsg1032Act09 ( nMoney ) ;
		break ;
	}
	EnableWindow ( false ) ;
}

void CDlgInvestMoney::OnBtnDepot()
{
	char szMoney[255] = "" ;
	m_EdtMoney.GetWindowText ( szMoney, 20 ) ;
	::RemoveChar ( szMoney, ',' ) ;
	DWORD nMoney = ( DWORD )_atoi64 ( szMoney ) ;
	if ( m_nType == 202 )
		g_objHero.SendAction25EF ( 0, nMoney, 0 ) ;
	else if ( m_nType == 205 )
		g_objHero.QueryNobility ()->SendMsg1032Act08 ( nMoney, 0 ) ;
	EnableWindow ( false ) ;
}

LRESULT CDlgInvestMoney::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam )
			m_EdtMoney.SetFocus () ;
	}
	else if ( message == WM_COMMAND )
	{
		if ( wParam == 1 )
			return true ;
		else if ( wParam == 2 )
		{
			EnableWindow ( false ) ;
			return true ;
		}
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgInvestMoney::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CDlgInvestMoney::GetDlgRect ( rect ) ;
	CMyDialog::AddKeyDlg ( this ) ;

	m_StaText1.Init ( rect.left, rect.top, 3 ) ;
	m_StaText2.Init ( rect.left, rect.top, 3 ) ;
	m_StaText3.Init ( rect.left, rect.top, 3 ) ;
	m_StaText1.SetFontType ( 1 ) ;
	m_StaText1.SetStaticPosType ( 0 ) ;
	m_StaText2.SetFontType ( 1 ) ;
	m_StaText2.SetStaticPosType ( 0 ) ;
	m_StaText3.SetFontType ( 1 ) ;
	m_StaText3.SetStaticPosType ( 0 ) ;
	m_ImgMoney.Init ( rect.left, rect.top, "PublicBtnMoney01", 2 ) ;
	m_EdtMoney.Init ( rect.left, rect.top ) ;
	m_EdtMoney.LimitText ( 20 ) ;
	m_EdtMoney.SetEditBkID ( "PublicSashName" ) ;
	m_EdtMoney.SetNumber ( true ) ;
	m_EdtMoney.SetZeroFirst ( false ) ;
	m_EdtMoney.SetWindowText ( "0" ) ;
	m_BtnDepot.Init ( rect.left, rect.top, "PayFromDepot" ) ;
	m_BtnOk.Init ( rect.left, rect.top, "PublicConfirm" ) ;
	m_BtnCancel.Init ( rect.left, rect.top, "PublicCancel" ) ;
	m_BtnDepot.GetWindowRect ( m_rcBtnDepot ) ;
	m_BtnOk.GetWindowRect ( m_rcBtnOk ) ;
	m_BtnCancel.GetWindowRect ( m_rcBtnCancel ) ;
	m_rcBtnDepot.OffsetRect ( -rect.left, -rect.top ) ;
	m_rcBtnOk.OffsetRect ( -rect.left, -rect.top ) ;
	m_rcBtnCancel.OffsetRect ( -rect.left, -rect.top ) ;

	m_strBg = "PublicInfoBG02" ;

	return TRUE;
}

BOOL CDlgInvestMoney::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, m_strBg.c_str (), EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni == NULL )
			return false ;
		ShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;

		m_StaText1.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaText2.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaText3.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgMoney.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_EdtMoney.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnOk.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnCancel.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnDepot.IsWindowEnabled () )
			m_BtnDepot.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

void CDlgInvestMoney::SetType(int nType)
{
	EnableWindow ( true ) ;
	m_nType = nType ;
	int nText1 = 0, nText2 = 0, nText3 = 0 ;
	switch ( nType )
	{
	case 201:
		nText1 = 141705 ;
		nText2 = 141706 ;
		nText3 = 141717 ;
		break ;
	case 202:
	case 205:
		nText1 = 141711 ;
		nText2 = 141712 ;
		nText3 = 141716 ;
		break ;
	case 301:
		nText1 = 141707 ;
		nText2 = 141708 ;
		nText3 = 141715 ;
		break ;
	case 302:
	case 305:
		nText1 = 141713 ;
		nText2 = 141714 ;
		nText3 = 141715 ;
		break ;
	}
	m_StaText1.SetWindowText ( GameDataSetQuery()->GetStr ( nText1 ) ) ;
	m_StaText2.SetWindowText ( GameDataSetQuery()->GetStr ( nText2 ) ) ;
	m_StaText3.SetWindowText ( GameDataSetQuery()->GetStr ( nText3 ) ) ;
	m_EdtMoney.SetWindowText ( "0" ) ;
	CDlgInvestMoney::ResetButtons () ;
}

void CDlgInvestMoney::ResetButtons()
{
	CRect rect ;
	CDlgInvestMoney::GetDlgRect ( rect ) ;
	m_BtnDepot.MoveWindow ( m_rcBtnDepot ) ;
	m_BtnOk.MoveWindow ( m_rcBtnOk ) ;
	m_BtnCancel.MoveWindow ( m_rcBtnCancel ) ;
	m_BtnDepot.ChangeImage ( "PayFromDepot" ) ;
	m_BtnOk.ChangeImage ( "PublicConfirm" ) ;
	m_BtnCancel.ChangeImage ( "PublicCancel" ) ;
	m_BtnDepot.EnableWindow ( false ) ;
	if ( m_nType == 202 || m_nType == 205 )
	{
		m_BtnOk.ChangeImage ( "PayFromEmony" ) ;
		int nDepotWidth = m_rcBtnDepot.Width () + m_rcBtnOk.Width () / 3 ;
		int nOkWidth = m_rcBtnOk.Width () / 3 + m_rcBtnOk.Width () ;
		int nCancelWidth = m_rcBtnCancel.Width () ;
		int nGap = ( rect.right - nCancelWidth - nOkWidth - nDepotWidth - rect.left - 32 ) / 2 ;
		int nOkX = nGap + nDepotWidth + 16 ;
		int nCancelX = nOkX + nGap + nOkWidth ;
		m_BtnDepot.MoveWindow ( 16, m_rcBtnDepot.top, nDepotWidth, m_rcBtnDepot.Height () ) ;
		m_BtnOk.MoveWindow ( nOkX, m_rcBtnOk.top, nOkWidth, m_rcBtnOk.Height () ) ;
		m_BtnCancel.MoveWindow ( nCancelX, m_rcBtnCancel.top, nCancelWidth, m_rcBtnCancel.Height () ) ;
		m_BtnDepot.EnableWindow ( true ) ;
	}
}

void CDlgInvestMoney::OnChangeEdtMoney()
{
	char szMoney[255] = "" ;
	m_EdtMoney.GetWindowText ( szMoney, 20 ) ;
	::RemoveChar ( szMoney, ',' ) ;
	m_nChangeCount++ ;
	if ( m_nChangeCount % 2 != 0 )
	{
		unsigned __int64 i64Money = _atoi64 ( szMoney ) ;
		if ( i64Money >= 0x7FFFFFFF )
			i64Money = 0x7FFFFFFF ;
		_i64toa ( i64Money, szMoney, 10 ) ;
		::InsertComma ( szMoney ) ;
		m_EdtMoney.SetWindowText ( szMoney ) ;
		m_EdtMoney.SetSel ( 20, 20 ) ;
	}
}

void CDlgInvestMoney::OnBtnCancel()
{
	EnableWindow ( false ) ;
}

void CDlgInvestMoney::AfterCreate()
{
	if ( g_pGameFont )
		m_EdtMoney.SetFont ( g_pGameFont ) ;
}

BOOL CDlgInvestMoney::IsCaptureKey()
{
	if ( m_bShow && CWnd::GetFocus () == &m_EdtMoney )
		return true ;
	return false ;
}
