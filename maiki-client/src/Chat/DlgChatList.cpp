#include "stdafx.h"
#include "DlgChatList.h"
#include "ChatGui.h"
#include "BmpManager.h"

CDlgChatList::CDlgChatList(CWnd* pParent )
	: CBaseDialog(CDlgChatList::IDD, pParent)
{
}

CDlgChatList::~CDlgChatList()
{
}

void CDlgChatList::DoDataExchange(CDataExchange* pDX)
{
	CBaseDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_BTN_CLOSE, m_btnClose);
	DDX_Control(pDX, IDC_LIST_CHAT, m_lstChat);
}

BEGIN_MESSAGE_MAP(CDlgChatList, CBaseDialog)
	ON_WM_DESTROY()
	ON_WM_TIMER()
	ON_WM_CTLCOLOR()
	ON_WM_PAINT()
	ON_WM_ERASEBKGND()
	ON_BN_CLICKED(IDC_BTN_CLOSE, OnBtnClose)
END_MESSAGE_MAP()

LRESULT CDlgChatList::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	return CBaseDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgChatList::OnInitDialog()
{
	CBaseDialog::OnInitDialog();

	g_objChatGui.PlaceWnd(this, CDlgChatList::IDD);
	g_objChatGui.PlaceWnd(&m_btnClose, m_btnClose.GetDlgCtrlID());
	g_objChatGui.PlaceWnd(&m_lstChat, m_lstChat.GetDlgCtrlID());
	m_lstChat.Init();
	::SetTimer(m_hWnd, 1, 200, NULL);
	m_btnClose.SetImage("CSCloseico");

	CDib* pDib = g_objBmpManager.GetBmp("CSChatListGB01", 0, 2);
	if (pDib)
	{
		BMP_KEY key;
		key.byThird		= 0;
		key.bySecond	= 0;
		key.byFirst		= 8;
		HBITMAP hBmp = pDib->MakeBitmap(NULL);
		HRGN hRgn = ::CreateDibRgn(hBmp, ::GetDibSize(pDib), key);
		::SetWindowRgn(m_hWnd, hRgn, TRUE);
		::DeleteObject(hBmp);
		::DeleteObject(hRgn);
	}

	RECT rect;
	::GetWindowRect(m_hWnd, &rect);
	m_dibBk.Create(rect.right - rect.left, rect.bottom - rect.top, 24);
	if (pDib)
		pDib->Paste(&m_dibBk, 0, 0);

	return TRUE;
}

BOOL CDlgChatList::DestroyWindow()
{
	return CBaseDialog::DestroyWindow();
}

void CDlgChatList::OnDestroy()
{
	CBaseDialog::OnDestroy();
}

void CDlgChatList::OnTimer(UINT nIDEvent)
{
	if (::IsWindowVisible(m_hWnd))
	{
		if (nIDEvent == 1)
			m_lstChat.Refresh();
		CBaseDialog::OnTimer(nIDEvent);
	}
}

HBRUSH CDlgChatList::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	return CBaseDialog::OnCtlColor(pDC, pWnd, nCtlColor);
}

void CDlgChatList::OnPaint()
{
	CPaintDC dc(this);

	m_dibBk.Draw(dc, 0, 0);
}

BOOL CDlgChatList::OnEraseBkgnd(CDC* pDC)
{
	return CBaseDialog::OnEraseBkgnd(pDC);
}

void CDlgChatList::OnBtnClose()
{
	ShowWindow(SW_HIDE);
}
