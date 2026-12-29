#include "stdafx.h"
#include "MyShell.h"
#include "FontScale.h"
#include "MyIni.h"
#include "MyShellDlg.h"
#include "BaseFunc.h"
#include "3DRoleDataEx.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CFontScale g_objFontScale ;

static const char* s_pszGuiIni = "ini/GUI.ini" ;

extern CMyShellDlg* gpDlgShell ;

CFontScale::CFontScale()
{
	m_FontCell[0].nWidth = 6 ;		m_FontCell[0].nHeight = 11 ;
	m_FontCell[1].nWidth = 6 ;		m_FontCell[1].nHeight = 12 ;
	m_FontCell[2].nWidth = 7 ;		m_FontCell[2].nHeight = 13 ;
	m_FontCell[3].nWidth = 8 ;		m_FontCell[3].nHeight = 15 ;
	m_FontCell[4].nWidth = 8 ;		m_FontCell[4].nHeight = 16 ;
	m_FontCell[5].nWidth = 10 ;		m_FontCell[5].nHeight = 19 ;
	m_FontCell[6].nWidth = 11 ;		m_FontCell[6].nHeight = 21 ;
	m_bScale = false ;
	m_nUnused = 0 ;
	m_fScaleX = 0 ;
	m_fScaleY = 0 ;
	m_pIni = NULL ;
	m_hFocusWnd = NULL ;
	m_bEnableFocus = FALSE ;
	m_bAutoWrite = FALSE ;
	m_hTitleWnd = NULL ;
	m_bDisplayTitle = FALSE ;
	m_bWriteTitle = FALSE ;
	m_bForceCreateWnd = FALSE ;
	IniDataGet ( "GuiSetup.ini", "Option", "ForceCreateWnd", m_bForceCreateWnd, false ) ;
	IniDataGet ( "GuiSetup.ini", "AutoWrite", "State", m_bAutoWrite, false ) ;
	IniDataGet ( "GuiSetup.ini", "AutoWrite", "WriteTitle", m_bWriteTitle, false ) ;
}

CFontScale::~CFontScale()
{
	if ( m_pIni )
		delete m_pIni ;
	m_pIni = NULL ;
	m_setLink.clear () ;
	m_mapWndID.clear () ;
}

BOOL CFontScale::Adjust(CWnd* pWnd, int nID)
{
	if ( pWnd == NULL )
		return FALSE ;
	CRect rect ;
	pWnd->GetWindowRect ( rect ) ;
	BOOL bPlaced = FALSE ;
	if ( m_bScale )
	{
		pWnd->MoveWindow ( rect.left, rect.top,
						   ( int ) ( ( rect.right - rect.left ) * m_fScaleX + 0.5f ),
						   ( int ) ( ( rect.bottom - rect.top ) * m_fScaleY + 0.5f ), FALSE ) ;
	}
	if ( nID <= 0 || m_pIni == NULL )
		return bPlaced ;
	m_mapWndID[pWnd->GetSafeHwnd()] = nID ;
	int nParentID = 0 ;
	CWnd* pParent = pWnd->GetParent() ;
	if ( pParent )
	{
		std::map<HWND, int>::iterator it = m_mapWndID.find ( pParent->GetSafeHwnd() ) ;
		if ( it != m_mapWndID.end() )
			nParentID = it->second ;
	}
	char szSection[256] = "" ;
	sprintf ( szSection, "%d-%d", nParentID, nID ) ;
	if ( m_pIni->HasSection ( szSection ) )
	{
		int nX = m_pIni->GetInt ( szSection, "x" ) ;
		int nY = m_pIni->GetInt ( szSection, "y" ) ;
		int nWidth = m_pIni->GetInt ( szSection, "w" ) ;
		int nHeight = m_pIni->GetInt ( szSection, "h" ) ;
		if ( nX != 0 || nY != 0 )
			bPlaced = TRUE ;
		if ( nX == -1 )	nX = rect.left ;
		if ( nY == -1 )	nY = rect.top ;
		if ( nWidth == -1 )	nWidth = rect.Width() ;
		if ( nHeight == -1 )	nHeight = rect.Height() ;
		pWnd->MoveWindow ( nX, nY, nWidth, nHeight, FALSE ) ;
		const char* pszLink = m_pIni->GetString ( szSection, "link" ) ;
		if ( pszLink == NULL || pszLink[0] == '\0' )
			return bPlaced ;
		char szLink[256] = "" ;
		strncpy ( szLink, pszLink, 255 ) ;
		if ( strstr ( szLink, "<LinkID=" ) != NULL )
		{
			char szLinkID[256] = "" ;
			int nLinkID = 0 ;
			sscanf ( szLink, "<LinkID=%d>", &nLinkID ) ;
			sprintf ( szLinkID, "%d", nLinkID ) ;
			RoleDataQueryEx ()->GetCompatibleText ( szLinkID, szLink, 256 ) ;
			if ( szLink[0] == '\0' )
				return bPlaced ;
			m_setLinkText.push_back ( std::string ( szLink ) ) ;
			m_setLink.push_back ( m_setLinkText.back ().c_str () ) ;
		}
		else
		{
			m_setLink.push_back ( pszLink ) ;
		}
		::SetWindowLong ( pWnd->m_hWnd, GWL_USERDATA, m_setLink.size () ) ;
		return bPlaced ;
	}
	if ( !m_bAutoWrite )
		return bPlaced ;
	CRect rcWnd ;
	pWnd->GetWindowRect ( rcWnd ) ;
	int nX = rcWnd.left ;
	int nY = rcWnd.top ;
	int nWidth = rcWnd.right - rcWnd.left ;
	int nHeight = rcWnd.bottom - rcWnd.top ;
	if ( pParent )
	{
		CRect rcParent ;
		pParent->GetWindowRect ( rcParent ) ;
		nX = rcWnd.left - rcParent.left ;
		nY = rcWnd.top - rcParent.top ;
	}
	char szTemp[64] = "" ;
	sprintf ( szTemp, "%d", nX ) ;
	::WritePrivateProfileString ( szSection, "x", szTemp, s_pszGuiIni ) ;
	sprintf ( szTemp, "%d", nY ) ;
	::WritePrivateProfileString ( szSection, "y", szTemp, s_pszGuiIni ) ;
	sprintf ( szTemp, "%d", nWidth ) ;
	::WritePrivateProfileString ( szSection, "w", szTemp, s_pszGuiIni ) ;
	sprintf ( szTemp, "%d", nHeight ) ;
	::WritePrivateProfileString ( szSection, "h", szTemp, s_pszGuiIni ) ;
	pWnd->GetWindowText ( szTemp, 64 ) ;
	::WritePrivateProfileString ( szSection, "Title", szTemp, s_pszGuiIni ) ;
	return bPlaced ;
}

void CFontScale::LoadIni()
{
	m_pIni = CMyIni::CreateNew ( s_pszGuiIni, false ) ;
}

void CFontScale::WriteAni(CWnd* pWnd, int nID, const char* pszAni)
{
	if ( !m_bWriteTitle || pWnd == NULL || nID <= 0 || m_pIni == NULL )
		return ;
	int nParentID = 0 ;
	CWnd* pParent = pWnd->GetParent () ;
	if ( pParent )
	{
		std::map<HWND, int>::iterator it = m_mapWndID.find ( pParent->GetSafeHwnd () ) ;
		if ( it != m_mapWndID.end () )
			nParentID = it->second ;
	}
	char szSection[256] = "" ;
	sprintf ( szSection, "%d-%d", nParentID, nID ) ;
	if ( m_pIni->HasSection ( szSection ) )
		::WritePrivateProfileString ( szSection, "Ani", pszAni, s_pszGuiIni ) ;
}

const char* CFontScale::GetString(CWnd* pWnd, int nID, const char* pszIndex)
{
	if ( gpDlgShell == NULL || !gpDlgShell->m_bInitSuc )
		return NULL ;
	if ( nID <= 0 || m_pIni == NULL || pszIndex == NULL )
		return NULL ;
	int nParentID = 0 ;
	CWnd* pParent = NULL ;
	if ( pWnd )
		pParent = pWnd->GetParent () ;
	if ( pParent )
	{
		std::map<HWND, int>::iterator it = m_mapWndID.find ( pParent->GetSafeHwnd() ) ;
		if ( it != m_mapWndID.end() )
			nParentID = it->second ;
	}
	char szSection[256] = "" ;
	sprintf ( szSection, "%d-%d", nParentID, nID ) ;
	if ( !m_pIni->HasSection ( szSection ) )
		return NULL ;
	return m_pIni->GetString ( szSection, pszIndex ) ;
}

void CFontScale::WritePos(CWnd* pWnd, int nID, int x, int y, int cx, int cy)
{
	if ( pWnd == NULL || nID == 0 || !m_bAutoWrite )
		return ;
	int nParentID = 0 ;
	CWnd* pParent = pWnd->GetParent () ;
	if ( pParent )
	{
		std::map<HWND, int>::iterator it = m_mapWndID.find ( pParent->GetSafeHwnd () ) ;
		if ( it != m_mapWndID.end () )
			nParentID = it->second ;
	}
	char szSection[256] = "" ;
	sprintf ( szSection, "%d-%d", nParentID, nID ) ;
	if ( !m_pIni->HasSection ( szSection ) )
		return ;
	char szTemp[64] = "" ;
	sprintf ( szTemp, "%d", x ) ;
	::WritePrivateProfileString ( szSection, "x", szTemp, s_pszGuiIni ) ;
	sprintf ( szTemp, "%d", y ) ;
	::WritePrivateProfileString ( szSection, "y", szTemp, s_pszGuiIni ) ;
	sprintf ( szTemp, "%d", cx ) ;
	::WritePrivateProfileString ( szSection, "w", szTemp, s_pszGuiIni ) ;
	sprintf ( szTemp, "%d", cy ) ;
	::WritePrivateProfileString ( szSection, "h", szTemp, s_pszGuiIni ) ;
}

CWnd* CFontScale::FindWnd(int nParentID, int nID)
{
	for ( std::map<HWND, int>::iterator it = m_mapWndID.begin () ; it != m_mapWndID.end () ; it++ )
	{
		if ( it->second != nID )
			continue ;
		CWnd* pWnd = CWnd::FromHandle ( it->first ) ;
		if ( pWnd == NULL )
			continue ;
		CWnd* pParent = pWnd->GetParent () ;
		if ( nParentID == 0 && pParent == gpDlgShell )
			return pWnd ;
		if ( pParent == NULL )
			continue ;
		std::map<HWND, int>::iterator itParent = m_mapWndID.find ( pParent->GetSafeHwnd () ) ;
		if ( itParent != m_mapWndID.end () && itParent->second == nParentID )
			return pWnd ;
	}
	return NULL ;
}

void CFontScale::Reload(int nParentID, int nID)
{
	if ( m_pIni )
		delete m_pIni ;
	m_pIni = NULL ;
	m_pIni = CMyIni::CreateNew ( s_pszGuiIni, false ) ;
	if ( nID == 0 )
		return ;
	char szSection[256] = "" ;
	sprintf ( szSection, "%d-%d", nParentID, nID ) ;
	CWnd* pWnd = this->FindWnd ( nParentID, nID ) ;
	if ( pWnd == NULL )
		return ;
	CRect rect ;
	pWnd->GetWindowRect ( rect ) ;
	if ( !m_pIni->HasSection ( szSection ) )
		return ;
	int nX = m_pIni->GetInt ( szSection, "x" ) ;
	int nY = m_pIni->GetInt ( szSection, "y" ) ;
	int nWidth = m_pIni->GetInt ( szSection, "w" ) ;
	int nHeight = m_pIni->GetInt ( szSection, "h" ) ;
	if ( nX == 0 && nY == 0 )
	{
		CWnd* pParent = pWnd->GetParent () ;
		if ( pParent )
		{
			pParent->ScreenToClient ( rect ) ;
			nX = rect.left ;
			nY = rect.top ;
		}
	}
	if ( nX == -1 )	nX = rect.left ;
	if ( nY == -1 )	nY = rect.top ;
	if ( nWidth == -1 )	nWidth = rect.Width () ;
	if ( nHeight == -1 )	nHeight = rect.Height () ;
	pWnd->MoveWindow ( nX, nY, nWidth, nHeight, FALSE ) ;
}

HWND CFontScale::GetFocusWnd(int* pParentID, int* pID)
{
	*pParentID = 0 ;
	*pID = 0 ;
	if ( !m_bEnableFocus )
		return NULL ;
	HWND hWnd = NULL ;
	m_hTitleWnd = NULL ;
	if ( m_hFocusWnd )
	{
		hWnd = m_hFocusWnd ;
		m_hFocusWnd = NULL ;
	}
	else
	{
		POINT pt ;
		::GetCursorPos ( &pt ) ;
		hWnd = ::WindowFromPoint ( pt ) ;
	}
	if ( hWnd )
	{
		std::map<HWND, int>::iterator it = m_mapWndID.find ( hWnd ) ;
		if ( it != m_mapWndID.end () )
			*pID = it->second ;
		it = m_mapWndID.find ( ::GetParent ( hWnd ) ) ;
		if ( it != m_mapWndID.end () )
			*pParentID = it->second ;
	}
	m_hTitleWnd = hWnd ;
	return hWnd ;
}

HRGN CFontScale::BitmapToRegion(HBITMAP hBmp, int nWidth, int nHeight, COLORREF crTransparent)
{
	HRGN hRgn = NULL ;
	if ( hBmp == NULL )
		return hRgn ;
	HDC hMemDC = ::CreateCompatibleDC ( NULL ) ;
	if ( hMemDC )
	{
		BITMAPINFOHEADER RGB32BITSBITMAPINFO = { sizeof ( BITMAPINFOHEADER ), nWidth, nHeight, 1, 32, BI_RGB, 0, 0, 0, 0, 0 } ;
		VOID* pbits32 ;
		HBITMAP hbm32 = ::CreateDIBSection ( hMemDC, ( BITMAPINFO* ) &RGB32BITSBITMAPINFO, DIB_RGB_COLORS, &pbits32, NULL, 0 ) ;
		if ( hbm32 )
		{
			HBITMAP holdBmp = ( HBITMAP ) ::SelectObject ( hMemDC, hbm32 ) ;
			if ( holdBmp )
			{
				HDC hDC = ::CreateCompatibleDC ( hMemDC ) ;
				if ( hDC )
				{
					BITMAP bm32 ;
					::GetObject ( hbm32, sizeof ( bm32 ), &bm32 ) ;
					while ( bm32.bmWidthBytes % 4 )
						bm32.bmWidthBytes++ ;
					HBITMAP holdBmp2 = ( HBITMAP ) ::SelectObject ( hDC, hBmp ) ;
					::BitBlt ( hMemDC, 0, 0, nWidth, nHeight, hDC, 0, 0, SRCCOPY ) ;
					const DWORD ALLOC_UNIT = 100 ;
					DWORD maxRects = ALLOC_UNIT ;
					HANDLE hData = ::GlobalAlloc ( GMEM_MOVEABLE, sizeof ( RGNDATAHEADER ) + ( sizeof ( RECT ) * maxRects ) ) ;
					RGNDATA* pData = ( RGNDATA* ) ::GlobalLock ( hData ) ;
					pData->rdh.dwSize = sizeof ( RGNDATAHEADER ) ;
					pData->rdh.iType = RDH_RECTANGLES ;
					pData->rdh.nCount = pData->rdh.nRgnSize = 0 ;
					::SetRect ( &pData->rdh.rcBound, MAXLONG, MAXLONG, 0, 0 ) ;
					const COLORREF cTolerance = 0 ;
					BYTE lr = GetRValue ( crTransparent ) ;
					BYTE lg = GetGValue ( crTransparent ) ;
					BYTE lb = GetBValue ( crTransparent ) ;
					BYTE hr = ( BYTE ) min ( 0xff, lr + GetRValue ( cTolerance ) ) ;
					BYTE hg = ( BYTE ) min ( 0xff, lg + GetGValue ( cTolerance ) ) ;
					BYTE hb = ( BYTE ) min ( 0xff, lb + GetBValue ( cTolerance ) ) ;
					BYTE* p32 = ( BYTE* ) bm32.bmBits + ( bm32.bmHeight - 1 ) * bm32.bmWidthBytes ;
					for ( int y = 0 ; y < nHeight ; y++ )
					{
						for ( int x = 0 ; x < nWidth ; x++ )
						{
							int x0 = x ;
							LONG* p = ( LONG* ) p32 + x ;
							while ( x < nWidth )
							{
								BYTE b = GetRValue ( *p ) ;
								if ( b >= lr && b <= hr )
								{
									b = GetGValue ( *p ) ;
									if ( b >= lg && b <= hg )
									{
										b = GetBValue ( *p ) ;
										if ( b >= lb && b <= hb )
											break ;
									}
								}
								p++ ;
								x++ ;
							}
							if ( x > x0 )
							{
								if ( pData->rdh.nCount >= maxRects )
								{
									::GlobalUnlock ( hData ) ;
									maxRects += ALLOC_UNIT ;
									hData = ::GlobalReAlloc ( hData, sizeof ( RGNDATAHEADER ) + ( sizeof ( RECT ) * maxRects ), GMEM_MOVEABLE ) ;
									pData = ( RGNDATA* ) ::GlobalLock ( hData ) ;
								}
								RECT* pr = ( RECT* ) &pData->Buffer ;
								::SetRect ( &pr[pData->rdh.nCount], x0, y, x, y + 1 ) ;
								if ( x0 < pData->rdh.rcBound.left )
									pData->rdh.rcBound.left = x0 ;
								if ( y < pData->rdh.rcBound.top )
									pData->rdh.rcBound.top = y ;
								if ( x > pData->rdh.rcBound.right )
									pData->rdh.rcBound.right = x ;
								if ( y + 1 > pData->rdh.rcBound.bottom )
									pData->rdh.rcBound.bottom = y + 1 ;
								pData->rdh.nCount++ ;
								if ( pData->rdh.nCount == 2000 )
								{
									HRGN h = ::ExtCreateRegion ( NULL, sizeof ( RGNDATAHEADER ) + ( sizeof ( RECT ) * maxRects ), pData ) ;
									if ( hRgn )
									{
										::CombineRgn ( hRgn, hRgn, h, RGN_OR ) ;
										::DeleteObject ( h ) ;
									}
									else
										hRgn = h ;
									pData->rdh.nCount = 0 ;
									::SetRect ( &pData->rdh.rcBound, MAXLONG, MAXLONG, 0, 0 ) ;
								}
							}
						}
						p32 -= bm32.bmWidthBytes ;
					}
					HRGN h = ::ExtCreateRegion ( NULL, sizeof ( RGNDATAHEADER ) + ( sizeof ( RECT ) * maxRects ), pData ) ;
					if ( hRgn )
					{
						::CombineRgn ( hRgn, hRgn, h, RGN_OR ) ;
						::DeleteObject ( h ) ;
					}
					else
						hRgn = h ;
					::GlobalUnlock ( hData ) ;
					::GlobalFree ( hData ) ;
					::SelectObject ( hDC, holdBmp2 ) ;
					::DeleteDC ( hDC ) ;
				}
				::SelectObject ( hMemDC, holdBmp ) ;
				::DeleteObject ( hbm32 ) ;
			}
		}
		::DeleteDC ( hMemDC ) ;
	}
	::DeleteObject ( hBmp ) ;
	return hRgn ;
}
