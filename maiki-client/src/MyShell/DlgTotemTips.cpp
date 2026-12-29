#include "stdafx.h"
#include "myshell.h"
#include "DlgTotemTips.h"

#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgTotemTips::CDlgTotemTips(CWnd* pParent )
	: CMyDialog(CDlgTotemTips::IDD, pParent)
{
}


void CDlgTotemTips::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 3134, m_BtnTutorial);
	DDX_Control(pDX, 1481, m_StaDesc2);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 2524, m_StaDesc);
	DDX_Control(pDX, 1180, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgTotemTips, CMyDialog)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(3134, OnBtnTutorial)
END_MESSAGE_MAP()

void CDlgTotemTips::OnBtnClose()
{
	EnableWindow ( false ) ;
}

void CDlgTotemTips::OnBtnTutorial()
{
	GetParent ()->PostMessage ( WM_MY_MESSAGE, 652, 0x60001 ) ;
}

BOOL CDlgTotemTips::Show()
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

	m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaDesc.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaDesc2.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnTutorial.IsWindowEnabled () )
		m_BtnTutorial.Show ( m_Pnt.x, m_Pnt.y ) ;
	return true ;
}

BOOL CDlgTotemTips::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_StaTitle.Init(rect.left, rect.top, 3);
	m_StaTitle.SetFontType(2);
	m_StaDesc.Init(rect.left, rect.top, 2);
	m_StaDesc.SetFontSize(7, 14);
	m_StaDesc.SetFontColor(0xAEAFB1);
	m_StaDesc.SetFontName(1);
	m_StaDesc.SetStaticPosType(0);
	m_StaDesc2.Init(rect.left, rect.top, 2);
	m_StaDesc2.SetFontSize(7, 14);
	m_StaDesc2.SetFontColor(0xAEAFB1);
	m_StaDesc2.SetFontName(1);
	m_StaDesc2.SetStaticPosType(0);

	m_BtnClose.Init(rect.left, rect.top, "CorpsClose");
	m_BtnTutorial.Init(rect.left, rect.top, "Tutorial");

	this->Clear () ;

	m_strBg = "nsrim4";
	return TRUE;
}

void CDlgTotemTips::Clear ()
{
	m_StaTitle.SetWindowText ( NULL ) ;
	m_StaDesc.SetWindowText ( NULL ) ;
	m_StaDesc2.SetWindowText ( NULL ) ;
	m_BtnTutorial.EnableWindow ( false ) ;
}

void CDlgTotemTips::SetPage ( int nPage )
{
	this->Clear () ;
	if ( nPage == 0 )
	{
		m_BtnTutorial.EnableWindow ( true ) ;
		m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 129331 ) ) ;
		char szMsg[256] = "" ;
		strcpy ( szMsg, GameDataSetQuery()->GetStr ( 129329 ) ) ;
		CMyShellApp::StringChange ( szMsg, 0 ) ;
		m_StaDesc.SetWindowText ( szMsg ) ;
		strcpy ( szMsg, GameDataSetQuery()->GetStr ( 129330 ) ) ;
		CMyShellApp::StringChange ( szMsg, 0 ) ;
		m_StaDesc2.SetWindowText ( szMsg ) ;
	}
	else if ( nPage == 1 )
	{
		m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 160681 ) ) ;
		char szMsg[256] = "" ;
		strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160682 ) ) ;
		CMyShellApp::StringChange ( szMsg, 0 ) ;
		m_StaDesc.SetWindowText ( szMsg ) ;
	}
	else if ( nPage == 2 )
	{
		m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 160683 ) ) ;
		char szMsg[256] = "" ;
		strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160684 ) ) ;
		CMyShellApp::StringChange ( szMsg, 0 ) ;
		m_StaDesc.SetWindowText ( szMsg ) ;
	}
}
