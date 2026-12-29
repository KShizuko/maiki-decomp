#include "stdafx.h"
#include "NpcServer.h"
#include "NpcServerDlg.h"

BEGIN_MESSAGE_MAP(CNpcServerApp, CWinApp)
	ON_COMMAND(ID_HELP, CWinApp::OnHelp)
END_MESSAGE_MAP()

CNpcServerApp::CNpcServerApp()
{
}

CNpcServerApp theApp;

BOOL CNpcServerApp::InitInstance()
{	MkInstallVc6Runtime();

#ifdef _AFXDLL
#else
#endif

	CNpcServerDlg dlg;
	m_pMainWnd = &dlg;
	int nResponse = dlg.DoModal();
	if (nResponse == IDOK)
	{
	}
	else if (nResponse == IDCANCEL)
	{
	}

	return FALSE;
}
