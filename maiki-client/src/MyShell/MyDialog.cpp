#include "stdafx.h"
#include "myshell.h"
#include "MyDialog.h"

#include "MyShellDlg.h"
#include "BaseFunc.h"
#include <algorithm>
#include <new>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CMyShellDlg* gpDlgShell ;

const UINT	WM_MYDIALOG_AFTERINIT	= 0x8D2 ;

const int	MYDIALOG_NOSHOW_A	= 0x265 ;
const int	MYDIALOG_NOSHOW_B	= 0x262 ;
const int	MYDIALOG_NOSHOW_C	= 0x146 ;
const int	MYDIALOG_NOSHOW_D	= 0x116 ;
const int	MYDIALOG_NOSHOW_E	= 0x2A6 ;

std::vector<DWORD>				CMyDialog::s_setShown ;
std::map<HWND, CMyDialog*>		CMyDialog::s_mapDlg ;
std::vector<DWORD>				CMyDialog::s_setSaved ;
std::map<DWORD, IDlgProxy*>		CMyDialog::s_mapProxy ;
std::vector<DLG_TASK*>			CMyDialog::s_setTask ;
std::vector<DWORD>				CMyDialog::s_setSliding ;
std::vector<CMyDialog*>			CMyDialog::s_setTop ;
std::vector<CMyDialog*>			CMyDialog::s_setKey ;
std::vector<CWnd*>				CMyDialog::s_setBottom ;
DWORD	CMyDialog::s_dwRestoreBegin	= 0 ;
DWORD	CMyDialog::s_dwSerialCount	= 0 ;
BOOL	CMyDialog::s_bRestore		= FALSE ;
BOOL	CMyDialog::s_bMouseMove		= FALSE ;

CMyDialog::CMyDialog(UINT nIDTemplate, CWnd* pParent )
	: CDialog(nIDTemplate, pParent)
{
	m_Pnt.x = 0 ;
	m_ptCursor.x = 0 ;
	m_ptDragPos.x = 0 ;
	m_Pnt.y = 0 ;
	m_ptCursor.y = 0 ;
	m_ptDragPos.y = 0 ;
	m_ptWnd.x = 0 ;
	m_ptWnd.y = 0 ;
	m_dwSlideBegin = 0 ;
	m_fSlideStep = 0 ;
	m_nSlideState = SLIDE_NONE ;
	m_nSlideFrom = 0 ;
	m_bShow = FALSE ;
	m_bDrag = FALSE ;
	m_bDragging = FALSE ;
	m_nIDD = nIDTemplate ;
	m_bIniPlaced = FALSE ;
	m_pParent = NULL ;
	m_nSlideTime = SLIDE_DEFAULT_TIME ;
	m_dwSerial = ++s_dwSerialCount ;
	m_bCreated = false ;
	m_nCmdShow = SW_SHOWNORMAL ;
	m_strBg = "" ;
	m_bSlideReset = FALSE ;
	m_rcPos = CRect ( 0, 0, 0, 0 ) ;
}

CMyDialog::~CMyDialog()
{
}


BEGIN_MESSAGE_MAP(CMyDialog, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_MOVE()
	ON_WM_MOUSEMOVE()
END_MESSAGE_MAP()

BOOL CMyDialog::DoCreate(UINT nIDTemplate, CWnd* pParent, bool bShow, bool bEnable)
{
	if ( m_bCreated )
		return TRUE ;

	m_bCreated = true ;
	BOOL bResult = CDialog::Create ( nIDTemplate, pParent ) ;
	if ( !bResult )
		return bResult ;

	this->AfterCreate () ;
	if ( bShow )
	{
		if ( m_rcPos.left != 0 || m_rcPos.top != 0 || m_rcPos.right != 0 || m_rcPos.bottom != 0 )
			this->SetDlgPos ( m_rcPos.left, m_rcPos.top, m_rcPos.right, m_rcPos.bottom ) ;
		CDialog::ShowWindow ( m_nCmdShow ) ;
		CDialog::ModifyStyle ( 0, WS_DISABLED, 0 ) ;
		m_bShow = bEnable ;
		CDialog::EnableWindow ( bEnable ) ;
		if ( bEnable )
			this->BringToTop () ;
		if ( s_setBottom.size () != 0 )
		{
			for ( unsigned int i = 0; i < s_setBottom.size (); i++ )
			{
				CWnd* pWnd = s_setBottom[i] ;
				if ( pWnd != NULL && pWnd->m_hWnd != NULL )
					pWnd->SetWindowPos ( &CWnd::wndBottom, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE | SWP_SHOWWINDOW ) ;
			}
		}
	}
	HWND hShell = ( gpDlgShell != NULL ) ? gpDlgShell->m_hWnd : NULL ;
	HWND hParent = ( pParent != NULL ) ? pParent->m_hWnd : NULL ;
	if ( hShell == hParent )
		s_mapDlg[this->GetSafeHwnd ()] = this ;
	return bResult ;
}

BOOL CMyDialog::Register(UINT nIDTemplate, CWnd* pParent, int nMode, int nReserved)
{
	if ( g_objFontScale.IsForceCreateWnd () && nMode != 0 )
		nMode = 0 ;
	m_nCreateMode = nMode ;
	if ( nMode == 0 )
		return this->DoCreate ( nIDTemplate, pParent, false, false ) ;
	m_nIDD = nIDTemplate ;
	m_pParent = pParent ;
	return TRUE ;
}

BOOL CMyDialog::EnableWindow(BOOL bEnable)
{
	if ( m_bCreated )
	{
		BOOL bResult = CDialog::EnableWindow ( bEnable ) ;
		if ( bEnable )
			this->BringToTop () ;
		if ( m_nCreateMode != 2 )
			return bResult ;
		if ( !bEnable && m_nSlideState == SLIDE_NONE )
		{
			CDialog::DestroyWindow () ;
			m_bCreated = false ;
		}
		return TRUE ;
	}
	if ( bEnable )
		this->DoCreate ( m_nIDD, m_pParent, true, true ) ;
	return TRUE ;
}

BOOL CMyDialog::ShowWindow(int nCmdShow)
{
	if ( m_bCreated )
		return CDialog::ShowWindow ( nCmdShow ) ;
	m_nCmdShow = nCmdShow ;
	return TRUE ;
}

BOOL CMyDialog::IsWindowEnabled()
{
	if ( m_bCreated )
		return CDialog::IsWindowEnabled () ;
	return FALSE ;
}

BOOL CMyDialog::IsWindowVisible()
{
	if ( m_bCreated )
		return ::IsWindowVisible ( m_hWnd ) ;
	return FALSE ;
}

LRESULT CMyDialog::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_DESTROY:
		m_bCreated = false ;
		s_mapDlg.erase ( m_hWnd ) ;
		break ;
	case WM_ENABLE:
		this->OnEnableDialog ( (BOOL)wParam ) ;
		break ;
	case WM_PAINT:
		{
			PAINTSTRUCT ps ;
			::BeginPaint ( m_hWnd, &ps ) ;
			::EndPaint ( m_hWnd, &ps ) ;
		}
		return 0 ;
	case WM_ERASEBKGND:
		return 1 ;
	case WM_DRAWITEM:
	case WM_NCPAINT:
		return 0 ;
	case WM_INITDIALOG:
		::PostMessage ( m_hWnd, WM_MYDIALOG_AFTERINIT, 0, 0 ) ;
		break ;
	case WM_COMMAND:
		if ( wParam == 1 || wParam == 2 )
			return 1 ;
		break ;
	case WM_TIMER:
		this->OnDragTimer () ;
		break ;
	case WM_LBUTTONDOWN:
		this->BeginDrag () ;
		this->MouseEvent ( LOWORD ( lParam ), HIWORD ( lParam ), 1 ) ;
		break ;
	case WM_RBUTTONDOWN:
		this->MouseEvent ( LOWORD ( lParam ), HIWORD ( lParam ), 1 ) ;
		break ;
	case WM_LBUTTONUP:
		this->EndDrag () ;
		break ;
	case WM_MYDIALOG_AFTERINIT:
		if ( m_strBg.size () != 0 )
		{
			g_objFontScale.WriteAni ( this, m_nIDD, m_strBg.c_str () ) ;
		}
		break ;
	}
	return CDialog::WindowProc(message, wParam, lParam);
}

BOOL CMyDialog::PreTranslateMessage(MSG* pMsg)
{
	if ( pMsg->message == WM_LBUTTONDOWN )
		this->BringToTop () ;
	return CDialog::PreTranslateMessage(pMsg);
}

void CMyDialog::BringToTop()
{
	if ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) ) == (CWnd*)gpDlgShell )
	{
		this->ArrangeTop () ;
		return ;
	}
	CWnd* pParent = CWnd::FromHandle ( ::GetParent ( m_hWnd ) ) ;
	if ( pParent != NULL && CWnd::FromHandle ( ::GetParent ( pParent->m_hWnd ) ) == (CWnd*)gpDlgShell )
		( ( CMyDialog* )pParent )->ArrangeTop () ;
}

void CMyDialog::ArrangeTop()
{
	HWND hWnd ;
	for ( unsigned int i = 0; i < s_setBottom.size (); i++ )
	{
		hWnd = ( s_setBottom[i] != NULL ) ? s_setBottom[i]->m_hWnd : NULL ;
		if ( hWnd == this->GetSafeHwnd () )
			return ;
	}
	for ( unsigned int i = 0; i < s_setTop.size (); i++ )
	{
		if ( s_setTop[i] == this )
		{
			CMyDialog* pDlg = s_setTop[i] ;
			s_setTop.erase ( s_setTop.begin () + i ) ;
			s_setTop.push_back ( pDlg ) ;
			::BringWindowToTop ( pDlg->m_hWnd ) ;
			return ;
		}
	}
	::BringWindowToTop ( m_hWnd ) ;
	for ( unsigned int i = 0; i < s_setTop.size (); i++ )
	{
		CMyDialog* pDlg = s_setTop[i] ;
		if ( pDlg != NULL && pDlg->m_hWnd != NULL && pDlg->m_bShow )
			::BringWindowToTop ( pDlg->m_hWnd ) ;
	}
}

void CMyDialog::OnMove(int x, int y)
{
	CDialog::OnMove(x, y);

	m_ptWnd.x = x ;
	m_ptWnd.y = y ;
}

HBRUSH CMyDialog::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode ( TRANSPARENT ) ;
	return g_StockBrush ;
}

BOOL CMyDialog::SlideStep(int nFrom, int nTo)
{
	int nSlideTime = m_nSlideTime ;
	if ( TimeGet () - m_dwSlideBegin > (DWORD)nSlideTime )
	{
		m_Pnt.y = m_ptWnd.y ;
		m_Pnt.x = m_ptWnd.x ;
		m_nSlideState = SLIDE_NONE ;
		m_dwSlideBegin = 0 ;
		CMyDialog::RemoveSliding ( m_dwSerial ) ;
		return TRUE ;
	}
	int* pPos ;
	if ( m_nSlideFrom == 1 || m_nSlideFrom == 2 )
		pPos = (int*)&m_Pnt.x ;
	else
		pPos = (int*)&m_Pnt.y ;
	m_fSlideStep = ( nTo - nFrom ) * 0.05f ;
	int nFrameTime = nSlideTime / 20 ;
	DWORD dwFrames = ( TimeGet () - m_dwSlideBegin ) / nFrameTime ;
	*pPos = (int)( dwFrames * m_fSlideStep + *pPos ) ;
	return FALSE ;
}

int CMyDialog::GetSlideOffset()
{
	RECT rect ;
	int nOffset ;
	this->GetDlgRect ( &rect ) ;
	if ( m_nSlideFrom == 1 )
		nOffset = rect.left - rect.right ;
	else if ( m_nSlideFrom == 2 )
		nOffset = CMyBitmap::GetScreenWidth () ;
	else if ( m_nSlideFrom == 3 )
		nOffset = rect.top - rect.bottom ;
	else if ( m_nSlideFrom == 4 )
		nOffset = CMyBitmap::GetScreenHeight () ;
#pragma warning(suppress: 4701)
	return nOffset ;
}

BOOL CMyDialog::Show()
{
	if ( g_objFontScale.m_bDisplayTitle && m_bShow && this->GetSafeHwnd () != NULL && this->GetSafeHwnd () == g_objFontScale.m_hTitleWnd )
	{
		char szTitle[256] = "" ;
		sprintf ( szTitle, "Dialog=[%s]", m_strBg.c_str () ) ;
		g_objFontScale.m_strDisplayTitle = "" ;
		char* pszTitle = szTitle ;
		if ( pszTitle != NULL )
			g_objFontScale.m_strDisplayTitle = pszTitle ;
	}
	if ( m_bSlideReset )
	{
		m_bSlideReset = FALSE ;
		m_dwSlideBegin = TimeGet () ;
	}
	int nOffset ;
	switch ( m_nSlideState )
	{
	case SLIDE_NONE:
		m_Pnt.x = m_ptWnd.x ;
		m_Pnt.y = m_ptWnd.y ;
		return FALSE ;
	case SLIDE_IN:
		if ( m_nSlideFrom == 1 || m_nSlideFrom == 2 )
		{
			nOffset = this->GetSlideOffset () ;
			m_Pnt.x = nOffset ;
			m_Pnt.y = m_ptWnd.y ;
			return this->SlideStep ( nOffset, m_ptWnd.x ) != FALSE ;
		}
		m_Pnt.x = m_ptWnd.x ;
		nOffset = this->GetSlideOffset () ;
		m_Pnt.y = nOffset ;
		return this->SlideStep ( nOffset, m_ptWnd.y ) != FALSE ;
	case SLIDE_OUT:
		if ( m_nSlideFrom == 1 || m_nSlideFrom == 2 )
		{
			nOffset = this->GetSlideOffset () ;
			if ( !this->SlideStep ( m_ptWnd.x, nOffset ) )
				return FALSE ;
		}
		else
		{
			nOffset = this->GetSlideOffset () ;
			if ( !this->SlideStep ( m_ptWnd.y, nOffset ) )
				return FALSE ;
		}
		if ( m_bShow )
			this->EnableWindow ( FALSE ) ;
		m_bShow = FALSE ;
		return FALSE ;
	}
	return FALSE ;
}

void CMyDialog::OnEnableDialog(BOOL bEnable)
{
	if ( bEnable )
	{
		if ( m_nSlideFrom != 0 )
		{
			m_bSlideReset = TRUE ;
			m_nSlideState = SLIDE_IN ;
			CMyDialog::AddSliding ( m_dwSerial ) ;
		}
		else
		{
			m_Pnt.x = m_ptWnd.x ;
			m_Pnt.y = m_ptWnd.y ;
		}
		m_bShow = TRUE ;
		CMyDialog::AddShown ( m_dwSerial, this ) ;
	}
	else
	{
		if ( m_bShow && m_nSlideFrom != 0 )
		{
			m_bSlideReset = TRUE ;
			m_nSlideState = SLIDE_OUT ;
			CMyDialog::AddSliding ( m_dwSerial ) ;
		}
		else
		{
			m_bShow = FALSE ;
			m_Pnt.x = m_ptWnd.x ;
			m_Pnt.y = m_ptWnd.y ;
		}
		CMyDialog::RemoveShown ( m_dwSerial, this ) ;
	}
}

BOOL CMyDialog::OnInitDialog()
{
	CDialog::OnInitDialog();

	m_bIniPlaced = g_objFontScale.Adjust ( this, m_nIDD ) ;
	if ( m_bDrag )
		::SetTimer ( m_hWnd, 1000, 10, NULL ) ;
	return TRUE;
}

void CMyDialog::BeginDrag()
{
	if ( m_bDrag && !m_bDragging )
	{
		CPoint pt ;
		::GetCursorPos ( &pt ) ;
		m_ptCursor = pt ;
		m_ptDragPos = m_Pnt ;
		m_bDragging = TRUE ;
	}
}

void CMyDialog::EndDrag()
{
	if ( m_bDrag && m_bDragging == TRUE )
		m_bDragging = FALSE ;
}

void CMyDialog::OnDragTimer()
{
	if ( m_bDrag && m_bDragging )
	{
		CPoint pt ;
		::GetCursorPos ( &pt ) ;
		RECT rect ;
		this->GetDlgRect ( &rect ) ;
		m_Pnt.x = pt.x + ( m_ptDragPos.x - m_ptCursor.x ) ;
		m_Pnt.y = pt.y + ( m_ptDragPos.y - m_ptCursor.y ) ;
		this->MoveWindow ( m_Pnt.x, m_Pnt.y, rect.right - rect.left, rect.bottom - rect.top, FALSE ) ;
	}
}

void CMyDialog::RemoveSliding(DWORD dwSerial)
{
	std::vector<DWORD>::iterator it = std::find ( s_setSliding.begin (), s_setSliding.end (), dwSerial ) ;
	if ( it != s_setSliding.end () )
		s_setSliding.erase ( it ) ;
}

BOOL CMyDialog::IsSliding(DWORD dwSerial)
{
	return std::find ( s_setSliding.begin (), s_setSliding.end (), dwSerial ) != s_setSliding.end () ;
}

void CMyDialog::AddSliding(DWORD dwSerial)
{
	if ( std::find ( s_setSliding.begin (), s_setSliding.end (), dwSerial ) == s_setSliding.end () )
		s_setSliding.push_back ( dwSerial ) ;
}

void CMyDialog::RemoveShown(DWORD dwSerial, CMyDialog* pDlg)
{
	std::vector<DWORD>::iterator it = std::find ( s_setShown.begin (), s_setShown.end (), dwSerial ) ;
	if ( it != s_setShown.end () )
		s_setShown.erase ( it ) ;
}

void CMyDialog::AddShown(DWORD dwSerial, CMyDialog* pDlg)
{
	if ( std::find ( s_setShown.begin (), s_setShown.end (), dwSerial ) == s_setShown.end () )
		s_setShown.push_back ( dwSerial ) ;
}

void CMyDialog::HideAll()
{
	std::vector<IDlgProxy*> setProxy ;
	for ( std::vector<DWORD>::iterator it = s_setShown.begin (); it != s_setShown.end (); it++ )
	{
		DWORD dwSerial = *it ;
		std::map<DWORD, IDlgProxy*>::iterator itProxy = s_mapProxy.find ( dwSerial ) ;
		if ( itProxy != s_mapProxy.end () )
		{
			s_setSaved.push_back ( dwSerial ) ;
			setProxy.push_back ( itProxy->second ) ;
		}
	}
	s_setShown.clear () ;
	for ( std::vector<IDlgProxy*>::iterator itp = setProxy.begin (); itp != setProxy.end (); itp++ )
		(*itp)->Close () ;
}

void CMyDialog::BeginRestore()
{
	s_bRestore = TRUE ;
	s_dwRestoreBegin = TimeGet () ;
}

void CMyDialog::ProcessRestore()
{
	if ( !s_bRestore )
		return ;
	if ( TimeGet () - s_dwRestoreBegin <= 300 )
		return ;

	DLG_TASK* pTask = CMyDialog::CreateTask ( 0, 0 ) ;
	for ( std::vector<DWORD>::iterator it = s_setSaved.begin (); it != s_setSaved.end (); it++ )
	{
		DWORD dwSerial = *it ;
		std::map<DWORD, IDlgProxy*>::iterator itProxy = s_mapProxy.find ( dwSerial ) ;
		if ( itProxy != s_mapProxy.end () )
			pTask->mapProxy[dwSerial] = itProxy->second ;
	}
	s_setSaved.clear () ;
	CMyDialog::QueueTask ( pTask ) ;
	s_bRestore = FALSE ;
}

void CMyDialog::AddProxy(DWORD dwSerial, IDlgProxy* pProxy)
{
	if ( s_mapProxy.find ( dwSerial ) == s_mapProxy.end () )
		s_mapProxy[dwSerial] = pProxy ;
}

void CMyDialog::DestroyProxies()
{
	for ( std::map<DWORD, IDlgProxy*>::iterator it = s_mapProxy.begin (); it != s_mapProxy.end (); it++ )
	{
		if ( it->second != NULL )
			::operator delete ( it->second ) ;
		it->second = NULL ;
	}
	s_mapProxy.clear () ;
}

DWORD CMyDialog::GetSerial()
{
	return m_dwSerial ;
}

DLG_TASK* CMyDialog::CreateTask(int nMode, int nDelay)
{
#pragma push_macro("new")
#undef new
	DLG_TASK* pTask = new (std::nothrow) DLG_TASK ( nMode, TimeGet () + nDelay + 300 ) ;
#pragma pop_macro("new")
	return pTask ;
}

void CMyDialog::AddTaskDlg(DLG_TASK* pTask, CMyDialog* pDlg)
{
	DWORD dwSerial = pDlg->GetSerial () ;
	std::map<DWORD, IDlgProxy*>::iterator itProxy = s_mapProxy.find ( dwSerial ) ;
	if ( itProxy != s_mapProxy.end () )
		pTask->mapProxy[pDlg->GetSerial ()] = itProxy->second ;
}

void CMyDialog::QueueTask(DLG_TASK* pTask)
{
	s_setTask.push_back ( pTask ) ;
}

void CMyDialog::ProcessTasks()
{
	if ( s_setTask.size () == 0 )
		return ;

	std::vector<DLG_TASK*>::iterator it = s_setTask.begin () ;
	while ( it != s_setTask.end () )
	{
		DLG_TASK* pTask = *it ;
		if ( TimeGet () < pTask->dwTime )
		{
			it++ ;
			continue ;
		}

		BOOL bCreated = FALSE ;
		std::map<DWORD, IDlgProxy*>::iterator itProxy ;
		for ( itProxy = pTask->mapProxy.begin (); itProxy != pTask->mapProxy.end (); itProxy++ )
		{
			if ( pTask->nMode == 0 )
			{
				CMyDialog* pDlg = itProxy->second->GetDialog () ;
				if ( pDlg == NULL || pDlg->m_hWnd == NULL )
				{
					pDlg->DoCreate ( pDlg->m_nIDD, pDlg->m_pParent, true, false ) ;
					bCreated = TRUE ;
				}
			}
		}
		if ( bCreated )
			return ;

		itProxy = pTask->mapProxy.begin () ;
		while ( itProxy != pTask->mapProxy.end () )
		{
			if ( CMyDialog::IsSliding ( itProxy->first ) )
			{
				itProxy++ ;
				continue ;
			}
			if ( pTask->nMode == 0 )
				itProxy->second->Open () ;
			else
				itProxy->second->Close () ;
			itProxy = pTask->mapProxy.erase ( itProxy ) ;
		}

		if ( pTask->mapProxy.size () == 0 )
		{
			delete pTask ;
			it = s_setTask.erase ( it ) ;
		}
		else
			it++ ;
	}
}

void CMyDialog::MoveWindow(int x, int y, int nWidth, int nHeight, BOOL bRepaint)
{
	if ( m_bCreated )
	{
		CDialog::MoveWindow ( x, y, nWidth, nHeight, bRepaint ) ;
		return ;
	}
	m_rcPos.left = x ;
	m_rcPos.top = y ;
	m_rcPos.right = nWidth ;
	m_rcPos.bottom = nHeight ;
}

void CMyDialog::MoveWindow(LPCRECT lpRect, BOOL bRepaint)
{
	if ( m_bCreated )
	{
		CDialog::MoveWindow ( lpRect, bRepaint ) ;
		return ;
	}
	m_rcPos.left = lpRect->left ;
	m_rcPos.top = lpRect->top ;
	m_rcPos.bottom = lpRect->bottom ;
	m_rcPos.right = lpRect->right ;
}

void CMyDialog::SetDlgPos(int x, int y, int cx, int cy)
{
	if ( !m_bCreated )
	{
		m_rcPos.left = x ;
		m_rcPos.top = y ;
		m_rcPos.bottom = cy ;
		m_rcPos.right = cx ;
		return ;
	}
	if ( m_bIniPlaced )
		return ;
	this->MoveWindow ( x, y, cx, cy, FALSE ) ;
	g_objFontScale.WritePos ( this, m_nIDD, x, y, cx, cy ) ;
}

void CMyDialog::GetDlgRect(LPRECT lpRect)
{
	if ( lpRect == NULL )
		return ;
	if ( m_bCreated )
	{
		::GetWindowRect ( m_hWnd, lpRect ) ;
		return ;
	}
	char szName[30] = "" ;
	sprintf ( szName, "#%d", m_nIDD ) ;
	DLGTEMPLATE* pTemplate = (DLGTEMPLATE*)::LoadResource ( NULL, ::FindResource ( NULL, szName, RT_DIALOG ) ) ;
	if ( pTemplate != NULL )
	{
		lpRect->left = pTemplate->x ;
		lpRect->top = pTemplate->y ;
		lpRect->right = pTemplate->cx + pTemplate->x ;
		lpRect->bottom = pTemplate->cy + pTemplate->y ;
	}
}

BOOL CMyDialog::IsAnyCaptureKey()
{
	for ( unsigned int i = 0; i < s_setKey.size (); i++ )
	{
		if ( s_setKey[i]->IsCaptureKey () )
			return TRUE ;
	}
	return FALSE ;
}

void CMyDialog::AddKeyDlg(CMyDialog* pDlg)
{
	if ( std::find ( s_setKey.begin (), s_setKey.end (), pDlg ) == s_setKey.end () )
		s_setKey.push_back ( pDlg ) ;
}

void CMyDialog::AddTopDlg(CMyDialog* pDlg)
{
	if ( std::find ( s_setTop.begin (), s_setTop.end (), pDlg ) == s_setTop.end () )
		s_setTop.push_back ( pDlg ) ;
}

void CMyDialog::OnMouseMove(UINT nFlags, CPoint point)
{
	s_bMouseMove = TRUE ;
	this->MouseEvent ( point.x, point.y, 0 ) ;

	CDialog::OnMouseMove(nFlags, point);
}

BOOL CALLBACK CMyDialog::EnumDlgProc(HWND hWnd, LPARAM lParam)
{
	std::map<HWND, CMyDialog*>& mapDlg = CMyDialog::GetDlgMap () ;
	std::map<HWND, CMyDialog*>::iterator it = mapDlg.find ( hWnd ) ;
	if ( it != mapDlg.end () && it->second != NULL )
		CMyDialog::AddDrawn ( *(std::list<CMyDialog*>*)lParam, it->second ) ;
	return TRUE ;
}

std::map<HWND, CMyDialog*>& CMyDialog::GetDlgMap()
{
	return s_mapDlg ;
}

void CMyDialog::ShowAll()
{
	std::list<CMyDialog*> setDlg ;
	setDlg.clear () ;
	::EnumChildWindows ( ( gpDlgShell != NULL ) ? gpDlgShell->m_hWnd : NULL, CMyDialog::EnumDlgProc, (LPARAM)&setDlg ) ;
	for ( std::list<CMyDialog*>::iterator it = setDlg.begin (); it != setDlg.end (); it++ )
	{
		CMyDialog* pDlg = *it ;
		if ( pDlg == NULL || pDlg->m_hWnd == NULL )
			continue ;
		if ( pDlg->m_nIDD == MYDIALOG_NOSHOW_A || pDlg->m_nIDD == MYDIALOG_NOSHOW_B || pDlg->m_nIDD == MYDIALOG_NOSHOW_C
				|| pDlg->m_nIDD == MYDIALOG_NOSHOW_D || pDlg->m_nIDD == MYDIALOG_NOSHOW_E )
			continue ;
		pDlg->Show () ;
	}
}

void CMyDialog::MouseEvent(int x, int y, int nEvent)
{
	POINT pt ;
	pt.x = x ;
	pt.y = y ;
	::ClientToScreen ( m_hWnd, &pt ) ;
	::ScreenToClient ( gpDlgShell->m_hWnd, &pt ) ;
	MouseSet ( pt.x, pt.y, nEvent ) ;
}

void CMyDialog::BeforeClose()
{
}

void CMyDialog::AfterOpen()
{
}

void CMyDialog::AfterCreate()
{
}

BOOL CMyDialog::IsCaptureKey()
{
	return FALSE ;
}
