#include "stdafx.h"
#include "myshell.h"
#include "DlgNobilityList.h"
#include "DlgNobilityDonate.h"

#include "Hero.h"
#include "Player.h"
#include "GameMsg.h"
#include "Nobility.h"
#include "3DRoleDataEx.h"
#include "MyGameDataImp.h"
#include "Shop.h"
#include "FontScale.h"
#include "MyShellDlg.h"
#include "GameDataSetProvisional.h"
#include <math.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CMyShellDlg* gpDlgShell ;

const DWORD	NOBILITYLIST_LEVEL_FULL		= 70 ;
const int	NOBILITYLIST_SHORT_OFFSET	= 20 ;
const __int64	NOBILITYLIST_DONATION_MIN	= NOBILITY_DONATION_MIN ;
const float	NOBILITYLIST_EMONEY_RATE	= 1.369863e-05f ;
const DWORD	NOBILITYLIST_COLOR_RANK		= 0xC69608 ;
const DWORD	NOBILITYLIST_COLOR_HERO		= 0xFF0000 ;

CDlgNobilityList::CDlgNobilityList(CWnd* pParent )
	: CMyDialog(CDlgNobilityList::IDD, pParent)
{
	m_i64Donation = 0 ;
	m_nEmoney = 0 ;
	m_pChkTitle[0] = &m_ChkKing ;
	m_pChkTitle[1] = &m_ChkDuke ;
	m_pChkTitle[2] = &m_ChkMarquis ;
	m_pChkTitle[3] = &m_ChkEarl ;
	m_pChkTitle[4] = &m_ChkViscount ;
	m_pChkTitle[5] = &m_ChkBaron ;
	m_pImgRank[0] = &m_ImgRank1 ;
	m_pImgRank[1] = &m_ImgRank2 ;
	m_pImgRank[2] = &m_ImgRank3 ;
	m_pImgRank[3] = &m_ImgRank4 ;
	m_pImgRank[4] = &m_ImgRank5 ;
	m_pImgRank[5] = &m_ImgRank6 ;
	m_pImgRank[6] = &m_ImgRank7 ;
	m_pImgRank[9] = &m_ImgRank10 ;
	m_pStaRank[0] = &m_StaRank1 ;
	m_pStaRank[1] = &m_StaRank2 ;
	m_pStaRank[2] = &m_StaRank3 ;
	m_pStaRank[3] = &m_StaRank4 ;
	m_pStaRank[4] = &m_StaRank5 ;
	m_pStaRank[5] = &m_StaRank6 ;
	m_pStaRank[6] = &m_StaRank7 ;
	m_pStaRank[7] = &m_StaRank8 ;
	m_pStaRank[8] = &m_StaRank9 ;
	m_pImgRank[8] = &m_ImgRank9 ;
	m_pStaRank[9] = &m_StaRank10 ;
	m_nTitle = 1 ;
	m_pImgRank[7] = &m_ImgRank8 ;
}


void CDlgNobilityList::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1469, m_StaTip);
	DDX_Control(pDX, 1148, m_BtnCloseShort);
	DDX_Control(pDX, 1180, m_BtnCloseX);
	DDX_Control(pDX, 3051, m_StaSelf);
	DDX_Control(pDX, 1468, m_StaInfo);
	DDX_Control(pDX, 3062, m_ImgSelf);
	DDX_Control(pDX, 3059, m_ImgRank9);
	DDX_Control(pDX, 3058, m_ImgRank8);
	DDX_Control(pDX, 3057, m_ImgRank7);
	DDX_Control(pDX, 3056, m_ImgRank6);
	DDX_Control(pDX, 3055, m_ImgRank5);
	DDX_Control(pDX, 3065, m_ImgRank4);
	DDX_Control(pDX, 3064, m_ImgRank3);
	DDX_Control(pDX, 3063, m_ImgRank2);
	DDX_Control(pDX, 3060, m_ImgRank10);
	DDX_Control(pDX, 3050, m_ImgRank1);
	DDX_Control(pDX, 1094, m_EditDonation);
	DDX_Control(pDX, 1146, m_ChkViscount);
	DDX_Control(pDX, 1147, m_ChkBaron);
	DDX_Control(pDX, 3049, m_ChkKing);
	DDX_Control(pDX, 2508, m_ChkMarquis);
	DDX_Control(pDX, 1143, m_ChkDuke);
	DDX_Control(pDX, 2505, m_BtnDonate);
	DDX_Control(pDX, 1144, m_BtnChatEffect);
	DDX_Control(pDX, 1145, m_ChkEarl);
	DDX_Control(pDX, 1115, m_BtnHelp);
	DDX_Control(pDX, 1467, m_StaPage);
	DDX_Control(pDX, 1457, m_StaRank1);
	DDX_Control(pDX, 1458, m_StaRank2);
	DDX_Control(pDX, 1459, m_StaRank3);
	DDX_Control(pDX, 1460, m_StaRank4);
	DDX_Control(pDX, 1461, m_StaRank5);
	DDX_Control(pDX, 1462, m_StaRank6);
	DDX_Control(pDX, 1463, m_StaRank7);
	DDX_Control(pDX, 1464, m_StaRank8);
	DDX_Control(pDX, 1465, m_StaRank9);
	DDX_Control(pDX, 1466, m_StaRank10);
	DDX_Control(pDX, 1142, m_BtnClose);
	DDX_Control(pDX, 1141, m_BtnNext);
	DDX_Control(pDX, 1140, m_BtnPrev);
}


BEGIN_MESSAGE_MAP(CDlgNobilityList, CMyDialog)
	ON_EN_CHANGE(1094, OnChangeEditDonation)
	ON_BN_CLICKED(1140, OnBtnPrev)
	ON_BN_CLICKED(1141, OnBtnNext)
	ON_BN_CLICKED(1142, OnBtnClose)
	ON_BN_CLICKED(1115, OnBtnHelp)
	ON_BN_CLICKED(1145, OnChkEarl)
	ON_BN_CLICKED(2505, OnBtnDonate)
	ON_BN_CLICKED(1144, OnBtnChatEffect)
	ON_BN_CLICKED(1143, OnChkDuke)
	ON_BN_CLICKED(2508, OnChkMarquis)
	ON_BN_CLICKED(3049, OnChkKing)
	ON_BN_CLICKED(1147, OnChkBaron)
	ON_BN_CLICKED(1146, OnChkViscount)
	ON_BN_CLICKED(1180, OnBtnCloseX)
	ON_BN_CLICKED(1148, OnBtnCloseShort)
END_MESSAGE_MAP()

BOOL CDlgNobilityList::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	CMyDialog::AddKeyDlg ( this ) ;

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	for ( int i = 0; i < NOBILITYLIST_RANK_LINES; i++ )
	{
		m_pStaRank[i]->Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
		m_pStaRank[i]->SetStaticPosType ( 0 ) ;
		m_pImgRank[i]->Init ( rect.left, rect.top, NULL, 0, -1, "NULL" ) ;
	}
	char szTitle[NOBILITYLIST_TITLE_TABS][128] = { "kni_but_w", "kni_but_gj", "kni_but_hj", "kni_but_bj", "kni_but_zj", "kni_but_xj" } ;
	for ( int j = 0; j < NOBILITYLIST_TITLE_TABS; j++ )
		m_pChkTitle[j]->Init ( rect.left, rect.top, szTitle[j], 2, "NULL" ) ;

	m_StaPage.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaPage.SetStaticPosType ( 0 ) ;
	m_BtnClose.Init ( rect.left, rect.top, "kni_but_gb", 0, 0, "NULL", 2 ) ;
	m_BtnCloseShort.Init ( rect.left, rect.top, "kni_but_gb", 0, 0, "NULL", 2 ) ;
	m_BtnNext.Init ( rect.left, rect.top, "kni_but_y", 0, 0, "NULL", 2 ) ;
	m_BtnNext.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 127218 ), 0xFFFFFF ) ;
	m_BtnPrev.Init ( rect.left, rect.top, "kni_but_z", 0, 0, "NULL", 2 ) ;
	m_BtnPrev.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 127219 ), 0xFFFFFF ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "kni_but_bz", 0, 0, "NULL", 2 ) ;
	m_BtnCloseX.Init ( rect.left, rect.top, "kni_but_x", 0, 0, "NULL", 2 ) ;
	m_StaSelf.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	DWORD dwColor = strtol ( GameDataSetQuery()->GetStr ( 161006 ), NULL, 16 ) ;
	if ( dwColor == 0 )
		dwColor = 0xFFFFFF ;
	m_StaSelf.SetFontColor ( dwColor ) ;
	m_StaTip.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaTip.SetFontColor ( dwColor ) ;
	m_StaTip.SetWindowText ( GameDataSetQuery()->GetStr ( 190007 ) ) ;
	m_ImgSelf.Init ( rect.left, rect.top, NULL, 0, -1, "NULL" ) ;
	m_EditDonation.Init ( rect.left, rect.top, false, NULL, 0, 0xFFFFFF ) ;
	m_EditDonation.SetOffset ( CPoint ( 1, 0 ) ) ;
	::SendMessage ( m_EditDonation.m_hWnd, EM_LIMITTEXT, 13, 0 ) ;
	m_EditDonation.SetWindowText ( "0" ) ;
	m_BtnDonate.Init ( rect.left, rect.top, "kni_but_jk", 0, 0, "NULL", 2 ) ;
	m_BtnChatEffect.Init ( rect.left, rect.top, "kni_but_lqzyltxg", 0, 0, "NULL", 2 ) ;
	m_StaInfo.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_StaInfo.SetFontColor ( dwColor ) ;
	m_StaInfo.SetFontName ( 1 ) ;
	if ( g_objHero.GetLev () < NOBILITYLIST_LEVEL_FULL )
	{
		for ( int k = 0; k < NOBILITYLIST_TITLE_TABS; k++ )
			m_pChkTitle[k]->EnableWindow ( false ) ;
	}
	else
	{
		char szUnClick[NOBILITYLIST_TITLE_TABS][128] = { "kni_wBtnUnClick", "kni_gjBtnUnClick", "kni_hjBtnUnClick", "kni_bjBtnUnClick", "kni_zjBtnUnClick", "kni_xjBtnUnClick" } ;
		int nFrom, nTab ;
		m_nTitle = NobilityTabsByRank ( g_objHero.GetNobilityRank (), &nFrom, &nTab ) ;
		for ( int nOff = nFrom; nOff < NOBILITYLIST_TITLE_TABS; nOff++ )
		{
			m_pChkTitle[nOff]->ChangeImage ( szUnClick[nOff] ) ;
			m_pChkTitle[nOff]->SetEnable ( false ) ;
		}
		if ( nTab >= 0 )
			this->SetTab ( nTab ) ;
	}
	m_strBg = "kni_p" ;
	CMyDialog::GetDlgRect ( m_rcDlg ) ;
	return TRUE;
}

BOOL CDlgNobilityList::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return true ;
	IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
		m_strBg.c_str (),
		EXIGENCE_IMMEDIATE );
	if ( pShowAni == NULL )
		return false ;
	if ( pShowAni->GetFrameAmount () >= 2 )
	{
		pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
		pShowAni->Show ( 1, m_Pnt.x, m_Pnt.y + 512 ) ;
	}
	else
		pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;

	for ( int i = 0; i < NOBILITYLIST_RANK_LINES; i++ )
		m_pStaRank[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnClose.IsWindowEnabled () )
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnCloseShort.IsWindowEnabled () )
		m_BtnCloseShort.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnNext.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;

	char szPage[64] = "" ;
	sprintf ( szPage, "%d/%d", m_nPage + 1, g_objHero.QueryNobility ()->GetData04 () ) ;
	m_StaPage.SetWindowText ( szPage ) ;
	m_StaPage.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_nPage > 0 )
	{
		if ( !m_BtnPrev.IsWindowEnabled () )
			m_BtnPrev.EnableWindow ( true ) ;
	}
	else
	{
		if ( m_BtnPrev.IsWindowEnabled () )
			m_BtnPrev.EnableWindow ( false ) ;
	}
	if ( m_BtnPrev.IsWindowEnabled () )
		m_BtnPrev.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnCloseX.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaSelf.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_ImgSelf.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaInfo.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_StaTip.IsWindowEnabled () )
		m_StaTip.Show ( m_Pnt.x, m_Pnt.y ) ;
	for ( int j = 0; j < NOBILITYLIST_TITLE_TABS; j++ )
	{
		if ( m_pChkTitle[j]->IsWindowEnabled () )
			m_pChkTitle[j]->Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	for ( int k = 0; k < NOBILITYLIST_RANK_LINES; k++ )
	{
		if ( m_pImgRank[k]->IsWindowEnabled () )
			m_pImgRank[k]->Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	if ( m_EditDonation.IsWindowEnabled () )
		m_EditDonation.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnDonate.IsWindowEnabled () )
		m_BtnDonate.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnChatEffect.IsWindowEnabled () )
		m_BtnChatEffect.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnChatEffect.IsWindowEnabled () && m_BtnChatEffect.IsMouseFocus () )
	{
		CRect rect ;
		::GetWindowRect ( m_BtnChatEffect.m_hWnd, rect ) ;
		CDlgNobilityList::ScreenToClient ( rect ) ;
		ShowTipText ( GameDataSetQuery()->GetStr ( 161019 ), m_Pnt.x + rect.left, m_Pnt.y + rect.top, 20, 0xFFFFFF, 0 ) ;
	}
	return true ;
}

void CDlgNobilityList::ResetInfo()
{
	m_EditDonation.SetWindowText ( "0" ) ;
	m_StaInfo.SetWindowText ( NULL ) ;
	m_StaSelf.SetWindowText ( NULL ) ;
	m_i64Donation = 0 ;
	m_nEmoney = 0 ;
	if ( g_objHero.GetLev () >= NOBILITYLIST_LEVEL_FULL )
	{
		m_strBg = "kni_p" ;
		m_BtnChatEffect.EnableWindow ( true ) ;
		m_EditDonation.EnableWindow ( true ) ;
		m_BtnDonate.EnableWindow ( true ) ;
		m_BtnClose.EnableWindow ( true ) ;
		m_StaTip.EnableWindow ( false ) ;
		m_BtnCloseShort.EnableWindow ( false ) ;
		for ( int i = 0; i < NOBILITYLIST_TITLE_TABS; i++ )
			m_pChkTitle[i]->EnableWindow ( true ) ;
		g_objFontScale.Adjust ( this, CDlgNobilityList::IDD ) ;
		g_objFontScale.Adjust ( &m_BtnClose, m_BtnClose.GetDlgCtrlID () ) ;
		return ;
	}
	m_strBg = "kni_p_sm" ;
	m_BtnChatEffect.EnableWindow ( false ) ;
	m_EditDonation.EnableWindow ( false ) ;
	m_BtnDonate.EnableWindow ( false ) ;
	m_BtnClose.EnableWindow ( false ) ;
	m_StaTip.EnableWindow ( true ) ;
	m_BtnCloseShort.EnableWindow ( true ) ;
	for ( int j = 0; j < NOBILITYLIST_TITLE_TABS; j++ )
		m_pChkTitle[j]->EnableWindow ( false ) ;
	CRect rect = m_rcDlg ;
	POINT pt = { rect.left, rect.top } ;
	::ScreenToClient ( gpDlgShell->m_hWnd, &pt ) ;
	MoveWindow ( pt.x, pt.y, rect.right - rect.left, rect.bottom - rect.top - NOBILITYLIST_SHORT_OFFSET, FALSE ) ;
	::GetWindowRect ( m_BtnClose.m_hWnd, rect ) ;
	CDlgNobilityList::ScreenToClient ( rect ) ;
	m_BtnClose.MoveWindow ( rect.left, rect.top - NOBILITYLIST_SHORT_OFFSET, rect.right - rect.left, rect.bottom - rect.top, FALSE ) ;
}

void CDlgNobilityList::Refresh()
{
	this->ResetInfo () ;
	NobilityInfo* pInfo = g_objHero.QueryNobility ()->GetInfo () ;
	if ( pInfo == NULL )
		return ;
	char szText[256] = { 0 } ;
	char szRank[128] = { 0 } ;
	if ( pInfo->nRank == 0 )
		strcpy ( szRank, GameDataSetQuery()->GetStr ( 161018 ) ) ;
	else
		sprintf ( szRank, "%d", pInfo->nRank ) ;
	char szDonation[128] = { 0 } ;
	sprintf ( szDonation, "%I64d", pInfo->i64Donation ) ;
	InsertComma ( szDonation ) ;
	sprintf ( szText, "%-22s%-16s%16s", szRank, g_objHero.GetName (), szDonation ) ;
	m_StaSelf.SetWindowText ( szText ) ;
	if ( pInfo->nTitle > 0 )
	{
		const ChawDetailInfo* pTitle = RoleDataQueryEx ()->GetChawDetail ( pInfo->nTitle ) ;
		if ( pTitle != NULL )
			m_ImgSelf.InsertImage ( ( char* )pTitle->strText2[1].c_str (), 0, 0, false, 0xFF ) ;
	}
	else
		m_ImgSelf.InsertImage ( ( char* )GameDataSetQuery()->GetStr ( 161044 ), 0, 0, false, 0xFF ) ;
	if ( g_objHero.GetLev () < NOBILITYLIST_LEVEL_FULL )
		return ;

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
		if ( g_objHero.QueryNobility ()->GetInfo () == NULL )
			return ;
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

void CDlgNobilityList::ShowRank(int nPage)
{
	for ( int i = 0; i < NOBILITYLIST_RANK_LINES; i++ )
	{
		m_pStaRank[i]->SetWindowText ( "" ) ;
		m_pStaRank[i]->SetFontColor ( NOBILITYLIST_COLOR_RANK ) ;
		m_pImgRank[i]->RemoveImage () ;
	}
	int nAmount = g_objHero.QueryNobility ()->GetRankAmount () ;
	if ( nAmount > 0 )
		m_nPage = nPage ;
	for ( int j = 0; j < nAmount; j++ )
	{
		if ( j >= NOBILITYLIST_RANK_LINES )
			break ;
		NobilityRankInfo* pRank = g_objHero.QueryNobility ()->GetRankByIndex ( j ) ;
		if ( pRank == NULL )
			continue ;
		const ChawDetailInfo* pTitle = RoleDataQueryEx ()->GetChawDetail ( ( int )pRank->dwData20 ) ;
		if ( pTitle == NULL )
			continue ;
		char szLine[256] = "" ;
		char szDonation[128] = { 0 } ;
		sprintf ( szDonation, "%I64d", pRank->i64Data ) ;
		InsertComma ( szDonation ) ;
		sprintf ( szLine, "%-22d%-16s%16s", pRank->dwData, pRank->strName.c_str (), szDonation ) ;
		m_pStaRank[j % NOBILITYLIST_RANK_LINES]->SetWindowText ( szLine ) ;
		if ( strcmp ( g_objHero.GetName (), pRank->strName.c_str () ) == 0 )
			m_pStaRank[j % NOBILITYLIST_RANK_LINES]->SetFontColor ( NOBILITYLIST_COLOR_HERO ) ;
		m_pImgRank[j]->InsertImage ( ( char* )pTitle->strText2[1].c_str (), 0, 0, false, 0xFF ) ;
	}
}

void CDlgNobilityList::OnBtnPrev()
{
	if ( m_nPage > 0 )
		g_objHero.QueryNobility ()->QueryRank ( m_nPage - 1 ) ;
}

void CDlgNobilityList::OnBtnNext()
{
	if ( ( int )g_objHero.QueryNobility ()->GetData04 () > m_nPage + 1 )
		g_objHero.QueryNobility ()->QueryRank ( m_nPage + 1 ) ;
	else if ( m_nPage > 0 )
		g_objHero.QueryNobility ()->QueryRank ( 0 ) ;
}

void CDlgNobilityList::OnChkEarl()
{
	if ( !m_pChkTitle[3]->GetEnable () )
		return ;
	this->SetTab ( 3 ) ;
	m_nTitle = 5 ;
	this->Refresh () ;
}

void CDlgNobilityList::OnChkDuke()
{
	if ( !m_pChkTitle[1]->GetEnable () )
		return ;
	this->SetTab ( 1 ) ;
	m_nTitle = 3 ;
	this->Refresh () ;
}

void CDlgNobilityList::OnChkMarquis()
{
	if ( !m_pChkTitle[2]->GetEnable () )
		return ;
	this->SetTab ( 2 ) ;
	m_nTitle = 4 ;
	this->Refresh () ;
}

void CDlgNobilityList::OnChkKing()
{
	if ( !m_pChkTitle[0]->GetEnable () )
		return ;
	this->SetTab ( 0 ) ;
	m_nTitle = 1 ;
	this->Refresh () ;
}

void CDlgNobilityList::OnChkBaron()
{
	if ( !m_pChkTitle[5]->GetEnable () )
		return ;
	this->SetTab ( 5 ) ;
	m_nTitle = 7 ;
	this->Refresh () ;
}

void CDlgNobilityList::OnChkViscount()
{
	if ( !m_pChkTitle[4]->GetEnable () )
		return ;
	this->SetTab ( 4 ) ;
	m_nTitle = 6 ;
	this->Refresh () ;
}

void CDlgNobilityList::SetTab(int nTab)
{
	if ( nTab < 0 || nTab >= NOBILITYLIST_TITLE_TABS )
		return ;
	for ( int i = 0; i < NOBILITYLIST_TITLE_TABS; i++ )
	{
		if ( m_pChkTitle[i]->GetEnable () )
			m_pChkTitle[i]->SetCheckValue ( 0 ) ;
	}
	if ( m_pChkTitle[nTab]->GetEnable () )
		m_pChkTitle[nTab]->SetCheckValue ( 1 ) ;
}

void CDlgNobilityList::OnChangeEditDonation()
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

void CDlgNobilityList::OnBtnDonate()
{
	char szText[64] ;
	m_EditDonation.GetWindowText ( szText, 64 ) ;
	RemoveChar ( szText, ',' ) ;
	__int64 i64Donation = _atoi64 ( szText ) ;
	if ( i64Donation < NOBILITYLIST_DONATION_MIN )
	{
		::PostCmd ( 717, 0 ) ;
		return ;
	}
	if ( ( __int64 )g_objHero.GetMoney () >= i64Donation )
	{
		m_EditDonation.SetFocus () ;
		m_i64Donation = i64Donation ;
		m_nEmoney = ( int )ceil ( ( double )i64Donation * ( double )NOBILITYLIST_EMONEY_RATE ) ;
		::PostCmd ( 719, 1 ) ;
		return ;
	}
	double dEmoney = ( double )i64Donation * ( double )NOBILITYLIST_EMONEY_RATE ;
	DWORD dwEmoney = g_objHero.GetEmoney () ;
	if ( ceil ( dEmoney ) > ( double )dwEmoney )
	{
		m_EditDonation.SetWindowText ( "" ) ;
		::PostCmd ( 718, 0 ) ;
		return ;
	}
	m_i64Donation = i64Donation ;
	m_nEmoney = ( int )ceil ( dEmoney ) ;
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 604, 1 ) ;
}

LRESULT CDlgNobilityList::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE && wParam )
	{
		m_nChange = 0 ;
		for ( int i = 0; i < NOBILITYLIST_RANK_LINES; i++ )
		{
			m_pStaRank[i]->SetWindowText ( "" ) ;
			m_pStaRank[i]->SetFontColor ( NOBILITYLIST_COLOR_RANK ) ;
			m_pImgRank[i]->RemoveImage () ;
		}
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

void CDlgNobilityList::GetDonation(__int64* pi64Donation, DWORD* pdwEmoney)
{
	*pi64Donation = m_i64Donation ;
	*pdwEmoney = m_nEmoney ;
}

void CDlgNobilityList::OnBtnChatEffect()
{
	NobilityInfo* pInfo = g_objHero.QueryNobility ()->GetInfo () ;
	if ( pInfo == NULL )
		return ;
	int nLimit = g_objHero.GetPackageLimit ( PACKAGE_BAG ) ;
	int nFree = nLimit - g_objHero.GetItemAmount ( PACKAGE_BAG ) ;
	if ( pInfo->nTitle > 0 && nFree >= 1 )
	{
		g_objHero.QueryNobility ()->SendMsgNameA6 () ;
		return ;
	}
	if ( pInfo->nTitle <= 0 )
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161020 ), 0x7D5, 0xFF0000, 0, false, false ) ;
	else if ( nFree < 1 )
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161021 ), 0x7D5, 0xFF0000, 0, false, false ) ;
}

BOOL CDlgNobilityList::IsCaptureKey()
{
	if ( m_bShow && CWnd::GetFocus () == &m_EditDonation )
		return true ;
	return false ;
}

void CDlgNobilityList::AfterCreate()
{
	if ( g_pGameFont )
		m_EditDonation.SetFont ( g_pGameFont ) ;
}

void CDlgNobilityList::OnBtnClose()
{
	this->EnableWindow(false);
}

void CDlgNobilityList::OnBtnCloseX()
{
	this->EnableWindow(false);
}

void CDlgNobilityList::OnBtnCloseShort()
{
	this->EnableWindow(false);
}

void CDlgNobilityList::OnBtnHelp()
{
}
