#include "stdafx.h"
#include "myshell.h"
#include "DlgPwdCardActivate.h"
#include "MyShellDlg.h"

#include "Hero.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"
#include <stdlib.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgPwdCardActivate::CDlgPwdCardActivate(CWnd* pParent )
	: CMyDialog(CDlgPwdCardActivate::IDD, pParent)
{
	m_nDataE00 = 0 ;
}


void CDlgPwdCardActivate::DoDataExchange(CDataExchange* pDX)
{
	DDX_Control(pDX, 1259, m_BtnCancel);
	DDX_Control(pDX, 1612, m_BtnDelete);
	DDX_Control(pDX, 2299, m_StaText);
	DDX_Control(pDX, 2459, m_EditSerial);
	DDX_Control(pDX, 1114, m_BtnSubmit);
	DDX_Control(pDX, 1258, m_BtnLater);
}


BEGIN_MESSAGE_MAP(CDlgPwdCardActivate, CMyDialog)
	ON_BN_CLICKED(1114, OnBtnSubmit)
	ON_BN_CLICKED(1258, OnBtnLater)
	ON_BN_CLICKED(1612, OnBtnDelete)
	ON_BN_CLICKED(1259, OnBtnCancel)
END_MESSAGE_MAP()

BOOL CDlgPwdCardActivate::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	CRect rect ;
	this->GetDlgRect ( rect ) ;
	CMyDialog::AddKeyDlg ( this ) ;
	m_StaText.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_StaText.SetFontType ( 2 ) ;
	m_StaText.SetFontColor ( 0xC69608 ) ;
	m_StaText.SetFontSize ( 7, 0x0E ) ;
	m_StaText.SetLineHeight ( 0x16 ) ;
	m_StaText.SetWindowText ( GameDataSetQuery()->GetStr ( 143258 ) ) ;
	m_BtnSubmit.Init ( rect.left, rect.top, "code-refer", 0, 0, "NULL", 0 ) ;
	m_BtnSubmit.SetEffectType ( 2 ) ;
	m_BtnLater.Init ( rect.left, rect.top, "code-later", 0, 0, "NULL", 0 ) ;
	m_BtnLater.SetEffectType ( 2 ) ;
	m_BtnCancel.Init ( rect.left, rect.top, "PublicCancel", 0, 0, "NULL", 0 ) ;
	m_BtnCancel.SetEffectType ( 2 ) ;
	m_BtnDelete.Init ( rect.left, rect.top, "code-delete", 0, 0, "NULL", 0 ) ;
	m_BtnDelete.SetEffectType ( 2 ) ;
	m_EditSerial.Init ( rect.left, rect.top, 0, NULL, 0, 0xFFFFFF ) ;
	::SendMessage ( m_EditSerial.m_hWnd, EM_LIMITTEXT, PWDCARD_SERIAL_MAX, 0 ) ;
	m_EditSerial.SetEditBkID ( "PublicSashName" ) ;
	m_EditSerial.SetNumber ( true ) ;
	m_EditSerial.SetZeroFirst ( false ) ;
	m_strBg = "PublicInfoBG02" ;
	return TRUE ;
}

BOOL CDlgPwdCardActivate::Show()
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
		m_EditSerial.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnDelete.IsWindowEnabled () )
			m_BtnDelete.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnSubmit.IsWindowEnabled () )
			m_BtnSubmit.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnLater.IsWindowEnabled () )
			m_BtnLater.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnCancel.IsWindowEnabled () )
			m_BtnCancel.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

void CDlgPwdCardActivate::Reset( int nMode )
{
	m_nDataE00 = nMode ;
	m_EditSerial.SetWindowText ( NULL ) ;
	m_EditSerial.EnableWindow ( true ) ;
	if ( nMode == 0 )
	{
		m_StaText.SetWindowText ( GameDataSetQuery()->GetStr ( 143258 ) ) ;
		m_BtnLater.EnableWindow ( true ) ;
		m_BtnDelete.EnableWindow ( true ) ;
		m_BtnSubmit.EnableWindow ( true ) ;
		m_BtnCancel.EnableWindow ( false ) ;
	}
	else if ( nMode == 1 )
	{
		m_StaText.SetWindowText ( GameDataSetQuery()->GetStr ( 161564 ) ) ;
		m_BtnSubmit.EnableWindow ( true ) ;
		m_BtnCancel.EnableWindow ( true ) ;
		m_BtnLater.EnableWindow ( false ) ;
		m_BtnDelete.EnableWindow ( false ) ;
	}
}

void CDlgPwdCardActivate::OnBtnSubmit()
{
	CString str ;
	m_EditSerial.GetWindowText ( str ) ;
	if ( str.GetLength () != 0 )
	{
		m_EditSerial.EnableWindow ( false ) ;
		if ( m_nDataE00 == 0 )
			g_objHero.SendAction2645 ( ( long )_atoi64 ( str ) ) ;
		else if ( m_nDataE00 == 1 )
		{
			g_objHero.SendAction2646Two ( ( long )_atoi64 ( str ) ) ;
			this->EnableWindow ( false ) ;
		}
	}
}

void CDlgPwdCardActivate::OnBtnLater()
{
	::PostCmd ( 1197, 143509 ) ;
	this->EnableWindow ( false ) ;
}

void CDlgPwdCardActivate::OnBtnDelete()
{
	CDlgPwdCardActivate::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x17E, 0 ) ;
}

void CDlgPwdCardActivate::OnBtnCancel()
{
	this->EnableWindow ( false ) ;
}

void CDlgPwdCardActivate::AfterCreate()
{
	if ( g_pGameFont )
		m_EditSerial.SetFont ( g_pGameFont ) ;
}

BOOL CDlgPwdCardActivate::IsCaptureKey()
{
	if ( m_bShow && CWnd::GetFocus () == &m_EditSerial )
		return true ;
	return false ;
}
