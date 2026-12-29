#include "stdafx.h"
#include "myshell.h"
#include "DlgFriendShare.h"

#include "FeatureHub.h"
#include "GameDataSetProvisional.h"
#include "../Chat/IChatInfoManager.h"
#include <stdlib.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgFriendShare::CDlgFriendShare(CWnd* pParent )
	: CMyDialog(CDlgFriendShare::IDD, pParent)
{
	m_pStaRank[0] = &m_StaRank1 ;
	m_pStaRank[1] = &m_StaRank2 ;
	m_pStaRank[2] = &m_StaRank3 ;
	m_pStaRank[3] = &m_StaRank4 ;
	m_pStaRank[4] = &m_StaRank5 ;
	m_pStaRank[5] = &m_StaRank6 ;
	m_pStaRank[6] = &m_StaRank7 ;
	m_pStaRank[7] = &m_StaRank8 ;
	m_pStaRank[8] = &m_StaRank9 ;
	m_pStaRank[9] = &m_StaRank10 ;
	m_pStaRank[10] = &m_StaRank11 ;
	m_pStaRank[11] = &m_StaRank12 ;
	m_pStaRank[12] = &m_StaRank13 ;
	m_pStaRank[13] = &m_StaRank14 ;
	m_pStaRank[14] = &m_StaRank15 ;
	m_pStaName[0] = &m_StaName1 ;
	m_pStaName[1] = &m_StaName2 ;
	m_pStaName[2] = &m_StaName3 ;
	m_pStaName[3] = &m_StaName4 ;
	m_pStaName[4] = &m_StaName5 ;
	m_pStaName[5] = &m_StaName6 ;
	m_pStaName[6] = &m_StaName7 ;
	m_pStaName[7] = &m_StaName8 ;
	m_pStaName[8] = &m_StaName9 ;
	m_pStaName[9] = &m_StaName10 ;
	m_pStaName[10] = &m_StaName11 ;
	m_pStaName[11] = &m_StaName12 ;
	m_pStaName[12] = &m_StaName13 ;
	m_pStaName[13] = &m_StaName14 ;
	m_pStaName[14] = &m_StaName15 ;
	m_pStaExp[0] = &m_StaExp1 ;
	m_pStaExp[1] = &m_StaExp2 ;
	m_pStaExp[2] = &m_StaExp3 ;
	m_pStaExp[3] = &m_StaExp4 ;
	m_pStaExp[4] = &m_StaExp5 ;
	m_pStaExp[5] = &m_StaExp6 ;
	m_pStaExp[6] = &m_StaExp7 ;
	m_pStaExp[7] = &m_StaExp8 ;
	m_pStaExp[8] = &m_StaExp9 ;
	m_pStaExp[9] = &m_StaExp10 ;
	m_pStaExp[10] = &m_StaExp11 ;
	m_pStaExp[11] = &m_StaExp12 ;
	m_pStaExp[12] = &m_StaExp13 ;
	m_pStaExp[13] = &m_StaExp14 ;
	m_pStaExp[14] = &m_StaExp15 ;
	m_pBtnChat[0] = &m_BtnChat1 ;
	m_pBtnChat[1] = &m_BtnChat2 ;
	m_pBtnChat[2] = &m_BtnChat3 ;
	m_pBtnChat[3] = &m_BtnChat4 ;
	m_pBtnChat[4] = &m_BtnChat5 ;
	m_pBtnChat[5] = &m_BtnChat6 ;
	m_pBtnChat[6] = &m_BtnChat7 ;
	m_pBtnChat[7] = &m_BtnChat8 ;
	m_pBtnChat[8] = &m_BtnChat9 ;
	m_pBtnChat[9] = &m_BtnChat10 ;
	m_pBtnChat[10] = &m_BtnChat11 ;
	m_pBtnChat[11] = &m_BtnChat12 ;
	m_pBtnChat[12] = &m_BtnChat13 ;
	m_pBtnChat[13] = &m_BtnChat14 ;
	m_pBtnChat[14] = &m_BtnChat15 ;
	m_nIconSize = 32 ;
	m_nPage = 0 ;
	m_nPageMax = 0 ;
	m_nSelect = 0 ;
}


void CDlgFriendShare::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 3186, m_ImgTitle);
	DDX_Control(pDX, 3069, m_StaRank15);
	DDX_Control(pDX, 3068, m_StaRank14);
	DDX_Control(pDX, 3067, m_StaRank13);
	DDX_Control(pDX, 3055, m_StaRank12);
	DDX_Control(pDX, 3044, m_StaRank11);
	DDX_Control(pDX, 1486, m_StaName15);
	DDX_Control(pDX, 1485, m_StaName14);
	DDX_Control(pDX, 1484, m_StaName13);
	DDX_Control(pDX, 1483, m_StaName12);
	DDX_Control(pDX, 1482, m_StaName11);
	DDX_Control(pDX, 3074, m_StaExp15);
	DDX_Control(pDX, 3073, m_StaExp14);
	DDX_Control(pDX, 3072, m_StaExp13);
	DDX_Control(pDX, 3071, m_StaExp12);
	DDX_Control(pDX, 3070, m_StaExp11);
	DDX_Control(pDX, 3079, m_BtnChat15);
	DDX_Control(pDX, 3078, m_BtnChat14);
	DDX_Control(pDX, 3077, m_BtnChat13);
	DDX_Control(pDX, 3076, m_BtnChat12);
	DDX_Control(pDX, 3075, m_BtnChat11);
	DDX_Control(pDX, 3057, m_BtnChat1);
	DDX_Control(pDX, 3058, m_BtnChat2);
	DDX_Control(pDX, 3059, m_BtnChat3);
	DDX_Control(pDX, 3060, m_BtnChat4);
	DDX_Control(pDX, 3061, m_BtnChat5);
	DDX_Control(pDX, 3062, m_BtnChat6);
	DDX_Control(pDX, 3063, m_BtnChat7);
	DDX_Control(pDX, 3064, m_BtnChat8);
	DDX_Control(pDX, 3065, m_BtnChat9);
	DDX_Control(pDX, 3066, m_BtnChat10);
	DDX_Control(pDX, 1695, m_StaInfo);
	DDX_Control(pDX, 3056, m_StaPage);
	DDX_Control(pDX, 1624, m_BtnPageDown);
	DDX_Control(pDX, 1623, m_BtnPageUp);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 2285, m_StaText3);
	DDX_Control(pDX, 2284, m_StaText2);
	DDX_Control(pDX, 2283, m_StaText1);
	DDX_Control(pDX, 3030, m_StaRankTitle);
	DDX_Control(pDX, 3042, m_StaRank9);
	DDX_Control(pDX, 3041, m_StaRank8);
	DDX_Control(pDX, 3040, m_StaRank7);
	DDX_Control(pDX, 3039, m_StaRank6);
	DDX_Control(pDX, 3038, m_StaRank5);
	DDX_Control(pDX, 3037, m_StaRank4);
	DDX_Control(pDX, 3036, m_StaRank3);
	DDX_Control(pDX, 3035, m_StaRank2);
	DDX_Control(pDX, 3043, m_StaRank10);
	DDX_Control(pDX, 3033, m_StaRank1);
	DDX_Control(pDX, 3031, m_StaNameTitle);
	DDX_Control(pDX, 1480, m_StaName9);
	DDX_Control(pDX, 1479, m_StaName8);
	DDX_Control(pDX, 1395, m_StaName7);
	DDX_Control(pDX, 1394, m_StaName6);
	DDX_Control(pDX, 1393, m_StaName5);
	DDX_Control(pDX, 1392, m_StaName4);
	DDX_Control(pDX, 1478, m_StaName3);
	DDX_Control(pDX, 1477, m_StaName2);
	DDX_Control(pDX, 1481, m_StaName10);
	DDX_Control(pDX, 1476, m_StaName1);
	DDX_Control(pDX, 3053, m_StaExp9);
	DDX_Control(pDX, 3052, m_StaExp8);
	DDX_Control(pDX, 3051, m_StaExp7);
	DDX_Control(pDX, 3050, m_StaExp6);
	DDX_Control(pDX, 3049, m_StaExp5);
	DDX_Control(pDX, 3048, m_StaExp4);
	DDX_Control(pDX, 3047, m_StaExp3);
	DDX_Control(pDX, 3046, m_StaExp2);
	DDX_Control(pDX, 3054, m_StaExp10);
	DDX_Control(pDX, 3045, m_StaExp1);
	DDX_Control(pDX, 3032, m_StaExpTitle);
	DDX_Control(pDX, 3034, m_BtnClose);
	DDX_Control(pDX, 3029, m_BtnClaim);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1180, m_BtnCloseX);
}


BEGIN_MESSAGE_MAP(CDlgFriendShare, CMyDialog)
	ON_BN_CLICKED(1624, OnBtnPageDown)
	ON_BN_CLICKED(1623, OnBtnPageUp)
	ON_BN_CLICKED(1180, OnBtnCloseX)
	ON_BN_CLICKED(3034, OnBtnClose)
	ON_BN_CLICKED(3029, OnBtnClaim)
END_MESSAGE_MAP()

LRESULT CDlgFriendShare::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE && wParam )
		this->ResetList () ;
	return CMyDialog::WindowProc ( message, wParam, lParam ) ;
}

void CDlgFriendShare::ResetList()
{
	m_nPage = 0 ;
	m_nSelect = -1 ;
	FeatureHubQuery ()->UpdateEntry28 () ;
	this->Refresh () ;
}

void CDlgFriendShare::UpdateList()
{
	FeatureHubQuery ()->UpdateEntry28 () ;
	this->Refresh () ;
}

BOOL CDlgFriendShare::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	CRect rect ;
	this->GetDlgRect ( rect ) ;
	for ( int i = 0 ; i < ROW_AMOUNT ; i ++ )
	{
		m_pStaRank[i]->Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
		m_pStaName[i]->Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
		m_pStaExp[i]->Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
		m_pStaRank[i]->SetStaticPosType ( 1 ) ;
		m_pStaName[i]->SetStaticPosType ( 1 ) ;
		m_pStaExp[i]->SetStaticPosType ( 2 ) ;
		m_pBtnChat[i]->Init ( rect.left, rect.top, "Button51", 0, 0, "NULL", 0 ) ;
		m_pStaRank[i]->SetWindowText ( NULL ) ;
		m_pStaName[i]->SetWindowText ( NULL ) ;
		m_pStaExp[i]->SetWindowText ( NULL ) ;
	}
	m_StaTitle.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaText1.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaText2.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaText3.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaText1.SetStaticPosType ( 0 ) ;
	m_StaText2.SetStaticPosType ( 0 ) ;
	m_StaText3.SetStaticPosType ( 0 ) ;
	m_StaPage.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaPage.SetWindowText ( NULL ) ;
	m_StaNameTitle.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaRankTitle.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaExpTitle.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaRankTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 145915 ) ) ;
	m_StaNameTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 145916 ) ) ;
	m_StaExpTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 145917 ) ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 145911 ) ) ;
	m_StaText2.SetWindowText ( GameDataSetQuery()->GetStr ( 145913 ) ) ;
	m_StaText3.SetWindowText ( GameDataSetQuery()->GetStr ( 145914 ) ) ;
	m_StaInfo.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_StaInfo.SetFontColor ( 0xC69608 ) ;
	m_StaInfo.SetFontSize ( 7, 14 ) ;
	m_StaInfo.SetFontName ( 0 ) ;
	m_StaInfo.SetStaticPosType ( 0 ) ;
	m_StaInfo.SetWindowText ( NULL ) ;
	m_StaInfo.EnableWindow ( false ) ;
	m_StaText1.EnableWindow ( false ) ;
	m_StaText2.EnableWindow ( false ) ;
	m_BtnCloseX.Init ( rect.left, rect.top, "PublicBtnClose", 0, 0, "NULL", 0 ) ;
	m_BtnCloseX.SetEffectType ( 1 ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp", 0, 0, "NULL", 0 ) ;
	m_BtnHelp.SetEffectType ( 1 ) ;
	m_BtnClose.Init ( rect.left, rect.top, "PublicClose", 0, 0, "NULL", 0 ) ;
	m_BtnClose.SetEffectType ( 1 ) ;
	m_BtnClaim.Init ( rect.left, rect.top, "hail_fellow_lq", 0, 0, "NULL", 0 ) ;
	m_BtnClaim.SetEffectType ( 1 ) ;
	m_BtnClaim.EnableWindow ( false ) ;
	m_BtnPageUp.Init ( rect.left, rect.top, "PublicBtnPageU", 0, 0, "NULL", 0 ) ;
	m_BtnPageDown.Init ( rect.left, rect.top, "PublicBtnPageD", 0, 0, "NULL", 0 ) ;
	m_nIconSize = atoi ( GameDataSetQuery()->GetStr ( 145918 ) ) ;
	m_ImgTitle.Init ( rect.left, rect.top, "FrdShareRankTitle", 2, -1, "NULL" ) ;
	m_strBg = "hiephoffswlcd" ;
	return TRUE ;
}

BOOL CDlgFriendShare::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_IMMEDIATE );
		if ( pShowAni != NULL )
			pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
		for ( int i = 0 ; i < ROW_AMOUNT ; i ++ )
		{
			if ( m_pStaRank[i]->IsWindowEnabled () )
				m_pStaRank[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			if ( m_pStaName[i]->IsWindowEnabled () )
				m_pStaName[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			if ( m_pStaExp[i]->IsWindowEnabled () )
				m_pStaExp[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			if ( m_pBtnChat[i]->IsWindowEnabled () )
				m_pBtnChat[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			if ( m_pStaExp[i]->IsWindowEnabled () )
			{
				CRect rect ;
				m_pStaExp[i]->GetWindowRect ( rect ) ;
				this->ScreenToClient ( rect ) ;
				this->ShowIcon ( rect.right + 2, ( rect.bottom - rect.top ) / 2 - m_nIconSize / 2 + rect.top ) ;
			}
		}
		m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnCloseX.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnPageUp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnPageDown.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaPage.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		this->ShowSelect () ;
	}
	return true ;
}

void CDlgFriendShare::ShowIcon(int nPosX, int nPosY)
{
	IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "EXPball100", EXIGENCE_IMMEDIATE ) ;
	if ( pAni != NULL )
		pAni->ShowEx ( 0, m_Pnt.x + nPosX, m_Pnt.y + nPosY, NULL, m_nIconSize, m_nIconSize, 0, 0 ) ;
}

void CDlgFriendShare::OnBtnPageDown()
{
	m_nPage ++ ;
	if ( m_nPage > m_nPageMax )
		m_nPage = m_nPageMax ;
	this->Refresh () ;
}

void CDlgFriendShare::OnBtnPageUp()
{
	m_nPage -- ;
	if ( m_nPage < 0 )
		m_nPage = 0 ;
	this->Refresh () ;
}

void CDlgFriendShare::Refresh()
{
	char szText[256] ;
	this->ResetChatFrame () ;
	int nAmount = ( WORD )FeatureHubQuery ()->GetEntry28Amount () ;
	if ( nAmount != 0 )
		m_nPageMax = ( nAmount - 1 ) / 15 ;
	else
		m_nPageMax = 0 ;
	if ( m_nPage > m_nPageMax )
		m_nPage = m_nPageMax ;
	int nRow = 0 ;
	for ( int nIndex = m_nPage * 15 ; nIndex < nAmount ; nIndex ++, nRow ++ )
	{
		if ( nRow >= ROW_AMOUNT )
			break ;
		FEATUREHUB_ENTRY28* pEntry = FeatureHubQuery ()->GetEntry28ByIndex ( nIndex ) ;
		int nExp = ( int )( pEntry->nData1C * ( double )1.6666666f ) ;
		double dExp = nExp * ( double )0.0001f ;
		sprintf ( szText, ( dExp < 0.00001 ) ? "%d" : "%.4f", dExp ) ;
		m_pStaExp[nRow]->SetWindowText ( szText ) ;
		_itoa ( nIndex + 1, szText, 10 ) ;
		m_pStaRank[nRow]->SetWindowText ( szText ) ;
		strcpy ( szText, pEntry->strName.c_str () ) ;
		m_pStaName[nRow]->SetWindowText ( szText ) ;
		if ( m_nSelect == nIndex )
			m_pStaName[nRow]->SetFontColor ( 0xFF00 ) ;
		else if ( pEntry->bOnline )
			m_pStaName[nRow]->SetFontColor ( 0xFFFFFF ) ;
		else
			m_pStaName[nRow]->SetFontColor ( 0xFF0000 ) ;
		m_pStaRank[nRow]->EnableWindow ( true ) ;
		m_pStaName[nRow]->EnableWindow ( true ) ;
		m_pStaExp[nRow]->EnableWindow ( true ) ;
		m_pBtnChat[nRow]->EnableWindow ( pEntry->bOnline ) ;
	}
	for ( ; nRow < ROW_AMOUNT ; nRow ++ )
	{
		m_pStaRank[nRow]->EnableWindow ( false ) ;
		m_pStaName[nRow]->EnableWindow ( false ) ;
		m_pStaExp[nRow]->EnableWindow ( false ) ;
		m_pBtnChat[nRow]->EnableWindow ( false ) ;
	}
	sprintf ( szText, "%d/%d", m_nPage + 1, m_nPageMax + 1 ) ;
	m_StaPage.SetWindowText ( szText ) ;
}

BOOL CDlgFriendShare::PreTranslateMessage(MSG* pMsg)
{
	switch ( pMsg->message )
	{
	case WM_LBUTTONDOWN:
		{
			int nRow = 0 ;
			int nAmount = ( WORD )FeatureHubQuery ()->GetEntry28Amount () ;
			for ( int nIndex = m_nPage * 15 ; nIndex < nAmount && nRow < ROW_AMOUNT ; nIndex ++, nRow ++ )
			{
				FEATUREHUB_ENTRY28* pEntry = FeatureHubQuery ()->GetEntry28ByIndex ( nIndex ) ;
				if ( pEntry && m_pStaRank[nRow]->IsWindowEnabled ()
					&& ( m_pStaRank[nRow]->IsMouseFocus () || m_pStaName[nRow]->IsMouseFocus () || m_pStaExp[nRow]->IsMouseFocus () ) )
				{
					m_nSelect = nIndex ;
					break ;
				}
			}
			this->Refresh () ;
		}
		break ;
	case WM_LBUTTONUP:
		{
			int nRow = 0 ;
			int nAmount = ( WORD )FeatureHubQuery ()->GetEntry28Amount () ;
			for ( int nIndex = m_nPage * 15 ; nIndex < nAmount && nRow < ROW_AMOUNT ; nIndex ++, nRow ++ )
			{
				FEATUREHUB_ENTRY28* pEntry = FeatureHubQuery ()->GetEntry28ByIndex ( nIndex ) ;
				if ( pEntry && m_pBtnChat[nRow]->IsWindowEnabled () && m_pBtnChat[nRow]->IsMouseFocus () )
				{
					m_nSelect = nIndex ;
					CPoint pt ( 510, 150 ) ;
					::ClientToScreen ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, &pt ) ;
					ChaterInfoMgrQuery ()->OpenSession ( pEntry->strName.c_str (), pEntry->dwLook, 0, pt.x, pt.y ) ;
				}
			}
			this->Refresh () ;
		}
		break ;
	}
	return CMyDialog::PreTranslateMessage ( pMsg ) ;
}

void CDlgFriendShare::ShowSelect()
{
	if ( m_nSelect >= 0 && m_nSelect < ROW_AMOUNT )
	{
		IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "HotkeySetSelect", EXIGENCE_IMMEDIATE ) ;
		if ( pAni != NULL )
		{
			CRect rcDlg ;
			this->GetDlgRect ( rcDlg ) ;
			CRect rect ;
			m_pStaName[m_nSelect]->GetWindowRect ( rect ) ;
			pAni->Show ( 0, m_Pnt.x - rcDlg.left + rect.left, m_Pnt.y - rcDlg.top + rect.top ) ;
		}
	}
}

void CDlgFriendShare::ResetChatFrame()
{
	for ( int i = 0 ; i < ROW_AMOUNT ; i ++ )
	{
		if ( m_pBtnChat[i] == NULL )
			break ;
		m_pBtnChat[i]->SetCurFrame ( 0 ) ;
	}
}

void CDlgFriendShare::OnBtnCloseX()
{
	EnableWindow ( false ) ;
}

void CDlgFriendShare::OnBtnClose()
{
	EnableWindow ( false ) ;
}

void CDlgFriendShare::OnBtnClaim()
{
}
