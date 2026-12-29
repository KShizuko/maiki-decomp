#if !defined(MK_CHAT_DLGCHATTEXT_H)
#define MK_CHAT_DLGCHATTEXT_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "resource.h"
#include "ChatRichEdit.h"
#include <afxtempl.h>

class CDib;

class CChatEdit : public CChatRichEdit, public IChatEditNotify
{
public:
	virtual int		LoadEmotion(int nIcon, CList<CDib*, CDib*>* pList, BOOL bItem);

public:
	virtual void	OnTextChange(DWORD dwParam);
};

class CDlgChatText : public CDialog
{
public:
	CDlgChatText(CWnd* pParent = NULL);

	HWND		GetEditHwnd();
	CWnd*		SetEditFocus();
	void		SetBkDib(CDib* pDib);
	CChatEdit*	GetEdit()	{ return &m_edit; }

	enum { IDD = IDD_DIALOG_CHATTEXT };
	CChatEdit	m_edit;

	CDib*		m_pBkDib;
	CWnd*		m_pOwner;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnAmbientProperty(COleControlSite* pSite, DISPID dispid, VARIANT* pvar);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	DECLARE_MESSAGE_MAP()
};

#endif
