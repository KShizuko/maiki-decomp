#include "stdafx.h"
#include "myshell.h"
#include "DlgFamilyPrize.h"

#include "Hero.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgFamilyPrize::CDlgFamilyPrize(CWnd* pParent )
	: CMyDialog(CDlgFamilyPrize::IDD, pParent)
{
}


void CDlgFamilyPrize::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 2344, m_StaTip2);
	DDX_Control(pDX, 2343, m_StaTip);
	DDX_Control(pDX, 3233, m_ImgItem2);
	DDX_Control(pDX, 3232, m_ImgItem1);
	DDX_Control(pDX, 1180, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgFamilyPrize, CMyDialog)
	ON_BN_CLICKED(1180, OnBtnClose)
END_MESSAGE_MAP()

BOOL CDlgFamilyPrize::Show()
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

		m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTip.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTip2.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_ImgItem1.IsWindowEnabled () )
			m_ImgItem1.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_ImgItem2.IsWindowEnabled () )
			m_ImgItem2.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

BOOL CDlgFamilyPrize::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_StaTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 161535 ) ) ;

	m_StaTip.Init ( rect.left, rect.top, 2 ) ;
	m_StaTip.SetFontSize ( 7, 14 ) ;
	m_StaTip.SetFontName ( 1 ) ;
	m_StaTip.SetFontColor ( 0xC69608 ) ;
	char szText[256] = "" ;
	strncpy ( szText, GameDataSetQuery()->GetStr ( 161533 ), 255 ) ;
	CMyShellApp::StringChange ( szText, 0 ) ;
	m_StaTip.SetWindowText ( szText ) ;

	m_StaTip2.Init ( rect.left, rect.top, 2 ) ;
	m_StaTip2.SetFontColor ( 0xC69608 ) ;
	m_StaTip2.SetFontName ( 1 ) ;
	memset ( szText, 0, sizeof ( szText ) ) ;
	strncpy ( szText, GameDataSetQuery()->GetStr ( 161534 ), 255 ) ;
	CMyShellApp::StringChange ( szText, 0 ) ;
	m_StaTip2.SetWindowText ( szText ) ;

	m_ImgItem1.Init ( rect.left, rect.top, NULL, 8, -1, "PublicSash32" ) ;
	m_ImgItem1.SetBkOffset ( 0, 1 ) ;
	m_ImgItem1.SetItemPos ( 0xE0 ) ;
	m_ImgItem2.Init ( rect.left, rect.top, NULL, 8, -1, "PublicSash32" ) ;
	m_ImgItem2.SetBkOffset ( 0, 1 ) ;
	m_ImgItem2.SetItemPos ( 0xE1 ) ;
	m_BtnClose.Init ( rect.left, rect.top, "Fam-Seizesclose" ) ;

	m_strBg = "Fam-SeizesclewBG01";
	return TRUE;
}

void CDlgFamilyPrize::SetMode(int nMode)
{
	if ( !m_bCreated )
		return ;
	m_StaTip2.EnableWindow ( false ) ;
	m_ImgItem1.EnableWindow ( false ) ;
	m_ImgItem2.EnableWindow ( false ) ;
	HERO_RECORD1C04* pRecord = g_objHero.GetRecord1C04 () ;
	if ( pRecord == NULL )
		return ;
	if ( g_objHero.GetData1440 () != pRecord->dwData0C )
		return ;
	char szText[256] = "" ;
	if ( nMode == 0 )
	{
		strncpy ( szText, GameDataSetQuery()->GetStr ( 161533 ), 255 ) ;
		CMyShellApp::StringChange ( szText, 0 ) ;
		m_StaTip.SetWindowText ( szText ) ;
		m_StaTip2.EnableWindow ( true ) ;
	}
	else
	{
		strncpy ( szText, GameDataSetQuery()->GetStr ( 161536 ), 255 ) ;
		CMyShellApp::StringChange ( szText, 0 ) ;
		m_StaTip.SetWindowText ( szText ) ;
	}
	if ( pRecord->dwData20 != 0 )
	{
		char szIcon[64] = "" ;
		sprintf ( szIcon, "Item%u", pRecord->dwData20 ) ;
		m_ImgItem1.InsertImage ( szIcon, 0, 0, true, 0xFF ) ;
		m_ImgItem1.EnableWindow ( true ) ;
	}
	if ( ( int )pRecord->dwData18 > 0 && pRecord->dwData24 != 0 )
	{
		char szIcon[64] = "" ;
		sprintf ( szIcon, "Item%u", pRecord->dwData24 ) ;
		m_ImgItem2.InsertImage ( szIcon, 0, 0, true, 0xFF ) ;
		m_ImgItem2.EnableWindow ( true ) ;
	}
}

void CDlgFamilyPrize::OnBtnClose()
{
	this->EnableWindow(false);
}
