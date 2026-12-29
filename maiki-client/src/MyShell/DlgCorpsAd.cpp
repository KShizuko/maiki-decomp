#include "stdafx.h"
#include "myshell.h"
#include "DlgCorpsAd.h"

#include "Hero.h"
#include "FeatureHub.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"
#include <stdio.h>
#include <string>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CFont*	g_pGameFont ;

CDlgCorpsAd::CDlgCorpsAd(CWnd* pParent )
	: CMyDialog(CDlgCorpsAd::IDD, pParent)
{
}


void CDlgCorpsAd::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 3244, m_StaInfo);
	DDX_Control(pDX, 1093, m_EdtText);
	DDX_Control(pDX, 1616, m_BtnAmend);
	DDX_Control(pDX, 1617, m_BtnIncome);
	DDX_Control(pDX, 1180, m_BtnClose);
	DDX_Control(pDX, 1615, m_BtnBid);
}


BEGIN_MESSAGE_MAP(CDlgCorpsAd, CMyDialog)
	ON_BN_CLICKED(1615, OnBtnBid)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(1617, OnBtnIncome)
	ON_BN_CLICKED(1616, OnBtnAmend)
END_MESSAGE_MAP()

BOOL CDlgCorpsAd::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_IMMEDIATE );
		if ( pShowAni == NULL )
			return false ;
		pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
		m_StaInfo.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_EdtText.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnBid.IsWindowEnabled () )
			m_BtnBid.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnAmend.IsWindowEnabled () )
			m_BtnAmend.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnIncome.IsWindowEnabled () )
			m_BtnIncome.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

BOOL CDlgCorpsAd::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	this->GetDlgRect ( rect ) ;
	m_StaInfo.Init ( rect.left, rect.top, 2 ) ;
	m_StaInfo.SetFontSize ( 7, 14 ) ;
	m_StaInfo.SetFontName ( 1 ) ;
	m_StaInfo.SetFontColor ( 0xC69608 ) ;
	CMyDialog::AddKeyDlg ( this ) ;
	m_EdtText.Init ( rect.left, rect.top, true, NULL, 0, 0xFFFFFF ) ;
	m_EdtText.SetFontColor ( 0xC69608 ) ;
	::SendMessage ( m_EdtText.m_hWnd, EM_LIMITTEXT, 255, 0 ) ;
	m_BtnBid.Init ( rect.left, rect.top, "Corps_ad_contest" ) ;
	m_BtnAmend.Init ( rect.left, rect.top, "Corps_ad_amendad" ) ;
	m_BtnIncome.Init ( rect.left, rect.top, "Corps_ad_income" ) ;
	m_BtnClose.Init ( rect.left, rect.top, "New_pet_but_gb" ) ;

	m_strBg = "Corps_ad_particularBG" ;
	return TRUE;
}

void CDlgCorpsAd::ClearInfo()
{
	if ( !m_bCreated )
		return ;
	m_BtnBid.EnableWindow ( false ) ;
	m_BtnAmend.EnableWindow ( false ) ;
	m_BtnIncome.EnableWindow ( false ) ;
	m_EdtText.EnableWindow ( false ) ;
	m_StaInfo.SetWindowText ( NULL ) ;
	m_EdtText.SetWindowText ( NULL ) ;
}

void CDlgCorpsAd::SetInfo()
{
	this->ClearInfo () ;

	OBJID idBoard = 0 ;
	int nState = -1 ;
	std::string strOwner ;
	std::string strBoard ;
	DWORD dwValue = 0 ;
	DWORD dwHour = 0 ;
	DWORD dwMinute = 0 ;
	DWORD dwMinBid = 0 ;
	std::string strText = "" ;
	FeatureHubQuery ()->GetAuction ( idBoard, nState, strBoard, strOwner, dwValue, dwHour, dwMinute, dwMinBid, strText ) ;

	if ( nState == 2 )
	{
		char szText[512] = "" ;
		sprintf ( szText, GameDataSetQuery()->GetStr ( 161574 ), strOwner.c_str (), strBoard.c_str (), dwValue, dwHour, dwMinute, dwMinBid ) ;
		CMyShellApp::StringChange ( szText, 0 ) ;
		m_StaInfo.SetWindowText ( szText ) ;
		memset ( szText, 0, sizeof ( szText ) ) ;
		strcpy ( szText, GameDataSetQuery()->GetStr ( 161575 ) ) ;
		strcat ( szText, strText.c_str () ) ;
		m_EdtText.SetWindowText ( szText ) ;
	}
	else if ( nState == 0 )
	{
		char szText[512] = "" ;
		sprintf ( szText, GameDataSetQuery()->GetStr ( 161618 ), strBoard.c_str (), dwValue, dwHour, dwMinute, dwMinBid ) ;
		CMyShellApp::StringChange ( szText, 0 ) ;
		m_StaInfo.SetWindowText ( szText ) ;
		memset ( szText, 0, sizeof ( szText ) ) ;
		strcpy ( szText, GameDataSetQuery()->GetStr ( 161575 ) ) ;
		strcat ( szText, strText.c_str () ) ;
		m_EdtText.SetWindowText ( szText ) ;
	}

	int nNum = 0 ;
	memset ( m_pBtnShow, 0, sizeof ( m_pBtnShow ) ) ;
	if ( nState == 2 && g_objHero.GetSydicateID () != 0 && strcmp ( g_objHero.GetSyndicate (), strOwner.c_str () ) == 0 )
	{
		if ( CorpsAdCanManage ( g_objHero.GetSyndicateRank () ) )
		{
			m_BtnAmend.EnableWindow ( true ) ;
			m_pBtnShow[nNum++] = &m_BtnAmend ;
		}
	}
	else if ( CorpsAdCanManage ( g_objHero.GetSyndicateRank () ) )
	{
		m_BtnBid.EnableWindow ( true ) ;
		m_pBtnShow[nNum++] = &m_BtnBid ;
	}
	if ( g_objHero.GetSyndicateRank () == 1000 )
	{
		m_BtnIncome.EnableWindow ( true ) ;
		m_pBtnShow[nNum++] = &m_BtnIncome ;
	}
	m_BtnClose.EnableWindow ( true ) ;
	m_pBtnShow[nNum++] = &m_BtnClose ;
	this->ArrangeButton ( nNum ) ;
}

void CDlgCorpsAd::ArrangeButton( int nNum )
{
	CRect rect ;
	this->GetDlgRect ( rect ) ;
	int nX = CorpsAdButtonLeft ( rect, nNum ) ;
	for ( int i = 0; i < 4; i++ )
	{
		if ( m_pBtnShow[i] == NULL || !m_pBtnShow[i]->IsWindowEnabled () )
			continue ;
		CRect rcBtn ;
		m_pBtnShow[i]->GetWindowRect ( rcBtn ) ;
		CDlgCorpsAd::ScreenToClient ( rcBtn ) ;
		m_pBtnShow[i]->MoveWindow ( nX, rcBtn.top, rcBtn.Width (), rcBtn.Height (), false ) ;
		nX += rcBtn.Width () + 30 ;
	}
}

void CDlgCorpsAd::AfterCreate()
{
	if ( g_pGameFont )
		m_EdtText.SetFont ( g_pGameFont ) ;
}

BOOL CDlgCorpsAd::IsCaptureKey()
{
	if ( m_bShow && CWnd::GetFocus () == &m_EdtText )
		return true ;
	return false ;
}

void CDlgCorpsAd::OnBtnBid()
{
	CDlgCorpsAd::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x2CA, 0 ) ;
	EnableWindow ( false ) ;
}

void CDlgCorpsAd::OnBtnClose()
{
	EnableWindow ( false ) ;
}

void CDlgCorpsAd::OnBtnIncome()
{
	FeatureHubQuery ()->SendQueryIncome () ;
	CDlgCorpsAd::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x2CC, 0 ) ;
}

void CDlgCorpsAd::OnBtnAmend()
{
	CDlgCorpsAd::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x2CB, 0 ) ;
}
