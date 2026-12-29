#include "stdafx.h"
#include "myshell.h"
#include "DlgCodeSubmit.h"

#include "FeatureHub.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CFont*	g_pGameFont ;

CDlgCodeSubmit::CDlgCodeSubmit(CWnd* pParent )
	: CMyDialog(CDlgCodeSubmit::IDD, pParent)
{
}


void CDlgCodeSubmit::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1093, m_EdtCode);
	DDX_Control(pDX, 2234, m_BtnSubmit);
}


BEGIN_MESSAGE_MAP(CDlgCodeSubmit, CMyDialog)
	ON_BN_CLICKED(2234, OnBtnSubmit)
END_MESSAGE_MAP()

BOOL CDlgCodeSubmit::Show()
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
		m_EdtCode.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnSubmit.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

LRESULT CDlgCodeSubmit::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam )
			m_EdtCode.SetFocus () ;
		else
			m_EdtCode.SetWindowText ( "" ) ;
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgCodeSubmit::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	CRect rect ;
	this->GetDlgRect ( rect ) ;
	CMyDialog::AddKeyDlg ( this ) ;
	m_EdtCode.Init ( rect.left, rect.top, 0, NULL, 0, 0xFFFFFF ) ;
	::SendMessage ( m_EdtCode.m_hWnd, EM_LIMITTEXT, 15, 0 ) ;
	m_BtnSubmit.Init ( rect.left, rect.top, "code-refer", 0, 0, "NULL", 0 ) ;
	m_strBg = "equip_tijiao" ;
	return TRUE;
}

void CDlgCodeSubmit::AfterCreate()
{
	if ( g_pGameFont )
		m_EdtCode.SetFont ( g_pGameFont ) ;
}

BOOL CDlgCodeSubmit::IsCaptureKey()
{
	if ( m_bShow && CWnd::GetFocus () == &m_EdtCode )
		return true ;
	return false ;
}

void CDlgCodeSubmit::OnBtnSubmit()
{
	char szText[256] = "" ;
	m_EdtCode.GetWindowText ( szText, 256 ) ;
	if ( strlen ( szText ) != 0 )
	{
		FeatureHubQuery ()->SendNameDC ( szText ) ;
		EnableWindow ( false ) ;
	}
}
