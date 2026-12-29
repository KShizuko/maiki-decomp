#if !defined(MK_CHAT_CHATRICHEDIT_H)
#define MK_CHAT_CHATRICHEDIT_H

#if _MSC_VER > 1000
#pragma once
#endif

#include <afxtempl.h>
#include <richedit.h>
#include <richole.h>
#include <string>
#include <list>
#include <map>

class CDib;

struct CHAT_TEXT_FORMAT
{
	DWORD		dwMask;
	DWORD		dwEffects;
	int			nHeight;
	COLORREF	crColor;
	char		szFaceName[32];
};

class IChatEditNotify
{
public:
	virtual void	OnTextChange(DWORD dwParam) = 0;
};

struct CHAT_LINK_INFO
{
	DWORD		dwData1;
	DWORD		dwData2;
	DWORD		dwId;
	CHARRANGE	cr;
	DWORD		dwLife;
	DWORD		dwAge;
	DWORD		dwFlags;

	CHAT_LINK_INFO()	{ memset(this, 0, sizeof(*this)); }
};

struct CHAT_EMOTION_INFO
{
	DWORD	dwId;
	DWORD	dwParam;
	LONG	cp;
	int		nIcon;
	int		nFrames;
	int		nFrame;
	BOOL	bDrawn;
	DWORD	dwReserved;
	CList<CDib*, CDib*>	listDib;

	CHAT_EMOTION_INFO();
	~CHAT_EMOTION_INFO();
};

struct CHAT_REPLACE_INFO
{
	DWORD	dwKey;
	int		nIcon;

	CHAT_REPLACE_INFO()		{ dwKey = 0; nIcon = -1; }
	~CHAT_REPLACE_INFO()	{ dwKey = 0; nIcon = -1; }
};

class CChatRichEdit : public CRichEditCtrl
{
public:
	CChatRichEdit();
	virtual ~CChatRichEdit();

public:
	virtual BOOL	Create(DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID);
	virtual BOOL	EnableAutoURL(BOOL bEnable);
	virtual void	SetText(const char* pszText);
	virtual void	GetPlainText(std::string& strText);
	virtual void	GetPlainText(char* pszBuf, int nSize);
	virtual void	ClearText();
	virtual void	AppendText(const char* pszText, BOOL bAtCaret, BOOL bIndent, CHAT_TEXT_FORMAT* pFormat);
	virtual void	ScrollToEnd(BOOL bForce);
	virtual void	AddLink(const char* pszText, DWORD dwId, DWORD dwData1, DWORD dwData2, DWORD dwLife, DWORD dwFlags,
						CHAT_TEXT_FORMAT* pFormat);
	virtual void	RemoveLinks(DWORD dwValue, int nKind);
	virtual void	GetDefaultLogFont(LOGFONT* pLogFont);
	virtual void	GetDefaultFormat(CHAT_TEXT_FORMAT* pFormat);
	virtual void	SetDefaultLogFont(LOGFONT lf, COLORREF crColor);
	virtual void	SetDefaultFormat(CHAT_TEXT_FORMAT format);
	virtual void	ResetFormat();
	virtual BOOL	InsertEmotion(DWORD dwParam, int nIcon, BOOL bItem);
	virtual BOOL	ReplaceWithEmotion(DWORD dwParam, int nIcon, LONG* pnStart, LONG* pnEnd);
	virtual void	AddReplace(DWORD dwKey, int nIcon);
	virtual DWORD	GetEmotionId();
	virtual int		GetText(std::string& strText);
	virtual void	SetNotify(IChatEditNotify* pNotify)	{ m_pNotify = pNotify; }
	virtual int		LoadEmotion(int nIcon, CList<CDib*, CDib*>* pList, BOOL bItem);

public:
	BOOL	IsTransparent();
	void	SetTransparent(BOOL bTransparent);
	void	InsertText(std::string strText);
	void	SetBkDib(HWND hWndParent, CDib* pDib, int nParam);

protected:
	void	InitFormat();
	void	FormatToCharFormat(CHARFORMAT& cf, CHAT_TEXT_FORMAT format);
	void	CharFormatToFormat(CHAT_TEXT_FORMAT& format, CHARFORMAT cf);
	void	LogFontToCharFormat(CHARFORMAT& cf, LOGFONT* pLogFont, COLORREF crColor);
	void	CharFormatToLogFont(LOGFONT* pLogFont, CHARFORMAT& cf);
	CHAT_LINK_INFO*	FindLink(DWORD dwValue, int nKind);
	void	RemoveLink(CHAT_LINK_INFO* pInfo);
	void	ProcessReplace();
	void	ClearReplace();
	void	ReplaceEmotion(DWORD dwKey, int nIcon);
	void	InitDraw();
	void	ReleaseDraw();
	CHAT_EMOTION_INFO*	InsertEmotionObject(int nIcon, DWORD dwId, DWORD dwParam, BOOL bItem);
	CHAT_EMOTION_INFO*	FindEmotion(DWORD dwValue, BOOL bByParam);
	void	DrawEmotion(BOOL bNextFrame);
	void	PurgeEmotion();
	void	RemoveAllEmotion();
	void	Destroy();
	void	GetObjects(CList<REOBJECT, REOBJECT&>& listObj, int nLineFrom, int nLineTo);
	BOOL	InsertOleObject(DWORD dwId, int cx, int cy, LONG* pcp);
	void	RebuildObjects();
	int		GetLastLineHeight();
	int		GetVisibleLines(int* pnFirst, int* pnLast);
	void	Paste();
	void	DrawBk(HDC hdc);

public:
	IChatEditNotify*	m_pNotify;
	DWORD				m_dwUnused44;
	float				m_fScale;
	BYTE				m_bDraw;

protected:
	int					m_nEmotionCount;
	DWORD				m_dwEmotionTime;
	CHARFORMAT			m_cfSel;
	CHARFORMAT			m_cfDefault;
	std::list<CHAT_LINK_INFO*>	m_listLink;
	std::map<CHAT_REPLACE_INFO*, CHAT_REPLACE_INFO*>	m_mapReplace;
	CRgn				m_rgn;
	HBRUSH				m_hFrameBrush;
	HDC					m_hBkDC;
	HDC					m_hMemDC;
	HBITMAP				m_hBkBmp;
	DWORD				m_dwEmotionId;
	BOOL				m_bShowEmotion;
	int					m_nInterval;
	BOOL				m_bDestroyed;
	std::string			m_strUnused;
	CList<CHAT_EMOTION_INFO*, CHAT_EMOTION_INFO*>	m_listEmotion;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void PreSubclassWindow();
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	afx_msg void OnLink(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnChange();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnDestroy();

	DECLARE_MESSAGE_MAP()
};

BOOL	ChatInitRichEdit2();

#endif
