#include "stdafx.h"
#include "myshell.h"
#include "DlgCorpsAdBid.h"

#include "Hero.h"
#include "FeatureHub.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"
#include <stdio.h>
#include <string.h>
#include <string>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CFont*	g_pGameFont ;

CDlgCorpsAdBid::CDlgCorpsAdBid(CWnd* pParent )
	: CMyDialog(CDlgCorpsAdBid::IDD, pParent)
{
}


void CDlgCorpsAdBid::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2302, m_StaTip);
	DDX_Control(pDX, 2304, m_StaMinPrice);
	DDX_Control(pDX, 2303, m_StaPrice);
	DDX_Control(pDX, 3244, m_StaInfo);
	DDX_Control(pDX, 1094, m_EdtPrice);
	DDX_Control(pDX, 1093, m_EdtText);
	DDX_Control(pDX, 1180, m_BtnClose);
	DDX_Control(pDX, 3245, m_BtnBid);
}


BEGIN_MESSAGE_MAP(CDlgCorpsAdBid, CMyDialog)
	ON_BN_CLICKED(3245, OnBtnBid)
	ON_BN_CLICKED(1180, OnBtnClose)
END_MESSAGE_MAP()

BOOL CDlgCorpsAdBid::Show()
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
		m_EdtPrice.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnBid.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTip.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaPrice.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaMinPrice.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

BOOL CDlgCorpsAdBid::OnInitDialog()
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
	::SendMessage ( m_EdtText.m_hWnd, EM_LIMITTEXT, 200, 0 ) ;
	m_EdtPrice.Init ( rect.left, rect.top, true, NULL, 0, 0xFFFFFF ) ;
	m_EdtPrice.SetFontColor ( 0xC69608 ) ;
	::SendMessage ( m_EdtPrice.m_hWnd, EM_LIMITTEXT, 12, 0 ) ;
	m_EdtPrice.SetNumber ( true, false ) ;
	m_EdtPrice.SetEditBkID ( "CorpsBG02" ) ;
	m_BtnBid.Init ( rect.left, rect.top, "Corps_ad_contest" ) ;
	m_BtnClose.Init ( rect.left, rect.top, "New_pet_but_gb" ) ;
	m_StaTip.Init ( rect.left, rect.top, 2 ) ;
	m_StaTip.SetFontSize ( 7, 14 ) ;
	m_StaTip.SetFontName ( 1 ) ;
	m_StaTip.SetFontColor ( 0xC69608 ) ;
	char szText[256] = "" ;
	strncpy ( szText, GameDataSetQuery()->GetStr ( 161576 ), 255 ) ;
	CMyShellApp::StringChange ( szText, 0 ) ;
	m_StaTip.SetWindowText ( szText ) ;
	m_StaPrice.Init ( rect.left, rect.top, 3 ) ;
	m_StaPrice.SetFontName ( 1 ) ;
	m_StaPrice.SetWindowText ( GameDataSetQuery()->GetStr ( 161578 ) ) ;
	m_StaMinPrice.Init ( rect.left, rect.top, 3 ) ;
	m_StaMinPrice.SetFontName ( 1 ) ;

	m_strBg = "Corps_ad_contestBG" ;
	return TRUE;
}

void CDlgCorpsAdBid::ClearInfo()
{
	if ( !m_bCreated )
		return ;
	m_StaInfo.SetWindowText ( NULL ) ;
	m_StaMinPrice.SetWindowText ( NULL ) ;
	m_EdtText.SetWindowText ( NULL ) ;
	m_EdtPrice.SetWindowText ( NULL ) ;
}

void CDlgCorpsAdBid::SetInfo()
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

	char szText[256] = "" ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( 161579 ), strBoard.c_str (), dwValue, dwHour, dwMinute, g_objHero.GetSyndicate (), g_objHero.GetSyndicateEmoney () ) ;
	CMyShellApp::StringChange ( szText, 0 ) ;
	m_StaInfo.SetWindowText ( szText ) ;
	memset ( szText, 0, sizeof ( szText ) ) ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( 161580 ), dwMinBid ) ;
	m_StaMinPrice.SetWindowText ( szText ) ;
	m_EdtText.SetFocus () ;
}

void CDlgCorpsAdBid::AfterCreate()
{
	if ( g_pGameFont )
	{
		m_EdtText.SetFont ( g_pGameFont ) ;
		m_EdtPrice.SetFont ( g_pGameFont ) ;
	}
}

BOOL CDlgCorpsAdBid::IsCaptureKey()
{
	if ( m_bShow && ( CWnd::GetFocus () == &m_EdtText || CWnd::GetFocus () == &m_EdtPrice ) )
		return true ;
	return false ;
}

void CDlgCorpsAdBid::OnBtnBid()
{
	char szText[256] = "" ;
	m_EdtText.GetWindowText ( szText, 256 ) ;
	if ( strlen ( szText ) == 0 )
	{
		::PostCmd ( 1197, 161581 ) ;
		return ;
	}

	OBJID idBoard = 0 ;
	int nState = -1 ;
	std::string strOwner ;
	std::string strBoard ;
	DWORD dwValue = 0 ;
	DWORD dwHour = 0 ;
	DWORD dwMinute = 0 ;
	DWORD dwMinBid = 0 ;
	std::string strOld = "" ;
	FeatureHubQuery ()->GetAuction ( idBoard, nState, strBoard, strOwner, dwValue, dwHour, dwMinute, dwMinBid, strOld ) ;

	char szPrice[128] = "" ;
	m_EdtPrice.GetWindowText ( szPrice, 127 ) ;
	int nPrice = CorpsAdBidPrice ( szPrice ) ;
	int nCheck = CorpsAdBidCheck ( nPrice, dwMinBid, g_objHero.GetSyndicateEmoney () ) ;
	if ( nCheck == 1 )
	{
		char szMsg[256] = "" ;
		sprintf ( szMsg, GameDataSetQuery()->GetStr ( 161582 ), dwMinBid ) ;
		g_objHero.SetActionMessage ( szMsg ) ;
		::PostCmd ( 1086, 0 ) ;
		return ;
	}
	if ( nCheck == 2 )
	{
		::PostCmd ( 1197, 161583 ) ;
		return ;
	}
	FeatureHubQuery ()->SetStr3C0 ( std::string ( szText ) ) ;
	FeatureHubQuery ()->SendBid ( std::string ( szText ), nPrice ) ;
	EnableWindow ( false ) ;
}

void CDlgCorpsAdBid::OnBtnClose()
{
	EnableWindow ( false ) ;
}
