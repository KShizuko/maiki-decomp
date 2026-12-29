#include "stdafx.h"
#include "DlgChatTip.h"
#include "ChatRichEdit.h"
#include "BmpManager.h"
#include "Dib.h"
#include <new>

CDlgChatTip::CDlgChatTip(CWnd* pParent )
	: CDialog(CDlgChatTip::IDD, pParent)
{
	memset(m_szText, 0, sizeof(m_szText));
	m_pBkDib = NULL;
}

BEGIN_MESSAGE_MAP(CDlgChatTip, CDialog)
	ON_WM_PAINT()
	ON_WM_DESTROY()
END_MESSAGE_MAP()

BOOL CDlgChatTip::OnInitDialog()
{
	CDialog::OnInitDialog();

	RECT rect;
	::GetWindowRect(m_hWnd, &rect);

	m_pBkDib = new (std::nothrow) CDib;
	m_pBkDib->Create(rect.right - rect.left, rect.bottom - rect.top, 24);

	CDib* pDib = g_objBmpManager.GetBmp("CSChatsuspend", 0, 2);
	if (pDib)
		pDib->Paste(m_pBkDib, 0, 0);

	return TRUE;
}

void CDlgChatTip::SetText(const char* pszText)
{
	if (pszText)
	{
		memset(m_szText, 0, sizeof(m_szText));
		strcpy(m_szText, pszText);
		Invalidate(FALSE);
	}
}

void CDlgChatTip::OnDestroy()
{
	CDialog::OnDestroy();

	if (m_pBkDib)
	{
		delete m_pBkDib;
		m_pBkDib = NULL;
	}
}

void CDlgChatTip::OnPaint()
{
	CPaintDC dc(this);

	RECT rect;
	::GetClientRect(m_hWnd, &rect);
	m_pBkDib->Draw(dc, &rect);

	CFont font;
	font.Attach(::CreateFont(12, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0x20, "宋体"));
	CFont* pOldFont = dc.SelectObject(&font);
	dc.TextOut(rect.left + 2, rect.top + 2, CString(m_szText));
	dc.SelectObject(pOldFont);
	dc.SetBkMode(TRANSPARENT);
	::DeleteObject(font);
}
