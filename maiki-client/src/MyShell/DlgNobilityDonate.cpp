#include "stdafx.h"
#include "myshell.h"
#include "DlgNobilityDonate.h"

#include "Hero.h"
#include "GameMsg.h"
#include "Nobility.h"
#include "3DRoleDataEx.h"
#include "MyGameDataImp.h"
#include "Shop.h"
#include "MyShellDlg.h"
#include "GameDataSetProvisional.h"
#include <math.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const __int64	NOBILITYDONATE_DONATION_MIN	= NOBILITY_DONATION_MIN ;
const float		NOBILITYDONATE_EMONEY_RATE	= 1.369863e-05f ;
const DWORD		NOBILITYDONATE_COLOR_RULE	= 0xC69608 ;

CDlgNobilityDonate::CDlgNobilityDonate(CWnd* pParent )
	: CMyDialog(CDlgNobilityDonate::IDD, pParent)
	, m_nChange ( 0 )
{
	m_i64Donation = 0 ;
	m_nEmoney = 0 ;
	m_pStaRule[0] = &m_StaRule1 ;
	m_pStaRule[1] = &m_StaRule2 ;
	m_pStaRule[2] = &m_StaRule3 ;
	m_pStaRule[3] = &m_StaRule4 ;
	m_pChkTitle[0] = &m_ChkKing ;
	m_pChkTitle[1] = &m_ChkDuke ;
	m_pChkTitle[2] = &m_ChkMarquis ;
	m_pChkTitle[3] = &m_ChkEarl ;
	m_pChkTitle[4] = &m_ChkViscount ;
	m_pStaRule[5] = &m_StaRule6 ;
	m_pChkTitle[5] = &m_ChkBaron ;
	m_nTitle = 1 ;
	m_pStaRule[4] = &m_StaRule5 ;
}


void CDlgNobilityDonate::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 3046, m_BtnChatEffect);
	DDX_Control(pDX, 3048, m_StaInfo);
	DDX_Control(pDX, 3060, m_StaRule6);
	DDX_Control(pDX, 3059, m_StaRule5);
	DDX_Control(pDX, 3058, m_StaRule4);
	DDX_Control(pDX, 3057, m_StaRule3);
	DDX_Control(pDX, 3056, m_StaRule2);
	DDX_Control(pDX, 3050, m_StaRule1);
	DDX_Control(pDX, 1146, m_ChkViscount);
	DDX_Control(pDX, 1147, m_ChkBaron);
	DDX_Control(pDX, 3049, m_ChkKing);
	DDX_Control(pDX, 1144, m_ChkMarquis);
	DDX_Control(pDX, 1143, m_ChkDuke);
	DDX_Control(pDX, 1180, m_BtnCloseX);
	DDX_Control(pDX, 1145, m_ChkEarl);
	DDX_Control(pDX, 1115, m_BtnHelp);
	DDX_Control(pDX, 1094, m_EditDonation);
	DDX_Control(pDX, 1141, m_BtnClose);
	DDX_Control(pDX, 1140, m_BtnList);
	DDX_Control(pDX, 1139, m_BtnDonate);
	DDX_Control(pDX, 1457, m_StaTip);
}


BEGIN_MESSAGE_MAP(CDlgNobilityDonate, CMyDialog)
	ON_EN_CHANGE(1094, OnChangeEditDonation)
	ON_BN_CLICKED(1139, OnBtnDonate)
	ON_BN_CLICKED(1140, OnBtnList)
	ON_BN_CLICKED(1141, OnBtnClose)
	ON_BN_CLICKED(1115, OnBtnHelp)
	ON_BN_CLICKED(1145, OnChkEarl)
	ON_BN_CLICKED(1180, OnBtnCloseX)
	ON_BN_CLICKED(1143, OnChkDuke)
	ON_BN_CLICKED(1144, OnChkMarquis)
	ON_BN_CLICKED(3049, OnChkKing)
	ON_BN_CLICKED(1147, OnChkBaron)
	ON_BN_CLICKED(1146, OnChkViscount)
	ON_BN_CLICKED(3046, OnBtnChatEffect)
END_MESSAGE_MAP()

BOOL CDlgNobilityDonate::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return true ;
	IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
		m_strBg.c_str (),
		EXIGENCE_IMMEDIATE );
	if ( pShowAni == NULL )
		return false ;
	pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
	pShowAni->Show ( 1, m_Pnt.x, m_Pnt.y + 512 ) ;

	m_EditDonation.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnDonate.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
	for ( int i = 0; i < NOBILITYDONATE_TITLES; i++ )
	{
		m_pStaRule[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		m_pChkTitle[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	m_BtnChatEffect.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnCloseX.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaInfo.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnChatEffect.IsWindowEnabled () && m_BtnChatEffect.IsMouseFocus () )
	{
		CRect rect ;
		::GetWindowRect ( m_BtnChatEffect.m_hWnd, rect ) ;
		CDlgNobilityDonate::ScreenToClient ( rect ) ;
		ShowTipText ( GameDataSetQuery()->GetStr ( 161019 ), m_Pnt.x + rect.left, m_Pnt.y + rect.top, 20, 0xFFFFFF, 0 ) ;
	}
	return true ;
}

void CDlgNobilityDonate::AfterCreate()
{
	if ( g_pGameFont )
		m_EditDonation.SetFont ( g_pGameFont ) ;
}

BOOL CDlgNobilityDonate::IsCaptureKey()
{
	if ( m_bShow && CWnd::GetFocus () == &m_EditDonation )
		return true ;
	return false ;
}

BOOL CDlgNobilityDonate::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	CMyDialog::AddKeyDlg ( this ) ;

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_EditDonation.Init ( rect.left, rect.top, false, NULL, 0, 0xFFFFFF ) ;
	m_EditDonation.SetOffset ( CPoint ( 1, 0 ) ) ;
	::SendMessage ( m_EditDonation.m_hWnd, EM_LIMITTEXT, 13, 0 ) ;
	m_EditDonation.SetWindowText ( "0" ) ;
	m_BtnList.Init ( rect.left, rect.top, "ContributeTaxis", 0, 0, "NULL", 0 ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "NoblessHelp", 0, 0, "NULL", 0 ) ;
	m_StaTip.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "kni_but_bz", 0, 0, "NULL", 2 ) ;
	m_BtnCloseX.Init ( rect.left, rect.top, "kni_but_x", 0, 0, "NULL", 2 ) ;
	m_BtnDonate.Init ( rect.left, rect.top, "kni_but_jk", 0, 0, "NULL", 2 ) ;
	m_BtnChatEffect.Init ( rect.left, rect.top, "kni_but_lqzyltxg", 0, 0, "NULL", 2 ) ;
	m_BtnClose.Init ( rect.left, rect.top, "kni_but_gb", 0, 0, "NULL", 2 ) ;
	char szTitle[NOBILITYDONATE_TITLES][128] = { "kni_but_w", "kni_but_gj", "kni_but_hj", "kni_but_bj", "kni_but_zj", "kni_but_xj" } ;
	for ( int j = 0; j < NOBILITYDONATE_TITLES; j++ )
		m_pChkTitle[j]->Init ( rect.left, rect.top, szTitle[j], 2, "NULL" ) ;

	m_StaInfo.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	DWORD dwColor = strtol ( GameDataSetQuery()->GetStr ( 161006 ), NULL, 16 ) ;
	if ( dwColor == 0 )
		dwColor = 0xFFFFFF ;
	m_StaInfo.SetFontColor ( dwColor ) ;
	m_StaInfo.SetFontName ( 1 ) ;

	m_infoRule[0].nPlaces = 3 ;
	m_infoRule[0].strCondition = GameDataSetQuery()->GetStr ( 161007 ) ;
	m_infoRule[0].nLevel = 6 ;
	m_infoRule[1].nPlaces = 12 ;
	m_infoRule[1].strCondition = GameDataSetQuery()->GetStr ( 161008 ) ;
	m_infoRule[1].nLevel = 5 ;
	m_infoRule[2].nPlaces = 35 ;
	m_infoRule[2].strCondition = GameDataSetQuery()->GetStr ( 161009 ) ;
	m_infoRule[2].nLevel = 4 ;
	m_infoRule[3].nPlaces = -1 ;
	m_infoRule[3].strCondition = GameDataSetQuery()->GetStr ( 161010 ) ;
	m_infoRule[3].nLevel = 3 ;
	m_infoRule[4].nPlaces = -1 ;
	m_infoRule[4].strCondition = GameDataSetQuery()->GetStr ( 161011 ) ;
	m_infoRule[4].nLevel = 2 ;
	m_infoRule[5].nPlaces = -1 ;
	m_infoRule[5].strCondition = GameDataSetQuery()->GetStr ( 161012 ) ;
	m_infoRule[5].nLevel = 1 ;

	for ( int k = 0; k < NOBILITYDONATE_TITLES; k++ )
	{
		m_pStaRule[k]->Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
		m_pStaRule[k]->SetFontColor ( NOBILITYDONATE_COLOR_RULE ) ;
		char szLine[128] = { 0 } ;
		char szPlaces[128] = { 0 } ;
		if ( m_infoRule[k].nPlaces == -1 )
			strcpy ( szPlaces, GameDataSetQuery()->GetStr ( 161013 ) ) ;
		else
			sprintf ( szPlaces, "%d", m_infoRule[k].nPlaces ) ;
		sprintf ( szLine, "%6s%8s%-20s%6d", szPlaces, " ", m_infoRule[k].strCondition.c_str (), m_infoRule[k].nLevel ) ;
		m_pStaRule[k]->SetWindowText ( szLine ) ;
	}
	{
		char szUnClick[NOBILITYDONATE_TITLES][128] = { "kni_wBtnUnClick", "kni_gjBtnUnClick", "kni_hjBtnUnClick", "kni_bjBtnUnClick", "kni_zjBtnUnClick", "kni_xjBtnUnClick" } ;
		int nFrom, nTab ;
		m_nTitle = NobilityTabsByRank ( g_objHero.GetNobilityRank (), &nFrom, &nTab ) ;
		for ( int nOff = nFrom; nOff < NOBILITYDONATE_TITLES; nOff++ )
		{
			m_pChkTitle[nOff]->ChangeImage ( szUnClick[nOff] ) ;
			m_pChkTitle[nOff]->SetEnable ( false ) ;
			m_pChkTitle[nOff]->EnableWindow ( false ) ;
		}
		if ( nTab >= 0 )
			this->SetTab ( nTab ) ;
	}
	m_strBg = "kni_j" ;
	return TRUE;
}

void CDlgNobilityDonate::ResetInfo()
{
	if ( m_bCreated )
	{
		m_BtnList.EnableWindow ( false ) ;
		m_StaInfo.SetWindowText ( NULL ) ;
		m_i64Donation = 0 ;
		m_nEmoney = 0 ;
	}
}

void CDlgNobilityDonate::Refresh()
{
	this->ResetInfo () ;
	NobilityInfo* pInfo = g_objHero.QueryNobility ()->GetInfo () ;
	if ( pInfo == NULL )
		return ;
	char szText[256] = { 0 } ;
	if ( pInfo->nTitle == 0 )
		sprintf ( szText, GameDataSetQuery()->GetStr ( 190002 ) ) ;
	else
	{
		const ChawDetailInfo* pTitle = RoleDataQueryEx ()->GetChawDetail ( pInfo->nTitle ) ;
		if ( pTitle )
			sprintf ( szText, GameDataSetQuery()->GetStr ( 161014 ), pTitle->strText[0].c_str () ) ;
	}
	if ( m_nTitle == 1 )
	{
		this->SetTab ( 0 ) ;
		if ( pInfo->nTitle == 1 || pInfo->nTitle == 2 )
		{
			m_StaInfo.SetWindowText ( szText ) ;
			return ;
		}
		__int64 i64Need ;
		if ( g_objHero.QueryNobility ()->GetDataE0 ( 0 ) == 0 )
		{
			i64Need = NOBILITY_DONATION_MIN ;
			const ChawDetailInfo* pTitle = RoleDataQueryEx ()->GetChawDetail ( 1 ) ;
			if ( pTitle )
			{
				char szNone[64] = "" ;
				sprintf ( szNone, GameDataSetQuery()->GetStr ( 190006 ), pTitle->strText[0].c_str () ) ;
				strcat ( szText, szNone ) ;
			}
		}
		else
			i64Need = NobilityNeed ( g_objHero.QueryNobility ()->GetDataE0 ( 0 ), pInfo->i64Donation ) ;
		char szNeed[128] = "" ;
		sprintf ( szNeed, "%I64d", i64Need ) ;
		InsertComma ( szNeed ) ;
		const ChawDetailInfo* pTitle = RoleDataQueryEx ()->GetChawDetail ( 1 ) ;
		if ( pTitle == NULL )
			return ;
		char szLine[256] = "" ;
		sprintf ( szLine, GameDataSetQuery()->GetStr ( 161015 ), pTitle->strText[0].c_str (), szNeed ) ;
		strcat ( szText, szLine ) ;
		if ( i64Need < NOBILITY_DONATION_MIN )
			strcat ( szText, GameDataSetQuery()->GetStr ( 190005 ) ) ;
		m_StaInfo.SetWindowText ( szText ) ;
		return ;
	}
	if ( pInfo->nTitle > 0 && pInfo->nTitle <= m_nTitle )
	{
		m_StaInfo.SetWindowText ( szText ) ;
		return ;
	}
	int nEmpty = 7 ;
	for ( int i = 3; i <= 4; i++ )
	{
		if ( g_objHero.QueryNobility ()->GetDataE0 ( i - 2 ) == 0 )
		{
			nEmpty = i ;
			break ;
		}
	}
	int nTitle = m_nTitle ;
	if ( nEmpty < m_nTitle )
	{
		nTitle = nEmpty ;
		const ChawDetailInfo* pTitle = RoleDataQueryEx ()->GetChawDetail ( nEmpty ) ;
		if ( pTitle )
		{
			char szNone[64] = "" ;
			sprintf ( szNone, GameDataSetQuery()->GetStr ( 190006 ), pTitle->strText[0].c_str () ) ;
			strcat ( szText, szNone ) ;
		}
	}
	__int64 i64Need ;
	if ( g_objHero.QueryNobility ()->GetDataE0 ( nTitle - 2 ) == 0 )
		i64Need = NOBILITY_DONATION_MIN ;
	else if ( nTitle >= 1 && nTitle <= 4 )
		i64Need = NobilityNeed ( g_objHero.QueryNobility ()->GetDataE0 ( nTitle - 2 ), pInfo->i64Donation ) ;
	else
		i64Need = g_objHero.QueryNobility ()->GetDataE0 ( nTitle - 2 ) - pInfo->i64Donation ;
	char szNeed[128] = "" ;
	sprintf ( szNeed, "%I64d", i64Need ) ;
	InsertComma ( szNeed ) ;
	const ChawDetailInfo* pTitle = RoleDataQueryEx ()->GetChawDetail ( nTitle ) ;
	if ( pTitle == NULL )
		return ;
	char szLine[256] = "" ;
	sprintf ( szLine, GameDataSetQuery()->GetStr ( 161015 ), pTitle->strText[0].c_str (), szNeed ) ;
	strcat ( szText, szLine ) ;
	if ( i64Need < NOBILITY_DONATION_MIN )
		strcat ( szText, GameDataSetQuery()->GetStr ( 190005 ) ) ;
	__int64 i64Data3 = g_objHero.QueryNobility ()->GetDataE0 ( 3 ) ;
	if ( g_objHero.QueryNobility ()->GetDataE0 ( 2 ) <= i64Data3 && ( m_nTitle == 5 || m_nTitle == 6 || m_nTitle == 7 ) )
	{
		__int64 i64Value = g_objHero.QueryNobility ()->GetDataE0 ( m_nTitle - 2 ) ;
		if ( i64Value > 0 )
		{
			char szUpper[256] = "" ;
			char szValue[128] = "" ;
			sprintf ( szValue, "%I64d", i64Value ) ;
			InsertComma ( szValue ) ;
			const ChawDetailInfo* pChosen = RoleDataQueryEx ()->GetChawDetail ( m_nTitle ) ;
			int nUpper = 0 ;
			if ( g_objHero.QueryNobility ()->GetDataE0 ( 0 ) < i64Value )
				nUpper = 1 ;
			else if ( g_objHero.QueryNobility ()->GetDataE0 ( 1 ) < i64Value )
				nUpper = 3 ;
			else if ( g_objHero.QueryNobility ()->GetDataE0 ( 2 ) < i64Value )
				nUpper = 4 ;
			if ( nUpper )
			{
				const ChawDetailInfo* pUpper = RoleDataQueryEx ()->GetChawDetail ( nUpper ) ;
				sprintf ( szUpper, GameDataSetQuery()->GetStr ( 190004 ), pChosen->strText[0].c_str (), szValue, pUpper->strText[0].c_str () ) ;
				strcat ( szText, szUpper ) ;
			}
		}
	}
	m_StaInfo.SetWindowText ( szText ) ;
}

void CDlgNobilityDonate::OnChangeEditDonation()
{
	char szText[64] ;
	m_EditDonation.GetWindowText ( szText, 64 ) ;
	if ( m_EditDonation.GetWindowTextLength () <= 0 )
		return ;
	if ( szText[0] == '0' && strlen ( szText ) > 1 )
	{
		m_EditDonation.SetWindowText ( szText + 1 ) ;
		return ;
	}
	m_nChange++ ;
	if ( m_nChange % 2 == 0 )
		return ;
	RemoveChar ( szText, ',' ) ;
	InsertComma ( szText ) ;
	m_EditDonation.SetWindowText ( szText ) ;
	int nLength = m_EditDonation.GetWindowTextLength () ;
	::SendMessage ( m_EditDonation.m_hWnd, EM_SETSEL, m_EditDonation.GetWindowTextLength (), nLength ) ;
	::SendMessage ( m_EditDonation.m_hWnd, EM_SCROLLCARET, 0, 0 ) ;
}

void CDlgNobilityDonate::OnBtnDonate()
{
	char szText[64] = { 0 } ;
	m_EditDonation.GetWindowText ( szText, 64 ) ;
	RemoveChar ( szText, ',' ) ;
	__int64 i64Donation = _atoi64 ( szText ) ;
	if ( i64Donation < NOBILITYDONATE_DONATION_MIN )
	{
		::PostCmd ( 717, 0 ) ;
		return ;
	}
	if ( ( __int64 )g_objHero.GetMoney () >= i64Donation )
	{
		m_EditDonation.SetFocus () ;
		m_i64Donation = i64Donation ;
		m_nEmoney = ( int )ceil ( ( double )i64Donation * ( double )NOBILITYDONATE_EMONEY_RATE ) ;
		::PostCmd ( 719, 0 ) ;
		return ;
	}
	double dEmoney = ( double )i64Donation * ( double )NOBILITYDONATE_EMONEY_RATE ;
	DWORD dwEmoney = g_objHero.GetEmoney () ;
	if ( ceil ( dEmoney ) > ( double )dwEmoney )
	{
		m_EditDonation.SetWindowText ( "" ) ;
		::PostCmd ( 718, 0 ) ;
		return ;
	}
	m_i64Donation = i64Donation ;
	m_nEmoney = ( int )ceil ( dEmoney ) ;
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 604, 0 ) ;
}

void CDlgNobilityDonate::OnBtnList()
{
	g_objHero.QueryNobility ()->QueryRank ( 0 ) ;
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 501, 0 ) ;
	this->EnableWindow ( false ) ;
}

LRESULT CDlgNobilityDonate::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam )
		{
			m_nChange = 0 ;
		}
		else
			::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 606, 0 ) ;
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

void CDlgNobilityDonate::OnChkEarl()
{
	this->SetTab ( 3 ) ;
	m_nTitle = 5 ;
	this->Refresh () ;
}

void CDlgNobilityDonate::OnChkDuke()
{
	this->SetTab ( 1 ) ;
	m_nTitle = 3 ;
	this->Refresh () ;
}

void CDlgNobilityDonate::OnChkMarquis()
{
	this->SetTab ( 2 ) ;
	m_nTitle = 4 ;
	this->Refresh () ;
}

void CDlgNobilityDonate::OnChkKing()
{
	this->SetTab ( 0 ) ;
	m_nTitle = 1 ;
	this->Refresh () ;
}

void CDlgNobilityDonate::OnChkBaron()
{
	this->SetTab ( 5 ) ;
	m_nTitle = 7 ;
	this->Refresh () ;
}

void CDlgNobilityDonate::OnChkViscount()
{
	this->SetTab ( 4 ) ;
	m_nTitle = 6 ;
	this->Refresh () ;
}

void CDlgNobilityDonate::SetTab(int nTab)
{
	if ( nTab < 0 || nTab >= NOBILITYDONATE_TITLES )
		return ;
	for ( int i = 0; i < NOBILITYDONATE_TITLES; i++ )
	{
		if ( m_pChkTitle[i]->GetEnable () )
			m_pChkTitle[i]->SetCheckValue ( 0 ) ;
	}
	if ( m_pChkTitle[nTab]->GetEnable () )
		m_pChkTitle[nTab]->SetCheckValue ( 1 ) ;
}

void CDlgNobilityDonate::GetDonation(__int64* pi64Donation, DWORD* pdwEmoney)
{
	*pi64Donation = m_i64Donation ;
	*pdwEmoney = m_nEmoney ;
}

void CDlgNobilityDonate::OnBtnChatEffect()
{
	NobilityInfo* pInfo = g_objHero.QueryNobility ()->GetInfo () ;
	if ( pInfo == NULL )
		return ;
	int nAmount = g_objHero.GetItemAmount ( PACKAGE_BAG ) ;
	int nFree = g_objHero.GetPackageLimit ( PACKAGE_BAG ) - nAmount ;
	if ( pInfo->nTitle > 0 && nFree >= 1 )
	{
		g_objHero.QueryNobility ()->SendMsgNameA6 () ;
		return ;
	}
	if ( pInfo->nTitle <= 0 )
		::PostCmd ( CMD_NORMAL + 197, 161020 ) ;
	else if ( nFree < 1 )
		::PostCmd ( CMD_NORMAL + 197, 161021 ) ;
}

void CDlgNobilityDonate::OnBtnClose()
{
	this->EnableWindow(false);
}

void CDlgNobilityDonate::OnBtnCloseX()
{
	this->EnableWindow(false);
}

void CDlgNobilityDonate::OnBtnHelp()
{
}
