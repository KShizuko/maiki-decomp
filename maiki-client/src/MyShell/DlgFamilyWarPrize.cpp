#include "stdafx.h"
#include "myshell.h"
#include "DlgFamilyWarPrize.h"

#include "MyShellDlg.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgFamilyWarPrize::CDlgFamilyWarPrize(CWnd* pParent )
	: CMyDialog(CDlgFamilyWarPrize::IDD, pParent)
{
	m_pStaPrize[0][0] = &m_Sta2466 ;
	m_pStaPrize[0][1] = &m_Sta2473 ;
	m_pStaPrize[0][2] = &m_Sta2483 ;
	m_pStaPrize[0][3] = &m_Sta2498 ;
	m_pStaPrize[0][4] = &m_Sta2515 ;
	m_pStaPrize[1][0] = &m_Sta2471 ;
	m_pStaPrize[1][1] = &m_Sta2474 ;
	m_pStaPrize[1][2] = &m_Sta2475 ;
	m_pStaPrize[1][3] = &m_Sta2476 ;
	m_pStaPrize[1][4] = &m_Sta2477 ;
	m_pChkTab[0] = &m_ChkCircs ;
	m_pChkTab[1] = &m_ChkLucre ;
	m_pChkTab[2] = &m_ChkOccupy ;
}


void CDlgFamilyWarPrize::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2504, m_BtnHortation);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1180, m_BtnClose);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 2515, m_Sta2515);
	DDX_Control(pDX, 2498, m_Sta2498);
	DDX_Control(pDX, 2483, m_Sta2483);
	DDX_Control(pDX, 2473, m_Sta2473);
	DDX_Control(pDX, 2477, m_Sta2477);
	DDX_Control(pDX, 2476, m_Sta2476);
	DDX_Control(pDX, 2475, m_Sta2475);
	DDX_Control(pDX, 2474, m_Sta2474);
	DDX_Control(pDX, 2471, m_Sta2471);
	DDX_Control(pDX, 2466, m_Sta2466);
	DDX_Control(pDX, 2503, m_ChkOccupy);
	DDX_Control(pDX, 2502, m_ChkLucre);
	DDX_Control(pDX, 2501, m_ChkCircs);
}


BEGIN_MESSAGE_MAP(CDlgFamilyWarPrize, CMyDialog)
	ON_BN_CLICKED(2501, OnChkCircs)
	ON_BN_CLICKED(2502, OnChkLucre)
	ON_BN_CLICKED(2503, OnChkOccupy)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(1113, OnBtnHelp)
END_MESSAGE_MAP()

LRESULT CDlgFamilyWarPrize::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgFamilyWarPrize::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	CRect rect ;
	this->GetDlgRect ( rect ) ;
	m_StaTitle.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 160447 ) ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_Sta2466.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_Sta2466.SetFontType ( 2 ) ;
	m_Sta2473.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_Sta2473.SetFontType ( 2 ) ;
	m_Sta2483.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_Sta2483.SetFontType ( 2 ) ;
	m_Sta2498.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_Sta2498.SetFontType ( 2 ) ;
	m_Sta2515.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_Sta2515.SetFontType ( 2 ) ;
	m_Sta2471.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_Sta2471.SetFontName ( 1 ) ;
	m_Sta2474.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_Sta2474.SetFontName ( 1 ) ;
	m_Sta2475.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_Sta2475.SetFontName ( 1 ) ;
	m_Sta2476.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_Sta2476.SetFontName ( 1 ) ;
	m_Sta2477.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_Sta2477.SetFontName ( 1 ) ;
	m_ChkCircs.Init ( rect.left, rect.top, "Fam-OccupyCircs", 2, "NULL" ) ;
	m_ChkLucre.Init ( rect.left, rect.top, "Fam-OccupyLucre", 2, "NULL" ) ;
	m_ChkOccupy.Init ( rect.left, rect.top, "Fam-Occupy", 2, "NULL" ) ;
	m_BtnHortation.Init ( rect.left, rect.top, "Fam-SeriesHortation", 0, 0, "NULL", 0 ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp", 0, 0, "NULL", 0 ) ;
	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose", 0, 0, "NULL", 0 ) ;
	this->Reset () ;
	m_strBg = "SyndicateBG" ;
	return TRUE;
}

BOOL CDlgFamilyWarPrize::Show()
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
	int i ;
	for ( i = 0 ; i < 5 ; i++ )
	{
		m_pStaPrize[0][i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		m_pStaPrize[1][i]->Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	for ( i = 0 ; i < 3 ; i++ )
		m_pChkTab[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnHortation.Show ( m_Pnt.x, m_Pnt.y ) ;
	return true ;
}

void CDlgFamilyWarPrize::Refresh()
{
	this->Reset () ;
	this->SetTab ( 1 ) ;
	int nPrize[5][2] = { { 160437, 160442 },
						 { 160438, 160443 },
						 { 160439, 160444 },
						 { 160440, 160445 },
						 { 160441, 160446 } } ;
	for ( int i = 0 ; i < 5 ; i++ )
	{
		const char* pszTitle = GameDataSetQuery()->GetStr ( nPrize[i][0] ) ;
		if ( pszTitle != NULL )
			m_pStaPrize[0][i]->SetWindowText ( pszTitle ) ;
		const char* pszText = GameDataSetQuery()->GetStr ( nPrize[i][1] ) ;
		if ( pszText != NULL )
		{
			CMyShellApp::StringChange ( pszText, 0 ) ;
			m_pStaPrize[1][i]->SetWindowText ( pszText ) ;
		}
	}
}

void CDlgFamilyWarPrize::Reset()
{
	if ( !m_bCreated )
		return ;
	for ( int i = 0 ; i < 5 ; i++ )
	{
		m_pStaPrize[0][i]->SetWindowText ( "" ) ;
		m_pStaPrize[1][i]->SetWindowText ( "" ) ;
	}
}

void CDlgFamilyWarPrize::SetTab ( int nTab )
{
	if ( nTab < 0 || nTab >= 3 )
		return ;
	for ( int i = 0 ; i < 3 ; i++ )
		m_pChkTab[i]->SetCheckValue ( 0 ) ;
	m_pChkTab[nTab]->SetCheckValue ( 1 ) ;
}

void CDlgFamilyWarPrize::OnChkCircs()
{
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x1C0, 0 ) ;
	this->EnableWindow ( false ) ;
}

void CDlgFamilyWarPrize::OnChkLucre()
{
	this->SetTab ( 1 ) ;
}

void CDlgFamilyWarPrize::OnChkOccupy()
{
	this->SetTab ( 2 ) ;
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x1BE, 0 ) ;
}

void CDlgFamilyWarPrize::OnBtnClose()
{
	this->EnableWindow ( false ) ;
}

void CDlgFamilyWarPrize::OnBtnHelp()
{
}
