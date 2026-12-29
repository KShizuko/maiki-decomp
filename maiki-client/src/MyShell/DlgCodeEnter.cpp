#include "stdafx.h"
#include "myshell.h"
#include "DlgCodeEnter.h"
#include "MyShellDlg.h"
#include "Hero.h"
#include "BaseFunc.h"

#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgCodeEnter::CDlgCodeEnter(CWnd* pParent )
	: CMyDialog(CDlgCodeEnter::IDD, pParent)
{
}


void CDlgCodeEnter::DoDataExchange(CDataExchange* pDX)
{
	DDX_Control(pDX, 2276, m_StaLetter3);
	DDX_Control(pDX, 2275, m_StaLetter2);
	DDX_Control(pDX, 2274, m_StaLetter1);
	DDX_Control(pDX, 2299, m_StaText);
	DDX_Control(pDX, 2462, m_EdtCode3);
	DDX_Control(pDX, 2461, m_EdtCode2);
	DDX_Control(pDX, 2463, m_EdtCode1);
	DDX_Control(pDX, 2460, m_BtnAfresh);
	DDX_Control(pDX, 1114, m_BtnRefer);
	DDX_Control(pDX, 1258, m_BtnLater);
}


BEGIN_MESSAGE_MAP(CDlgCodeEnter, CMyDialog)
	ON_BN_CLICKED(2460, OnBtnAfresh)
	ON_BN_CLICKED(1114, OnBtnRefer)
	ON_BN_CLICKED(1258, OnBtnLater)
END_MESSAGE_MAP()

LRESULT CDlgCodeEnter::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgCodeEnter::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);
	CMyDialog::AddKeyDlg ( this ) ;

	m_StaText.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_StaText.SetFontType ( 2 ) ;
	m_StaText.SetFontColor ( 0xC69608 ) ;
	m_StaText.SetFontSize ( 7, 14 ) ;
	m_StaText.SetLineHeight ( 22 ) ;

	m_EdtCode1.Init ( rect.left, rect.top, false, NULL, 0x000000, 0xffffff ) ;
	::SendMessage ( m_EdtCode1.m_hWnd, EM_LIMITTEXT, 2, 0 ) ;
	m_EdtCode1.SetNumber ( true, true ) ;
	m_EdtCode1.SetEditBkID ( "code-enter" ) ;
	m_EdtCode2.Init ( rect.left, rect.top, false, NULL, 0x000000, 0xffffff ) ;
	::SendMessage ( m_EdtCode2.m_hWnd, EM_LIMITTEXT, 2, 0 ) ;
	m_EdtCode2.SetNumber ( true, true ) ;
	m_EdtCode2.SetEditBkID ( "code-enter" ) ;
	m_EdtCode3.Init ( rect.left, rect.top, false, NULL, 0x000000, 0xffffff ) ;
	::SendMessage ( m_EdtCode3.m_hWnd, EM_LIMITTEXT, 2, 0 ) ;
	m_EdtCode3.SetNumber ( true, true ) ;
	m_EdtCode3.SetEditBkID ( "code-enter" ) ;

	m_StaLetter1.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaLetter2.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaLetter3.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;

	m_BtnRefer.Init ( rect.left, rect.top, "code-refer" ) ;
	m_BtnRefer.SetEffectType ( 2 ) ;
	m_BtnLater.Init ( rect.left, rect.top, "code-later" ) ;
	m_BtnLater.SetEffectType ( 2 ) ;
	m_BtnAfresh.Init ( rect.left, rect.top, "code-afresh" ) ;
	m_BtnAfresh.SetEffectType ( 2 ) ;

	m_strBg = "code-downface";
	return TRUE;
}

BOOL CDlgCodeEnter::Show()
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

	m_BtnRefer.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnAfresh.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnLater.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaText.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaLetter1.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaLetter2.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaLetter3.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_EdtCode1.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_EdtCode2.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_EdtCode3.Show ( m_Pnt.x, m_Pnt.y ) ;
	return true ;
}

void CDlgCodeEnter::SetLetters(const char* pszLetters)
{
	m_EdtCode1.SetWindowText ( NULL ) ;
	m_EdtCode2.SetWindowText ( NULL ) ;
	m_EdtCode3.SetWindowText ( NULL ) ;
	char szLetter[3][2] ;
	szLetter[0][1] = 0 ;
	szLetter[1][1] = 0 ;
	szLetter[2][1] = 0 ;
	szLetter[0][0] = pszLetters[0] ;
	szLetter[1][0] = pszLetters[1] ;
	szLetter[2][0] = pszLetters[2] ;
	m_StaLetter1.SetWindowText ( szLetter[0] ) ;
	m_StaLetter2.SetWindowText ( szLetter[1] ) ;
	m_StaLetter3.SetWindowText ( szLetter[2] ) ;
}

void CDlgCodeEnter::ResetCode()
{
	if ( !m_bCreated )
		return ;
	m_EdtCode1.SetWindowText ( NULL ) ;
	m_EdtCode2.SetWindowText ( NULL ) ;
	m_EdtCode3.SetWindowText ( NULL ) ;
	m_EdtCode1.EnableWindow ( true ) ;
	m_EdtCode2.EnableWindow ( true ) ;
	m_EdtCode3.EnableWindow ( true ) ;
	char* pszLetters = g_objHero.GetData62E4 () ;
	SetLetters ( pszLetters ) ;
	char szMsg[255] = {0} ;
	sprintf ( szMsg, GameDataSetQuery()->GetStr ( 143252 ), pszLetters ) ;
	m_StaText.SetWindowText ( szMsg ) ;
}

void CDlgCodeEnter::OnBtnAfresh()
{
	ResetCode () ;
}

void CDlgCodeEnter::OnBtnRefer()
{
	int nCode[4] = { 0 } ;
	CString strCode1 ;
	CString strCode2 ;
	CString strCode3 ;
	m_EdtCode1.GetWindowText ( strCode1 ) ;
	m_EdtCode2.GetWindowText ( strCode2 ) ;
	m_EdtCode3.GetWindowText ( strCode3 ) ;
	if ( strCode1.GetLength () == 0 || strCode2.GetLength () == 0 || strCode3.GetLength () == 0 )
		return ;
	nCode[0] = atoi ( strCode1 ) ;
	nCode[1] = atoi ( strCode2 ) ;
	nCode[2] = atoi ( strCode3 ) ;
	g_objHero.SendName51 ( nCode, m_dwType ) ;
	DisableEdits () ;
}

void CDlgCodeEnter::OnBtnLater()
{
	EnableWindow ( false ) ;
	if ( m_dwType == 0 )
		GetParent ()->PostMessage ( WM_MY_MESSAGE, 381, 1 ) ;
}

void CDlgCodeEnter::Open(DWORD dwType)
{
	EnableWindow ( true ) ;
	m_dwType = dwType ;
	ResetCode () ;
}

void CDlgCodeEnter::DisableEdits()
{
	m_EdtCode1.EnableWindow ( false ) ;
	m_EdtCode2.EnableWindow ( false ) ;
	m_EdtCode3.EnableWindow ( false ) ;
}

void CDlgCodeEnter::AfterCreate()
{
	if ( g_pGameFont )
	{
		m_EdtCode1.SetFont ( g_pGameFont ) ;
		m_EdtCode2.SetFont ( g_pGameFont ) ;
		m_EdtCode3.SetFont ( g_pGameFont ) ;
	}
}

BOOL CDlgCodeEnter::IsCaptureKey()
{
	if ( m_bShow && ( CWnd::GetFocus () == &m_EdtCode1 || CWnd::GetFocus () == &m_EdtCode2 || CWnd::GetFocus () == &m_EdtCode3 ) )
		return true ;
	return false ;
}
