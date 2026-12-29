#if !defined(AFX_FONTSCALE_H__5F2A1C3E_7B44_4D0A_9E61_0C7D2B8A4F13__INCLUDED_)
#define AFX_FONTSCALE_H__5F2A1C3E_7B44_4D0A_9E61_0C7D2B8A4F13__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include <map>
#include <vector>
#include <deque>
#include <string>
class CMyIni;

class CFontScale
{
public:
	CFontScale();
	virtual ~CFontScale();

	BOOL Adjust ( CWnd* pWnd, int nID = 0 );
	void LoadIni ();
	const char* GetString ( CWnd* pWnd, int nID, const char* pszIndex );
	const char* GetLink ( int nIndex ) { return m_setLink[nIndex] ; }
	void WriteAni ( CWnd* pWnd, int nID, const char* pszAni );
	void WritePos ( CWnd* pWnd, int nID, int x, int y, int cx, int cy );
	CWnd* FindWnd ( int nParentID, int nID );
	void Reload ( int nParentID, int nID );
	HWND GetFocusWnd ( int* pParentID, int* pID );
	HRGN BitmapToRegion ( HBITMAP hBmp, int nWidth, int nHeight, COLORREF crTransparent );
	BOOL IsForceCreateWnd () { return m_bForceCreateWnd ; }

	struct FontCell
	{
		int nWidth ;
		int nHeight ;
	} m_FontCell[7] ;
	BOOL	m_bScale ;
	int		m_nUnused ;
	float	m_fScaleX ;
	float	m_fScaleY ;
	CMyIni*	m_pIni ;
	std::map<HWND, int>	m_mapWndID ;
	std::vector<const char*>	m_setLink ;
	std::deque<std::string>	m_setLinkText ;
	HWND	m_hFocusWnd ;
	BOOL	m_bEnableFocus ;
	BOOL	m_bAutoWrite ;
	BOOL	m_bWriteTitle ;
	BOOL	m_bForceCreateWnd ;
	HWND	m_hTitleWnd ;
	BOOL	m_bDisplayTitle ;
	std::string	m_strDisplayTitle ;
};

#endif
