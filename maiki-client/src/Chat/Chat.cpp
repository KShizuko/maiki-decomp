#include "stdafx.h"
#include "Chat.h"
#include "ChatRichEdit.h"
#include "BmpManager.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

BEGIN_MESSAGE_MAP(CChatApp, CWinApp)
END_MESSAGE_MAP()

CChatApp::CChatApp()
{
}

CChatApp theApp;

BOOL CChatApp::InitInstance()
{
	return CWinApp::InitInstance();
}

int CChatApp::ExitInstance()
{
	g_objBmpManager.Destroy();
	return CWinApp::ExitInstance();
}
