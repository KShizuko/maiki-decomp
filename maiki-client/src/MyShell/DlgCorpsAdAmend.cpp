#include "stdafx.h"
#include "myshell.h"
#include "DlgCorpsAdAmend.h"

#include "FeatureHub.h"
#include "GameDataSetProvisional.h"
#include <string.h>
#include <string>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CFont*	g_pGameFont ;

CDlgCorpsAdAmend::CDlgCorpsAdAmend(CWnd* pParent )
	: CMyDialog(CDlgCorpsAdAmend::IDD, pParent)
{
}


void CDlgCorpsAdAmend::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1093, m_EdtText);
	DDX_Control(pDX, 3246, m_BtnAmend);
	DDX_Control(pDX, 1180, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgCorpsAdAmend, CMyDialog)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(3246, OnBtnAmend)
END_MESSAGE_MAP()

BOOL CDlgCorpsAdAmend::Show()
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
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnAmend.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_EdtText.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

BOOL CDlgCorpsAdAmend::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	this->GetDlgRect ( rect ) ;
	m_BtnAmend.Init ( rect.left, rect.top, "Corps_ad_amend" ) ;
	m_BtnClose.Init ( rect.left, rect.top, "New_pet_but_gb" ) ;
	CMyDialog::AddKeyDlg ( this ) ;
	m_EdtText.Init ( rect.left, rect.top, true, NULL, 0, 0xFFFFFF ) ;
	m_EdtText.SetFontColor ( 0xC69608 ) ;
	::SendMessage ( m_EdtText.m_hWnd, EM_LIMITTEXT, 200, 0 ) ;

	m_strBg = "Corps_ad_amendadBG" ;
	return TRUE;
}

void CDlgCorpsAdAmend::SetInfo()
{
	if ( !m_bCreated )
		return ;
	m_EdtText.SetWindowText ( NULL ) ;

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
	m_EdtText.SetWindowText ( strText.c_str () ) ;
	m_EdtText.SetFocus () ;
}

void CDlgCorpsAdAmend::AfterCreate()
{
	if ( g_pGameFont )
		m_EdtText.SetFont ( g_pGameFont ) ;
}

BOOL CDlgCorpsAdAmend::IsCaptureKey()
{
	if ( m_bShow && CWnd::GetFocus () == &m_EdtText )
		return true ;
	return false ;
}

void CDlgCorpsAdAmend::OnBtnClose()
{
	EnableWindow ( false ) ;
}

void CDlgCorpsAdAmend::OnBtnAmend()
{
	char szText[256] = "" ;
	m_EdtText.GetWindowText ( szText, 256 ) ;
	if ( strlen ( szText ) != 0 )
	{
		FeatureHubQuery ()->SendAdvertText ( szText ) ;
		EnableWindow ( false ) ;
	}
}
