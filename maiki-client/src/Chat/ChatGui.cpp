#include "stdafx.h"
#include "ChatGui.h"
#include "MyIni.h"
#include <stdio.h>

const char*	g_pszChatGuiIni	= "ini/CHATGUI.ini";

CChatGui	g_objChatGui;

CChatGui::CChatGui()
{
	m_nSize[0][0]	= 6;	m_nSize[0][1]	= 0x0B;
	m_nSize[1][0]	= 6;	m_nSize[1][1]	= 0x0C;
	m_nSize[2][0]	= 7;	m_nSize[2][1]	= 0x0D;
	m_nSize[3][0]	= 8;	m_nSize[3][1]	= 0x0F;
	m_nSize[4][0]	= 8;	m_nSize[4][1]	= 0x10;
	m_nSize[5][0]	= 0x0A;	m_nSize[5][1]	= 0x13;
	m_nSize[6][0]	= 0x0B;	m_nSize[6][1]	= 0x15;
	m_fScaleX		= 0;
	m_fScaleY		= 0;
	m_bScale		= 0;
	m_nReserved40	= 0;
	m_pIni			= NULL;
}

CChatGui::~CChatGui()
{
	if (m_pIni)
	{
		try
		{
			delete m_pIni;
		}
		catch(...)
		{
		}
		m_pIni = NULL;
	}
}

void CChatGui::Init()
{
	m_pIni = CMyIni::CreateNew(g_pszChatGuiIni, false);
}

void CChatGui::PlaceWnd(CWnd* pWnd, int nId)
{
	if (!pWnd)
		return;

	RECT rect;
	::GetWindowRect(pWnd->m_hWnd, &rect);
	if (m_bScale)
	{
		pWnd->MoveWindow(rect.left, rect.top, (int)((rect.right - rect.left) * m_fScaleX + 0.5f),
						 (int)((rect.bottom - rect.top) * m_fScaleY + 0.5f), FALSE);
	}

	if (nId <= 0)
		return;
	if (!m_pIni)
		return;

	m_mapWnd[pWnd->m_hWnd] = nId;

	int nParentId = 0;
	CWnd* pParent = pWnd->GetParent();
	if (pParent)
	{
		MAP_WNDID::iterator it = m_mapWnd.find(pParent->m_hWnd);
		if (it != m_mapWnd.end())
			nParentId = it->second;
	}

	char szSection[256] = "";
	sprintf(szSection, "%d-%d", nParentId, nId);
	if (m_pIni->HasSection(szSection))
	{
		int x = m_pIni->GetInt(szSection, "x");
		int y = m_pIni->GetInt(szSection, "y");
		int w = m_pIni->GetInt(szSection, "w");
		int h = m_pIni->GetInt(szSection, "h");
		if (x == -1)
			x = rect.left;
		if (y == -1)
			y = rect.top;
		if (w == -1)
			w = rect.right - rect.left;
		if (h == -1)
			h = rect.bottom - rect.top;
		pWnd->MoveWindow(x, y, w, h, FALSE);
		return;
	}

	::GetWindowRect(pWnd->m_hWnd, &rect);
	int x = rect.left;
	int y = rect.top;
	int w = rect.right - rect.left;
	int h = rect.bottom - rect.top;
	if (pParent)
	{
		RECT rcParent;
		::GetWindowRect(pParent->m_hWnd, &rcParent);
		x = rect.left - rcParent.left;
		y = rect.top - rcParent.top;
	}

	char szText[64] = "";
	sprintf(szText, "%d", x);
	::WritePrivateProfileString(szSection, "x", szText, g_pszChatGuiIni);
	sprintf(szText, "%d", y);
	::WritePrivateProfileString(szSection, "y", szText, g_pszChatGuiIni);
	sprintf(szText, "%d", w);
	::WritePrivateProfileString(szSection, "w", szText, g_pszChatGuiIni);
	sprintf(szText, "%d", h);
	::WritePrivateProfileString(szSection, "h", szText, g_pszChatGuiIni);
	pWnd->GetWindowText(szText, 64);
	::WritePrivateProfileString(szSection, "Title", szText, g_pszChatGuiIni);
}
