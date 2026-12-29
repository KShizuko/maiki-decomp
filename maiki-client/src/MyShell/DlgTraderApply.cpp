#include "stdafx.h"
#include "myshell.h"
#include "DlgTraderApply.h"

#include "FeatureHub.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgTraderApply::CDlgTraderApply(CWnd* pParent )
	: CMyDialog(CDlgTraderApply::IDD, pParent)
{
}


void CDlgTraderApply::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 3342, m_ImgDate);
	DDX_Control(pDX, 2234, m_BtnOk);
	DDX_Control(pDX, 1258, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgTraderApply, CMyDialog)
	ON_BN_CLICKED(1258, OnBtnClose)
	ON_BN_CLICKED(2234, OnBtnOk)
END_MESSAGE_MAP()

BOOL CDlgTraderApply::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_BtnOk.Init ( rect.left, rect.top, "TH-traderapply" ) ;
	m_BtnClose.Init ( rect.left, rect.top, "TH-tradercancel" ) ;
	m_ImgDate.Init ( rect.left, rect.top, ( char * )"", 2 ) ;

	m_strBg = "TH-applybecomeBG";
	return TRUE;
}

BOOL CDlgTraderApply::Show()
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

		m_BtnOk.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_ImgDate.IsWindowEnabled () )
			m_ImgDate.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

void CDlgTraderApply::HideDate()
{
	if ( m_bCreated )
		m_ImgDate.EnableWindow ( false ) ;
}

void CDlgTraderApply::SetState( int nState )
{
	if ( !m_bCreated )
		return ;
	this->HideDate () ;
	m_nState = nState ;
	if ( nState == 0 )
	{
		m_strBg = "TH-applybecomeBG";
		m_BtnOk.ChangeImage ( "TH-traderapply" ) ;
		m_BtnClose.ChangeImage ( "TH-tradercancel" ) ;
	}
	else if ( nState == 1 )
	{
		m_strBg = "TH-statusauditingBG";
		m_BtnOk.ChangeImage ( "TH-repealapply" ) ;
		m_BtnClose.ChangeImage ( "TH-tradershut" ) ;
		char szDate[256] = "" ;
		if ( FeatureHubQuery ()->GetDate2F4Text ( szDate ) && strlen ( szDate ) != 0 )
		{
			m_ImgDate.InsertImage ( szDate, 0, 0, 0, 0xFF ) ;
			m_ImgDate.EnableWindow ( true ) ;
		}
	}
	else if ( nState == 2 )
	{
		m_strBg = "TH-cancelapplyBG";
		m_BtnOk.ChangeImage ( "TH-repealtraderhao" ) ;
		m_BtnClose.ChangeImage ( "TH-tradershut" ) ;
	}
}

void CDlgTraderApply::OnBtnOk()
{
	if ( m_nState == 0 )
	{
		FeatureHubQuery ()->SendNameEE () ;
		this->EnableWindow ( false ) ;
	}
	else if ( m_nState == 1 )
		::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x2AE, 0 ) ;
	else if ( m_nState == 2 )
		::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x2AF, 0 ) ;
}

void CDlgTraderApply::OnBtnClose()
{
	this->EnableWindow(false);
}
