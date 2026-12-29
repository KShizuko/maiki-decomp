#include "stdafx.h"
#include "myshell.h"
#include "DlgCastleEnter.h"

#include "CastleManager.h"
#include "GameDataSetProvisional.h"
#include <stdio.h>
#include <string.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgCastleEnter::CDlgCastleEnter(CWnd* pParent )
	: CMyDialog(CDlgCastleEnter::IDD, pParent)
{
	m_nKind = 0 ;
}


void CDlgCastleEnter::DoDataExchange(CDataExchange* pDX)
{
	DDX_Control(pDX, 2629, m_StaName1);
	DDX_Control(pDX, 2573, m_StaLevel1);
	DDX_Control(pDX, 2610, m_BtnEnter1);
	DDX_Control(pDX, 2572, m_StaLevel0);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 2628, m_StaName0);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 2609, m_BtnOther);
	DDX_Control(pDX, 2608, m_BtnEnter0);
	DDX_Control(pDX, 1180, m_BtnClose);
	DDX_Control(pDX, 1258, m_BtnCancel);
}


BEGIN_MESSAGE_MAP(CDlgCastleEnter, CMyDialog)
	ON_BN_CLICKED(1258, OnBtnClose)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(2608, OnBtnEnter0)
	ON_BN_CLICKED(2609, OnBtnOther)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(2610, OnBtnEnter1)
END_MESSAGE_MAP()

LRESULT CDlgCastleEnter::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	return CMyDialog::WindowProc ( message, wParam, lParam ) ;
}

BOOL CDlgCastleEnter::Show()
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
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaName0.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaName1.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaLevel0.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaLevel1.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnEnter0.IsWindowEnabled () )
			m_BtnEnter0.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnEnter1.IsWindowEnabled () )
			m_BtnEnter1.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnCancel.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnOther.IsWindowEnabled () )
			m_BtnOther.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

BOOL CDlgCastleEnter::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	CRect rect ;
	this->GetDlgRect ( rect ) ;
	m_StaTitle.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaName0.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaLevel0.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaName1.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaLevel1.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_BtnEnter0.Init ( rect.left, rect.top, "alc_but_jr", 0, 0, "NULL", 2 ) ;
	m_BtnEnter1.Init ( rect.left, rect.top, "alc_but_jr", 0, 0, "NULL", 2 ) ;
	m_BtnOther.Init ( rect.left, rect.top, "alc_but_jrblcb", 0, 0, "NULL", 0 ) ;
	m_BtnCancel.Init ( rect.left, rect.top, "alc_but_qx", 0, 0, "NULL", 0 ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp", 0, 0, "NULL", 0 ) ;
	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose", 0, 0, "NULL", 0 ) ;
	m_strBg = "alc_xxzl2dt" ;
	this->Reset () ;
	return TRUE ;
}

void CDlgCastleEnter::Reset()
{
	if ( !m_bCreated )
		return ;
	m_StaTitle.SetWindowText ( NULL ) ;
	m_StaName0.SetWindowText ( NULL ) ;
	m_StaLevel0.SetWindowText ( NULL ) ;
	m_StaName1.SetWindowText ( NULL ) ;
	m_StaLevel1.SetWindowText ( NULL ) ;
	m_BtnEnter0.EnableWindow ( false ) ;
	m_BtnEnter1.EnableWindow ( false ) ;
	m_BtnOther.EnableWindow ( false ) ;
}

void CDlgCastleEnter::SetKind(int nKind)
{
	this->Reset () ;
	m_nKind = nKind ;
	if ( m_nKind == 0 )
		m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 160830 ) ) ;
	else if ( m_nKind == 1 )
		m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 160831 ) ) ;
	CASTLE_TEXT rec ;
	char szLevel[256] ;
	if ( CastleManagerQuery()->GetText ( m_nKind, 0, &rec ) )
	{
		m_StaName0.SetWindowText ( rec.str.c_str () ) ;
		memset ( szLevel, 0, sizeof ( szLevel ) ) ;
		IGameDataSet* pDataSet = GameDataSetQuery () ;
		sprintf ( szLevel, pDataSet->GetStr ( 160816 ), rec.ucData0C ) ;
		m_StaLevel0.SetWindowText ( szLevel ) ;
		m_BtnEnter0.EnableWindow ( true ) ;
	}
	rec.dwData00 = 0 ; rec.dwData04 = 0 ; rec.dwData08 = 0 ; rec.ucData0C = 0 ; rec.str.erase () ;
	if ( CastleManagerQuery()->GetText ( m_nKind, 1, &rec ) )
	{
		m_StaName1.SetWindowText ( rec.str.c_str () ) ;
		memset ( szLevel, 0, sizeof ( szLevel ) ) ;
		IGameDataSet* pDataSet = GameDataSetQuery () ;
		sprintf ( szLevel, pDataSet->GetStr ( 160816 ), rec.ucData0C ) ;
		m_StaLevel1.SetWindowText ( szLevel ) ;
		m_BtnEnter1.EnableWindow ( true ) ;
	}
	rec.dwData00 = 0 ; rec.dwData04 = 0 ; rec.dwData08 = 0 ; rec.ucData0C = 0 ; rec.str.erase () ;
	if ( m_nKind == 0 )
	{
		if ( CastleManagerQuery()->GetText ( 1, 0, &rec ) )
		{
			m_BtnOther.EnableWindow ( true ) ;
			m_BtnOther.ChangeImage ( "alc_but_jrblcb" ) ;
		}
	}
	else if ( m_nKind == 1 )
	{
		if ( CastleManagerQuery()->GetText ( 0, 0, &rec ) )
		{
			m_BtnOther.EnableWindow ( true ) ;
			m_BtnOther.ChangeImage ( "alc_but_jrzjcb" ) ;
		}
	}
}

void CDlgCastleEnter::OnBtnEnter0()
{
	CASTLE_TEXT rec ;
	if ( CastleManagerQuery()->GetText ( m_nKind, 0, &rec ) )
	{
		CastleManagerQuery()->SendCmd15 ( rec.dwData08 ) ;
		EnableWindow ( false ) ;
	}
}

void CDlgCastleEnter::OnBtnEnter1()
{
	CASTLE_TEXT rec ;
	if ( CastleManagerQuery()->GetText ( m_nKind, 1, &rec ) )
	{
		CastleManagerQuery()->SendCmd15 ( rec.dwData08 ) ;
		EnableWindow ( false ) ;
	}
}

void CDlgCastleEnter::OnBtnOther()
{
	if ( m_nKind == 0 )
		this->SetKind ( 1 ) ;
	else if ( m_nKind == 1 )
		this->SetKind ( 0 ) ;
}

void CDlgCastleEnter::OnBtnClose()
{
	this->EnableWindow(false);
}

void CDlgCastleEnter::OnBtnHelp()
{
}
