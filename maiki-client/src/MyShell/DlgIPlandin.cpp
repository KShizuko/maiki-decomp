#include "stdafx.h"
#include "myshell.h"
#include "DlgIPlandin.h"

#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgIPlandin::CDlgIPlandin(CWnd* pParent )
	: CMyDialog(CDlgIPlandin::IDD, pParent)
{
}


void CDlgIPlandin::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 3233, m_StaText);
	DDX_Control(pDX, 3232, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgIPlandin, CMyDialog)
	ON_BN_CLICKED(3232, OnBtnClose)
END_MESSAGE_MAP()

BOOL CDlgIPlandin::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_BtnClose.Init(rect.left, rect.top, "PublicBtnClose");
	m_StaText.Init(rect.left, rect.top, 2);
	m_StaText.SetFontName(1);
	m_StaText.SetFontType(0);
	m_StaText.SetWindowText("");
	m_StaText.SetFontColor(strtol(GameDataSetQuery()->GetStr(127622), NULL, 16));

	m_strBg = "IPlandinBG";
	return TRUE;
}

BOOL CDlgIPlandin::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_IMMEDIATE );
		if ( pShowAni != NULL )
			pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;

		m_StaText.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

void CDlgIPlandin::SetText( const char* pszText )
{
	if ( pszText )
		m_StaText.SetWindowText ( pszText ) ;
}

void CDlgIPlandin::OnBtnClose()
{
	this->EnableWindow(false);
}
