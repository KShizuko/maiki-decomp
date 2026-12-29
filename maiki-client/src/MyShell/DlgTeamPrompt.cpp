#include "stdafx.h"
#include "myshell.h"
#include "DlgTeamPrompt.h"

#include "Hero.h"
#include "GameMsg.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgTeamPrompt::CDlgTeamPrompt(CWnd* pParent )
	: CMyDialog(CDlgTeamPrompt::IDD, pParent)
{
}


void CDlgTeamPrompt::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 3036, m_StaText1);
	DDX_Control(pDX, 3037, m_StaText2);
	DDX_Control(pDX, 1114, m_BtnConfirm);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1180, m_BtnCloseX);
	DDX_Control(pDX, 1258, m_BtnCancel);
}


BEGIN_MESSAGE_MAP(CDlgTeamPrompt, CMyDialog)
	ON_BN_CLICKED(1180, OnBtnCloseX)
	ON_BN_CLICKED(1258, OnBtnCancel)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(1114, OnBtnConfirm)
END_MESSAGE_MAP()

BOOL CDlgTeamPrompt::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	CRect rect ;
	this->GetDlgRect ( rect ) ;
	m_StaText1.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_StaText1.SetFontName ( 1 ) ;
	m_StaText1.SetFontType ( 0 ) ;
	m_StaText2.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_StaText2.SetFontName ( 1 ) ;
	m_StaText2.SetFontType ( 0 ) ;
	m_BtnCloseX.Init ( rect.left, rect.top, "PublicBtnClose", 0, 0, "NULL", 0 ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp", 0, 0, "NULL", 0 ) ;
	m_BtnCancel.Init ( rect.left, rect.top, "PublicCancel", 0, 0, "NULL", 0 ) ;
	m_BtnConfirm.Init ( rect.left, rect.top, "PublicConfirm", 0, 0, "NULL", 0 ) ;
	m_strBg = "groseaclewdi" ;
	CDlgTeamPrompt::SetText () ;
	return TRUE ;
}

BOOL CDlgTeamPrompt::Show()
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
		m_StaText1.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaText2.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnCloseX.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnCancel.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnConfirm.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

void CDlgTeamPrompt::SetText()
{
	m_StaText1.SetWindowText ( GameDataSetQuery()->GetStr ( 127350 ) ) ;
	m_StaText2.SetWindowText ( GameDataSetQuery()->GetStr ( 127351 ) ) ;
}

void CDlgTeamPrompt::OnBtnConfirm()
{
	if ( g_objHero.IsDead () )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10705 ), 2005, 0xFF0000, 0, 0, 0 ) ;
		EnableWindow ( false ) ;
		return ;
	}
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x265, 0 ) ;
	EnableWindow ( false ) ;
}

void CDlgTeamPrompt::OnBtnCloseX()
{
	EnableWindow ( false ) ;
}

void CDlgTeamPrompt::OnBtnCancel()
{
	EnableWindow ( false ) ;
}

void CDlgTeamPrompt::OnBtnHelp()
{
}
