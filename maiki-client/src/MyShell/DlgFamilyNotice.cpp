#include "stdafx.h"
#include "myshell.h"
#include "DlgFamilyNotice.h"
#include "MyShellDlg.h"

#include "Hero.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgFamilyNotice::CDlgFamilyNotice(CWnd* pParent )
	: CMyDialog(CDlgFamilyNotice::IDD, pParent)
{
}


void CDlgFamilyNotice::DoDataExchange(CDataExchange* pDX)
{
	DDX_Control(pDX, 1332, m_StaTitle);
	DDX_Control(pDX, 1703, m_StaNotice);
	DDX_Control(pDX, 1093, m_EdtNotice);
	DDX_Control(pDX, 1289, m_ImgBg);
	DDX_Control(pDX, 1477, m_BtnSend);
	DDX_Control(pDX, 1478, m_BtnCancel);
	DDX_Control(pDX, 1480, m_BtnClose);
	DDX_Control(pDX, 1479, m_BtnHelp);
}


BEGIN_MESSAGE_MAP(CDlgFamilyNotice, CMyDialog)
	ON_BN_CLICKED(1477, OnBtnSend)
	ON_BN_CLICKED(1478, OnBtnCancel)
	ON_BN_CLICKED(1480, OnBtnClose)
	ON_BN_CLICKED(1479, OnBtnHelp)
	ON_EN_MAXTEXT(1093, OnEditMaxText)
END_MESSAGE_MAP()

void CDlgFamilyNotice::OnBtnSend()
{
	switch ( m_nMode )
	{
	case 1:
		this->SetMode ( 2 ) ;
		break ;
	case 2:
		{
			char szText[508] = "" ;
			m_EdtNotice.GetWindowText ( szText, 508 ) ;
			g_objHero.SendTalk2130 ( szText ) ;
			this->OnBtnClose () ;
		}
		break ;
	}
}

LRESULT CDlgFamilyNotice::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_COMMAND )
	{
		if ( wParam == 1 )
			return 1 ;
		if ( wParam == 2 )
		{
			if ( m_nMode == 0 || m_nMode == 1 )
				this->OnBtnClose () ;
			return 1 ;
		}
	}
	return CMyDialog::WindowProc ( message, wParam, lParam ) ;
}

BOOL CDlgFamilyNotice::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);
	CMyDialog::AddKeyDlg ( this ) ;
	m_BtnSend.Init ( rect.left, rect.top, "MessageSend", 0, 0, "NULL", 0 ) ;
	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose", 0, 0, "NULL", 0 ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp", 0, 0, "NULL", 0 ) ;
	m_BtnCancel.Init ( rect.left, rect.top, "PublicCancel", 0, 0, "NULL", 0 ) ;
	m_StaTitle.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 129101 ) ) ;
	m_StaNotice.Init ( rect.left, rect.top, 2, NULL, "MessageBG", 0 ) ;
	m_StaNotice.SetIconSize ( 19, 19 ) ;
	m_StaNotice.SetBkOffset ( 11, 15 ) ;
	m_StaNotice.SetWindowText ( "" ) ;
	m_EdtNotice.Init ( rect.left, rect.top, 1, NULL, 0, 0xFFFFFF ) ;
	::SendMessage ( m_EdtNotice.m_hWnd, EM_LIMITTEXT, 254, 0 ) ;
	m_EdtNotice.SetOffset ( CPoint ( 2, 3 ) ) ;
	m_ImgBg.Init ( rect.left, rect.top, "MessageBG", 2, -1, "NULL" ) ;
	m_strBg = "PublicBG03" ;
	return TRUE;
}

BOOL CDlgFamilyNotice::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return TRUE ;
	IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, m_strBg.c_str (), EXIGENCE_IMMEDIATE ) ;
	if ( !pShowAni )
		return FALSE ;
	pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y, 0, 0 ) ;
	m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_nMode >= 0 )
	{
		if ( m_nMode <= 1 )
		{
			m_StaNotice.Show ( m_Pnt.x, m_Pnt.y ) ;
			if ( m_nMode == 1 )
				m_BtnSend.Show ( m_Pnt.x, m_Pnt.y ) ;
		}
		else if ( m_nMode == 2 )
		{
			m_ImgBg.Show ( m_Pnt.x, m_Pnt.y ) ;
			if ( m_bEdited && m_EdtNotice.GetWindowTextLength () >= 253 )
			{
				m_bEdited = false ;
				char szText[508] = "" ;
				m_EdtNotice.GetWindowText ( szText, 508 ) ;
				if ( !CMyBitmap::IsDBCSLeadByte ( szText, 253 ) )
				{
					szText[253] = '\0' ;
					m_EdtNotice.SetWindowText ( szText ) ;
					int nEnd = m_EdtNotice.GetWindowTextLength () ;
					::SendMessage ( m_EdtNotice.m_hWnd, EM_SETSEL, m_EdtNotice.GetWindowTextLength (), nEnd ) ;
					::SendMessage ( m_EdtNotice.m_hWnd, EM_SCROLLCARET, 0, 0 ) ;
				}
			}
			m_EdtNotice.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_BtnSend.Show ( m_Pnt.x, m_Pnt.y ) ;
		}
	}
	m_BtnCancel.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
	return TRUE ;
}

void CDlgFamilyNotice::SetMode(int nMode)
{
	m_nMode = nMode ;
	if ( !m_bCreated )
		return ;
	if ( nMode < 0 )
		return ;
	if ( nMode <= 1 )
	{
		m_StaNotice.SetWindowText ( g_objHero.GetData1560 () ) ;
		m_BtnSend.ChangeImage ( "SynAdBtn" ) ;
		m_BtnCancel.ChangeImage ( "PublicClose" ) ;
	}
	else if ( nMode == 2 )
	{
		m_EdtNotice.SetWindowText ( g_objHero.GetData1560 () ) ;
		m_BtnSend.ChangeImage ( "MessageSend" ) ;
		m_BtnCancel.ChangeImage ( "PublicCancel" ) ;
		m_EdtNotice.SetFocus () ;
		::SendMessage ( m_EdtNotice.m_hWnd, EM_SETSEL, 0, m_EdtNotice.GetWindowTextLength () ) ;
		::SendMessage ( m_EdtNotice.m_hWnd, EM_SCROLLCARET, 0, 0 ) ;
	}
}

void CDlgFamilyNotice::OnEditMaxText()
{
	char szText[508] = "" ;
	m_EdtNotice.GetWindowText ( szText, 508 ) ;
	if ( CMyBitmap::IsDBCSLeadByte ( szText, 253 ) )
		return ;
	szText[253] = '\0' ;
	m_bEdited = true ;
	m_EdtNotice.SetWindowText ( szText ) ;
	int nEnd = m_EdtNotice.GetWindowTextLength () ;
	::SendMessage ( m_EdtNotice.m_hWnd, EM_SETSEL, m_EdtNotice.GetWindowTextLength (), nEnd ) ;
	::SendMessage ( m_EdtNotice.m_hWnd, EM_SCROLLCARET, 0, 0 ) ;
}

void CDlgFamilyNotice::AfterCreate()
{
	if ( g_pGameFont )
		m_EdtNotice.SetFont ( g_pGameFont ) ;
}

BOOL CDlgFamilyNotice::IsCaptureKey()
{
	if ( m_bShow && CWnd::GetFocus () == &m_EdtNotice )
		return true ;
	return false ;
}

void CDlgFamilyNotice::OnBtnCancel()
{
	this->OnBtnClose () ;
}

void CDlgFamilyNotice::OnBtnClose()
{
	this->EnableWindow(false);
}

void CDlgFamilyNotice::OnBtnHelp()
{
}
