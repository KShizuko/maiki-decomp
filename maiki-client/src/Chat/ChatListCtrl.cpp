#include "stdafx.h"
#include "ChatListCtrl.h"
#include "ChatInfoManagerImp.h"
#include "BmpManager.h"
#include <stdio.h>
#include <stdlib.h>
#include <mmsystem.h>

CChatListCtrl::CChatListCtrl()
{
	m_bReserved44	= 0;
	m_bTick			= 1;
	m_bLeft			= 0;

	g_objChatInfoManager.AddNotify(this);
}

CChatListCtrl::~CChatListCtrl()
{
	g_objChatInfoManager.RemoveNotify(this);
}

BEGIN_MESSAGE_MAP(CChatListCtrl, CListCtrl)
	ON_NOTIFY_REFLECT(HDN_ITEMDBLCLICK, OnItemdblclick)
	ON_WM_PAINT()
	ON_NOTIFY_REFLECT(NM_DBLCLK, OnDblclk)
	ON_WM_ERASEBKGND()
END_MESSAGE_MAP()

void CChatListCtrl::AddItem(const char* pszName, DWORD dwLook, int nType, int nState)
{
	CString strLook;
	CString strType;
	CString strState;
	strLook.Format("%d", dwLook + 10000);
	strType.Format("%d", nType);
	strState.Format("%d", nState);
	this->InsertSession(pszName, strLook, strType, strState);
}

void CChatListCtrl::InsertSession(const char* pszName, const char* pszLook, const char* pszType, const char* pszState)
{
	int nItem = InsertItem(LVIF_TEXT, 0, pszName, 0, 0, 0, 0);
	SetItemText(nItem, 1, pszLook);
	SetItemText(nItem, 2, pszType);
	SetItemText(nItem, 3, g_objChatInfoManager.GetSessionName(pszName, atoi(pszType)));
	SetItemText(nItem, 4, pszState);
	SetItem(nItem, 0, LVIF_PARAM, NULL, 0, 0, 0, 1);
}

BOOL CChatListCtrl::Init()
{
	InsertColumn(0, "", LVCFMT_LEFT, -1, -1);
	InsertColumn(1, "", LVCFMT_LEFT, -1, -1);
	InsertColumn(2, "", LVCFMT_LEFT, -1, -1);
	InsertColumn(3, "", LVCFMT_LEFT, -1, -1);
	InsertColumn(4, "", LVCFMT_LEFT, -1, -1);
	SetColumnWidth(0, 0x50);

	CDib* pDib = g_objBmpManager.GetBmp("CSChatListGB02", 0, EBMP_CHAT);
	RECT rect;
	GetParent()->GetWindowRect(&rect);
	m_dibBk.Create(rect.right - rect.left, rect.bottom - rect.top, 24);
	if (pDib)
		pDib->Paste(&m_dibBk, 0, 0);

	CImageList imageList;
	imageList.Create(1, 0x1C, ILC_COLOR32 | ILC_MASK, 1, 0);
	SetImageList(&imageList, LVSIL_SMALL);
	return TRUE;
}

int CChatListCtrl::FindItem(const char* pszSessionName, int nType)
{
	int nAmount = GetItemCount();
	for (int i = 0; i < nAmount; i++)
	{
		int nItemType = atoi(GetItemText(i, 2));
		CString strName = GetItemText(i, 3);
		if (nItemType == nType && strName == pszSessionName)
			return i;
	}
	return -1;
}

void CChatListCtrl::DrawFace(int nItem, HDC hdc, RECT rect, int nLook, int nType, int nState)
{
	if (GetItemData(nItem))
	{
		if ((::timeGetTime() / 300) & 1)
			m_bTick = 1;
		else
		{
			if (m_bTick)
			{
				m_bLeft = (m_bLeft == 0);
				m_bTick = 0;
			}
			if (m_bLeft)
				::OffsetRect(&rect, -1, 1);
			else
				::OffsetRect(&rect, 1, 1);
		}
	}

	char szTitle[100] = "";
	CDib* pDib = NULL;
	if (nType == E_CHATTYPE_PRIVATE && nState != E_CHATSTATE_NODLG)
	{
		sprintf(szTitle, "Face%d_bmp", nLook);
		pDib = g_objBmpManager.GetBmp(szTitle, 1, EBMP_FACEICON);
	}
	else if (nType == E_CHATTYPE_TEAM || nType == E_CHATTYPE_PRIVATE)
		pDib = g_objBmpManager.GetBmp("CSCaptain", 0, EBMP_CHAT);
	else
		return;

	if (pDib)
		pDib->Draw(hdc, &rect);
}

void CChatListCtrl::OnChatNotify(int nType, DWORD dwData, DWORD dwParam)
{
	CHAT_NOTIFY_INFO* pInfo = (CHAT_NOTIFY_INFO*)dwParam;
	switch (nType)
	{
	case CHAT_NOTIFY_ADDSESSION:
		{
			const char* pszSessionName = g_objChatInfoManager.GetSessionName(pInfo->szName, pInfo->nType);
			int nItem = this->FindItem(pszSessionName, pInfo->nType);
			if (nItem != -1 && !g_objChatInfoManager.IsSessionVisible(pszSessionName, pInfo->nType))
			{
				SetItem(nItem, 0, LVIF_PARAM, NULL, 0, 0, 0, 1);
				return;
			}
			this->AddItem(pInfo->szName, pInfo->dwLook, pInfo->nType, pInfo->nState);
		}
		break;
	case CHAT_NOTIFY_ADDMSG:
		{
			const char* pszSessionName = g_objChatInfoManager.GetSessionName(pInfo->szName, pInfo->nType);
			int nItem = this->FindItem(pszSessionName, pInfo->nType);
			if (nItem == -1)
				return;
			if (!g_objChatInfoManager.IsSessionVisible(pszSessionName, pInfo->nType))
				SetItem(nItem, 0, LVIF_PARAM, NULL, 0, 0, 0, 1);
		}
		break;
	case CHAT_NOTIFY_DELSESSION:
		{
			int nItem = this->FindItem(pInfo->szName, pInfo->nType);
			if (nItem != -1)
				DeleteItem(nItem);
			Invalidate();
		}
		break;
	case CHAT_NOTIFY_OPENDLG:
		{
			int nItem = this->FindItem(pInfo->szName, pInfo->nType);
			if (nItem != -1)
				SetItem(nItem, 0, LVIF_PARAM, NULL, 0, 0, 0, 0);
		}
		break;
	}
}

void CChatListCtrl::OnItemdblclick(NMHDR* pNMHDR, LRESULT* pResult)
{
	*pResult = 0;
}

void CChatListCtrl::Refresh()
{
	int nAmount = GetItemCount();
	for (int i = 0; i < nAmount; i++)
	{
		if (GetItemData(i))
		{
			RECT rect;
			GetItemRect(i, &rect, LVIR_BOUNDS);
			rect.right	= 0x1C;
			rect.bottom	= rect.top + 0x1C;
			InvalidateRect(&rect, TRUE);
		}
	}
}

void CChatListCtrl::OnPaint()
{
	CPaintDC dc(this);

	CDib* pDib = g_objBmpManager.GetBmp("CSChatListGB02", 0, EBMP_CHAT);
	if (pDib)
		pDib->Paste(&m_dibBk, 0, 0);

	RECT rect;
	::GetClientRect(m_hWnd, &rect);
	CBitmap bitmap;
	bitmap.CreateCompatibleBitmap(&dc, rect.right - rect.left, rect.bottom - rect.top);
	CDC memDC;
	memDC.CreateCompatibleDC(&dc);
	memDC.SelectObject(&bitmap);
	m_dibBk.Draw(memDC.GetSafeHdc(), 0, 0);
	memDC.SetBkMode(TRANSPARENT);
	memDC.SetTextColor(0xFFFFFF);

	int nAmount = GetItemCount();
	for (int i = 0; i < nAmount; i++)
	{
		RECT rcItem;
		GetItemRect(i, &rcItem, LVIR_BOUNDS);
		CString strLook = GetItemText(i, 1);
		CString strType = GetItemText(i, 2);
		CString strName = GetItemText(i, 3);
		CString strState = GetItemText(i, 4);
		int nLook = atoi(strLook);
		int nType = atoi(strType);
		int nState = atoi(strState);
		RECT rcFace = { rcItem.left + 3, rcItem.top, rcItem.left + 0x1B, rcItem.top + 0x18 };
		this->DrawFace(i, memDC.GetSafeHdc(), rcFace, nLook, nType, nState);
		memDC.TextOut(rcItem.left + 0x20, rcItem.top, strName);
	}

	dc.BitBlt(0, 0, rect.right - rect.left, rect.bottom - rect.top, &memDC, 0, 0, SRCCOPY);
	memDC.DeleteDC();
}

void CChatListCtrl::OnDblclk(NMHDR* pNMHDR, LRESULT* pResult)
{
	POSITION pos = GetFirstSelectedItemPosition();
	while (pos)
	{
		GetNextSelectedItem(pos);
		NMLISTVIEW* pNMListView = (NMLISTVIEW*)pNMHDR;
		if (pNMListView->iItem == -1)
			continue;

		SetItem(pNMListView->iItem, 0, LVIF_PARAM, NULL, 0, 0, 0, 0);
		CString strName = GetItemText(pNMListView->iItem, 0);
		CString strType = GetItemText(pNMListView->iItem, 2);
		CString strState = GetItemText(pNMListView->iItem, 4);
		int nType = atoi(strType);
		int nState = atoi(strState);
		IChatInfo* pInfo = g_objChatInfoManager.GetChatInfo(strName, nType);
		if (!pInfo)
			continue;

		CHAT_NOTIFY_INFO info;
		strcpy(info.szName, g_objChatInfoManager.GetSessionName(strName, nType));
		info.nType = nType;
		if (nState == E_CHATSTATE_NODLG)
		{
			g_objChatInfoManager.Notify(CHAT_NOTIFY_NODLG, 0, (DWORD)&info);
		}
		else
		{
			g_objChatInfoManager.Notify(CHAT_NOTIFY_HOTKEY, 0, (DWORD)&info);
			g_objChatInfoManager.OpenSession(strName, pInfo->GetLook(), nType, 300, 400);
		}
		*pResult = 0;
		return;
	}
	*pResult = 0;
}

BOOL CChatListCtrl::OnEraseBkgnd(CDC* pDC)
{
	return TRUE;
}

void CChatListCtrl::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{
}
