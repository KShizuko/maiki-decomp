#include "stdafx.h"
#include "ChatRichEdit.h"
#include "ChatLink.h"
#include "BaseFunc.h"
#include "Dib.h"
#include <mbstring.h>
#include <shellapi.h>
#include <mmsystem.h>
#include <new>

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

class CChatRichEdit2Loader
{
public:
	CChatRichEdit2Loader()			{ m_hInstRichEdit20 = NULL; }
	virtual ~CChatRichEdit2Loader()	{ if (m_hInstRichEdit20) ::FreeLibrary(m_hInstRichEdit20); }
	HINSTANCE	m_hInstRichEdit20;
};
static CChatRichEdit2Loader s_objRichEdit2Loader;

BOOL ChatInitRichEdit2()
{
	if (!AfxInitRichEdit())
		return FALSE;
	if (s_objRichEdit2Loader.m_hInstRichEdit20 == NULL)
		s_objRichEdit2Loader.m_hInstRichEdit20 = ::LoadLibraryA("RICHED20.DLL");
	return s_objRichEdit2Loader.m_hInstRichEdit20 != NULL;
}

CHAT_EMOTION_INFO::CHAT_EMOTION_INFO()
{
	dwId		= 0;
	dwParam		= 0;
	cp			= 0;
	nIcon		= -1;
	nFrames		= 1;
	nFrame		= 0;
	bDrawn		= TRUE;
	dwReserved	= 0;
}

CHAT_EMOTION_INFO::~CHAT_EMOTION_INFO()
{
	while (listDib.GetCount() != 0)
	{
		CDib* pDib = listDib.RemoveHead();
		if (pDib)
			delete pDib;
	}
}

CChatRichEdit::CChatRichEdit()
{
	ChatInitRichEdit2();
	m_bDestroyed	= FALSE;
	m_pNotify		= NULL;
	m_dwEmotionId	= 0;
	m_bDraw			= 1;
	m_dwEmotionTime	= 0;
	m_nEmotionCount	= 0;
	m_fScale		= 1.0f;
	this->InitDraw();
	m_dwUnused44	= 0;
	memset(&m_cfSel, 0, sizeof(m_cfSel));
	memset(&m_cfDefault, 0, sizeof(m_cfDefault));
	m_bShowEmotion	= TRUE;
}

CChatRichEdit::~CChatRichEdit()
{
	this->ClearReplace();
	this->RemoveAllEmotion();
}

BEGIN_MESSAGE_MAP(CChatRichEdit, CRichEditCtrl)
	ON_NOTIFY_REFLECT(EN_LINK, OnLink)
	ON_CONTROL_REFLECT(EN_CHANGE, OnChange)
	ON_WM_TIMER()
	ON_WM_LBUTTONDOWN()
	ON_WM_DESTROY()
END_MESSAGE_MAP()

BOOL CChatRichEdit::Create(DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID)
{
	if (!ChatInitRichEdit2())
		return FALSE;
	CWnd* pWnd = this;
	return pWnd->Create("RichEdit20A", NULL, dwStyle, rect, pParentWnd, nID, NULL);
}

void CChatRichEdit::InitFormat()
{
	memset(&m_cfSel, 0, sizeof(m_cfSel));
	m_cfSel.cbSize = sizeof(CHARFORMAT);
	GetSelectionCharFormat(m_cfSel);
	memset(&m_cfDefault, 0, sizeof(m_cfDefault));
	m_cfDefault.cbSize = sizeof(CHARFORMAT);
	GetDefaultCharFormat(m_cfDefault);
}

BOOL CChatRichEdit::EnableAutoURL(BOOL bEnable)
{
	if (::SendMessage(m_hWnd, EM_AUTOURLDETECT, bEnable, 0))
		return FALSE;
	if (bEnable)
	{
		LRESULT lMask = ::SendMessage(m_hWnd, EM_GETEVENTMASK, 0, 0);
		::SendMessage(m_hWnd, EM_SETEVENTMASK, 0, lMask | ENM_LINK | ENM_MOUSEEVENTS);
	}
	return TRUE;
}

BOOL CChatRichEdit::IsTransparent()
{
	if (!::IsWindow(m_hWnd))
		return FALSE;
	return (BYTE)(::GetWindowLong(m_hWnd, GWL_EXSTYLE) & WS_EX_TRANSPARENT) == WS_EX_TRANSPARENT;
}

void CChatRichEdit::SetTransparent(BOOL bTransparent)
{
	if (!::IsWindow(m_hWnd))
		return;
	if (bTransparent)
		ModifyStyleEx(0, WS_EX_TRANSPARENT, SWP_SHOWWINDOW);
	else
		ModifyStyleEx(WS_EX_TRANSPARENT, 0, SWP_SHOWWINDOW);
}

void CChatRichEdit::PreSubclassWindow()
{
	this->InitFormat();
	this->EnableAutoURL(FALSE);
	LRESULT lMask = ::SendMessage(m_hWnd, EM_GETEVENTMASK, 0, 0);
	::SendMessage(m_hWnd, EM_SETEVENTMASK, 0, lMask | ENM_CHANGE);
	::SetTimer(m_hWnd, 1001, 1000, NULL);
	CRichEditCtrl::PreSubclassWindow();
}

void CChatRichEdit::OnLink(NMHDR* pNMHDR, LRESULT* pResult)
{
	ENLINK* pLink = (ENLINK*)pNMHDR;
	*pResult = 0;
	if (pLink->msg != WM_LBUTTONDOWN)
		return;

	::SendMessage(m_hWnd, EM_HIDESELECTION, 1, 0);
	::SendMessage(m_hWnd, EM_EXSETSEL, 0, (LPARAM)&pLink->chrg);
	CHARFORMAT2 cf;
	memset(&cf, 0, sizeof(cf));
	cf.cbSize = sizeof(CHARFORMAT2);
	::SendMessage(m_hWnd, EM_GETCHARFORMAT, SCF_SELECTION, (LPARAM)&cf);

	CString str;
	if (pLink->chrg.cpMax - pLink->chrg.cpMin > 0)
	{
		char szText[260];
		memset(szText, 0, sizeof(szText));
		::SendMessage(m_hWnd, EM_GETSELTEXT, 0, (LPARAM)szText);
		str = szText;
	}
	SetSel(pLink->chrg.cpMin, pLink->chrg.cpMin);
	::SendMessage(m_hWnd, EM_HIDESELECTION, 0, 0);

	CHAT_LINK_INFO* pInfo = this->FindLink(cf.lcid, 1);
	if (cf.lcid != 0 && pInfo != NULL)
	{
		if ((pInfo->dwFlags & 1) != 1)
			this->RemoveLinks(pInfo->dwId, 1);
		return;
	}

	std::string strTarget;
	switch (ChatLinkTarget(str, strTarget))
	{
	case CHATLINK_BROWSER:
		::ShellExecuteA(NULL, "open", "iexplore.exe", strTarget.c_str(), NULL, SW_SHOW);
		break;
	case CHATLINK_SHELL:
		::ShellExecuteA(NULL, "open", strTarget.c_str(), NULL, NULL, SW_SHOW);
		break;
	}
}

void CChatRichEdit::OnChange()
{
	if (m_bDestroyed)
		return;
	if (m_pNotify)
		m_pNotify->OnTextChange((DWORD)m_hWnd);
	this->DrawEmotion(FALSE);
}

void CChatRichEdit::OnTimer(UINT_PTR nIDEvent)
{
	switch (nIDEvent)
	{
	case 1000:
		if (::IsWindow(m_hWnd) && m_bDraw)
		{
			DWORD dwStart = ::GetTickCount();
			this->DrawEmotion(TRUE);
			DWORD dwTime = ::GetTickCount() - dwStart;
			if (dwTime > 50)
			{
				dwTime += 10;
				if ((int)dwTime >= m_nInterval - 5 && (int)dwTime <= m_nInterval + 5)
					break;
				m_nInterval = dwTime;
			}
			else
			{
				if (dwTime >= (DWORD)m_nInterval || m_nInterval <= 50)
					break;
				m_nInterval = 50;
			}
			::KillTimer(m_hWnd, 1000);
			::SetTimer(m_hWnd, 1000, m_nInterval, NULL);
		}
		break;
	case 1001:
		{
			std::list<CHAT_LINK_INFO*>::iterator it = m_listLink.begin();
			while (it != m_listLink.end())
			{
				CHAT_LINK_INFO* pInfo = *it;
				it++;
				if (pInfo->dwLife != 0 && (pInfo->dwFlags & 1) != 1)
				{
					if (pInfo->dwAge > pInfo->dwLife)
						this->RemoveLink(pInfo);
					else
						pInfo->dwAge++;
				}
			}
		}
		break;
	case 1002:
		this->ProcessReplace();
		break;
	}
	CRichEditCtrl::OnTimer(nIDEvent);
}

void CChatRichEdit::OnDestroy()
{
	m_bDestroyed = TRUE;
	this->ClearReplace();
	this->Destroy();
	CRichEditCtrl::OnDestroy();
}

void CChatRichEdit::SetText(const char* pszText)
{
	SetSel(0, -1);
	::SendMessage(m_hWnd, WM_CLEAR, 0, 0);
	this->AppendText(pszText, FALSE, TRUE, NULL);
}

void CChatRichEdit::GetPlainText(std::string& strText)
{
	CString str;
	GetWindowText(str);
	if (str.GetLength() != 0)
	{
		str.Replace("\r\n", "\n");
		strText = str.GetBuffer(str.GetLength());
		str.ReleaseBuffer(-1);
	}
}

void CChatRichEdit::GetPlainText(char* pszBuf, int nSize)
{
	CString str;
	GetWindowText(str);
	int nLen = str.GetLength();
	if (nLen > 0)
	{
		str.Replace("\r\n", "\n");
		if (nLen >= nSize)
			nLen = nSize;
		memcpy(pszBuf, str.GetBuffer(nLen), nLen);
		str.ReleaseBuffer(-1);
	}
}

void CChatRichEdit::ClearText()
{
	SetSel(0, -1);
	::SendMessage(m_hWnd, EM_REPLACESEL, 0, (LPARAM)"");
}

void CChatRichEdit::AppendText(const char* pszText, BOOL bAtCaret, BOOL bIndent, CHAT_TEXT_FORMAT* pFormat)
{
	DWORD dwStyle = GetStyle() & ES_READONLY;
	::SendMessage(m_hWnd, EM_SETREADONLY, 0, 0);

	CHARFORMAT cfOld;
	memset(&cfOld, 0, sizeof(cfOld));
	cfOld.cbSize = sizeof(CHARFORMAT);
	GetDefaultCharFormat(cfOld);
	DWORD dwMask = m_cfSel.dwMask;

	PARAFORMAT pf;
	pf.cbSize = sizeof(PARAFORMAT);
	pf.dwMask = PFM_STARTINDENT;
	pf.dxStartIndent = bIndent ? 200 : 0;

	if (!bAtCaret)
		SetSel(-1, -1);
	CHARRANGE crStart;
	::SendMessage(m_hWnd, EM_EXGETSEL, 0, (LPARAM)&crStart);
	::SendMessage(m_hWnd, EM_REPLACESEL, 0, (LPARAM)pszText);
	CHARRANGE crEnd;
	::SendMessage(m_hWnd, EM_EXGETSEL, 0, (LPARAM)&crEnd);
	crStart.cpMax = crEnd.cpMax;
	::SendMessage(m_hWnd, EM_EXSETSEL, 0, (LPARAM)&crStart);

	if (pFormat)
	{
		CHARFORMAT cf = m_cfSel;
		this->FormatToCharFormat(cf, *pFormat);
		dwMask = cf.dwMask;
		cf.dwMask = 0xE000000F;
		SetSelectionCharFormat(cf);
	}
	else
	{
		m_cfSel.dwMask = 0xE000000F;
		SetSelectionCharFormat(m_cfSel);
		m_cfSel.dwMask = dwMask;
	}
	SetParaFormat(pf);

	if (!bAtCaret)
		SetSel(-1, -1);
	else
		SetSel(crEnd.cpMax, crEnd.cpMax);
	pf.dxStartIndent = 0;
	SetParaFormat(pf);
	cfOld.dwMask = dwMask;
	SetSelectionCharFormat(cfOld);
	::SendMessage(m_hWnd, EM_SETREADONLY, dwStyle, 0);
}

void CChatRichEdit::ScrollToEnd(BOOL bForce)
{
	int nLen = ::SendMessage(m_hWnd, WM_GETTEXTLENGTH, 0, 0);
	POINT pt;
	::SendMessage(m_hWnd, EM_POSFROMCHAR, (WPARAM)&pt, nLen);
	POINT ptEnd = pt;
	RECT rect;
	::GetClientRect(m_hWnd, &rect);
	bool bScrolled = false;
	while (rect.bottom > 0 && pt.y > rect.bottom && !bForce)
	{
		::SendMessage(m_hWnd, WM_VSCROLL, SB_LINEDOWN, 0);
		bScrolled = true;
		::SendMessage(m_hWnd, EM_POSFROMCHAR, (WPARAM)&pt, nLen);
		ptEnd = pt;
	}
	if (bScrolled || bForce)
	{
		::SendMessage(m_hWnd, WM_VSCROLL, SB_BOTTOM, 0);
		::SendMessage(m_hWnd, WM_VSCROLL, SB_LINEDOWN, 0);
	}
}

void CChatRichEdit::GetDefaultFormat(CHAT_TEXT_FORMAT* pFormat)
{
	this->CharFormatToFormat(*pFormat, m_cfDefault);
}

void CChatRichEdit::SetDefaultFormat(CHAT_TEXT_FORMAT format)
{
	this->FormatToCharFormat(m_cfSel, format);
	this->FormatToCharFormat(m_cfDefault, format);
	SetDefaultCharFormat(m_cfDefault);
	SetSelectionCharFormat(m_cfSel);
}

void CChatRichEdit::GetDefaultLogFont(LOGFONT* pLogFont)
{
	this->CharFormatToLogFont(pLogFont, m_cfDefault);
}

void CChatRichEdit::SetDefaultLogFont(LOGFONT lf, COLORREF crColor)
{
	this->LogFontToCharFormat(m_cfSel, &lf, crColor);
	this->LogFontToCharFormat(m_cfDefault, &lf, crColor);
	SetDefaultCharFormat(m_cfDefault);
	SetSelectionCharFormat(m_cfSel);
}

void CChatRichEdit::FormatToCharFormat(CHARFORMAT& cf, CHAT_TEXT_FORMAT format)
{
	if (format.dwMask == 0)
		return;
	DWORD dwMask = 0;
	if ((format.dwMask & 0x80000000) == 0x80000000)
	{
		dwMask = CFM_SIZE;
		cf.yHeight = format.nHeight * 20;
	}
	if ((format.dwMask & 0x40000000) == 0x40000000)
	{
		dwMask |= CFM_COLOR;
		cf.crTextColor = format.crColor;
	}
	if ((format.dwMask & 0x20000000) == 0x20000000)
	{
		dwMask |= CFM_FACE;
		strcpy(cf.szFaceName, format.szFaceName);
	}
	if ((format.dwMask & 0x10000000) == 0x10000000)
	{
		dwMask |= CFM_BOLD | CFM_ITALIC | CFM_UNDERLINE | CFM_STRIKEOUT;
		cf.dwEffects = format.dwEffects;
	}
	cf.dwMask |= dwMask;
}

void CChatRichEdit::CharFormatToFormat(CHAT_TEXT_FORMAT& format, CHARFORMAT cf)
{
	DWORD dwMask = format.dwMask;
	if (dwMask == 0)
		return;
	if ((dwMask & 0x80000000) == 0x80000000)
		format.nHeight = cf.yHeight / 20;
	if ((dwMask & 0x40000000) == 0x40000000)
		format.crColor = cf.crTextColor;
	if ((dwMask & 0x20000000) == 0x20000000)
		strcpy(format.szFaceName, cf.szFaceName);
	if ((dwMask & 0x10000000) == 0x10000000)
		format.dwEffects = cf.dwEffects;
}

void CChatRichEdit::LogFontToCharFormat(CHARFORMAT& cf, LOGFONT* pLogFont, COLORREF crColor)
{
	DWORD dwEffects = 0;
	DWORD dwMask = 0;
	LONG yHeight = 0;
	if (pLogFont->lfWeight >= FW_BOLD)
	{
		dwMask = CFM_BOLD;
		dwEffects = CFE_BOLD;
	}
	if (pLogFont->lfItalic)
	{
		dwMask |= CFM_ITALIC;
		dwEffects |= CFE_ITALIC;
	}
	if (pLogFont->lfUnderline)
	{
		dwMask |= CFM_UNDERLINE;
		dwEffects |= CFE_UNDERLINE;
	}
	if (pLogFont->lfStrikeOut)
	{
		dwMask |= CFM_STRIKEOUT;
		dwEffects |= CFE_STRIKEOUT;
	}
	if (pLogFont->lfHeight != 0)
	{
		CDC dc;
		dc.Attach(::CreateDC("DISPLAY", NULL, NULL, NULL));
		int nPixY = dc.GetDeviceCaps(LOGPIXELSY);
		yHeight = -(int)(pLogFont->lfHeight * 1440.0 / nPixY);
		if (yHeight != 0)
			dwMask |= CFM_SIZE;
	}
	dwMask |= CFM_COLOR | CFM_FACE | CFM_CHARSET;
	cf.dwMask = dwMask;
	cf.dwEffects = dwEffects;
	cf.yHeight = yHeight;
	cf.crTextColor = crColor;
	cf.bCharSet = pLogFont->lfCharSet;
	cf.bPitchAndFamily = pLogFont->lfPitchAndFamily;
	strcpy(cf.szFaceName, pLogFont->lfFaceName);
}

void CChatRichEdit::CharFormatToLogFont(LOGFONT* pLogFont, CHARFORMAT& cf)
{
	if (cf.dwMask & CFM_SIZE)
	{
		CDC dc;
		dc.Attach(::CreateDC("DISPLAY", NULL, NULL, NULL));
		pLogFont->lfHeight = cf.yHeight * dc.GetDeviceCaps(LOGPIXELSY) / -1440;
	}
	else
		pLogFont->lfHeight = 0;
	pLogFont->lfWidth = 0;
	pLogFont->lfEscapement = 0;
	pLogFont->lfOrientation = 0;
	pLogFont->lfWeight = 0;
	pLogFont->lfItalic = 0;
	pLogFont->lfUnderline = 0;
	pLogFont->lfStrikeOut = 0;
	pLogFont->lfCharSet = 0;
	if ((BYTE)(cf.dwMask & CFM_ITALIC) == CFM_ITALIC)
		pLogFont->lfItalic = (BYTE)(cf.dwEffects & CFE_ITALIC) == CFE_ITALIC;
	if ((BYTE)(cf.dwMask & CFM_BOLD) == CFM_BOLD)
		pLogFont->lfWeight = (BYTE)(cf.dwEffects & CFE_BOLD) == CFE_BOLD ? FW_BOLD : FW_NORMAL;
	if ((BYTE)(cf.dwMask & CFM_UNDERLINE) == CFM_UNDERLINE)
		pLogFont->lfUnderline = (BYTE)(cf.dwEffects & CFE_UNDERLINE) == CFE_UNDERLINE;
	if ((BYTE)(cf.dwMask & CFM_STRIKEOUT) == CFM_STRIKEOUT)
		pLogFont->lfStrikeOut = (BYTE)(cf.dwEffects & CFE_STRIKEOUT) == CFE_STRIKEOUT;
	if (cf.dwMask & CFM_CHARSET)
		pLogFont->lfCharSet = cf.bCharSet;
	pLogFont->lfOutPrecision = 0;
	pLogFont->lfClipPrecision = 0;
	pLogFont->lfQuality = 0;
	if (cf.dwMask & CFM_FACE)
	{
		pLogFont->lfPitchAndFamily = cf.bPitchAndFamily;
		strcpy(pLogFont->lfFaceName, cf.szFaceName);
	}
	else
	{
		pLogFont->lfPitchAndFamily = 0;
		pLogFont->lfFaceName[0] = 0;
	}
}

void CChatRichEdit::AddLink(const char* pszText, DWORD dwId, DWORD dwData1, DWORD dwData2, DWORD dwLife, DWORD dwFlags,
							CHAT_TEXT_FORMAT* pFormat)
{
	DWORD dwStyle = GetStyle() & ES_READONLY;
	::SendMessage(m_hWnd, EM_SETREADONLY, 0, 0);
	CHARFORMAT2 cfOld;
	memset(&cfOld, 0, sizeof(cfOld));
	cfOld.cbSize = sizeof(CHARFORMAT2);
	::SendMessage(m_hWnd, EM_GETCHARFORMAT, SCF_SELECTION, (LPARAM)&cfOld);
	SetSel(-1, -1);

	CHARFORMAT2 cf;
	memset(&cf, 0, sizeof(cf));
	if (pFormat)
	{
		CHARFORMAT cfFormat = m_cfSel;
		this->FormatToCharFormat(cfFormat, *pFormat);
	}
	else
		memcpy(&cf, &m_cfSel, sizeof(CHARFORMAT));
	cf.dwMask |= CFM_LCID | CFM_LINK | CFM_UNDERLINE;
	cf.dwEffects |= CFE_AUTOCOLOR | CFE_LINK | CFE_UNDERLINE;
	CHARRANGE cr;
	cf.cbSize = sizeof(CHARFORMAT2);
	cf.crBackColor = 0xFFF0D2;
	cf.lcid = dwId;
	::SendMessage(m_hWnd, EM_EXGETSEL, 0, (LPARAM)&cr);
	::SendMessage(m_hWnd, EM_REPLACESEL, 0, (LPARAM)pszText);

	int nLen = _mbslen((const unsigned char*)pszText);
	CString str(pszText);
	str.Replace("\r\n", "\n");
	int nDiff = nLen - _mbslen((const unsigned char*)(LPCTSTR)str);
	cr.cpMax += nLen - nDiff;
	if ((BYTE)pszText[strlen(pszText) - 1] < 0x80)
	{
		::SendMessage(m_hWnd, EM_REPLACESEL, 0, (LPARAM)" ");
		cr.cpMax++;
	}
	::SendMessage(m_hWnd, EM_EXSETSEL, 0, (LPARAM)&cr);
	::SendMessage(m_hWnd, EM_SETCHARFORMAT, SCF_SELECTION, (LPARAM)&cf);
	SetSel(-1, -1);
	cfOld.dwMask = cf.dwMask;
	::SendMessage(m_hWnd, EM_SETCHARFORMAT, SCF_SELECTION, (LPARAM)&cfOld);
	::SendMessage(m_hWnd, EM_SETREADONLY, dwStyle, 0);

	CHAT_LINK_INFO* pInfo = new (std::nothrow) CHAT_LINK_INFO;
	if (pInfo)
	{
		pInfo->dwData1	= dwData1;
		pInfo->dwData2	= dwData2;
		pInfo->dwId		= dwId;
		pInfo->cr		= cr;
		pInfo->dwLife	= dwLife;
		pInfo->dwAge	= 0;
		pInfo->dwFlags	= dwFlags;
		m_listLink.push_back(pInfo);
	}
}

CHAT_LINK_INFO* CChatRichEdit::FindLink(DWORD dwValue, int nKind)
{
	std::list<CHAT_LINK_INFO*>::iterator it = m_listLink.begin();
	while (it != m_listLink.end())
	{
		CHAT_LINK_INFO* pInfo = *it;
		BOOL bFound;
		switch (nKind)
		{
		case 0:
			bFound = TRUE;
			break;
		case 1:
			bFound = pInfo && pInfo->dwId == dwValue;
			break;
		case 2:
			bFound = pInfo && pInfo->dwData1 == dwValue;
			break;
		case 3:
			bFound = pInfo && pInfo->dwData2 == dwValue;
			break;
		default:
			bFound = FALSE;
			break;
		}
		it++;
		if (pInfo && bFound)
			return pInfo;
	}
	return NULL;
}

void CChatRichEdit::RemoveLink(CHAT_LINK_INFO* pInfo)
{
	if (!pInfo)
		return;
	CHARRANGE crOld;
	::SendMessage(m_hWnd, EM_EXGETSEL, 0, (LPARAM)&crOld);
	::SendMessage(m_hWnd, EM_EXSETSEL, 0, (LPARAM)&pInfo->cr);
	CHARFORMAT2 cf;
	memset(&cf, 0, sizeof(cf));
	cf.cbSize = sizeof(CHARFORMAT2);
	::SendMessage(m_hWnd, EM_GETCHARFORMAT, SCF_SELECTION, (LPARAM)&cf);
	cf.dwMask = CFM_COLOR | CFM_LINK;
	cf.dwEffects = 0;
	::SendMessage(m_hWnd, EM_SETCHARFORMAT, SCF_SELECTION, (LPARAM)&cf);
	::SendMessage(m_hWnd, EM_EXSETSEL, 0, (LPARAM)&crOld);
	m_listLink.remove(pInfo);
	delete pInfo;
}

void CChatRichEdit::RemoveLinks(DWORD dwValue, int nKind)
{
	std::list<CHAT_LINK_INFO*>::iterator it = m_listLink.begin();
	while (it != m_listLink.end())
	{
		CHAT_LINK_INFO* pInfo = *it;
		BOOL bFound;
		switch (nKind)
		{
		case 0:
			bFound = TRUE;
			break;
		case 1:
			bFound = pInfo && pInfo->dwId == dwValue;
			break;
		case 2:
			bFound = pInfo && pInfo->dwData1 == dwValue && !(pInfo->dwFlags & 1);
			break;
		case 3:
			bFound = pInfo && pInfo->dwData2 == dwValue;
			break;
		default:
			bFound = FALSE;
			break;
		}
		it++;
		if (pInfo && bFound)
			this->RemoveLink(pInfo);
	}
}

BOOL CChatRichEdit::InsertEmotion(DWORD dwParam, int nIcon, BOOL bItem)
{
	this->InsertEmotionObject(nIcon, ++m_dwEmotionId, dwParam, bItem);
	return TRUE;
}

void CChatRichEdit::AddReplace(DWORD dwKey, int nIcon)
{
	if (nIcon <= 0)
		return;
	BOOL bFirst = FALSE;
	if (m_mapReplace.size() == 0)
		bFirst = TRUE;
	CHAT_REPLACE_INFO* pInfo = new (std::nothrow) CHAT_REPLACE_INFO;
	if (pInfo)
	{
		pInfo->dwKey = dwKey;
		pInfo->nIcon = nIcon;
		if (m_mapReplace.count(pInfo) != 0)
		{
			if (pInfo)
				delete pInfo;
			return;
		}
		m_mapReplace[pInfo] = pInfo;
	}
	if (bFirst)
		::SetTimer(m_hWnd, 1002, 50, NULL);
}

void CChatRichEdit::ProcessReplace()
{
	if (m_mapReplace.begin() != m_mapReplace.end())
	{
		CHAT_REPLACE_INFO* pInfo = m_mapReplace.begin()->second;
		m_mapReplace.erase(pInfo);
		if (pInfo)
		{
			this->ReplaceEmotion(pInfo->dwKey, pInfo->nIcon);
			delete pInfo;
		}
	}
	if (m_mapReplace.size() == 0)
		::KillTimer(m_hWnd, 1002);
}

void CChatRichEdit::ClearReplace()
{
	if (::IsWindow(m_hWnd))
		::KillTimer(m_hWnd, 1002);
	std::map<CHAT_REPLACE_INFO*, CHAT_REPLACE_INFO*>::iterator it;
	for (it = m_mapReplace.begin(); it != m_mapReplace.end(); it++)
	{
		if (it->second)
			delete it->second;
	}
	m_mapReplace.clear();
}

void CChatRichEdit::ReplaceEmotion(DWORD dwKey, int nIcon)
{
	CHAT_EMOTION_INFO* pInfo = this->FindEmotion(dwKey, TRUE);
	if (!pInfo)
		return;
	DWORD dwId = pInfo->dwId;
	IRichEditOle* pOle = GetIRichEditOle();
	int nCount = pOle->GetObjectCount();
	for (int i = 0; i < nCount; i++)
	{
		REOBJECT re;
		re.cbStruct = sizeof(REOBJECT);
		pOle->GetObject(i, &re, REO_GETOBJ_NO_INTERFACES);
		if (re.dwUser == dwId)
		{
			SetSel(re.cp, re.cp + 1);
			this->InsertEmotionObject(nIcon, ++m_dwEmotionId, dwKey, FALSE);
			SetSel(-1, -1);
			break;
		}
	}
	pOle->Release();
}

BOOL CChatRichEdit::ReplaceWithEmotion(DWORD dwParam, int nIcon, LONG* pnStart, LONG* pnEnd)
{
	CHARRANGE crOld;
	::SendMessage(m_hWnd, EM_EXGETSEL, 0, (LPARAM)&crOld);
	SetSel(*pnStart, *pnEnd);
	CHAT_EMOTION_INFO* pInfo = this->InsertEmotionObject(nIcon, ++m_dwEmotionId, dwParam, FALSE);
	if (pInfo)
	{
		CHARRANGE cr;
		int nLen = *pnEnd - *pnStart;
		if (*pnStart < crOld.cpMin && *pnEnd > crOld.cpMax)
		{
			cr.cpMin = pInfo->cp;
			cr.cpMax = pInfo->cp;
		}
		else
		{
			cr.cpMin = crOld.cpMin - nLen + 1;
			cr.cpMax = crOld.cpMax - nLen + 1;
		}
		::SendMessage(m_hWnd, EM_EXSETSEL, 0, (LPARAM)&cr);
		return TRUE;
	}
	::SendMessage(m_hWnd, EM_EXSETSEL, 0, (LPARAM)&crOld);
	return FALSE;
}

DWORD CChatRichEdit::GetEmotionId()
{
	return m_dwEmotionId;
}

int CChatRichEdit::GetText(std::string& strText)
{
	int nCount = 0;
	std::string strResult;
	CString str;
	GetWindowText(str);
	std::string strWnd;
	LONG nPos = 0;
	IRichEditOle* pOle = GetIRichEditOle();
	if (pOle)
	{
		UINT nObjects = pOle->GetObjectCount();
		REOBJECT re;
		re.cbStruct = sizeof(REOBJECT);
		char* pszWnd = str.GetBuffer(str.GetLength());
		str.ReleaseBuffer(-1);
		strWnd.append(pszWnd, strlen(pszWnd));
		for (UINT i = 0; i < nObjects; i++)
		{
			pOle->GetObject(i, &re, REO_GETOBJ_POLEOBJ);
			LONG nPrev = nPos;
			nPos = re.cp;
			CHAT_EMOTION_INFO* pInfo = this->FindEmotion(re.dwUser, FALSE);
			if (pInfo)
			{
				nCount++;
				char szCode[1024];
				memset(szCode, 0, sizeof(szCode));
				int nIcon = pInfo->nIcon;
				strResult.append(strWnd.substr(nPrev, nPos - nPrev), 0, std::string::npos);
				if (nIcon < 10)
					sprintf(szCode, "#0%d", nIcon);
				else
					sprintf(szCode, "#%d", nIcon);
				strResult.append(szCode, strlen(szCode));
			}
		}
		pOle->Release();
	}
	strResult.append(strWnd.substr(nPos, strWnd.size() - nPos), 0, std::string::npos);
	strText = strResult.c_str();
	return nCount;
}

void CChatRichEdit::InsertText(std::string strText)
{
	const char* pszText = strText.c_str();
	int nLast = 0;
	int nCode = 1;
	struct { char cCode; BOOL bItem; } setCode[2] = { { '#', FALSE }, { '@', TRUE } };
	int nLen = strlen(pszText);
	int i = 0;
	if (nLen > 0)
	{
		for (i = 0; i < nLen; )
		{
			int nKind;
			if (pszText[i] == '#')
				nKind = 1;
			else if (pszText[i] == '@')
				nKind = 2;
			else
			{
				i++;
				continue;
			}
			if (i + 2 >= nLen || pszText[i + 1] < '0' || pszText[i + 1] > '9' || pszText[i + 2] < '0' || pszText[i + 2] > '9')
			{
				i++;
				continue;
			}
			if (::timeGetTime() - m_dwEmotionTime > 60000)
			{
				m_dwEmotionTime = ::timeGetTime();
				m_nEmotionCount = 0;
			}
			m_nEmotionCount++;
			char szNum[3];
			szNum[0] = pszText[i + 1];
			szNum[1] = pszText[i + 2];
			szNum[2] = 0;
			int nIcon = atoi(szNum);
			char szBuf[1024] = "";
			strncpy(szBuf, pszText + nLast, i - nLast);
			this->AppendText(szBuf, FALSE, TRUE, NULL);
			if (nCode <= 10 && m_nEmotionCount < 40)
				this->InsertEmotion(nCode, nIcon, setCode[nKind - 1].bItem);
			nCode++;
			i += 3;
			nLast = i;
		}
	}
	char szBuf[1024] = "";
	strncpy(szBuf, pszText + nLast, i - nLast);
	this->AppendText(szBuf, FALSE, TRUE, NULL);
}

int CChatRichEdit::LoadEmotion(int nIcon, CList<CDib*, CDib*>* pList, BOOL bItem)
{
	return 0;
}

void CChatRichEdit::InitDraw()
{
	m_hBkDC = NULL;
	m_hMemDC = NULL;
	m_hBkBmp = NULL;
	m_hFrameBrush = NULL;
	m_hFrameBrush = ::CreateSolidBrush(0xDB8124);
	m_nInterval = 50;
}

void CChatRichEdit::ReleaseDraw()
{
	::KillTimer(m_hWnd, 1000);
	if (m_hBkDC)
	{
		::DeleteDC(m_hBkDC);
		::DeleteDC(m_hMemDC);
		::DeleteObject(m_hBkBmp);
		m_hBkDC = NULL;
		m_hMemDC = NULL;
		m_hBkBmp = NULL;
	}
	if (m_hFrameBrush)
	{
		::DeleteObject(m_hFrameBrush);
		m_hFrameBrush = NULL;
	}
}

void CChatRichEdit::SetBkDib(HWND hWndParent, CDib* pDib, int nParam)
{
	::KillTimer(m_hWnd, 1000);
	BOOL bTransparent = FALSE;
	if (m_hBkDC)
	{
		::DeleteDC(m_hBkDC);
		::DeleteObject(m_hBkBmp);
		::DeleteDC(m_hMemDC);
		m_rgn.DeleteObject();
		m_hBkDC = NULL;
		m_hMemDC = NULL;
		m_hBkBmp = NULL;
	}
	RECT rect;
	::GetWindowRect(m_hWnd, &rect);
	m_rgn.Attach(::CreateRectRgn(rect.left, rect.top, rect.right, rect.bottom));
	CDC* pDC = CDC::FromHandle(::GetDCEx(m_hWnd, (HRGN)m_rgn.GetSafeHandle(), DCX_CACHE));
	if (::IsWindow(hWndParent))
	{
		RECT rectParent = rect;
		::ScreenToClient(hWndParent, (POINT*)&rectParent.left);
		::ScreenToClient(hWndParent, (POINT*)&rectParent.right);
		rect = rectParent;
		bTransparent = this->IsTransparent();
	}
	m_hBkDC = ::CreateCompatibleDC(pDC->m_hDC);
	m_hMemDC = ::CreateCompatibleDC(pDC->m_hDC);
	m_hBkBmp = ::CreateCompatibleBitmap(pDC->m_hDC, rect.right - rect.left, rect.bottom - rect.top);
	::SelectObject(m_hBkDC, m_hBkBmp);
	if (bTransparent)
	{
		if (pDib)
		{
			RECT rectClient;
			::GetClientRect(hWndParent, &rectClient);
			HBITMAP hBmp = ::CreateCompatibleBitmap(pDC->m_hDC, rectClient.right - rectClient.left, rectClient.bottom - rectClient.top);
			HBITMAP hDibBmp = pDib->MakeBitmap(pDC->m_hDC);
			HGDIOBJ hOld = ::SelectObject(m_hMemDC, hBmp);
			rectClient.bottom -= nParam;
			pDib->Draw(m_hMemDC, &rectClient);
			::BitBlt(m_hBkDC, 0, 0, rect.right - rect.left, rect.bottom - rect.top, m_hMemDC, rect.left, rect.top, SRCCOPY);
			::SelectObject(m_hMemDC, hOld);
			::DeleteObject(hDibBmp);
			::DeleteObject(hBmp);
		}
		else
		{
			HBRUSH hBrush = ::CreateSolidBrush(0xFFFFFF);
			RECT rectBk;
			rectBk.left = 0;
			rectBk.top = 0;
			rectBk.right = rect.right - rect.left;
			rectBk.bottom = rect.bottom - rect.top;
			::FillRect(m_hBkDC, &rectBk, hBrush);
			::DeleteObject(hBrush);
		}
	}
	else
		this->DrawBk(m_hBkDC);
	if (pDC)
		::ReleaseDC(m_hWnd, pDC->m_hDC);
	this->DrawEmotion(FALSE);
	::SetTimer(m_hWnd, 1000, m_nInterval, NULL);
}

CHAT_EMOTION_INFO* CChatRichEdit::InsertEmotionObject(int nIcon, DWORD dwId, DWORD dwParam, BOOL bItem)
{
	if (nIcon < 0)
		return NULL;
	int nWidth = 0;
	int nHeight = 0;
	CHAT_EMOTION_INFO* pInfo = new (std::nothrow) CHAT_EMOTION_INFO;
	if (!pInfo)
		return NULL;
	int nFrames = this->LoadEmotion(nIcon, &pInfo->listDib, bItem);
	if (pInfo->listDib.GetCount() == 0)
	{
		delete pInfo;
		return NULL;
	}
	POSITION pos = pInfo->listDib.GetHeadPosition();
	while (pos)
	{
		CDib* pDib = pInfo->listDib.GetNext(pos);
		int nW = pDib->GetWidth();
		int nH = pDib->GetHeight();
		if (nWidth <= nW)
			nWidth = nW;
		if (nHeight <= nH)
			nHeight = nH;
	}
	pInfo->dwId = dwId;
	pInfo->dwParam = dwParam;
	pInfo->nIcon = nIcon;
	pInfo->nFrames = nFrames;
	int cx = (int)(nWidth * 26.47);
	int cy = (int)(nHeight * 26.47);
	m_listEmotion.AddTail(pInfo);
	LONG cp;
	this->InsertOleObject(dwId, cx, cy, &cp);
	pInfo->cp = cp;
	return pInfo;
}

CHAT_EMOTION_INFO* CChatRichEdit::FindEmotion(DWORD dwValue, BOOL bByParam)
{
	POSITION pos = m_listEmotion.GetHeadPosition();
	while (pos)
	{
		CHAT_EMOTION_INFO* pInfo = m_listEmotion.GetNext(pos);
		if (bByParam)
		{
			if (pInfo->dwParam == dwValue)
				return pInfo;
		}
		else if (pInfo->dwId == dwValue)
			return pInfo;
	}
	return NULL;
}

void CChatRichEdit::DrawEmotion(BOOL bNextFrame)
{
	if (!::IsWindow(m_hWnd) || !::IsWindowVisible(m_hWnd) || !m_bShowEmotion)
		return;

	POSITION pos = m_listEmotion.GetHeadPosition();
	if (pos != NULL)
	{
		int nLastLine = ::SendMessage(m_hWnd, EM_GETLINECOUNT, 0, 0) - 1;
		int nLastHeight = this->GetLastLineHeight();
		RECT rect;
		::GetWindowRect(m_hWnd, &rect);
		ScreenToClient(&rect);
		CList<REOBJECT, REOBJECT&> listObj;
		int nFirst = 0;
		int nLast = -1;
		this->GetVisibleLines(&nFirst, &nLast);
		this->GetObjects(listObj, nFirst, nLast);
		CDC* pDC = CDC::FromHandle(::GetDCEx(m_hWnd, (HRGN)m_rgn.GetSafeHandle(), DCX_CACHE));
		do
		{
			CHAT_EMOTION_INFO* pInfo = m_listEmotion.GetNext(pos);
			if (bNextFrame && pInfo->nFrames > 1)
				pInfo->nFrame = ::timeGetTime() / 200 % pInfo->nFrames;

			POSITION posFind = NULL;
			REOBJECT* pRe = NULL;
			POSITION posObj = listObj.GetHeadPosition();
			while (posObj)
			{
				posFind = posObj;
				pRe = &listObj.GetNext(posObj);
				if (pRe && pRe->dwUser == pInfo->dwId)
				{
					pInfo->cp = pRe->cp;
					break;
				}
				pRe = NULL;
				posFind = NULL;
			}

			if (pDC && pRe)
			{
				REOBJECT re = *pRe;
				POSITION posDib = pInfo->listDib.FindIndex(pInfo->nFrame);
				CDib* pDib = posDib ? pInfo->listDib.GetAt(posDib) : NULL;
				if (pDib)
				{
					pInfo->bDrawn = TRUE;
					int cx = (int)(re.sizel.cx * (1 / 26.47) + 0.5);
					int cy = (int)(re.sizel.cy * (1 / 26.47) + 0.5);
					POINT pt;
					::SendMessage(m_hWnd, EM_POSFROMCHAR, (WPARAM)&pt, re.cp);
					int y = pt.y;
					int nLine = ::SendMessage(m_hWnd, EM_EXLINEFROMCHAR, 0, re.cp);
					POINT ptNext;
					::SendMessage(m_hWnd, EM_POSFROMCHAR, (WPARAM)&ptNext, LineIndex(nLine + 1));
					int nHeight = ptNext.y - pt.y;
					if (nLine == nLastLine)
						nHeight = nLastHeight;
					if (nHeight > cy)
						y = pt.y + nHeight - cy;
					POINT ptTop = { pt.x, y };
					POINT ptBottom = { pt.x, y + cy };
					if (!::PtInRect(&rect, ptTop) && !::PtInRect(&rect, ptBottom) && (y > rect.top || y + cy < rect.bottom))
						continue;

					CHARRANGE cr;
					RECT rectCell;
					rectCell.left = 0;
					rectCell.top = 0;
					rectCell.right = cx;
					rectCell.bottom = cy;
					RECT rectDraw;
					::SendMessage(m_hWnd, EM_EXGETSEL, 0, (LPARAM)&cr);
					int nState = 0;
					if ((re.dwFlags & REO_SELECTED) == REO_SELECTED)
						nState = 1;
					else if (re.cp == cr.cpMin && re.cp + 1 == cr.cpMax)
						nState = 1;
					else if (re.cp >= cr.cpMin && (re.cp + 1 < cr.cpMax || (re.cp > cr.cpMin && re.cp + 1 == cr.cpMax)))
						nState = 2;

					HBITMAP hBmp = ::CreateCompatibleBitmap(pDC->m_hDC, cx, cy);
					HGDIOBJ hOld = ::SelectObject(m_hMemDC, hBmp);
					::BitBlt(m_hMemDC, 0, 0, cx, cy, m_hBkDC, pt.x, y, SRCCOPY);
					rectDraw.top = 0;
					rectDraw.left = 0;
					rectDraw.right = (int)((double)pDib->GetWidth() * m_fScale);
					rectDraw.bottom = (int)((double)pDib->GetHeight() * m_fScale);
					pDib->Draw(m_hMemDC, &rectDraw);
					if (nState == 1)
						::FrameRect(m_hMemDC, &rectCell, m_hFrameBrush);
					else if (nState == 2)
						::InvertRect(m_hMemDC, &rectCell);
					::BitBlt(pDC->m_hDC, pt.x, y, cx, cy, m_hMemDC, 0, 0, SRCCOPY);
					::SelectObject(m_hMemDC, hOld);
					::DeleteObject(hBmp);
				}
			}
			if (posFind)
				listObj.RemoveAt(posFind);
		}
		while (pos != NULL);
		if (pDC)
			::ReleaseDC(m_hWnd, pDC->m_hDC);
	}
	this->PurgeEmotion();
}

void CChatRichEdit::PurgeEmotion()
{
	IRichEditOle* pOle = GetIRichEditOle();
	int nObjects = pOle->GetObjectCount();
	if (m_listEmotion.GetCount() > nObjects)
	{
		CList<REOBJECT, REOBJECT&> listObj;
		this->GetObjects(listObj, 0, -1);
		POSITION pos = m_listEmotion.GetHeadPosition();
		while (pos)
		{
			POSITION posCur = pos;
			CHAT_EMOTION_INFO* pInfo = m_listEmotion.GetNext(pos);
			REOBJECT* pRe = NULL;
			POSITION posObj = listObj.GetHeadPosition();
			while (posObj)
			{
				pRe = &listObj.GetNext(posObj);
				if (pRe && pRe->dwUser == pInfo->dwId)
					break;
			}
			if (!pRe)
			{
				m_listEmotion.RemoveAt(posCur);
				if (pInfo)
					delete pInfo;
			}
		}
	}
	if (pOle)
		pOle->Release();
	if (m_listEmotion.GetCount() == 0)
		m_dwEmotionId = 0;
}

void CChatRichEdit::RemoveAllEmotion()
{
	m_dwEmotionId = 0;
	while (m_listEmotion.GetCount() != 0)
	{
		CHAT_EMOTION_INFO* pInfo = m_listEmotion.RemoveHead();
		if (pInfo)
			delete pInfo;
	}
}

void CChatRichEdit::Destroy()
{
	::KillTimer(m_hWnd, 1000);
	::KillTimer(m_hWnd, 1001);
	this->RemoveAllEmotion();
	this->ReleaseDraw();
	this->RebuildObjects();
	this->RemoveLinks(0, 0);
}

void CChatRichEdit::GetObjects(CList<REOBJECT, REOBJECT&>& listObj, int nLineFrom, int nLineTo)
{
	int nLast = ::SendMessage(m_hWnd, EM_GETLINECOUNT, 0, 0) - 1;
	if (nLineFrom < 0)
		nLineFrom = 0;
	if (nLineTo < 0)
		nLineTo = nLast;
	if (nLineFrom > nLast)
		nLineFrom = nLast;
	if (nLineTo > nLast)
		nLineTo = nLast;
	if (nLineFrom > nLineTo)
	{
		int nTemp = nLineFrom;
		nLineFrom = nLineTo;
		nLineTo = nTemp;
	}
	IRichEditOle* pOle = GetIRichEditOle();
	int nCount = pOle->GetObjectCount();
	for (int i = nCount - 1; i >= 0; i--)
	{
		REOBJECT re;
		re.cbStruct = sizeof(REOBJECT);
		pOle->GetObject(i, &re, REO_GETOBJ_POLEOBJ);
		int nLine = ::SendMessage(m_hWnd, EM_EXLINEFROMCHAR, 0, re.cp);
		if (nLine >= nLineFrom && nLine <= nLineTo)
			listObj.AddTail(re);
	}
	if (pOle)
		pOle->Release();
}

BOOL CChatRichEdit::InsertOleObject(DWORD dwId, int cx, int cy, LONG* pcp)
{
	IRichEditOle* pOle = GetIRichEditOle();
	if (!pOle)
		return FALSE;
	LPOLECLIENTSITE pSite;
	pOle->GetClientSite(&pSite);
	REOBJECT re;
	memset(&re, 0, sizeof(re));
	re.cbStruct = sizeof(REOBJECT);
	re.cp = REO_CP_SELECTION;
	re.dvaspect = DVASPECT_CONTENT;
	re.poleobj = NULL;
	re.pstg = NULL;
	re.polesite = pSite;
	re.dwUser = dwId;
	re.dwFlags = REO_BELOWBASELINE | REO_BLANK;
	re.sizel.cx = (int)((double)cx * m_fScale);
	re.sizel.cy = (int)((double)cy * m_fScale);
	*pcp = 0;
	return pOle->InsertObject(&re) == S_OK;
}

void CChatRichEdit::RebuildObjects()
{
	struct CHAT_OLE_OBJ
	{
		REOBJECT	re;
		HRESULT		hr;
	};

	this->RemoveAllEmotion();
	IRichEditOle* pOle = GetIRichEditOle();
	int nCount = pOle->GetObjectCount();
	if (nCount == 0)
	{
		this->ClearText();
		pOle->Release();
		return;
	}
	CHAT_OLE_OBJ* pObj = new CHAT_OLE_OBJ[nCount];
	for (int i = 0; i < nCount; i++)
	{
		REOBJECT re;
		memset(&re, 0, sizeof(re));
		re.cbStruct = sizeof(REOBJECT);
		HRESULT hr = pOle->GetObject(i, &re, REO_GETOBJ_ALL_INTERFACES);
		pObj[i].re = re;
		pObj[i].hr = hr;
	}
	this->ClearText();
	for (int j = 0; j < nCount; j++)
	{
		if (pObj[j].hr == S_OK)
		{
			REOBJECT re = pObj[j].re;
			if (re.poleobj)
				re.poleobj->Release();
			if (re.polesite)
				re.polesite->Release();
			if (re.pstg)
				re.pstg->Release();
		}
	}
	delete[] pObj;
	pOle->Release();
}

int CChatRichEdit::GetLastLineHeight()
{
	CList<REOBJECT, REOBJECT&> listObj;
	int nMax = 0;
	int nLast = ::SendMessage(m_hWnd, EM_GETLINECOUNT, 0, 0) - 1;
	this->GetObjects(listObj, nLast, nLast);
	while (listObj.GetCount() != 0)
	{
		REOBJECT re = listObj.RemoveHead();
		int nHeight = (int)(re.sizel.cy * (1 / 26.47) + 0.5);
		if (nMax <= nHeight)
			nMax = nHeight;
	}
	return nMax;
}

int CChatRichEdit::GetVisibleLines(int* pnFirst, int* pnLast)
{
	int nCount = 0;
	RECT rect;
	::GetWindowRect(m_hWnd, &rect);
	ScreenToClient(&rect);
	int nLines = ::SendMessage(m_hWnd, EM_GETLINECOUNT, 0, 0);
	int nFirst = ::SendMessage(m_hWnd, EM_GETFIRSTVISIBLELINE, 0, 0);
	*pnFirst = nFirst;
	*pnLast = nFirst;
	POINT pt;
	::SendMessage(m_hWnd, EM_POSFROMCHAR, (WPARAM)&pt, LineIndex(nFirst));
	int nLast = nLines - 1;
	while (*pnLast < nLast)
	{
		POINT ptNext;
		::SendMessage(m_hWnd, EM_POSFROMCHAR, (WPARAM)&ptNext, LineIndex(*pnLast + 1));
		int nHeight = ptNext.y - pt.y;
		POINT ptBottom = { pt.x, pt.y + nHeight };
		if (!::PtInRect(&rect, pt) && !::PtInRect(&rect, ptBottom) && (pt.y > rect.top || pt.y + nHeight < rect.bottom))
			break;
		(*pnLast)++;
		pt = ptNext;
		nCount++;
	}
	return nCount;
}

BOOL CChatRichEdit::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_KEYDOWN && pMsg->wParam == VK_RETURN)
		::GetKeyState(VK_CONTROL);
	return CRichEditCtrl::PreTranslateMessage(pMsg);
}

LRESULT CChatRichEdit::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if (message == WM_KEYDOWN)
	{
		if (wParam == VK_TAB && (::GetWindowLong(m_hWnd, GWL_STYLE) & WS_TABSTOP) == WS_TABSTOP)
			return 1;
		if ((::GetKeyState(VK_CONTROL) & 0x80) && (wParam == 'c' || wParam == 'C'))
		{
			WORD wType = (WORD)::SendMessage(m_hWnd, EM_SELECTIONTYPE, 0, 0);
			if (wType == SEL_EMPTY || wType == SEL_OBJECT || wType == (SEL_OBJECT | SEL_MULTIOBJECT))
				return 1;
		}
		if ((::GetKeyState(VK_CONTROL) & 0x80) && (wParam == 'v' || wParam == 'V'))
		{
			this->Paste();
			this->ResetFormat();
			return 1;
		}
	}
	return CRichEditCtrl::WindowProc(message, wParam, lParam);
}

void CChatRichEdit::ResetFormat()
{
	if (GetStyle() & ES_READONLY)
		return;
	CHAT_TEXT_FORMAT format;
	memset(&format, 0, sizeof(format));
	format.dwMask = 0xF0000000;
	this->GetDefaultFormat(&format);
	this->SetDefaultFormat(format);
}

void CChatRichEdit::Paste()
{
	if (GetStyle() & ES_READONLY)
		return;
	int nLen = ::SendMessage(m_hWnd, WM_GETTEXTLENGTH, 0, 0);
	int nLimit = ::SendMessage(m_hWnd, EM_GETLIMITTEXT, 0, 0);
	if (nLen > nLimit)
		return;
	if (!::OpenClipboard(m_hWnd))
		return;
	HANDLE hData = ::GetClipboardData(CF_TEXT);
	int nRoom = nLimit - nLen;
	if (hData && nRoom > 0)
	{
		char szText[1024];
		memset(szText, 0, sizeof(szText));
		char* pszData = (char*)::GlobalLock(hData);
		int nCut = nRoom - 1;
		if (IsDBCSLeadByte(pszData, nCut))
			nRoom = nCut;
		strncpy(szText, pszData, nRoom);
		::SendMessage(m_hWnd, EM_REPLACESEL, 0, (LPARAM)szText);
		::GlobalUnlock(hData);
	}
	::CloseClipboard();
}

void CChatRichEdit::OnLButtonDown(UINT nFlags, CPoint point)
{
	SetFocus();
	CRichEditCtrl::OnLButtonDown(nFlags, point);
}

void CChatRichEdit::DrawBk(HDC hdc)
{
	if (!hdc)
		::GetDC(m_hWnd);
	RECT rect;
	::GetWindowRect(m_hWnd, &rect);
	ScreenToClient(&rect);
}
