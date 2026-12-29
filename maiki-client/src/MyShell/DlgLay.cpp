#include "stdafx.h"
#include "myshell.h"
#include "DlgLay.h"

#include "Hero.h"
#include "CastleManager.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgLay::CDlgLay(CWnd* pParent )
	: CMyDialog(CDlgLay::IDD, pParent)
{
	m_nDir = 7 ;
}


void CDlgLay::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1880, m_StaTurnRight);
	DDX_Control(pDX, 3028, m_StaTurnLeft);
	DDX_Control(pDX, 1368, m_LayRight);
	DDX_Control(pDX, 1367, m_LayLeft);
	DDX_Control(pDX, 1364, m_LayCloseB);
	DDX_Control(pDX, 1363, m_LayBtnCloseS);
	DDX_Control(pDX, 1114, m_BtnOk);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1258, m_BtnCancel);
}


BEGIN_MESSAGE_MAP(CDlgLay, CMyDialog)
	ON_BN_CLICKED(1363, OnLayBtnCloses)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(1364, OnLayCloseb)
	ON_BN_CLICKED(1367, OnLayLeft)
	ON_BN_CLICKED(1368, OnLayRight)
	ON_BN_CLICKED(1114, OnBtnOk)
	ON_BN_CLICKED(1258, OnBtnCancel)
END_MESSAGE_MAP()

LRESULT CDlgLay::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgLay::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CMyDialog::GetDlgRect ( rect ) ;

	m_LayRight.Init ( rect.left, rect.top, "SceneTurnR", 0, 0, "NULL", 0 ) ;
	m_LayLeft.Init ( rect.left, rect.top, "SceneTurnL", 0, 0, "NULL", 0 ) ;
	m_BtnOk.Init ( rect.left, rect.top, "SceneConfirm", 0, 0, "NULL", 0 ) ;
	m_BtnCancel.Init ( rect.left, rect.top, "SceneCancel", 0, 0, "NULL", 0 ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp", 0, 0, "NULL", 0 ) ;
	m_LayCloseB.Init ( rect.left, rect.top, "PublicBtnClose", 0, 0, "NULL", 0 ) ;
	m_LayBtnCloseS.Init ( rect.left, rect.top, "PublicBtnClose", 0, 0, "NULL", 0 ) ;
	m_StaTurnRight.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaTurnLeft.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaTurnRight.SetFontName ( 1 ) ;
	m_StaTurnLeft.SetFontName ( 1 ) ;
	m_StaTurnRight.SetWindowText ( GameDataSetQuery()->GetStr ( 145574 ) ) ;
	m_StaTurnLeft.SetWindowText ( GameDataSetQuery()->GetStr ( 145573 ) ) ;

	return TRUE;
}

BOOL CDlgLay::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
														"SceneInfoBG",
														EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
			ShowAni->Show ( 0,
							m_Pnt.x,
							m_Pnt.y ) ;
		else
			return false ;

		m_LayRight.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_LayLeft.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_LayCloseB.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_LayBtnCloseS.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnOk.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnCancel.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTurnRight.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTurnLeft.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

void CDlgLay::OnLayBtnCloses()
{
	CDlgLay::OnBtnCancel () ;
}

void CDlgLay::OnBtnHelp()
{
}

void CDlgLay::OnLayCloseb()
{
	CDlgLay::OnBtnCancel () ;
}

void CDlgLay::OnLayLeft()
{
	m_nDir = g_objHero.SetMousePlayerDir ( g_objHero.GetMousePlayerDir ( MOUSE_PLAYER_ID ) + 1 ) ;
}

void CDlgLay::OnLayRight()
{
	m_nDir = g_objHero.SetMousePlayerDir ( g_objHero.GetMousePlayerDir ( MOUSE_PLAYER_ID ) - 1 ) ;
}

void CDlgLay::OnBtnOk()
{
	if ( g_objHero.CanPlaceMousePlayer () )
	{
		g_objHero.PutMousePlayer () ;
		this->EnableWindow ( false ) ;
	}
}

void CDlgLay::OnBtnCancel()
{
	g_objHero.DelMousePlayer () ;
	CastleManagerQuery ()->ProcessTask () ;
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 99, 0 ) ;
	this->EnableWindow ( false ) ;
}

void CDlgLay::CloseDlg()
{
	if ( m_bShow )
		this->EnableWindow ( false ) ;
}
