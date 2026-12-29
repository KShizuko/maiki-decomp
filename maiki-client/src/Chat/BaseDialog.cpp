#include "stdafx.h"
#include "BaseDialog.h"
#include "ChatInfoManagerImp.h"

IMPLEMENT_DYNAMIC(CBaseDialog, CDialog)

CBaseDialog::CBaseDialog(UINT nIDTemplate, CWnd* pParent)
	: CDialog(nIDTemplate, pParent)
{
	m_bDrag		= 0;
	m_nOffsetX	= 0;
	m_nOffsetY	= 0;
}

void CBaseDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CBaseDialog, CDialog)
	ON_WM_TIMER()
	ON_WM_DESTROY()
	ON_WM_CAPTURECHANGED()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
END_MESSAGE_MAP()

void CBaseDialog::OnTimer(UINT nIDEvent)
{
	if (nIDEvent == 1000 && m_bDrag)
	{
		POINT pt;
		::GetCursorPos(&pt);

		static CPoint s_ptCursor(0, 0);
		s_ptCursor = pt;

		RECT rect;
		this->GetDragRect(&rect);
		m_rcDrag = rect;
		::OffsetRect(&m_rcDrag, pt.x - m_nOffsetX - rect.left, pt.y - m_nOffsetY - rect.top);

		HDC hdc = ::GetDC(NULL);
		if (!::EqualRect(&m_rcDrag, &m_rcFocus))
		{
			::DrawFocusRect(hdc, &m_rcFocus);
			m_rcFocus = m_rcDrag;
			::DrawFocusRect(hdc, &m_rcDrag);
		}
		::ReleaseDC(NULL, hdc);
		g_objChatInfoManager.Notify(0xC9, (DWORD)&m_rcDrag, 0);
	}

	CDialog::OnTimer(nIDEvent);
}

void CBaseDialog::OnDestroy()
{
	CDialog::OnDestroy();
}

void CBaseDialog::OnCaptureChanged(CWnd* pWnd)
{
	if (m_bDrag)
	{
		::ReleaseCapture();
		::KillTimer(m_hWnd, 1000);
		m_bDrag = 0;
	}

	CDialog::OnCaptureChanged(pWnd);
}

void CBaseDialog::OnLButtonDown(UINT nFlags, CPoint point)
{
	SetCapture();
	m_bDrag = 1;

	RECT rect;
	::GetWindowRect(m_hWnd, &rect);
	POINT pt = point;
	::ClientToScreen(m_hWnd, &pt);
	m_nOffsetX	= pt.x - rect.left;
	m_nOffsetY	= pt.y - rect.top;
	m_rcDrag	= rect;
	m_rcFocus	= rect;

	HDC hdc = ::GetDC(NULL);
	::DrawFocusRect(hdc, &m_rcFocus);
	::ReleaseDC(NULL, hdc);
	g_objChatInfoManager.Notify(0xC8, 0, 0);
	::SetTimer(m_hWnd, 1000, 1, NULL);

	CDialog::OnLButtonDown(nFlags, point);
}

void CBaseDialog::OnLButtonUp(UINT nFlags, CPoint point)
{
	if (m_bDrag)
	{
		::KillTimer(m_hWnd, 1000);
		m_bDrag = 0;

		HDC hdc = ::GetDC(NULL);
		::DrawFocusRect(hdc, &m_rcDrag);
		::ReleaseDC(NULL, hdc);
		MoveWindow(m_rcDrag.left, m_rcDrag.top, m_rcDrag.right - m_rcDrag.left, m_rcDrag.bottom - m_rcDrag.top, TRUE);
		g_objChatInfoManager.Notify(0xCA, 0, 0);
	}

	::ReleaseCapture();
	CDialog::OnLButtonUp(nFlags, point);
}

BOOL CBaseDialog::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_ENABLE && pMsg->wParam)
		::BringWindowToTop(m_hWnd);

	return CDialog::PreTranslateMessage(pMsg);
}

void CBaseDialog::GetDragRect(LPRECT lpRect)
{
	::GetWindowRect(m_hWnd, lpRect);
}
