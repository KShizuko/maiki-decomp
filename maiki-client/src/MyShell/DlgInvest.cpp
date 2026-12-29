#include "stdafx.h"
#include "MyShell.h"
#include "DlgInvest.h"

#include "Hero.h"
#include "Shop.h"
#include "GameDataSetProvisional.h"
#include "Nobility.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	IVT_ON_FETCH_INCOME		= 0xEF ;
const int	IVT_ON_FETCH_DEPOSIT	= 0xF0 ;
const int	IVT_ON_ADD_DEPOSIT		= 0xF1 ;
const int	IVT_CMD_MSG				= CMD_NORMAL + 197 ;

CDlgInvest::CDlgInvest(CWnd* pParent )
	: CMyDialog(CDlgInvest::IDD, pParent)
{
	m_i64Income = 0 ;
}


void CDlgInvest::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2229, m_StaTitle);
	DDX_Control(pDX, 2288, m_StaPic2);
	DDX_Control(pDX, 2286, m_StaPic1);
	DDX_Control(pDX, 2282, m_StaIncome);
	DDX_Control(pDX, 2285, m_StaIncomeTitle);
	DDX_Control(pDX, 2287, m_StaDepositTitle);
	DDX_Control(pDX, 2283, m_StaDeposit);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 2191, m_BtnFetchDeposit);
	DDX_Control(pDX, 2281, m_BtnFetchIncome);
	DDX_Control(pDX, 1180, m_BtnClose);
	DDX_Control(pDX, 1258, m_BtnCancel);
	DDX_Control(pDX, 2190, m_BtnAddDeposit);
}

BEGIN_MESSAGE_MAP(CDlgInvest, CMyDialog)
	ON_BN_CLICKED(2190, OnBtnAddDeposit)
	ON_BN_CLICKED(1258, OnBtnCancel)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(2281, OnBtnFetchIncome)
	ON_BN_CLICKED(2191, OnBtnFetchDeposit)
	ON_BN_CLICKED(1113, OnBtnHelp)
END_MESSAGE_MAP()

LRESULT CDlgInvest::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_COMMAND )
	{
		if ( wParam == 1 )
			return true ;
		else if ( wParam == 2 )
		{
			CDlgInvest::OnBtnClose () ;
			return true ;
		}
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgInvest::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CDlgInvest::GetDlgRect ( rect ) ;

	m_StaTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 141700 ) ) ;
	m_StaPic1.Init ( rect.left, rect.top, 1, "PublicBtnMoney01" ) ;
	m_StaPic2.Init ( rect.left, rect.top, 1, "PublicBtnMoney01" ) ;
	m_StaIncomeTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaDepositTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaIncome.Init ( rect.left, rect.top, 3, NULL, "PublicSashName" ) ;
	m_StaDeposit.Init ( rect.left, rect.top, 3, NULL, "PublicSashName" ) ;
	m_BtnCancel.Init ( rect.left, rect.top, "PublicClose" ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp" ) ;
	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose" ) ;
	m_BtnFetchDeposit.Init ( rect.left, rect.top, "FetchDeposit" ) ;
	m_BtnFetchIncome.Init ( rect.left, rect.top, "FetchIncome" ) ;
	m_BtnAddDeposit.Init ( rect.left, rect.top, "AddDeposit" ) ;
	m_StaIncomeTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 141701 ) ) ;
	m_StaDepositTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 141702 ) ) ;

	m_strBg = "BankBG" ;

	return TRUE;
}

void CDlgInvest::SetInfo(const unsigned __int64& i64Income, const unsigned __int64& i64Deposit)
{
	char szMoney[255] = "" ;
	_ui64toa ( i64Income, szMoney, 10 ) ;
	InsertComma ( szMoney ) ;
	m_StaIncome.SetWindowText ( szMoney ) ;
	m_i64Income = i64Income ;
	_ui64toa ( i64Deposit, szMoney, 10 ) ;
	InsertComma ( szMoney ) ;
	m_StaDeposit.SetWindowText ( szMoney ) ;
}

void CDlgInvest::OnBtnAddDeposit()
{
	if ( m_nType == 1 || m_nType == 4 )
	{
		if ( ( USHORT ) g_objHero.GetSyndicateRank () != 1000 )
		{
			::PostCmd ( IVT_CMD_MSG, 141807 ) ;
			return ;
		}
	}
	CDlgInvest::GetParent ()->PostMessage ( WM_MY_MESSAGE, IVT_ON_ADD_DEPOSIT, m_nType ) ;
	EnableWindow ( false ) ;
}

void CDlgInvest::OnBtnFetchIncome()
{
	if ( m_i64Income != 0 )
	{
		if ( m_nType == 1 || m_nType == 4 )
		{
			if ( ( USHORT ) g_objHero.GetSyndicateRank () != 1000 )
			{
				::PostCmd ( IVT_CMD_MSG, 141800 ) ;
				return ;
			}
		}
		CDlgInvest::GetParent ()->PostMessage ( WM_MY_MESSAGE, IVT_ON_FETCH_INCOME, m_nType ) ;
		EnableWindow ( false ) ;
	}
}

void CDlgInvest::OnBtnFetchDeposit()
{
	if ( m_nType == 1 || m_nType == 4 )
	{
		if ( ( USHORT ) g_objHero.GetSyndicateRank () != 1000 )
		{
			::PostCmd ( IVT_CMD_MSG, 141808 ) ;
			return ;
		}
	}
	CDlgInvest::GetParent ()->PostMessage ( WM_MY_MESSAGE, IVT_ON_FETCH_DEPOSIT, m_nType ) ;
	EnableWindow ( false ) ;
}

BOOL CDlgInvest::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, m_strBg.c_str (), EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni == NULL )
			return false ;
		ShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;

		m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaPic1.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaIncome.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaIncomeTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnFetchIncome.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnCancel.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnAddDeposit.IsWindowEnabled () )
			m_BtnAddDeposit.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaDepositTitle.IsWindowEnabled () )
			m_StaDepositTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaDeposit.IsWindowEnabled () )
			m_StaDeposit.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaPic2.IsWindowEnabled () )
			m_StaPic2.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnFetchDeposit.IsWindowEnabled () )
			m_BtnFetchDeposit.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

void CDlgInvest::SetType(int nType)
{
	EnableWindow ( true ) ;
	m_nType = nType ;
	switch ( nType )
	{
	case 1:
	case 2:
	case 5:
		m_StaPic2.EnableWindow ( true ) ;
		m_StaDepositTitle.EnableWindow ( true ) ;
		m_StaDeposit.EnableWindow ( true ) ;
		m_BtnFetchDeposit.EnableWindow ( true ) ;
		m_BtnAddDeposit.EnableWindow ( true ) ;
		break ;
	case 3:
	case 4:
	case 6:
		m_StaPic2.EnableWindow ( false ) ;
		m_StaDepositTitle.EnableWindow ( false ) ;
		m_StaDeposit.EnableWindow ( false ) ;
		m_BtnFetchDeposit.EnableWindow ( false ) ;
		m_BtnAddDeposit.EnableWindow ( false ) ;
		break ;
	}
	m_StaDeposit.SetWindowText ( "0" ) ;
	m_StaIncome.SetWindowText ( "0" ) ;
	if ( nType == 2 || nType == 3 )
		g_objHero.SendAction25F2 ( 0 ) ;
	else if ( nType == 1 || nType == 4 )
		g_objHero.SendAction25F2 ( 1 ) ;
	else if ( nType == 5 || nType == 6 )
		g_objHero.QueryNobility ()->SendMsg1032Act0B ( nType == 5 ) ;
}

void CDlgInvest::OnBtnCancel()
{
	EnableWindow ( false ) ;
}

void CDlgInvest::OnBtnClose()
{
	EnableWindow ( false ) ;
}

void CDlgInvest::OnBtnHelp()
{
}
