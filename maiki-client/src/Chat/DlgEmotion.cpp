#include "stdafx.h"
#include "DlgEmotion.h"
#include "DlgChat.h"
#include "ChatGui.h"
#include "BmpManager.h"
#include "Dib.h"
#include <new>
#include <mmsystem.h>

CDlgEmotion::CDlgEmotion(CWnd* pParent )
	: CDialog(CDlgEmotion::IDD, pParent)
{
	m_pBkDib	= NULL;
	m_nPage		= 0;
	m_pOwner	= NULL;
	m_nPosX		= 0;
	m_nPosY		= 0;
	memset(m_setIcon, 0, sizeof(m_setIcon));
	m_nPageAmount	= 0;
	m_dwShowTime	= 0;
}

void CDlgEmotion::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_BTN_PREVPAGE, m_btnPrev);
	DDX_Control(pDX, IDC_BTN_NEXTPAGE, m_btnNext);
}

BEGIN_MESSAGE_MAP(CDlgEmotion, CDialog)
	ON_WM_DESTROY()
	ON_WM_KILLFOCUS()
	ON_WM_PAINT()
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_BTN_NEXTPAGE, OnBtnNextPage)
	ON_BN_CLICKED(IDC_BTN_PREVPAGE, OnBtnPrevPage)
	ON_WM_LBUTTONDOWN()
END_MESSAGE_MAP()

BOOL CDlgEmotion::OnInitDialog()
{
	CDialog::OnInitDialog();

	g_objChatGui.PlaceWnd(this, CDlgEmotion::IDD);
	g_objChatGui.PlaceWnd(&m_btnPrev, m_btnPrev.GetDlgCtrlID());
	g_objChatGui.PlaceWnd(&m_btnNext, m_btnNext.GetDlgCtrlID());
	m_btnPrev.SetImage("CSPgle");
	m_btnNext.SetImage("CSPgri");

	RECT rect;
	::GetWindowRect(m_hWnd, &rect);
	m_pBkDib = new (std::nothrow) CDib;
	m_pBkDib->Create(rect.right - rect.left, rect.bottom - rect.top, 24);

	CDib* pDib = g_objBmpManager.GetBmp("CSEmotionBG", 0, 2);
	if (pDib)
		pDib->Paste(m_pBkDib, 0, 0);

	BMP_KEY key;
	key.byThird		= 0;
	key.bySecond	= 0;
	key.byFirst		= 8;
	HBITMAP hBmp = pDib->MakeBitmap(NULL);
	HRGN hRgn = ::CreateDibRgn(hBmp, ::GetDibSize(pDib), key);
	::SetWindowRgn(m_hWnd, hRgn, TRUE);
	::DeleteObject(hBmp);
	::DeleteObject(hRgn);

	::SetTimer(m_hWnd, 1, 100, NULL);
	m_nPageAmount = g_objBmpManager.GetEmotionAmount(1) / 21;

	return TRUE;
}

void CDlgEmotion::OnDestroy()
{
	CDialog::OnDestroy();

	if (m_pBkDib)
	{
		try
		{
			delete m_pBkDib;
		}
		catch (...)
		{
		}
		m_pBkDib = NULL;
	}
}

void CDlgEmotion::OnKillFocus(CWnd* pNewWnd)
{
	CDialog::OnKillFocus(pNewWnd);
}

void CDlgEmotion::OnPaint()
{
	CPaintDC dc(this);

	RECT rect;
	::GetClientRect(m_hWnd, &rect);
	m_pBkDib->Draw(dc, &rect);
	dc.SetTextColor(0xFFFFFF);
	dc.SetBkMode(TRANSPARENT);

	CString str;
	str.Format("%d/%d", m_nPage + 1, m_nPageAmount + 1);
	dc.TextOut(5, 0x60, str, str.GetLength());
}

void CDlgEmotion::OnTimer(UINT nIDEvent)
{
	if (!::IsWindowVisible(m_hWnd))
		return;

	if (nIDEvent == 1)
	{
		POINT pt;
		::GetCursorPos(&pt);
		RECT rect;
		::GetWindowRect(m_hWnd, &rect);
		if (::PtInRect(&rect, pt))
			m_dwShowTime = ::timeGetTime();
		if (::timeGetTime() - m_dwShowTime >= 1000)
			ShowWindow(SW_HIDE);
	}
	else if (nIDEvent == 2)
	{
		CDib* pBg = g_objBmpManager.GetBmp("CSEmotionBG", 0, 2);
		if (pBg)
			pBg->Paste(m_pBkDib, 0, 0);

		int nAmount = g_objBmpManager.GetEmotionAmount(1);
		for (int n = 0; n < 21; n++)
			m_setIcon[n] = -1;

		int nEnd = nAmount;
		if (nAmount >= (m_nPage + 1) * 21)
			nEnd = (m_nPage + 1) * 21;

		RECT rcIcon = { 1, 1, 33, 33 };
		int nCol = 0;
		int* pIcon = m_setIcon;
		for (int i = m_nPage * 21; i < nEnd; i++)
		{
			if (nCol != 0 && nCol % 7 == 0)
			{
				rcIcon.left		= 1;
				rcIcon.right	= 33;
				::OffsetRect(&rcIcon, 0, 32);
				nCol = 0;
			}

			const char* pszTitle = g_objBmpManager.GetEmotionTitle(i, 1);
			int nFrameAmount = g_objBmpManager.GetFrameAmount(pszTitle, 1);
			std::string strTip = g_objBmpManager.GetEmotionTip(i);
			sscanf(pszTitle, "ICON%d_bmp", pIcon);

			int nFrame = 0;
			if (nFrameAmount > 1)
				nFrame = (::timeGetTime() / 200) % nFrameAmount;
			CDib* pDib = g_objBmpManager.GetBmp(pszTitle, nFrame, 1);
			if (pDib)
				pDib->Paste(m_pBkDib, rcIcon.left, rcIcon.top);

			POINT pt;
			::GetCursorPos(&pt);
			::ScreenToClient(m_hWnd, &pt);
			if (::PtInRect(&rcIcon, pt))
			{
				const char* pszTip = g_objBmpManager.GetEmotionTip(*pIcon);
				char szTip[255] = "";
				if (pszTip)
					strcpy(szTip, pszTip);
				char szCode[32] = "";
				sprintf(szCode, "#%02d", *pIcon);
				char szText[255] = "";
				sprintf(szText, "%s %s", szCode, szTip);

				CClientDC dc(this);
				CFont font;
				font.Attach(::CreateFont(12, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0x20, "宋体"));
				CFont* pOldFont = dc.SelectObject(&font);
				CSize size = dc.GetTextExtent(szText, strlen(szText));

				RECT rcScreen = rcIcon;
				ClientToScreen(&rcScreen);

				TIP_INFO tip;
				tip.strText	= szText;
				tip.rcItem	= rcScreen;
				tip.rcTip.left		= m_nPosX + pt.x;
				tip.rcTip.top		= m_nPosY + pt.y;
				tip.rcTip.right		= m_nPosX + pt.x + size.cx;
				tip.rcTip.bottom	= m_nPosY + pt.y + size.cy;
				((CDlgChat*)GetParent())->ShowTipInfo(tip);
				((CDlgChat*)GetParent())->m_bTip = 1;

				dc.SelectObject(pOldFont);
				::DeleteObject(font);
			}

			::OffsetRect(&rcIcon, 32, 0);
			nCol++;
			pIcon++;
		}

		rcIcon.left		= 1;
		rcIcon.top		= 1;
		rcIcon.right	= 0xE1;
		rcIcon.bottom	= 0x61;
		::InvalidateRect(m_hWnd, &rcIcon, FALSE);
	}

	CDialog::OnTimer(nIDEvent);
}

LRESULT CDlgEmotion::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if (message == WM_SHOWWINDOW)
	{
		if (wParam)
		{
			m_nPage = 0;
			::SetTimer(m_hWnd, 2, 1, NULL);
			m_dwShowTime = ::timeGetTime();
			return CDialog::WindowProc(message, wParam, lParam);
		}
		::KillTimer(m_hWnd, 2);
	}

	return CDialog::WindowProc(message, wParam, lParam);
}

void CDlgEmotion::OnBtnNextPage()
{
	int nAmount = g_objBmpManager.GetEmotionAmount(1);
	if ((m_nPage + 1) * 21 < nAmount)
		m_nPage = m_nPage + 1;

	RECT rect = { 0, 0x60, 0x32, 0x80 };
	::InvalidateRect(m_hWnd, &rect, TRUE);
}

void CDlgEmotion::OnBtnPrevPage()
{
	if (m_nPage > 0)
		m_nPage--;

	RECT rect = { 0, 0x60, 0x32, 0x80 };
	::InvalidateRect(m_hWnd, &rect, TRUE);
}

BOOL CDlgEmotion::PreTranslateMessage(MSG* pMsg)
{
	return CDialog::PreTranslateMessage(pMsg);
}

void CDlgEmotion::OnLButtonDown(UINT nFlags, CPoint point)
{
	RECT rect;
	::GetClientRect(m_hWnd, &rect);
	rect.bottom = rect.top + 0x60;
	if (::PtInRect(&rect, point))
	{
		int nIndex = (point.y / 32 * 7 + point.x / 32) % 21;
		int nIcon = m_setIcon[nIndex];
		if (nIcon != -1)
			::PostMessage(m_pOwner->m_hWnd, 0x52C, 1, nIcon);
	}

	CDialog::OnLButtonDown(nFlags, point);
}

BOOL CDlgEmotion::Create(UINT nIDTemplate, CWnd* pOwner, CWnd* pParentWnd)
{
	m_pOwner = pOwner;
	return CDialog::Create(nIDTemplate, pParentWnd);
}
