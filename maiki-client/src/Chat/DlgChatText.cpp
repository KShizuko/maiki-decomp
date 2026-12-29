#include "stdafx.h"
#include "DlgChatText.h"
#include "BmpManager.h"
#include "BaseFunc.h"
#include "Dib.h"
#include <new>

int CChatEdit::LoadEmotion(int nIcon, CList<CDib*, CDib*>* pList, BOOL bItem)
{
	char szTitle[25] = "";
	sprintf(szTitle, "ICON%d_bmp", nIcon);

	int nType = bItem ? 3 : 1;
	int nAmount = g_objBmpManager.GetFrameAmount(szTitle, nType);
	for (int i = 0; i < nAmount; i++)
	{
		CDib* pSrc = g_objBmpManager.GetBmp(szTitle, i, nType);
		if (pSrc)
		{
			CDib* pDib = new (std::nothrow) CDib;
			pDib->Clone(pSrc);
			pList->AddTail(pDib);
		}
	}
	return nAmount;
}

void CChatEdit::OnTextChange(DWORD dwParam)
{
	char szText[2048];

	::SendMessage(m_hWnd, WM_GETTEXTLENGTH, 0, 0);
	int nLimit = ::SendMessage(m_hWnd, EM_GETLIMITTEXT, 0, 0);
	GetWindowText(szText, 2048);
	if (strlen(szText) > (UINT)nLimit)
	{
		szText[nLimit] = 0;
		if (::IsDBCSLeadByte(szText, nLimit - 1))
			szText[nLimit - 1] = 0;
		SetWindowText(szText);
		SetSel(nLimit, nLimit);
		this->ScrollToEnd(TRUE);
	}
}

CDlgChatText::CDlgChatText(CWnd* pParent )
	: CDialog(CDlgChatText::IDD, pParent)
{
	m_pBkDib = NULL;
	m_pOwner = NULL;
}

void CDlgChatText::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_RICHEDIT_TEXT, m_edit);
}

BEGIN_MESSAGE_MAP(CDlgChatText, CDialog)
	ON_WM_PAINT()
	ON_WM_SIZE()
END_MESSAGE_MAP()

BOOL CDlgChatText::OnAmbientProperty(COleControlSite* pSite, DISPID dispid, VARIANT* pvar)
{
	return CDialog::OnAmbientProperty(pSite, dispid, pvar);
}

BOOL CDlgChatText::OnInitDialog()
{
	CDialog::OnInitDialog();

	m_edit.SetTransparent(TRUE);

	CHAT_TEXT_FORMAT format;
	memset(&format, 0, sizeof(format));
	format.dwMask = 0x40000000;

	LOGFONT lf;
	m_edit.GetDefaultLogFont(&lf);
	m_edit.GetDefaultFormat(&format);
	m_edit.SetDefaultLogFont(lf, 0x00A0F0FF);
	m_edit.ResetFormat();
	m_edit.SetNotify(&m_edit);

	return TRUE;
}

void CDlgChatText::OnPaint()
{
	CPaintDC dc(this);

	RECT rect;
	::GetClientRect(m_hWnd, &rect);
	m_pBkDib->Draw(dc, &rect);
	if (m_pOwner)
		m_edit.SetBkDib(m_pOwner->GetSafeHwnd(), m_pBkDib, 0);
}

void CDlgChatText::OnSize(UINT nType, int cx, int cy)
{
	CDialog::OnSize(nType, cx, cy);

	RECT rect;
	::GetClientRect(m_hWnd, &rect);
	if (m_edit.GetSafeHwnd())
		m_edit.MoveWindow(rect.left, rect.top, rect.right - rect.left, rect.bottom - rect.top, TRUE);
}

HWND CDlgChatText::GetEditHwnd()
{
	return m_edit.GetSafeHwnd();
}

CWnd* CDlgChatText::SetEditFocus()
{
	return m_edit.SetFocus();
}

void CDlgChatText::SetBkDib(CDib* pDib)
{
	m_pBkDib = pDib;
}

BOOL CDlgChatText::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_KEYDOWN && pMsg->wParam == VK_RETURN)
		GetParent()->PostMessage(0x52C, 2, 0);

	return CDialog::PreTranslateMessage(pMsg);
}

LRESULT CDlgChatText::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if (message == WM_COMMAND && (wParam == 1 || wParam == 2))
		return 1;

	return CDialog::WindowProc(message, wParam, lParam);
}
