#include "stdafx.h"
#include "myshell.h"
#include "DlgStarOffer.h"

#include "Hero.h"
#include "FeatureHub.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgStarOffer::CDlgStarOffer(CWnd* pParent )
	: CMyDialog(CDlgStarOffer::IDD, pParent)
{
	CMyDialog::AddTopDlg ( this ) ;
}


void CDlgStarOffer::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 3232, m_StaTitle);
	DDX_Control(pDX, 3233, m_StaText);
	DDX_Control(pDX, 3234, m_BtnOffer);
	DDX_Control(pDX, 3235, m_BtnRefuse);
}


BEGIN_MESSAGE_MAP(CDlgStarOffer, CMyDialog)
	ON_BN_CLICKED(3234, OnBtnOffer)
	ON_BN_CLICKED(3235, OnBtnRefuse)
END_MESSAGE_MAP()

BOOL CDlgStarOffer::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_StaTitle.Init ( rect.left, rect.top, 1 ) ;
	m_StaTitle.SetPictureID ( "con-offer" ) ;
	m_StaText.Init ( rect.left, rect.top, 2 ) ;
	m_StaText.SetFontName ( 1 ) ;
	m_StaText.SetFontSize ( 7, 14 ) ;
	m_StaText.SetWindowText ( "" ) ;
	m_BtnOffer.Init ( rect.left, rect.top, "con-offerbtn" ) ;
	m_BtnRefuse.Init ( rect.left, rect.top, "con-unofferbtn" ) ;

	m_strBg = "con-dialog";
	return TRUE;
}

BOOL CDlgStarOffer::Show()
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
		m_StaText.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnOffer.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnRefuse.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

void CDlgStarOffer::OnBtnOffer()
{
	if ( g_objHero.GetEmoney () < 80 )
	{
		::PostCmd ( CMD_NORMAL + 197, 127540 ) ;
		this->EnableWindow ( false ) ;
		return ;
	}
	FeatureHubQuery ()->SendMsg1035Act5 () ;
	this->EnableWindow ( false ) ;
}

void CDlgStarOffer::OnBtnRefuse()
{
	this->EnableWindow(false);
}

void CDlgStarOffer::SetProgress( int nProgress )
{
	if ( g_objHero.GetEmoney () < 80 )
		m_StaText.SetFontColor ( strtol ( GameDataSetQuery()->GetStr ( 127549 ), NULL, 16 ) ) ;
	else
		m_StaText.SetFontColor ( 0xFFFFFF ) ;
	char szText[256] = "" ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( 127539 ), nProgress ) ;
	m_StaText.SetWindowText ( szText ) ;
}
