#include "stdafx.h"
#include "ChatButton.h"
#include "BmpManager.h"
#include "Dib.h"

CChatButton::CChatButton()
{
	m_bDown		= 0;
	m_pDibUp	= NULL;
	m_pDibDown	= NULL;
}

CChatButton::~CChatButton()
{
}

BEGIN_MESSAGE_MAP(CChatButton, CButton)
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_PAINT()
	ON_WM_CREATE()
	ON_WM_DESTROY()
	ON_WM_ERASEBKGND()
END_MESSAGE_MAP()

void CChatButton::OnLButtonDown(UINT nFlags, CPoint point)
{
	m_bDown = 1;
	Invalidate();

	CButton::OnLButtonDown(nFlags, point);
}

void CChatButton::OnLButtonUp(UINT nFlags, CPoint point)
{
	m_bDown = 0;
	Invalidate();

	CButton::OnLButtonUp(nFlags, point);
}

void CChatButton::Draw(HDC hdc)
{
	RECT rect;
	::GetClientRect(m_hWnd, &rect);

	if (!m_bDown)
	{
		if (m_pDibUp)
		{
			int nHeight = m_pDibUp->GetHeight();
			int nWidth = m_pDibUp->GetWidth();
			RECT rcDraw = { rect.left, rect.top, nWidth, nHeight };
			m_pDibUp->Draw(hdc, &rcDraw);
		}
	}
	else
	{
		if (m_pDibDown)
		{
			int nHeight = m_pDibDown->GetHeight();
			int nWidth = m_pDibDown->GetWidth();
			RECT rcDraw = { rect.left, rect.top, nWidth, nHeight };
			m_pDibDown->Draw(hdc, &rcDraw);
		}
	}
}

void CChatButton::OnPaint()
{
	CPaintDC dc(this);

	this->Draw(dc);
}

void CChatButton::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{
	CDC* pDC = GetDC();
	this->Draw(pDC->GetSafeHdc());
	ReleaseDC(pDC);
}

int CChatButton::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CButton::OnCreate(lpCreateStruct) == -1)
		return -1;

	return 0;
}

void CChatButton::OnDestroy()
{
	CButton::OnDestroy();

	m_pDibUp	= NULL;
	m_pDibDown	= NULL;
}

void CChatButton::SetDib(CDib* pDibUp, CDib* pDibDown)
{
	m_pDibUp	= pDibUp;
	m_pDibDown	= pDibDown;
}

BOOL CChatButton::OnEraseBkgnd(CDC* pDC)
{
	return FALSE;
}

void CChatButton::SetImage(const char* pszTitle)
{
	BMP_KEY key;
	key.byThird		= 0;
	key.bySecond	= 0;
	key.byFirst		= 8;

	RECT rect;
	::GetWindowRect(m_hWnd, &rect);
	ScreenToClient(&rect);

	CDib* pDibUp = g_objBmpManager.GetBmp(pszTitle, 0, 2);
	CDib* pDibDown = g_objBmpManager.GetBmp(pszTitle, 1, 2);
	this->SetDib(pDibUp, pDibDown);

	if (pDibUp)
	{
		HBITMAP hBmp = pDibUp->MakeBitmap(NULL);
		HRGN hRgn = ::CreateDibRgn(hBmp, ::GetDibSize(pDibUp), key);
		::SetWindowRgn(m_hWnd, hRgn, TRUE);
		::DeleteObject(hBmp);
		::DeleteObject(hRgn);
	}
}
