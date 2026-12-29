#include "stdafx.h"
#include "DlgChat.h"
#include "ChatInfoManagerImp.h"
#include "ChatGui.h"
#include "BmpManager.h"
#include "BaseFunc.h"
#include "Dib.h"
#include <new>
#include <mmsystem.h>

CDlgChat::CDlgChat(CWnd* pParent )
	: CBaseDialog(CDlgChat::IDD, pParent)
{
	m_dwLook		= 0x2711;
	m_bTip			= 0;
	m_dwInfoTime	= 0;
	m_bShowInfo		= 0;
	m_nType = 0, m_pBkDib = NULL, m_dwUnused720 = 0;
	g_objChatInfoManager.AddNotify(this);
}

CDlgChat::~CDlgChat()
{
	g_objChatInfoManager.RemoveNotify(this);
}

void CDlgChat::DoDataExchange(CDataExchange* pDX)
{
	CBaseDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_BTN_ADDR, m_btnAddr);
	DDX_Control(pDX, IDC_STATIC_SELFTITLE, m_staSelfTitle);
	DDX_Control(pDX, IDC_STATIC_TARGETTITLE, m_staTargetTitle);
	DDX_Control(pDX, IDC_BTN_TRADE, m_btnTrade);
	DDX_Control(pDX, IDC_BTN_DETAIL, m_btnDetail);
	DDX_Control(pDX, IDC_STATIC_LEVELVALUE, m_staLevelValue);
	DDX_Control(pDX, IDC_STATIC_LEVEL, m_staLevel);
	DDX_Control(pDX, IDC_STATIC_MATE, m_staMate);
	DDX_Control(pDX, IDC_STATIC_POWERVALUE, m_staPowerValue);
	DDX_Control(pDX, IDC_STATIC_POWER, m_staPower);
	DDX_Control(pDX, IDC_STATIC_FAMILY, m_staFamily);
	DDX_Control(pDX, IDC_STATIC_LEGION, m_staLegion);
	DDX_Control(pDX, IDC_STATIC_INPUT, m_staInput);
	DDX_Control(pDX, IDC_STATIC_OUTPUT, m_staOutput);
	DDX_Control(pDX, IDC_BTN_CLOSE2, m_btnClose2);
	DDX_Control(pDX, IDC_STATIC_SELFFACE, m_staSelfFace);
	DDX_Control(pDX, IDC_STATIC_TARGETFACE, m_staTargetFace);
	DDX_Control(pDX, IDC_STATIC_TITLE, m_staTitle);
	DDX_Control(pDX, IDC_BTN_HELP, m_btnHelp);
	DDX_Control(pDX, IDC_BTN_CLOSE, m_btnClose);
	DDX_Control(pDX, IDC_BTN_LOG, m_btnLog);
	DDX_Control(pDX, IDC_BTN_SEND, m_btnSend);
	DDX_Control(pDX, IDC_BTN_EMOTION, m_btnEmotion);
	DDX_Control(pDX, IDC_BTN_BLACKLIST, m_btnBlacklist);
}

BEGIN_MESSAGE_MAP(CDlgChat, CBaseDialog)
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_BTN_SEND, OnBtnSend)
	ON_BN_CLICKED(IDC_BTN_EMOTION, OnBtnEmotion)
	ON_BN_CLICKED(IDC_BTN_LOG, OnBtnLog)
	ON_BN_CLICKED(IDC_BTN_BLACKLIST, OnBtnBlacklist)
	ON_BN_CLICKED(IDC_BTN_ADDR, OnBtnAddr)
	ON_WM_ERASEBKGND()
	ON_BN_CLICKED(IDC_BTN_HELP, OnBtnHelp)
	ON_BN_CLICKED(IDC_BTN_CLOSE, OnBtnClose)
	ON_WM_MOVE()
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDC_BTN_CLOSE2, OnBtnClose2)
	ON_BN_CLICKED(IDC_BTN_DETAIL, OnBtnDetail)
	ON_WM_PAINT()
	ON_BN_CLICKED(IDC_BTN_TRADE, OnBtnTrade)
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_PAINT()
	ON_WM_MOUSEMOVE()
	ON_WM_CAPTURECHANGED()
	ON_WM_DESTROY()
END_MESSAGE_MAP()

BOOL CDlgChat::OnInitDialog()
{
	CBaseDialog::OnInitDialog();

	g_objChatGui.PlaceWnd(this, CDlgChat::IDD);
	g_objChatGui.PlaceWnd(&m_btnLog, m_btnLog.GetDlgCtrlID());
	g_objChatGui.PlaceWnd(&m_btnSend, m_btnSend.GetDlgCtrlID());
	g_objChatGui.PlaceWnd(&m_btnEmotion, m_btnEmotion.GetDlgCtrlID());
	g_objChatGui.PlaceWnd(&m_btnBlacklist, m_btnBlacklist.GetDlgCtrlID());
	g_objChatGui.PlaceWnd(&m_btnHelp, m_btnHelp.GetDlgCtrlID());
	g_objChatGui.PlaceWnd(&m_btnClose, m_btnClose.GetDlgCtrlID());
	g_objChatGui.PlaceWnd(&m_btnClose2, m_btnClose2.GetDlgCtrlID());
	g_objChatGui.PlaceWnd(&m_staOutput, m_staOutput.GetDlgCtrlID());
	g_objChatGui.PlaceWnd(&m_staInput, m_staInput.GetDlgCtrlID());
	g_objChatGui.PlaceWnd(&m_staSelfFace, m_staSelfFace.GetDlgCtrlID());
	g_objChatGui.PlaceWnd(&m_staTargetFace, m_staTargetFace.GetDlgCtrlID());
	g_objChatGui.PlaceWnd(&m_staTitle, m_staTitle.GetDlgCtrlID());
	g_objChatGui.PlaceWnd(&m_staLegion, m_staLegion.GetDlgCtrlID());
	g_objChatGui.PlaceWnd(&m_staFamily, m_staFamily.GetDlgCtrlID());
	g_objChatGui.PlaceWnd(&m_staPower, m_staPower.GetDlgCtrlID());
	g_objChatGui.PlaceWnd(&m_staPowerValue, m_staPowerValue.GetDlgCtrlID());
	g_objChatGui.PlaceWnd(&m_staLevel, m_staLevel.GetDlgCtrlID());
	g_objChatGui.PlaceWnd(&m_staLevelValue, m_staLevelValue.GetDlgCtrlID());
	g_objChatGui.PlaceWnd(&m_staMate, m_staMate.GetDlgCtrlID());
	g_objChatGui.PlaceWnd(&m_btnDetail, m_btnDetail.GetDlgCtrlID());
	g_objChatGui.PlaceWnd(&m_btnTrade, m_btnTrade.GetDlgCtrlID());
	g_objChatGui.PlaceWnd(&m_staTargetTitle, m_staTargetTitle.GetDlgCtrlID());
	g_objChatGui.PlaceWnd(&m_staSelfTitle, m_staSelfTitle.GetDlgCtrlID());
	g_objChatGui.PlaceWnd(&m_btnAddr, m_btnAddr.GetDlgCtrlID());

	m_dlgOutput.Create(CDlgChatText::IDD, this);
	m_dlgOutput.SetWindowPos(&CWnd::wndNoTopMost, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE);
	m_dlgOutput.ShowWindow(SW_SHOW);
	m_dlgInput.Create(CDlgChatText::IDD, this);
	m_dlgInput.ShowWindow(SW_SHOW);
	::SendMessage(m_dlgInput.m_edit.m_hWnd, EM_EXLIMITTEXT, 0, 0xFF);
	m_dlgInput.SetWindowPos(&CWnd::wndNoTopMost, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE);
	m_dlgInput.m_edit.m_fScale = 0.8f;
	::SendMessage(m_dlgOutput.m_edit.m_hWnd, EM_SETREADONLY, 1, 0);

	CDib* pDibOutput = g_objBmpManager.GetBmp("chatbk", 0, 2);
	CDib* pDibInput = g_objBmpManager.GetBmp("chatbk", 0, 2);
	m_dlgOutput.SetBkDib(pDibOutput);
	m_dlgInput.SetBkDib(pDibInput);
	m_dlgOutput.m_pOwner	= this;
	m_dlgInput.m_pOwner		= this;

	RECT rect;
	::GetWindowRect(m_staOutput.m_hWnd, &rect);
	ScreenToClient(&rect);
	m_dlgOutput.MoveWindow(rect.left, rect.top, rect.right - rect.left, rect.bottom - rect.top, TRUE);
	::GetWindowRect(m_staInput.m_hWnd, &rect);
	ScreenToClient(&rect);
	m_dlgInput.MoveWindow(rect.left, rect.top, rect.right - rect.left, rect.bottom - rect.top, TRUE);

	CDib* pDib = g_objBmpManager.GetBmp("CSBottomBG", 0, 2);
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

	::GetClientRect(m_hWnd, &rect);
	m_pBkDib = new (std::nothrow) CDib;
	m_pBkDib->Create(rect.right - rect.left, rect.bottom - rect.top, 24);
	if (pDib)
		pDib->Paste(m_pBkDib, 0, 0);

	m_btnLog.SetImage("CSDialog");
	m_btnSend.SetImage("CSSend");
	m_btnEmotion.SetImage("CSEmotion");
	m_btnBlacklist.SetImage("CSBlacklist");
	m_btnHelp.SetImage("CSHelp");
	m_btnClose.SetImage("CSCloseico");
	m_btnClose2.SetImage("CSClose");
	m_btnDetail.SetImage("CSChatparticular");
	m_btnTrade.SetImage("CSTrade");
	m_btnAddr.SetImage("Addr_jrtxl");

	m_dlgEmotion.Create(CDlgEmotion::IDD, this, NULL);
	m_dlgTip.Create(CDlgChatTip::IDD, this);
	m_dlgInput.SetEditFocus();

	::SetTimer(m_hWnd, 1, 200, NULL);
	::SetTimer(m_hWnd, 3, 200, NULL);
	this->Refresh();
	if (m_bShowInfo)
		this->ShowInfo();

	return FALSE;
}

int CDlgChat::GetFocusState()
{
	HWND hWnd = CWnd::GetFocus()->GetSafeHwnd();
	if (hWnd == m_dlgInput.GetEditHwnd())
		return 1;

	if (hWnd == m_dlgOutput.GetEditHwnd()
		|| hWnd == m_staSelfFace.GetSafeHwnd()
		|| hWnd == m_staTargetFace.GetSafeHwnd()
		|| hWnd == m_staTitle.GetSafeHwnd()
		|| hWnd == m_btnHelp.GetSafeHwnd()
		|| hWnd == m_btnClose.GetSafeHwnd()
		|| hWnd == m_btnLog.GetSafeHwnd()
		|| hWnd == m_btnSend.GetSafeHwnd()
		|| hWnd == m_btnEmotion.GetSafeHwnd()
		|| hWnd == m_btnBlacklist.GetSafeHwnd()
		|| hWnd == m_btnClose2.GetSafeHwnd()
		|| hWnd == m_staLegion.GetSafeHwnd()
		|| hWnd == m_staFamily.GetSafeHwnd()
		|| hWnd == m_staPower.GetSafeHwnd()
		|| hWnd == m_staPowerValue.GetSafeHwnd()
		|| hWnd == m_staLevel.GetSafeHwnd()
		|| hWnd == m_staLevelValue.GetSafeHwnd()
		|| hWnd == m_staMate.GetSafeHwnd()
		|| hWnd == m_btnDetail.GetSafeHwnd()
		|| hWnd == m_btnTrade.GetSafeHwnd()
		|| hWnd == m_staSelfTitle.GetSafeHwnd()
		|| hWnd == m_staTargetTitle.GetSafeHwnd()
		|| hWnd == m_btnAddr.GetSafeHwnd()
		|| hWnd == this->GetSafeHwnd())
		return 2;

	return 0;
}

void CDlgChat::OnReturn()
{
}

void CDlgChat::SetLook(DWORD dwLook)
{
	m_dwLook = dwLook;
}

DWORD CDlgChat::GetLook()
{
	return m_dwLook;
}

void CDlgChat::Init(const char* pszName, DWORD dwLook, int eChatType)
{
	this->SetName(pszName);
	this->SetLook(dwLook);
	this->SetType(eChatType);
}

void CDlgChat::OnLButtonDown(UINT nFlags, CPoint point)
{
	CBaseDialog::OnLButtonDown(nFlags, point);
}

void CDlgChat::OnLButtonUp(UINT nFlags, CPoint point)
{
	CBaseDialog::OnLButtonUp(nFlags, point);
}

void CDlgChat::OnPaint()
{
	CPaintDC dc(this);

	RECT rect;
	::GetClientRect(m_hWnd, &rect);
	m_pBkDib->Draw(dc, &rect);

	char szFace[25] = "";
	sprintf(szFace, "Face%d_bmp", g_objChatInfoManager.GetHeroFace());

	CDib* pDibTitleTarget = NULL;
	CDib* pDibTitleSelf = NULL;
	if (m_nType == E_CHATTYPE_PRIVATE)
	{
		MAP_CHATINFO::iterator it = g_objChatInfoManager.m_setChatInfo[E_CHATTYPE_PRIVATE].find(m_strName);
		if (it != g_objChatInfoManager.m_setChatInfo[E_CHATTYPE_PRIVATE].end())
		{
			CChatInfo* pInfo = it->second;
			if (pInfo && pInfo->GetData())
			{
				if ((int)pInfo->m_info.dwInfo[3] > 0)
				{
					std::string strTitle;
					this->GetTitleBmp(pInfo->m_info.dwInfo[3], strTitle);
					if (strTitle.size() > 0)
						pDibTitleTarget = g_objBmpManager.GetBmp(strTitle.c_str(), 0, 2);
				}
				if ((int)pInfo->m_info.dwInfo[4] > 0)
				{
					std::string strTitle;
					this->GetTitleBmp(pInfo->m_info.dwInfo[4], strTitle);
					if (strTitle.size() > 0)
						pDibTitleSelf = g_objBmpManager.GetBmp(strTitle.c_str(), 0, 2);
				}
			}
		}
	}

	RECT rcFace;
	CDib* pDibFace = g_objBmpManager.GetBmp(szFace, 0, 0);
	if (pDibFace)
	{
		::GetWindowRect(m_staSelfFace.m_hWnd, &rcFace);
		ScreenToClient(&rcFace);
		if (pDibTitleSelf)
			pDibTitleSelf->Paste(pDibFace, 0x57, 0x5F);
		pDibFace->Draw(dc, rcFace.left, rcFace.top);
	}

	CDib* pDibTarget = NULL;
	if (m_nType == E_CHATTYPE_PRIVATE)
	{
		sprintf(szFace, "Face%d_bmp", g_objChatInfoManager.GetLook(m_strName.c_str(), E_CHATTYPE_PRIVATE) + 10000);
		pDibTarget = g_objBmpManager.GetBmp(szFace, 0, 0);
	}
	else if (m_nType == E_CHATTYPE_TEAM)
	{
		pDibTarget = g_objBmpManager.GetBmp("CSCaptain", 0, 2);
	}
	if (pDibTarget)
	{
		::GetWindowRect(m_staTargetFace.m_hWnd, &rcFace);
		ScreenToClient(&rcFace);
		if (pDibTitleTarget)
			pDibTitleTarget->Paste(pDibTarget, 0x57, 0x5F);
		pDibTarget->Draw(dc, rcFace.left, rcFace.top);
	}

	char szText[255] = "";
	::GetWindowRect(m_staTitle.m_hWnd, &rect);
	ScreenToClient(&rect);
	if (m_nType == E_CHATTYPE_PRIVATE)
		sprintf(szText, g_objChatInfoManager.GetString(E_STR_CHATWITH), m_strName.c_str(), g_objChatInfoManager.GetHeroName());
	else
		sprintf(szText, g_objChatInfoManager.GetString(E_STR_CHATWITH), g_objChatInfoManager.GetString(E_STR_TEAM),
			g_objChatInfoManager.GetHeroName());
	SetWindowText(szText);
	dc.SetBkMode(TRANSPARENT);
	dc.SetTextColor(0xFFFFFF);
	dc.TextOut(rect.top, rect.left, CString(szText));

	if (m_nType == E_CHATTYPE_PRIVATE)
	{
		MAP_CHATINFO::iterator it = g_objChatInfoManager.m_setChatInfo[E_CHATTYPE_PRIVATE].find(m_strName);
		if (it != g_objChatInfoManager.m_setChatInfo[E_CHATTYPE_PRIVATE].end())
		{
			CChatInfo* pInfo = it->second;
			if (pInfo && pInfo->GetData())
			{
				dc.SetTextColor(0x0B0526D);

				char szInfo[255] = "";
				if (strcmp(pInfo->m_info.strInfo[0].c_str(), "") != 0)
				{
					sprintf(szInfo, g_objChatInfoManager.GetString(E_STR_KNIGHTAGE), pInfo->m_info.strInfo[0].c_str());
					::GetWindowRect(m_staLegion.m_hWnd, &rect);
					ScreenToClient(&rect);
					dc.TextOut(rect.left, rect.top, CString(szInfo));
				}
				if (strcmp(pInfo->m_info.strInfo[1].c_str(), "") != 0)
				{
					memset(szInfo, 0, sizeof(szInfo));
					sprintf(szInfo, g_objChatInfoManager.GetString(E_STR_FAMILY), pInfo->m_info.strInfo[1].c_str());
					::GetWindowRect(m_staFamily.m_hWnd, &rect);
					ScreenToClient(&rect);
					dc.TextOut(rect.left, rect.top, CString(szInfo));
				}

				CDib* pDib = g_objBmpManager.GetBmp("CSChatBeffectiveness", 0, 2);
				if (pDib)
				{
					::GetWindowRect(m_staPower.m_hWnd, &rcFace);
					ScreenToClient(&rcFace);
					pDib->Draw(dc, rcFace.left, rcFace.top);
				}
				memset(szInfo, 0, sizeof(szInfo));
				_itoa(pInfo->m_info.dwInfo[1], szInfo, 10);
				::GetWindowRect(m_staPowerValue.m_hWnd, &rect);
				ScreenToClient(&rect);
				dc.TextOut(rect.left, rect.top, CString(szInfo));

				pDib = g_objBmpManager.GetBmp("CSChatgrade", 0, 2);
				if (pDib)
				{
					::GetWindowRect(m_staLevel.m_hWnd, &rcFace);
					ScreenToClient(&rcFace);
					pDib->Draw(dc, rcFace.left, rcFace.top);
				}
				memset(szInfo, 0, sizeof(szInfo));
				_itoa(pInfo->m_info.dwInfo[2], szInfo, 10);
				::GetWindowRect(m_staLevelValue.m_hWnd, &rect);
				ScreenToClient(&rect);
				dc.TextOut(rect.left, rect.top, CString(szInfo));

				pDib = g_objBmpManager.GetBmp(strcmp(g_objChatInfoManager.GetHeroName(), pInfo->m_info.strInfo[2].c_str()) ? "CSChathearts1"
					: "CSChathearts2", 0, 2);
				if (pDib)
				{
					BMP_KEY key;
					key.byThird		= 0;
					key.bySecond	= 0;
					key.byFirst		= 8;
					HBITMAP hBmp = pDib->MakeBitmap(NULL);
					HRGN hRgn = ::CreateDibRgn(hBmp, ::GetDibSize(pDib), key);
					::SetWindowRgn(m_staMate.m_hWnd, hRgn, TRUE);
					::DeleteObject(hBmp);
					::DeleteObject(hRgn);
					::GetWindowRect(m_staMate.m_hWnd, &rcFace);
					ScreenToClient(&rcFace);
					pDib->Draw(dc, rcFace.left, rcFace.top);
				}
			}
			m_btnDetail.ShowWindow(SW_SHOW);
			m_btnTrade.ShowWindow(SW_SHOW);
		}
	}
	else
	{
		m_btnDetail.ShowWindow(SW_HIDE);
		m_btnTrade.ShowWindow(SW_HIDE);
	}

	m_btnAddr.ShowWindow(g_objChatInfoManager.GetFlag() ? SW_SHOW : SW_HIDE);
	::InvalidateRect(m_btnSend.m_hWnd, NULL, TRUE);
	::InvalidateRect(m_btnHelp.m_hWnd, NULL, TRUE);
	::InvalidateRect(m_btnTrade.m_hWnd, NULL, TRUE);
	::InvalidateRect(m_btnAddr.m_hWnd, NULL, TRUE);
}

void CDlgChat::OnMouseMove(UINT nFlags, CPoint point)
{
	CBaseDialog::OnMouseMove(nFlags, point);
}

void CDlgChat::OnTimer(UINT nIDEvent)
{
	if (nIDEvent == 1)
	{
		if (m_bTip)
		{
			POINT pt;
			::GetCursorPos(&pt);
			if (!::PtInRect(&m_tip.rcItem, pt))
			{
				m_bTip = 0;
				m_tip.Reset();
				m_dlgTip.ShowWindow(SW_HIDE);
			}
		}
	}
	else if (nIDEvent == 2)
	{
		if (::timeGetTime() - m_dwInfoTime > 10000)
		{
			CHAT_NOTIFY_INFO info;
			info.nType = m_nType;
			strcpy(info.szName, m_strName.c_str());
			g_objChatInfoManager.Notify(0xD1, 0, (DWORD)&info);
			m_dwInfoTime = 0;
			::KillTimer(m_hWnd, 2);
		}
	}
	else if (nIDEvent == 3)
	{
		if (::IsWindowVisible(m_hWnd))
		{
			POINT pt;
			::GetCursorPos(&pt);
			RECT rect;
			::GetWindowRect(m_staMate.m_hWnd, &rect);
			if (::PtInRect(&rect, pt))
			{
				MAP_CHATINFO::iterator it = g_objChatInfoManager.m_setChatInfo[m_nType].find(m_strName);
				if (it != g_objChatInfoManager.m_setChatInfo[m_nType].end())
				{
					CChatInfo* pInfo = it->second;
					if (pInfo && pInfo->GetData())
					{
						char szText[256];
						strcpy(szText, pInfo->m_info.strInfo[2].c_str());
						strcpy(szText, g_objChatInfoManager.GetHeroName());
						if (strcmp(g_objChatInfoManager.GetHeroName(), pInfo->m_info.strInfo[2].c_str()) != 0)
							this->ShowTip(pt, rect, pInfo->m_info.strInfo[2].c_str());
					}
				}
			}

			::GetWindowRect(m_staSelfTitle.m_hWnd, &rect);
			if (::PtInRect(&rect, pt))
			{
				MAP_CHATINFO::iterator it = g_objChatInfoManager.m_setChatInfo[m_nType].find(m_strName);
				if (it != g_objChatInfoManager.m_setChatInfo[m_nType].end())
				{
					CChatInfo* pInfo = it->second;
					if (pInfo && pInfo->GetData())
					{
						char szText[255] = "";
						if (this->GetTitleText(pInfo->m_info.dwInfo[4], szText))
							this->ShowTip(pt, rect, szText);
					}
				}
			}

			::GetWindowRect(m_staTargetTitle.m_hWnd, &rect);
			if (::PtInRect(&rect, pt))
			{
				MAP_CHATINFO::iterator it = g_objChatInfoManager.m_setChatInfo[m_nType].find(m_strName);
				if (it != g_objChatInfoManager.m_setChatInfo[m_nType].end())
				{
					CChatInfo* pInfo = it->second;
					if (pInfo && pInfo->GetData())
					{
						char szText[255] = "";
						if (this->GetTitleText(pInfo->m_info.dwInfo[3], szText))
							this->ShowTip(pt, rect, szText);
					}
				}
			}
		}
	}

	CBaseDialog::OnTimer(nIDEvent);
}

void CDlgChat::OnCaptureChanged(CWnd* pWnd)
{
	CBaseDialog::OnCaptureChanged(pWnd);
}

void CDlgChat::OnDestroy()
{
	CBaseDialog::OnDestroy();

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

void CDlgChat::AddText(const char* pszText, int nMode, BOOL bLine, CHAT_TEXT_FORMAT* pFormat)
{
	this->MaskText((char*)pszText);

	if (nMode == 0)
	{
		if (bLine)
		{
			m_dlgOutput.m_edit.AppendText(pszText, 0, 0, pFormat);
		}
		else
		{
			m_dlgOutput.m_edit.m_bDraw = 0;
			m_dlgOutput.GetEdit()->InsertText(pszText);
			m_dlgOutput.m_edit.AppendText("\n", 0, 1, NULL);
			m_dlgOutput.m_edit.m_bDraw = 1;
		}

		int nLine = ::SendMessage(m_dlgOutput.m_edit.m_hWnd, EM_GETLINECOUNT, 0, 0) - 30;
		if (nLine > 0)
		{
			m_dlgOutput.m_edit.SetSel(0, m_dlgOutput.m_edit.LineIndex(nLine));
			::SendMessage(m_dlgOutput.m_edit.m_hWnd, EM_REPLACESEL, 0, (LPARAM)"");
		}
		m_dlgOutput.m_edit.ScrollToEnd(TRUE);
	}
	else if (nMode == 1)
	{
		m_dlgOutput.GetEdit()->InsertText(pszText);
	}
}

void CDlgChat::SetName(const char* pszName)
{
	m_strName = pszName;
}

const char* CDlgChat::GetName()
{
	return m_strName.c_str();
}

void CDlgChat::SetSpeaker(const char* pszName)
{
	m_strSpeaker = pszName;
}

void CDlgChat::SetType(int eChatType)
{
	m_nType = eChatType;
}

int CDlgChat::GetType()
{
	return m_nType;
}

char* CDlgChat::FormatText(const char* pszText)
{
	static char s_szText[256];

	strncpy(s_szText, pszText, 0xFF);
	if (::IsDBCSLeadByte(s_szText, 0xFE))
		s_szText[0xFE] = 0;
	else
		s_szText[0xFF] = 0;

	int nLen = strlen(s_szText);
	for (int i = 0; i < nLen; i++)
	{
		if (s_szText[i] == '\n')
			s_szText[i] = ' ';
	}
	return s_szText;
}

void CDlgChat::OnBtnSend()
{
	std::string strText;
	m_dlgInput.m_edit.GetText(strText);
	if (strText.size() > 0)
	{
		char* pszText = this->FormatText(strText.c_str());
		char szMsg[264] = { 0 };
		strcpy(szMsg, pszText);

		CHAT_TEXT_FUNC pTextFunc = g_objChatInfoManager.GetTextFunc();
		if (pTextFunc && pTextFunc(pszText, szMsg, 0x100) == -1)
			return;

		this->MaskText(szMsg);

		CHAT_NOTIFY_INFO info;
		info.nType = m_nType;
		strcpy(info.szName, m_strName.c_str());
		strcpy(info.szMsg, szMsg);
		g_objChatInfoManager.Notify(0xCB, 0, (DWORD)&info);

		CHAT_TEXT_FUNC pSendFunc = g_objChatInfoManager.GetSendFunc();
		if (pSendFunc && pSendFunc(szMsg, szMsg, 0x100))
		{
			char szTemp[264];
			strcpy(szTemp, szMsg + strlen(szMsg) - 3);
			strcat(szTemp, szMsg);
			strcpy(szMsg, szTemp);
		}
		m_dlgInput.m_edit.ClearText();

		char szLine[1024];
		if (m_nType == E_CHATTYPE_PRIVATE)
			sprintf(szLine, g_objChatInfoManager.GetString(E_STR_TALKTO), g_objChatInfoManager.GetHeroName(), m_strName.c_str());
		else
			sprintf(szLine, g_objChatInfoManager.GetString(E_STR_TALKTO), g_objChatInfoManager.GetHeroName(),
				g_objChatInfoManager.GetString(E_STR_EVERYBODY));

		CHAT_TEXT_FORMAT format;
		memset(&format, 0, sizeof(format));
		format.dwMask	= 0x50000000;
		format.crColor	= 0xFFA4A4;
		this->AddText(szLine, 0, TRUE, &format);
		format.crColor	= 0xFFFFFF;
		this->AddText(szMsg, 0, FALSE, &format);
	}
}

void CDlgChat::OnBtnEmotion()
{
	m_dlgEmotion.SetFocus();
	m_dlgEmotion.ShowWindow(SW_SHOW);
}

void CDlgChat::OnBtnLog()
{
	CHAT_NOTIFY_INFO info;
	info.nType = m_nType;
	strcpy(info.szName, m_strName.c_str());
	g_objChatInfoManager.Notify(0xCC, 0, (DWORD)&info);
}

void CDlgChat::OnBtnBlacklist()
{
	CHAT_NOTIFY_INFO info;
	info.nType = m_nType;
	strcpy(info.szName, m_strName.c_str());
	g_objChatInfoManager.Notify(0xCD, m_nType == E_CHATTYPE_PRIVATE, (DWORD)&info);
}

void CDlgChat::OnBtnAddr()
{
	CHAT_NOTIFY_INFO info;
	info.nType = m_nType;
	strcpy(info.szName, m_strName.c_str());
	g_objChatInfoManager.Notify(0xD5, 0, (DWORD)&info);
}

BOOL CDlgChat::OnEraseBkgnd(CDC* pDC)
{
	return CBaseDialog::OnEraseBkgnd(pDC);
}

void CDlgChat::OnBtnHelp()
{
	g_objChatInfoManager.Notify(0xD0, 0, 0);
}

void CDlgChat::OnBtnClose()
{
	m_dlgTip.ShowWindow(SW_HIDE);
	ShowWindow(SW_HIDE);
}

LRESULT CDlgChat::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if (message == 0x52C)
	{
		if (wParam == 1)
		{
			CString strText;
			m_dlgInput.m_edit.GetWindowText(strText);
			if (strText.GetLength() <= 0xFB)
			{
				char szCode[12];
				sprintf(szCode, "#%02d", lParam);
				m_dlgInput.GetEdit()->InsertText(szCode);
			}
		}
		else if (wParam == 2)
		{
			this->OnBtnSend();
		}
	}
	else if (message == WM_COMMAND)
	{
		if (wParam == 1 || wParam == 2)
			return 1;
	}

	return CBaseDialog::WindowProc(message, wParam, lParam);
}

void CDlgChat::OnMove(int x, int y)
{
	CBaseDialog::OnMove(x, y);
	this->MoveEmotion();
}

void CDlgChat::MoveEmotion()
{
	if (m_dlgEmotion.GetSafeHwnd())
	{
		RECT rcButton, rcEmotion;
		::GetWindowRect(m_btnEmotion.m_hWnd, &rcButton);
		::GetWindowRect(m_dlgEmotion.m_hWnd, &rcEmotion);
		m_dlgEmotion.SetWindowPos(&CWnd::wndTop, rcButton.left, rcEmotion.top - rcEmotion.bottom + rcButton.top, 0, 0, SWP_NOSIZE);
		m_dlgEmotion.m_nPosX = rcButton.left;
		m_dlgEmotion.m_nPosY = rcEmotion.top - rcEmotion.bottom + rcButton.top;
	}
}

HBRUSH CDlgChat::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	return CBaseDialog::OnCtlColor(pDC, pWnd, nCtlColor);
}

void CDlgChat::OnBtnClose2()
{
	this->Close();
}

void CDlgChat::OnChatNotify(int nType, DWORD dwData, DWORD dwParam)
{
	if (nType == 5)
	{
		if (CWnd::GetFocus()->GetSafeHwnd() == m_dlgInput.GetEditHwnd())
			this->OnBtnSend();
	}
	else if (nType == CHAT_NOTIFY_SETINFO)
	{
		if (this->GetSafeHwnd())
			this->ShowInfo();
		else
			m_bShowInfo = 1;
	}
	else if (nType == CHAT_NOTIFY_CLOSE)
	{
		this->OnBtnClose();
	}
}

void CDlgChat::OnBtnDetail()
{
	if (m_nType == E_CHATTYPE_PRIVATE)
	{
		MAP_CHATINFO::iterator it = g_objChatInfoManager.m_setChatInfo[E_CHATTYPE_PRIVATE].find(m_strName);
		if (it != g_objChatInfoManager.m_setChatInfo[E_CHATTYPE_PRIVATE].end())
		{
			CChatInfo* pInfo = it->second;
			if (pInfo && pInfo->GetData())
				g_objChatInfoManager.Notify(0xD2, pInfo->m_info.dwInfo[0], 0);
		}
	}
}

void CDlgChat::ShowTipInfo(TIP_INFO tip)
{
	if (::EqualRect(&m_tip.rcTip, &tip.rcTip))
		return;

	m_tip.Reset();
	m_tip = tip;
	m_dlgTip.SetText(m_tip.strText.c_str());
	m_dlgTip.SetWindowPos(&CWnd::wndTop, m_tip.rcTip.left + 10, m_tip.rcTip.top, m_tip.rcTip.right - m_tip.rcTip.left + 3,
		m_tip.rcTip.bottom - m_tip.rcTip.top + 3, SWP_SHOWWINDOW);
	m_dlgTip.ShowWindow(SW_SHOW);
}

void CDlgChat::OnBtnTrade()
{
	if (m_nType == E_CHATTYPE_PRIVATE)
	{
		MAP_CHATINFO::iterator it = g_objChatInfoManager.m_setChatInfo[E_CHATTYPE_PRIVATE].find(m_strName);
		if (it != g_objChatInfoManager.m_setChatInfo[E_CHATTYPE_PRIVATE].end())
		{
			CChatInfo* pInfo = it->second;
			if (pInfo && pInfo->GetData())
			{
				CHAT_NOTIFY_INFO info;
				info.nType = m_nType;
				strcpy(info.szName, m_strName.c_str());
				g_objChatInfoManager.Notify(0xD3, pInfo->m_info.dwInfo[0], (DWORD)&info);
			}
		}
	}
}

void CDlgChat::Close()
{
	::KillTimer(m_hWnd, 3);
	::KillTimer(m_hWnd, 2);
	::KillTimer(m_hWnd, 10000);
	g_objChatInfoManager.CloseSession(m_strName.c_str(), m_nType);
	g_objChatInfoManager.CloseDlg(this);
}

void CDlgChat::AddMsg(const char* pszText, const char* pszMsg, BOOL bSelf)
{
	CHAT_MSG msg;
	msg.strText	= pszText;
	msg.strMsg	= pszMsg;
	msg.bSelf	= bSelf;
	m_setMsg.push_back(msg);
}

void CDlgChat::Refresh()
{
	for (UINT i = 0; i < m_setMsg.size(); i++)
	{
		CHAT_MSG& msg = m_setMsg[i];
		CHAT_TEXT_FORMAT format;
		memset(&format, 0, sizeof(format));
		format.dwMask	= 0x50000000;
		format.dwEffects = 0;
		format.crColor	= msg.bSelf ? 0xFFA4A4 : 0x96FAC8;
		this->AddText(msg.strText.c_str(), 0, TRUE, &format);
		format.crColor	= 0xFFFFFF;
		this->AddText(msg.strMsg.c_str(), 0, FALSE, &format);
	}
	m_setMsg.erase(m_setMsg.begin(), m_setMsg.end());
}

void CDlgChat::ShowInfo()
{
	m_dwInfoTime = ::timeGetTime();
	::SetTimer(m_hWnd, 2, 1000, NULL);
	if (m_nType == E_CHATTYPE_PRIVATE)
	{
		MAP_CHATINFO::iterator it = g_objChatInfoManager.m_setChatInfo[E_CHATTYPE_PRIVATE].find(m_strName);
		if (it != g_objChatInfoManager.m_setChatInfo[E_CHATTYPE_PRIVATE].end())
		{
			CChatInfo* pInfo = it->second;
			if (pInfo && pInfo->GetData())
				m_btnTrade.SetImage(pInfo->m_info.dwInfo5 ? "CSTrade" : "CSTradeGray");
		}
	}
	::InvalidateRect(m_hWnd, NULL, TRUE);
}

bool CDlgChat::GetTitleText(int nTitle, char* pszText)
{
	if (nTitle > 0 && pszText)
	{
		switch (nTitle)
		{
		case 1:	strcpy(pszText, g_objChatInfoManager.GetString(E_STR_KING));		return true;
		case 2:	strcpy(pszText, g_objChatInfoManager.GetString(E_STR_QUEEN));		return true;
		case 3:	strcpy(pszText, g_objChatInfoManager.GetString(E_STR_DUKE));		return true;
		case 4:	strcpy(pszText, g_objChatInfoManager.GetString(E_STR_MARQUIS));		return true;
		case 5:	strcpy(pszText, g_objChatInfoManager.GetString(E_STR_EARL));		return true;
		case 6:	strcpy(pszText, g_objChatInfoManager.GetString(E_STR_VISCOUNT));	return true;
		case 7:	strcpy(pszText, g_objChatInfoManager.GetString(E_STR_LORD));		return true;
		}
	}
	return false;
}

void CDlgChat::ShowTip(POINT pt, RECT rcItem, const char* pszText)
{
	if (!pszText)
		return;

	CClientDC dc(this);
	CFont font;
	font.Attach(::CreateFont(12, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0x20, "宋体"));
	CFont* pOldFont = dc.SelectObject(&font);
	CSize size = dc.GetTextExtent(pszText, strlen(pszText));
	int nBottom	= size.cy + pt.y;
	int nRight	= size.cx + pt.x;

	TIP_INFO tip;
	tip.strText	= pszText;
	tip.rcItem	= rcItem;
	tip.rcTip.left		= pt.x;
	tip.rcTip.top		= pt.y;
	tip.rcTip.right		= nRight;
	tip.rcTip.bottom	= nBottom;
	this->ShowTipInfo(tip);
	m_bTip = 1;

	dc.SelectObject(pOldFont);
	::DeleteObject(font);
}

void CDlgChat::GetTitleBmp(int nTitle, std::string& strTitle)
{
	char szTitle[128] = { 0 };
	switch (nTitle)
	{
	case 1:	strcpy(szTitle, "SynKings");			break;
	case 2:	strcpy(szTitle, "SynQueens");			break;
	case 3:	strcpy(szTitle, "InsigniaSmall06");		break;
	case 4:	strcpy(szTitle, "InsigniaSmall05");		break;
	case 5:	strcpy(szTitle, "InsigniaSmall04");		break;
	case 6:	strcpy(szTitle, "InsigniaSmall03");		break;
	case 7:	strcpy(szTitle, "InsigniaSmall02");		break;
	}
	strTitle = szTitle;
}

void CDlgChat::MaskText(char* pszText)
{
	if (!pszText || strlen(pszText) == 0)
		return;

	std::vector<WCHAR*>* pWords = g_objChatInfoManager.GetMuteWords();
	if (!pWords)
		return;

	MaskMuteWords(pszText, *pWords);
}
