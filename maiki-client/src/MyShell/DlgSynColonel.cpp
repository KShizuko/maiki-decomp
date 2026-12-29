#include "stdafx.h"
#include "myshell.h"
#include "DlgSynColonel.h"

#include "Hero.h"
#include "GamePlayerSet.h"
#include "GameMsg.h"
#include "MyGameDataImp.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgSynColonel::CDlgSynColonel(CWnd* pParent )
	: CMyDialog(CDlgSynColonel::IDD, pParent)
{
	m_usRank = 0 ;
	m_idMember = 0 ;
	m_pChk[0] = &m_ChkAssist ;
	m_pChk[1] = &m_ChkFavorite ;
}


void CDlgSynColonel::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2235, m_ImgFull);
	DDX_Control(pDX, 2502, m_ChkAssist);
	DDX_Control(pDX, 2244, m_ChkFavorite);
	DDX_Control(pDX, 2506, m_StaDesc2);
	DDX_Control(pDX, 2478, m_StaFavorite);
	DDX_Control(pDX, 1389, m_StaName);
	DDX_Control(pDX, 2505, m_StaDesc1);
	DDX_Control(pDX, 2503, m_StaAssist);
	DDX_Control(pDX, 2507, m_BtnRefuse);
	DDX_Control(pDX, 1528, m_BtnProbe);
	DDX_Control(pDX, 2234, m_BtnConfirm);
	DDX_Control(pDX, 1258, m_BtnCancel);
}


BEGIN_MESSAGE_MAP(CDlgSynColonel, CMyDialog)
	ON_BN_CLICKED(2502, OnChkAssist)
	ON_BN_CLICKED(1258, OnBtnCancel)
	ON_BN_CLICKED(2234, OnBtnConfirm)
	ON_BN_CLICKED(1528, OnBtnProbe)
	ON_BN_CLICKED(2507, OnBtnRefuse)
	ON_BN_CLICKED(2244, OnChkFavorite)
END_MESSAGE_MAP()

LRESULT CDlgSynColonel::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE && wParam == 0 )
		m_usRank = ( USHORT )wParam ;
	return CMyDialog::WindowProc ( message, wParam, lParam ) ;
}

BOOL CDlgSynColonel::Show()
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
	pShowAni->Show ( 1, m_Pnt.x + 0x200, m_Pnt.y ) ;
	m_BtnConfirm.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnCancel.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_ChkAssist.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_ChkFavorite.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnProbe.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnRefuse.IsWindowEnabled () )
		m_BtnRefuse.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaName.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaAssist.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaFavorite.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaDesc1.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaDesc2.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( g_objHero.IsSynRankFull ( 603 ) )
	{
		m_ImgFull.EnableWindow ( true ) ;
		if ( m_ImgFull.IsWindowEnabled () )
			m_ImgFull.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_ImgFull.IsMouseFocus () )
		{
			CRect rect ;
			::GetWindowRect ( m_pChk[1]->m_hWnd, rect ) ;
			this->ScreenToClient ( rect ) ;
			char szTip[256] = "" ;
			char* pszRank = CPlayer::GetRankName ( 603, g_objHero.GetDataEBC () ) ;
			if ( pszRank != NULL )
				sprintf ( szTip, GameDataSetQuery()->GetStr ( 160540 ), pszRank ) ;
			::ShowTipText ( szTip, m_Pnt.x + rect.left, m_Pnt.y + rect.top, 21, 0xFFFFFF, 0 ) ;
		}
	}
	else
	{
		m_ImgFull.EnableWindow ( false ) ;
	}
	return true ;
}

BOOL CDlgSynColonel::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	CRect rect ;
	this->GetDlgRect ( rect ) ;
	m_StaName.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaName.SetFontName ( 1 ) ;
	m_StaName.SetFontColor ( 0xE9A61D ) ;
	m_StaAssist.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaAssist.SetFontName ( 1 ) ;
	m_StaAssist.SetWindowText ( GameDataSetQuery()->GetStr ( 160551 ) ) ;
	m_StaAssist.SetFontColor ( 0xE9A61D ) ;
	m_StaFavorite.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaFavorite.SetFontName ( 1 ) ;
	m_StaFavorite.SetFontColor ( 0xE9A61D ) ;
	m_StaDesc1.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaDesc1.SetFontName ( 1 ) ;
	m_StaDesc1.SetFontColor ( 0xE9A61D ) ;
	m_StaDesc2.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaDesc2.SetFontName ( 1 ) ;
	m_StaDesc2.SetFontColor ( 0xE9A61D ) ;
	m_ChkAssist.Init ( rect.left, rect.top, "BlankBtn", 2, "NULL" ) ;
	m_ChkFavorite.Init ( rect.left, rect.top, "BlankBtn", 2, "NULL" ) ;
	m_ImgFull.Init ( rect.left, rect.top, "Full", 2, -1, "NULL" ) ;
	m_BtnRefuse.Init ( rect.left, rect.top, "refuseBtn", 0, 0, "NULL", 0 ) ;
	m_BtnProbe.Init ( rect.left, rect.top, "probeBtn", 0, 0, "NULL", 0 ) ;
	m_BtnConfirm.Init ( rect.left, rect.top, "ConfirmBtn", 0, 0, "NULL", 0 ) ;
	m_BtnCancel.Init ( rect.left, rect.top, "CancelBtn", 0, 0, "NULL", 0 ) ;
	CDlgSynColonel::Reset () ;
	m_strBg = "fcolonelBG" ;
	return TRUE;
}

void CDlgSynColonel::Reset()
{
	if ( !m_bCreated )
		return ;
	m_StaName.SetWindowText ( NULL ) ;
	m_StaFavorite.SetWindowText ( NULL ) ;
	m_StaDesc1.SetWindowText ( NULL ) ;
	m_StaDesc2.SetWindowText ( NULL ) ;
	m_ImgFull.EnableWindow ( false ) ;
	m_BtnRefuse.EnableWindow ( false ) ;
	for ( int i = 0; i < 2; i++ )
		m_pChk[i]->SetCheckValue ( 0 ) ;
}

void CDlgSynColonel::Refresh()
{
	SynMemberInfo* pMember = g_objHero.FindSynMember ( m_idMember ) ;
	if ( pMember == NULL )
		return ;
	CDlgSynColonel::Reset () ;
	char szName[16] = "" ;
	strcpy ( szName, pMember->szName ) ;
	m_StaName.SetWindowText ( szName ) ;
	char szText[256] = "" ;
	char* pszData = g_objHero.GetDataED4 () ;
	if ( pszData != NULL && strlen ( pszData ) != 0 )
	{
		sprintf ( szText, GameDataSetQuery()->GetStr ( 160552 ), pszData ) ;
		m_BtnRefuse.EnableWindow ( true ) ;
	}
	else
	{
		strcpy ( szText, GameDataSetQuery()->GetStr ( 10075 ) ) ;
	}
	m_StaDesc1.SetWindowText ( szText ) ;
	char* pszRank = CPlayer::GetRankName ( 603, g_objHero.GetDataEBC () ) ;
	if ( pszRank != NULL && strlen ( pszRank ) != 0 )
		m_StaFavorite.SetWindowText ( pszRank ) ;
	DWORD dwData63C0 = g_objHero.m_dwData63C0 ;
	memset ( szText, 0, sizeof ( szText ) ) ;
	DWORD dwData63BC = g_objHero.m_dwData63BC ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( 160539 ), dwData63BC, dwData63C0 ) ;
	m_StaDesc2.SetWindowText ( szText ) ;
}

void CDlgSynColonel::OnChkAssist()
{
	CDlgSynColonel::SelectCheck ( 0 ) ;
	m_usRank = CDlgSynColonel::GetAssistRank () ;
}

void CDlgSynColonel::OnBtnConfirm()
{
	if ( m_usRank == 0 )
		return ;
	SynMemberInfo* pMember = g_objHero.FindSynMember ( m_idMember ) ;
	if ( pMember == NULL )
	{
		::PostCmd ( CMD_NORMAL + 197, 0x2A17 ) ;
		return ;
	}
	if ( m_usRank / 10 % 10 == 1 )
	{
		g_objHero.SetSynMemberRank ( m_idMember, 0 ) ;
		return ;
	}
	if ( !g_objHero.IsSynRankFull ( m_usRank ) )
	{
		if ( g_objHero.IsSynRank602 ( m_usRank ) && CDlgSynColonel::CheckMember () )
		{
			if ( m_usRank < pMember->usRank )
			{
				::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x1B9, m_idMember ) ;
			}
			else
			{
				CDlgSynColonel::SetRank () ;
				EnableWindow ( false ) ;
			}
		}
	}
}

void CDlgSynColonel::SetRank()
{
	g_objHero.SetSynMemberRank ( m_idMember, m_usRank ) ;
	EnableWindow ( false ) ;
}

void CDlgSynColonel::OnBtnProbe()
{
	g_objHero.SendName115 () ;
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x1EF, 1 ) ;
	EnableWindow ( false ) ;
}

void CDlgSynColonel::OnBtnRefuse()
{
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x18F, 2 ) ;
}

void CDlgSynColonel::OnChkFavorite()
{
	CDlgSynColonel::SelectCheck ( 1 ) ;
	m_usRank = g_objHero.GetHeroRank602 () ;
}

void CDlgSynColonel::SelectCheck(int nIndex)
{
	if ( nIndex < 0 || nIndex > 1 )
		return ;
	for ( int i = 0; i < 2; i++ )
		m_pChk[i]->SetCheckValue ( 0 ) ;
	m_pChk[nIndex]->SetCheckValue ( 1 ) ;
}

USHORT CDlgSynColonel::GetAssistRank()
{
	USHORT usTable[5][2] = { { 920, 610 }, { 990, 611 }, { 980, 611 }, { 890, 510 }, { 880, 510 } } ;
	USHORT usRank = g_objHero.GetSyndicateRank () ;
	for ( UINT i = 0; i < 5; i++ )
	{
		if ( usTable[i][0] == usRank )
			return usTable[i][1] ;
	}
	return 0 ;
}

bool CDlgSynColonel::CheckMember()
{
	SynMemberInfo* pMember = g_objHero.FindSynMember ( m_idMember ) ;
	if ( pMember == NULL )
		return false ;
	bool bResult = true ;
	if ( !pMember->bOnLine )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 160541 ), 2005, 0xFF0000, 0, 0, 0 ) ;
		bResult = false ;
	}
	else if ( g_objPlayerSet.GetPlayer ( m_idMember, false ) == NULL )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 160542 ), 2005, 0xFF0000, 0, 0, 0 ) ;
		bResult = false ;
	}
	else if ( pMember->usRank > 400 )
	{
		char szMsg[256] = "" ;
		if ( g_objHero.FindRecord63AC ( m_idMember ) != NULL )
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160543 ), pMember->szName ) ;
		else if ( g_objHero.IsSynRank602 ( pMember->usRank ) && g_objHero.FindRecord63AC ( m_idMember ) == NULL )
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160544 ), pMember->szName ) ;
		else
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160545 ), pMember->szName ) ;
		g_objGameMsg.AddMsg ( szMsg, 2005, 0xFF0000, 0, 0, 0 ) ;
		bResult = false ;
	}
	return bResult ;
}

void CDlgSynColonel::OnBtnCancel()
{
	EnableWindow ( false ) ;
}
