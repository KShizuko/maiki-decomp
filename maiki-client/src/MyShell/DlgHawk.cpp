#include "stdafx.h"
#include "myshell.h"
#include "DlgHawk.h"

#include "Hero.h"
#include "FeatureHub.h"
#include "GameDataSetProvisional.h"

extern CFont*	g_pGameFont ;

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgHawk::CDlgHawk(CWnd* pParent )
	: CMyDialog(CDlgHawk::IDD, pParent)
{
}


void CDlgHawk::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1930, m_StaTitle);
	DDX_Control(pDX, 1326, m_BtnCancel);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1093, m_EdtData);
	DDX_Control(pDX, IDC_HAWK_BTN_CLOSES, m_BtnClose);
	DDX_Control(pDX, IDC_HAWK_BTN_AGREE, m_BtnAgree);
}

BEGIN_MESSAGE_MAP(CDlgHawk, CMyDialog)
	ON_BN_CLICKED(IDC_HAWK_BTN_CLOSES, OnHawkBtnCloses)
	ON_BN_CLICKED(IDC_HAWK_BTN_AGREE, OnHawkBtnAgree)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(1326, OnHawkBtnCancel)
END_MESSAGE_MAP()

LRESULT CDlgHawk::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_ENABLE:
		if ( wParam )
		{
			m_EdtData.SetFocus();
			if ( m_strText.GetLength () > 0 && &m_EdtData != NULL && m_EdtData.m_hWnd != NULL )
			{
				m_EdtData.SetWindowText ( m_strText ) ;
				::SendMessage ( m_EdtData.m_hWnd, EM_SETSEL, m_strText.GetLength (), m_strText.GetLength () ) ;
				::SendMessage ( m_EdtData.m_hWnd, EM_SCROLLCARET, 0, 0 ) ;
			}
		}
		break ;
	case WM_COMMAND:
		if ( wParam == 1 )
		{
			return true ;
		}
		else if ( wParam == 2 )
		{
			CDlgHawk::OnHawkBtnCloses();
			return true ;
		}
		break ;
	}

	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgHawk::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CDlgHawk::GetDlgRect ( rect ) ;
	CMyDialog::AddKeyDlg ( this ) ;

	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose" ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp" ) ;
	m_BtnAgree.Init ( rect.left, rect.top, "PublicConfirm" ) ;
	m_BtnCancel.Init ( rect.left, rect.top, "PublicCancel" ) ;

	m_StaTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 61064 ) ) ;

	m_EdtData.Init ( rect.left, rect.top, true, "BoothSetAdBG", 0x000000, 0xffffff ) ;
	m_EdtData.SetLimitText ( 110 ) ;

	m_strBg = "BankBG" ;

	return TRUE;
}

BOOL CDlgHawk::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
													  m_strBg.c_str (),
													  EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
		{
			ShowAni->Show ( 0,
							m_Pnt.x,
							m_Pnt.y ) ;
		}
		else
			return false ;

		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnAgree.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnCancel.Show ( m_Pnt.x, m_Pnt.y ) ;

		m_EdtData.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

void CDlgHawk::OnHawkBtnCloses()
{
	CMyDialog::EnableWindow(false) ;
}

void CDlgHawk::OnHawkBtnAgree()
{
	if ( m_EdtData.GetWindowTextLength () > 0 )
	{
		char strText[256]="" ;
		m_EdtData.GetWindowText ( strText, 255 ) ;
		FeatureHubQuery ()->MaskMutedWord ( strText ) ;
		m_strText = strText ;
		RepairString(strText);
		g_objHero.m_objBoothManager.SetCryOut ( strText ) ;
		CMyDialog::EnableWindow(false);
	}
}

void CDlgHawk::OnBtnHelp()
{
}

void CDlgHawk::OnHawkBtnCancel()
{
	CDlgHawk::OnHawkBtnCloses () ;
}

void CDlgHawk::AfterCreate()
{
	if ( g_pGameFont )
		m_EdtData.SetFont ( g_pGameFont ) ;
}

BOOL CDlgHawk::IsCaptureKey()
{
	if ( m_bShow && CWnd::GetFocus () == &m_EdtData )
		return true ;
	return false ;
}
