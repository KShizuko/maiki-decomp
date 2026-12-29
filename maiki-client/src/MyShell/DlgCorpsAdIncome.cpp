#include "stdafx.h"
#include "myshell.h"
#include "DlgCorpsAdIncome.h"

#include "Hero.h"
#include "FeatureHub.h"
#include "GameMsg.h"
#include "GameDataSetProvisional.h"
#include <stdio.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgCorpsAdIncome::CDlgCorpsAdIncome(CWnd* pParent )
	: CMyDialog(CDlgCorpsAdIncome::IDD, pParent)
{
}


void CDlgCorpsAdIncome::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 3247, m_StaInfo);
	DDX_Control(pDX, 3248, m_BtnDistill);
	DDX_Control(pDX, 1180, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgCorpsAdIncome, CMyDialog)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(3248, OnBtnDistill)
END_MESSAGE_MAP()

BOOL CDlgCorpsAdIncome::Show()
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
		m_BtnDistill.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaInfo.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

BOOL CDlgCorpsAdIncome::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	this->GetDlgRect ( rect ) ;
	m_BtnClose.Init ( rect.left, rect.top, "New_pet_but_gb" ) ;
	m_BtnDistill.Init ( rect.left, rect.top, "Corps_ad_distill" ) ;
	m_StaInfo.Init ( rect.left, rect.top, 2 ) ;
	m_StaInfo.SetFontSize ( 7, 14 ) ;
	m_StaInfo.SetFontName ( 1 ) ;
	m_StaInfo.SetFontColor ( 0xC69608 ) ;

	m_strBg = "Corps_ad_incomeBG" ;
	return TRUE;
}

void CDlgCorpsAdIncome::SetInfo()
{
	if ( !m_bCreated )
		return ;
	m_StaInfo.SetWindowText ( NULL ) ;
	DWORD dwIncome = FeatureHubQuery ()->GetData3D0 () ;
	char szText[256] = "" ;
	CMyShellApp::StringChange ( szText, 0 ) ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( 161584 ), g_objHero.GetSyndicate (), dwIncome ) ;
	m_StaInfo.SetWindowText ( szText ) ;
}

void CDlgCorpsAdIncome::OnBtnClose()
{
	EnableWindow ( false ) ;
}

void CDlgCorpsAdIncome::OnBtnDistill()
{
	if ( FeatureHubQuery ()->GetData3D0 () > 0 )
		FeatureHubQuery ()->SendTakeIncome () ;
	else
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161601 ), _TXTATR_SYSTEM, 0xFF0000, 0, 0, 0 ) ;
	EnableWindow ( false ) ;
}
