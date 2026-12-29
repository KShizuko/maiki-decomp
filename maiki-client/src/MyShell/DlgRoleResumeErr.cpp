#include "stdafx.h"
#include "myshell.h"
#include "DlgRoleResumeErr.h"
#include "MyShellDlg.h"

#include "FeatureHub.h"
#include "Entrance.h"
#include "GameLogin.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"
#include <string.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CMyShellDlg*	gpDlgShell ;

CDlgRoleResumeErr::CDlgRoleResumeErr(CWnd* pParent )
	: CMyDialog(CDlgRoleResumeErr::IDD, pParent)
{
}


void CDlgRoleResumeErr::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2302, m_StaTip);
	DDX_Control(pDX, 3244, m_BtnLink);
}


BEGIN_MESSAGE_MAP(CDlgRoleResumeErr, CMyDialog)
	ON_BN_CLICKED(3244, OnBtnLink)
END_MESSAGE_MAP()

BOOL CDlgRoleResumeErr::Show()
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
		m_StaTip.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnLink.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

BOOL CDlgRoleResumeErr::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	this->GetDlgRect ( rect ) ;
	m_StaTip.Init ( rect.left, rect.top, 2 ) ;
	m_StaTip.SetFontSize ( 7, 14 ) ;
	m_StaTip.SetFontName ( 1 ) ;
	m_StaTip.SetFontColor ( 0xC69608 ) ;
	char szText[512] = "" ;
	strncpy ( szText, GameDataSetQuery()->GetStr ( 161573 ), 511 ) ;
	CMyShellApp::StringChange ( szText, 0 ) ;
	m_StaTip.SetWindowText ( szText ) ;
	m_BtnLink.Init ( rect.left, rect.top, "Main_OpenLink", 0, 0, "NULL", 2 ) ;

	m_strBg = "Main_RoleResLBG" ;
	return TRUE;
}

void CDlgRoleResumeErr::OnBtnLink()
{
	CDlgRoleResumeErr::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x2DA, 0 ) ;
	gpDlgShell->m_DlgLogin.ShowWindow ( SW_SHOW ) ;
	gpDlgShell->m_DlgLogin.SetFocus () ;
	g_uStatus = _STATUS_NONE ;
	if ( FeatureHubQuery ()->GetData4B4 () )
	{
		g_uStatus = _STATUS_EXIT ;
		g_objEntrance.ClearMsg () ;
		char szMsg[256] = "" ;
		strcpy ( szMsg, GameDataSetQuery()->GetStr ( 100116 ) ) ;
		g_objEntrance.AddMsg ( szMsg ) ;
	}
	EnableWindow ( false ) ;
}
