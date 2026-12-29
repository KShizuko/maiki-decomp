#include "stdafx.h"
#include "myshell.h"
#include "DlgReturnClaim.h"

#include "GameMsg.h"
#include "BaseFunc.h"
#include "FeatureHub.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CFont*	g_pGameFont ;

CDlgReturnClaim::CDlgReturnClaim(CWnd* pParent )
	: CMyDialog(CDlgReturnClaim::IDD, pParent)
{
	m_nAmount = 0 ;
	m_dwCloseDelay = 0 ;
	m_dwOpenTime = 0 ;
	m_nChange = 0 ;
	m_nType = 0 ;
}


void CDlgReturnClaim::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1536, m_BtnType);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 3232, m_StaType);
	DDX_Control(pDX, 1096, m_EdtTarget);
	DDX_Control(pDX, 1094, m_EdtAmount);
	DDX_Control(pDX, 1095, m_EdtFrom);
	DDX_Control(pDX, 1093, m_EdtCase);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 2234, m_BtnSubmit);
	DDX_Control(pDX, 2237, m_BtnClose);
	DDX_Control(pDX, 1180, m_BtnCloseX);
}


BEGIN_MESSAGE_MAP(CDlgReturnClaim, CMyDialog)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(2237, OnBtnClose)
	ON_BN_CLICKED(2234, OnBtnSubmit)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_EN_CHANGE(1094, OnChangeEdtAmount)
	ON_BN_CLICKED(1536, OnBtnType)
END_MESSAGE_MAP()

BOOL CDlgReturnClaim::Show()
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
		m_StaType.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_EdtTarget.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_EdtAmount.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_EdtFrom.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_EdtCase.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnCloseX.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnSubmit.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnType.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_DlgType.IsWindowEnabled () )
			m_DlgType.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

BOOL CDlgReturnClaim::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	CRect rect ;
	this->GetDlgRect ( rect ) ;
	CMyDialog::AddKeyDlg ( this ) ;
	m_StaTitle.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaType.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_EdtTarget.Init ( rect.left, rect.top, 0, NULL, 0, 0xFFFFFF ) ;
	::SendMessage ( m_EdtTarget.m_hWnd, EM_LIMITTEXT, 12, 0 ) ;
	m_EdtAmount.Init ( rect.left, rect.top, 0, NULL, 0, 0xFFFFFF ) ;
	::SendMessage ( m_EdtAmount.m_hWnd, EM_LIMITTEXT, 12, 0 ) ;
	m_EdtFrom.Init ( rect.left, rect.top, 0, NULL, 0, 0xFFFFFF ) ;
	::SendMessage ( m_EdtFrom.m_hWnd, EM_LIMITTEXT, 12, 0 ) ;
	m_EdtCase.Init ( rect.left, rect.top, 0, NULL, 0, 0xFFFFFF ) ;
	::SendMessage ( m_EdtCase.m_hWnd, EM_LIMITTEXT, 12, 0 ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp", 0, 0, "NULL", 0 ) ;
	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose", 0, 0, "NULL", 0 ) ;
	m_BtnCloseX.Init ( rect.left, rect.top, "PublicClose", 0, 0, "NULL", 0 ) ;
	m_BtnSubmit.Init ( rect.left, rect.top, "code-refer", 0, 0, "NULL", 0 ) ;
	m_BtnType.Init ( rect.left, rect.top, "PublicBtnPageD", 0, 0, "NULL", 0 ) ;
	m_DlgType.Register ( 490, this, 2, 0 ) ;
	m_DlgType.ShowWindow ( 5 ) ;
	m_DlgType.EnableWindow ( 0 ) ;
	m_DlgType.m_LstMsg.SetParentCob ( this ) ;
	m_DlgType.SetMode ( 5 ) ;
	m_dwCloseDelay = 900000 ;
	m_strBg = "equip_tishikuang" ;
	return TRUE;
}

LRESULT CDlgReturnClaim::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam )
			m_EdtCase.SetFocus () ;
	}
	else if ( message == 0x150 )
	{
		int nSel = ::SendMessage ( m_DlgType.m_LstMsg.m_hWnd, LB_GETCURSEL, 0, 0 ) ;
		if ( nSel >= 0 && nSel < 4 )
		{
			int nStr[4] = { 161291, 161292, 161293, 161294 } ;
			m_nType = nSel + 1 ;
			m_StaType.SetWindowText ( GameDataSetQuery()->GetStr ( nStr[nSel] ) ) ;
			m_DlgType.EnableWindow ( 0 ) ;
			m_EdtAmount.SetWindowText ( NULL ) ;
		}
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

void CDlgReturnClaim::BeginClaim()
{
	if ( m_bCreated )
	{
		this->ClearClaim () ;
		m_dwOpenTime = ::TimeGet () ;
	}
}

void CDlgReturnClaim::ClearClaim()
{
	m_nChange = 0 ;
	m_nAmount = 0 ;
	m_nType = 0 ;
	m_EdtCase.SetWindowText ( "" ) ;
	m_EdtAmount.SetWindowText ( "" ) ;
	m_EdtFrom.SetWindowText ( "" ) ;
	m_EdtTarget.SetWindowText ( "" ) ;
	m_StaType.SetWindowText ( "" ) ;
	m_DlgType.EnableWindow ( 0 ) ;
	m_StaType.SetWindowText ( GameDataSetQuery()->GetStr ( 161295 ) ) ;
}

void CDlgReturnClaim::OnBtnClose()
{
	if ( ::TimeGet () - m_dwOpenTime > m_dwCloseDelay )
		EnableWindow ( false ) ;
	else
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161310 ), 0x7D5, 0xFF0000, 0, false, false ) ;
}

void CDlgReturnClaim::OnBtnSubmit()
{
	if ( m_nType == 0 )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161296 ), 0x7D5, 0xFF0000, 0, false, false ) ;
		return ;
	}
	char szText[256] = "" ;
	m_EdtCase.GetWindowText ( szText, 256 ) ;
	if ( strlen ( szText ) == 0 )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161297 ), 0x7D5, 0xFF0000, 0, false, false ) ;
		return ;
	}
	DWORD dwCase = strtoul ( szText, NULL, 10 ) ;
	m_EdtAmount.GetWindowText ( szText, 256 ) ;
	if ( strlen ( szText ) == 0 )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161298 ), 0x7D5, 0xFF0000, 0, false, false ) ;
		return ;
	}
	int nAmount ;
	if ( m_nType == 4 || m_nType == 3 )
		nAmount = m_nAmount ;
	else
		nAmount = atol ( szText ) ;
	m_EdtFrom.GetWindowText ( szText, 256 ) ;
	if ( strlen ( szText ) == 0 )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161299 ), 0x7D5, 0xFF0000, 0, false, false ) ;
		return ;
	}
	int nFrom = atol ( szText ) ;
	m_EdtTarget.GetWindowText ( szText, 256 ) ;
	if ( strlen ( szText ) == 0 )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161300 ), 0x7D5, 0xFF0000, 0, false, false ) ;
		return ;
	}
	int nTarget = atol ( szText ) ;
	FeatureHubQuery ()->SendDataArrayE1 ( dwCase, m_nType, nAmount, nFrom, nTarget ) ;
}

void CDlgReturnClaim::OnBtnHelp()
{
}

void CDlgReturnClaim::OnChangeEdtAmount()
{
	if ( m_nType != 3 && m_nType != 4 )
		return ;
	char szText[12] = "" ;
	CMyEdit* pEdit = &m_EdtAmount ;
	pEdit->GetWindowText ( szText, 12 ) ;
	if ( strcmp ( szText, "0" ) == 0 )
	{
		pEdit->SetWindowText ( NULL ) ;
		return ;
	}
	m_nChange++ ;
	if ( m_nChange % 2 == 0 )
		return ;
	if ( pEdit->GetWindowTextLength () < 3 )
	{
		m_nChange = 0 ;
		m_nAmount = atol ( szText ) ;
		return ;
	}
	char* pComma = strchr ( szText, ',' ) ;
	if ( pComma != NULL )
	{
		char szPart[12] ;
		int nLen = pComma - szText ;
		strncpy ( szPart, szText, nLen ) ;
		szPart[nLen] = 0 ;
		strcat ( szPart, pComma + 1 ) ;
		char* pText ;
		char* pComma2 = strchr ( szPart, ',' ) ;
		if ( pComma2 != NULL )
		{
			nLen = pComma2 - szPart ;
			strncpy ( szText, szPart, nLen ) ;
			szText[nLen] = 0 ;
			strcat ( szText, pComma2 + 1 ) ;
			pText = szText ;
		}
		else
			pText = szPart ;
		char szNum[12] ;
		strcpy ( szNum, pText ) ;
		if ( szNum != NULL )
		{
			m_nAmount = atol ( szNum ) ;
			CString str ( szNum ) ;
			int n = strlen ( szNum ) ;
			if ( n > 3 && n < 7 )
				str.Insert ( n - 3, ',' ) ;
			else if ( n >= 7 )
			{
				if ( n >= 10 )
					str.Delete ( 9, n - 9 ) ;
				m_nAmount = atol ( str ) ;
				n = str.GetLength () ;
				str.Insert ( n - 6, ',' ) ;
				str.Insert ( n - 2, ',' ) ;
			}
			pEdit->SetWindowText ( str ) ;
			::SendMessage ( pEdit->m_hWnd, EM_SETSEL, 12, 12 ) ;
			::SendMessage ( pEdit->m_hWnd, EM_SCROLLCARET, 0, 0 ) ;
		}
	}
	else
	{
		m_nAmount = atol ( szText ) ;
		CString str ( szText ) ;
		int n = strlen ( szText ) ;
		if ( n > 3 && n < 7 )
			str.Insert ( n - 3, ',' ) ;
		else if ( n >= 7 )
		{
			if ( n >= 10 )
				str.Delete ( 9, n - 9 ) ;
			m_nAmount = atol ( str ) ;
			n = str.GetLength () ;
			str.Insert ( n - 6, ',' ) ;
			str.Insert ( n - 2, ',' ) ;
		}
		pEdit->SetWindowText ( str ) ;
		::SendMessage ( pEdit->m_hWnd, EM_SETSEL, 12, 12 ) ;
		::SendMessage ( pEdit->m_hWnd, EM_SCROLLCARET, 0, 0 ) ;
	}
}

void CDlgReturnClaim::AfterCreate()
{
	if ( g_pGameFont )
	{
		m_EdtCase.SetFont ( g_pGameFont ) ;
		m_EdtAmount.SetFont ( g_pGameFont ) ;
		m_EdtFrom.SetFont ( g_pGameFont ) ;
		m_EdtTarget.SetFont ( g_pGameFont ) ;
	}
}

BOOL CDlgReturnClaim::IsCaptureKey()
{
	if ( m_bShow && ( CWnd::GetFocus () == &m_EdtCase || CWnd::GetFocus () == &m_EdtAmount
		|| CWnd::GetFocus () == &m_EdtFrom || CWnd::GetFocus () == &m_EdtTarget ) )
		return true ;
	return false ;
}

void CDlgReturnClaim::OnBtnType()
{
	if ( !m_DlgType.m_bShow )
	{
		m_DlgType.EnableWindow ( 1 ) ;
		CRect rcPopup ;
		m_DlgType.GetDlgRect ( rcPopup ) ;
		CRect rect ;
		::GetWindowRect ( m_StaType.m_hWnd, rect ) ;
		this->ScreenToClient ( rect ) ;
		m_DlgType.MoveWindow ( rect.left, rect.bottom, rcPopup.right - rcPopup.left, rcPopup.bottom - rcPopup.top, 0 ) ;
		if ( m_nType < 0 )
			m_nType = 0 ;
		else if ( m_nType > 4 )
			m_nType = 4 ;
		::SendMessage ( m_DlgType.m_LstMsg.m_hWnd, LB_SETCURSEL, m_nType - 1, 0 ) ;
	}
	else
	{
		m_DlgType.EnableWindow ( 0 ) ;
	}
}
