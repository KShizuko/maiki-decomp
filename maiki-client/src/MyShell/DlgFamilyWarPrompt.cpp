#include "stdafx.h"
#include "myshell.h"
#include "DlgFamilyWarPrompt.h"

#include "Hero.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgFamilyWarPrompt::CDlgFamilyWarPrompt(CWnd* pParent )
	: CMyDialog(CDlgFamilyWarPrompt::IDD, pParent)
{
}


void CDlgFamilyWarPrompt::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2299, m_StaText);
	DDX_Control(pDX, 1143, m_BtnConfirm);
	DDX_Control(pDX, 1102, m_BtnCancel);
}


BEGIN_MESSAGE_MAP(CDlgFamilyWarPrompt, CMyDialog)
	ON_BN_CLICKED(1102, OnBtnCancel)
	ON_BN_CLICKED(1143, OnBtnConfirm)
END_MESSAGE_MAP()

void CDlgFamilyWarPrompt::OnBtnCancel()
{
	EnableWindow ( false ) ;
}

void CDlgFamilyWarPrompt::OnBtnConfirm()
{
	g_objHero.Send2051Action24 () ;
	EnableWindow ( false ) ;
}

BOOL CDlgFamilyWarPrompt::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	CRect rect ;
	this->GetDlgRect ( rect ) ;
	m_StaText.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_StaText.SetFontColor ( 0xC69608 ) ;
	m_StaText.SetFontName ( 0 ) ;
	m_StaText.SetFontSize ( 8, 16 ) ;
	m_BtnConfirm.Init ( rect.left, rect.top, "PublicConfirm", 0, 0, "NULL", 0 ) ;
	m_BtnConfirm.SetEffectType ( 2 ) ;
	m_BtnCancel.Init ( rect.left, rect.top, "PublicCancel", 0, 0, "NULL", 0 ) ;
	m_BtnCancel.SetEffectType ( 2 ) ;
	m_strBg = "PublicInfoBG02" ;
	return TRUE ;
}

void CDlgFamilyWarPrompt::Popup()
{
	HeroInfo1510* pInfo = g_objHero.GetInfo1510 () ;
	if ( pInfo == NULL )
		return ;
	EnableWindow ( true ) ;
	if ( pInfo->dwData38 > 0 )
		m_StaText.SetWindowText ( GameDataSetQuery()->GetStr ( 127291 ) ) ;
	else
		m_StaText.SetWindowText ( GameDataSetQuery()->GetStr ( 127290 ) ) ;
}

BOOL CDlgFamilyWarPrompt::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return false ;
	IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
		m_strBg.c_str (),
		EXIGENCE_IMMEDIATE );
	if ( pShowAni == NULL )
		return false ;
	pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
	m_StaText.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnConfirm.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnCancel.Show ( m_Pnt.x, m_Pnt.y ) ;
	return true ;
}
