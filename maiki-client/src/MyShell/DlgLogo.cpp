#include "stdafx.h"
#include "myshell.h"
#include "DlgLogo.h"

#include <io.h>
#include <string>
#include <olectl.h>
#include "GameDataSetProvisional.h"
#include "3DRoleData.h"
#include "3DRoleDataEx.h"
#include "MyGameDataImp.h"
#include "BaseFunc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgLogo::CDlgLogo(CWnd* pParent )
	: CDialog(CDlgLogo::IDD, pParent)
{
	m_bLoaded = false ;
}


void CDlgLogo::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CDlgLogo, CDialog)
	ON_WM_DESTROY()
	ON_WM_CTLCOLOR()
	ON_WM_TIMER()
	ON_WM_SHOWWINDOW()
END_MESSAGE_MAP()

BOOL CDlgLogo::OnInitDialog()
{
	CDialog::OnInitDialog();

	char strName[128] = "" ;
	if ( !IniStrGet ( "ini/common.ini", "Logo", "Bmp", strName, false ) )
		strcpy ( strName, "Data/Main/Logo1.bmp" ) ;

	CBitmap bmp ;
	if ( LoadPicture ( strName, &bmp ) )
	{
		m_Hbr = CreatePatternBrush ( (HBITMAP)bmp ) ;
		BITMAP bm ;
		bmp.GetBitmap ( &bm ) ;
		CDlgLogo::MoveWindow ( 0, 0, bm.bmWidth, bm.bmHeight, TRUE ) ;
		CDlgLogo::CenterWindow ( NULL ) ;
		DeleteObject ( (HBITMAP)bmp ) ;
	}

	m_nData6C = 0 ;
	CDlgLogo::SetTimer ( 1, 500, NULL ) ;

	return TRUE;
}

void CDlgLogo::OnDestroy()
{
	CDialog::OnDestroy();

	if (m_Hbr)
		DeleteObject( m_Hbr ) ;
}

HBRUSH CDlgLogo::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;

	return m_Hbr ;
}

void CDlgLogo::OnTimer(UINT_PTR nIDEvent)
{
	if ( nIDEvent == 1 && !m_bLoaded )
	{
		CDlgLogo::KillTimer ( 1 ) ;
		g_objFontScale.LoadIni () ;
		GameDataSetQuery()->Init ( FALSE ) ;
		RoleDataQuery()->Init () ;
		RoleDataQueryEx()->Init () ;
		MyGameDataImpQuery()->Load () ;
		CDialog::OnOK () ;
	}

	CDialog::OnTimer(nIDEvent);
}

LRESULT CDlgLogo::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_COMMAND && ( wParam == IDOK || wParam == IDCANCEL ) && !m_bLoaded )
		return true ;

	return CDialog::WindowProc(message, wParam, lParam);
}

void CDlgLogo::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CDialog::OnShowWindow(bShow, nStatus);
}

BOOL CDlgLogo::LoadPicture ( const char* pszFile, CBitmap* pBmp )
{
	HANDLE hFile = ::CreateFile ( pszFile, GENERIC_READ, 0, NULL, OPEN_EXISTING, 0, NULL ) ;
	if ( hFile == INVALID_HANDLE_VALUE )
		return FALSE ;
	DWORD dwSize = ::GetFileSize ( hFile, NULL ) ;
	if ( dwSize == (DWORD)-1 )
	{
		::CloseHandle ( hFile ) ;
		return FALSE ;
	}
	HGLOBAL hGlobal = ::GlobalAlloc ( GMEM_MOVEABLE, dwSize ) ;
	if ( hGlobal == NULL )
	{
		::CloseHandle ( hFile ) ;
		return FALSE ;
	}
	LPVOID pData = ::GlobalLock ( hGlobal ) ;
	if ( pData == NULL )
	{
		::GlobalUnlock ( hGlobal ) ;
		::GlobalFree ( hGlobal ) ;
		::CloseHandle ( hFile ) ;
		return FALSE ;
	}
	DWORD dwRead = 0 ;
	::ReadFile ( hFile, pData, dwSize, &dwRead, NULL ) ;
	::GlobalUnlock ( hGlobal ) ;
	::CloseHandle ( hFile ) ;

	IPicture* pPicture = NULL ;
	IStream* pStream = NULL ;
	if ( ::CreateStreamOnHGlobal ( hGlobal, TRUE, &pStream ) != S_OK )
	{
		pStream->Release () ;
		::GlobalFree ( hGlobal ) ;
		return FALSE ;
	}
	if ( SUCCEEDED ( ::OleLoadPicture ( pStream, dwSize, TRUE, IID_IPicture, (LPVOID*)&pPicture ) ) )
	{
		OLE_XSIZE_HIMETRIC hmWidth ;
		OLE_YSIZE_HIMETRIC hmHeight ;
		pPicture->get_Width ( &hmWidth ) ;
		pPicture->get_Height ( &hmHeight ) ;
		CSize size ( hmWidth, hmHeight ) ;
		CDC* pDC = CDlgLogo::GetDC () ;
		pDC->HIMETRICtoDP ( &size ) ;
		CDC dcMem ;
		dcMem.CreateCompatibleDC ( pDC ) ;
		pBmp->CreateCompatibleBitmap ( pDC, size.cx, size.cy ) ;
		dcMem.SelectObject ( pBmp->GetSafeHandle () ) ;
		if ( FAILED ( pPicture->Render ( dcMem.GetSafeHdc (), 0, 0, size.cx, size.cy, 0, hmHeight, hmWidth, -hmHeight, NULL ) ) )
		{
			dcMem.DeleteDC () ;
			pPicture->Release () ;
			pStream->Release () ;
			::GlobalFree ( hGlobal ) ;
			return FALSE ;
		}
		dcMem.DeleteDC () ;
		pPicture->Release () ;
		pStream->Release () ;
	}
	::GlobalFree ( hGlobal ) ;
	return TRUE ;
}
