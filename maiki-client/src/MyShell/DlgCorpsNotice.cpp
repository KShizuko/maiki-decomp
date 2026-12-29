#include "stdafx.h"
#include "myshell.h"
#include "DlgCorpsNotice.h"

#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const DWORD	CORPSNOTICE_COLOR_TIP	= 0xFFFF00 ;

CDlgCorpsNotice::CDlgCorpsNotice(CWnd* pParent )
	: CMyDialog(CDlgCorpsNotice::IDD, pParent)
{
	m_dwData = 0 ;
	m_strText = "" ;
	m_nKind = 0 ;
}


void CDlgCorpsNotice::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2302, m_StaTip);
	DDX_Control(pDX, 2234, m_BtnConfirm);
	DDX_Control(pDX, 1180, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgCorpsNotice, CMyDialog)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(2234, OnBtnConfirm)
END_MESSAGE_MAP()

BOOL CDlgCorpsNotice::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return true ;
	IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
		m_strBg.c_str (),
		EXIGENCE_IMMEDIATE );
	if ( pShowAni == NULL )
		return false ;
	pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;

	m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnConfirm.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTip.Show ( m_Pnt.x, m_Pnt.y ) ;
	return true ;
}

BOOL CDlgCorpsNotice::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_BtnClose.Init ( rect.left, rect.top, "PublicCancel", 0, 0, "NULL", 0 ) ;
	m_BtnConfirm.Init ( rect.left, rect.top, "PublicConfirm", 0, 0, "NULL", 0 ) ;
	m_StaTip.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_StaTip.SetFontSize ( 8, 16 ) ;
	m_StaTip.SetFontColor ( CORPSNOTICE_COLOR_TIP ) ;
	m_strBg = "PublicQuitBG" ;

	return TRUE;
}

void CDlgCorpsNotice::SetNotice(int nKind, std::string strText, DWORD dwData)
{
	m_StaTip.SetWindowText ( "" ) ;
	m_nKind = nKind ;
	m_strText = strText ;
	m_dwData = dwData ;
	if ( nKind == 1 )
		m_StaTip.SetWindowText ( strText.c_str () ) ;
}

void CDlgCorpsNotice::OnBtnClose()
{
	this->EnableWindow ( false ) ;
}

void CDlgCorpsNotice::OnBtnConfirm()
{
	if ( m_nKind == 1 )
		::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 578, 0 ) ;
	this->EnableWindow ( false ) ;
}
