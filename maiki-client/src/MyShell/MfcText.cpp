#include "stdafx.h"
#include <afxocc.h>

void CWnd::SetWindowText(LPCTSTR lpszString)
{
	if ( m_pCtrlSite == NULL )
		::SetWindowText ( m_hWnd, lpszString ) ;
	else
		m_pCtrlSite->SetWindowText ( lpszString ) ;
}
