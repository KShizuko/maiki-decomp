#include "stdafx.h"
#include "myshell.h"
#include "DlgHelp.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgHelp::CDlgHelp(CWnd* pParent )
	: CMyDialog(CDlgHelp::IDD, pParent)
{
	m_hBmpBk = NULL ;
	m_hBmpMore = NULL ;
	m_hBmpClose = NULL ;
}


void CDlgHelp::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1221, m_HelpClose);
}

BEGIN_MESSAGE_MAP(CDlgHelp, CMyDialog)
	ON_WM_DESTROY()
	ON_BN_CLICKED(1221, OnButtonClose)
END_MESSAGE_MAP()

LRESULT CDlgHelp::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgHelp::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CDlgHelp::GetDlgRect ( rect ) ;
	rect.top -= 4 ;
	if ( ! m_Web.Create( NULL,
						 WS_CHILD | WS_VISIBLE,
						 rect,
						 this,
						 100 ) )
		return false;

	m_HelpClose.Init ( rect.left, rect.top, "PublicBtnClose" ) ;
	char strName[256] ;
	sprintf ( strName, "data\\interface\\Style01\\Log\\LogClose.bmp" ) ;
	if ( m_hBmpClose )
		DeleteObject ( m_hBmpClose ) ;
	m_hBmpClose = (HBITMAP)::LoadImage ( AfxGetInstanceHandle (),
									strName,
									IMAGE_BITMAP,
									0,
									0,
									LR_LOADFROMFILE ) ;
	::SendMessage ( m_HelpClose.m_hWnd, BM_SETIMAGE, IMAGE_BITMAP, ( LPARAM )m_hBmpClose ) ;

	return TRUE;
}

void CDlgHelp::OnDestroy()
{
	CMyDialog::OnDestroy();

	if ( m_hBmpClose )
		DeleteObject( m_hBmpClose ) ;
}

void CDlgHelp::OpenHelpDlg(int nLink)
{
	COleVariant varEmpty;

	if ( nLink > 0 )
	{
		const char* pszLink = g_objFontScale.GetLink ( nLink - 1 ) ;
		if ( pszLink != NULL )
		{
			m_Web.Navigate( pszLink, &varEmpty, &varEmpty,
							&varEmpty, &varEmpty );
			CDlgHelp::ShowWindow ( SW_SHOW ) ;
		}
	}
}

void CDlgHelp::OnButtonClose()
{
	CDlgHelp::ShowWindow ( SW_HIDE ) ;
}
