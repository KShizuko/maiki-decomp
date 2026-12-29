#include "stdafx.h"
#include "MyShell.h"
#include "DlgRoleRegist.h"
#include "FlashStandIn.h"

#include "MsgRegister.h"
#include "Hero.h"
#include "ND_Bitmap.h"
#include "BaseFunc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern UINT g_uStatus ;

CDlgRoleRegist::CDlgRoleRegist(CWnd* pParent )
	: CMyDialog(CDlgRoleRegist::IDD, pParent)
{
	m_pFlash = new CFlashStandIn ;
	m_dwLook = 0 ;
	memset ( m_szName, 0L, sizeof ( m_szName ) ) ;
	m_nRoleType = 0 ;
	memset ( m_szAccount, 0L, sizeof ( m_szAccount ) ) ;
	memset ( m_szPassword, 0L, sizeof ( m_szPassword ) ) ;
}

CDlgRoleRegist::~CDlgRoleRegist()
{
	delete m_pFlash ;
	m_pFlash = NULL ;
}


void CDlgRoleRegist::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	if ( m_pFlash->GetOwner () == NULL )
		m_pFlash->Create ( this, 2034, CRect ( 0, 0, 0, 0 ) ) ;
}

BEGIN_MESSAGE_MAP(CDlgRoleRegist, CMyDialog)
	ON_WM_SHOWWINDOW()
	ON_WM_CLOSE()
END_MESSAGE_MAP()

BOOL CDlgRoleRegist::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	MoveWindow ( 0, 0, CMyBitmap::GetScreenWidth (), CMyBitmap::GetScreenHeight (), true ) ;
	m_pFlash->MoveWindow ( 0, 0, CMyBitmap::GetScreenWidth (), CMyBitmap::GetScreenHeight (), true ) ;

	char szDir[256] = "" ;
	::GetCurrentDirectory ( 256, szDir ) ;
	char szMovie[MAX_PATH] ;
	sprintf ( szMovie, "%s%s", szDir, "/data/main/RoleRegist.dat" ) ;
	m_pFlash->SetMovie ( szMovie ) ;
	m_pFlash->Stop () ;

	CString strDir ( szDir ) ;
	strDir.Replace ( "\\", "/" ) ;
	m_pFlash->SetVariable ( "SetMainPath", strDir ) ;

	return TRUE;
}

void CDlgRoleRegist::SetRoleType ( int nRoleType )
{
	m_nRoleType = nRoleType ;
	CRect rect ;
	::GetWindowRect ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, rect ) ;
	MoveWindow ( rect, true ) ;
	char szType[16] ;
	sprintf ( szType, "%d", nRoleType ) ;
	m_pFlash->SetVariable ( "SetRoleType", szType ) ;
	m_pFlash->Play () ;
}

void CDlgRoleRegist::SetExit ()
{
	m_pFlash->SetVariable ( "SetExit", "1" ) ;
}

BEGIN_EVENTSINK_MAP(CDlgRoleRegist, CMyDialog)
	ON_EVENT(CDlgRoleRegist, 2034 , 150 , OnFSCommand, VTS_BSTR VTS_BSTR)
END_EVENTSINK_MAP()

void CDlgRoleRegist::OnFSCommand(LPCTSTR command, LPCTSTR args)
{
	if ( strcmp ( command, "RoleReturn" ) == 0 )
	{
		::PostCmd ( CMD_NORMAL + 194, 0 ) ;
		return ;
	}
	if ( strcmp ( command, "ExitCOnfirm" ) == 0 )
	{
		::PostCmd ( ON_EXIT, 1 ) ;
		return ;
	}
	if ( strcmp ( command, "SetLook" ) == 0 )
	{
		m_dwLook = atoi ( args ) ;
		return ;
	}
	if ( strcmp ( command, "SetName" ) == 0 )
	{
		strcpy ( m_szName, args ) ;
		return ;
	}
	if ( strcmp ( command, "RoleRigister" ) == 0 )
		CDlgRoleRegist::RoleRegister () ;
}

void CDlgRoleRegist::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CMyDialog::OnShowWindow(bShow, nStatus);

	if ( !bShow )
		m_pFlash->Stop () ;
}

void CDlgRoleRegist::SetAcnAndPsw ( const char* pszAccount, const char* pszPassword )
{
	strcpy ( m_szAccount, pszAccount ) ;
}

void CDlgRoleRegist::RoleRegister ()
{
	if ( m_szName[0] == 0 )
	{
		CDlgRoleRegist::SetLoginError ( CMyShellApp::StringChange ( GameDataSetQuery()->GetStr ( 10037 ), 0 ) ) ;
		return ;
	}
	if ( !::CheckName ( m_szName ) )
	{
		CDlgRoleRegist::SetLoginError ( CMyShellApp::StringChange ( GameDataSetQuery()->GetStr ( 141409 ), 0 ) ) ;
		return ;
	}
	if ( strcmp ( m_szAccount, m_szName ) == 0 )
	{
		CDlgRoleRegist::SetLoginError ( CMyShellApp::StringChange ( GameDataSetQuery()->GetStr ( 110082 ), 0 ) ) ;
		return ;
	}
	USHORT usProfession = 0 ;
	if ( !CDlgRoleRegist::GetRoleProfession ( m_nRoleType, usProfession ) )
		return ;

	char szAccount[16] = "Regist" ;
	char szPassword[16] = "Regist" ;
	g_uStatus = _STATUS_MAINTAINROLE ;
	CMsgRegister msg ;
	if ( msg.Create ( szAccount, m_szName, szPassword, m_dwLook, usProfession, g_objHero.m_idAccount, 1, 1 ) )
		msg.Send () ;
}

void CDlgRoleRegist::SetLoginError ( const char* pszError )
{
	m_pFlash->SetVariable ( "SetLoginError", pszError ) ;
}

void CDlgRoleRegist::RegSuccess ()
{
	m_pFlash->SetVariable ( "RegSuccess", "1" ) ;
}

void CDlgRoleRegist::OnClose()
{
	CDlgRoleRegist::SetExit () ;
}

LRESULT CDlgRoleRegist::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	return CMyDialog::WindowProc(message, wParam, lParam);
}
