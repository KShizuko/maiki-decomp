#include "stdafx.h"
#include "myshell.h"
#include "DlgJanissary.h"

#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgJanissary::CDlgJanissary(CWnd* pParent )
	: CMyDialog(CDlgJanissary::IDD, pParent)
{
}


void CDlgJanissary::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2302, m_StaText);
	DDX_Control(pDX, 1180, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgJanissary, CMyDialog)
	ON_BN_CLICKED(1180, OnBtnClose)
END_MESSAGE_MAP()

BOOL CDlgJanissary::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_StaText.Init(rect.left, rect.top, 2);
	m_StaText.SetFontSize(7, 14);
	m_BtnClose.Init(rect.left, rect.top, "closebtn");

	m_strBg = "janissaryBG";
	return TRUE;
}

BOOL CDlgJanissary::Show()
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

		m_StaText.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

void CDlgJanissary::SetText( int nIndex )
{
	m_StaText.SetWindowText ( NULL ) ;
	int nStr = nIndex + JANISSARY_STR_FIRST ;
	if ( nStr < JANISSARY_STR_FIRST || nStr > JANISSARY_STR_LAST )
		return ;
	char szText[512] = { 0 } ;
	strncpy ( szText, GameDataSetQuery()->GetStr ( nStr ), 511 ) ;
	szText[511] = 0 ;
	CMyShellApp::StringChange ( szText, 0 ) ;
	m_StaText.SetWindowText ( szText ) ;
}

void CDlgJanissary::OnBtnClose()
{
	this->EnableWindow(false);
}
