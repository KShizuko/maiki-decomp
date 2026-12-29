#include "stdafx.h"
#include "myshell.h"
#include "DlgGodBless.h"

#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgGodBless::CDlgGodBless(CWnd* pParent )
	: CMyDialog(CDlgGodBless::IDD, pParent)
{
}


void CDlgGodBless::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2276, m_StaText);
	DDX_Control(pDX, 1926, m_BtnHelp);
	DDX_Control(pDX, 2275, m_StaTitle);
	DDX_Control(pDX, 1221, m_BtnClose);
}

BEGIN_MESSAGE_MAP(CDlgGodBless, CMyDialog)
	ON_BN_CLICKED(1221, OnBtnClose)
	ON_BN_CLICKED(1926, OnBtnHelp)
END_MESSAGE_MAP()

LRESULT CDlgGodBless::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE && wParam )
		m_StaText.SetWindowText ( GameDataSetQuery()->GetStr ( 127024 ) ) ;
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgGodBless::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CDlgGodBless::GetDlgRect ( rect ) ;

	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp" ) ;
	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose" ) ;
	m_StaTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 127023 ) ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaText.Init ( rect.left, rect.top, 2 ) ;
	m_strBg = "Tinfo";
	return TRUE;
}

void CDlgGodBless::OnBtnClose()
{
	EnableWindow ( false ) ;
}

void CDlgGodBless::OnBtnHelp()
{
}

BOOL CDlgGodBless::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return TRUE ;
	IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
		m_strBg.c_str (),
		EXIGENCE_IMMEDIATE ) ;
	if ( ShowAni == NULL )
		return FALSE ;
	ShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;

	m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaText.Show ( m_Pnt.x, m_Pnt.y ) ;
	return TRUE ;
}
