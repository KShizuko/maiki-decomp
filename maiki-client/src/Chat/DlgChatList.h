#if !defined(MK_CHAT_DLGCHATLIST_H)
#define MK_CHAT_DLGCHATLIST_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "resource.h"
#include "BaseDialog.h"
#include "ChatButton.h"
#include "ChatListCtrl.h"
#include "Dib.h"

class CDlgChatList : public CBaseDialog
{
public:
	CDlgChatList(CWnd* pParent = NULL);
	virtual ~CDlgChatList();

	CDib			m_dibBk;

	enum { IDD = IDD_DIALOG_CHATLIST };
	CChatButton		m_btnClose;
	CChatListCtrl	m_lstChat;

	public:
	virtual BOOL DestroyWindow();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
	afx_msg void OnTimer(UINT nIDEvent);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnPaint();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnBtnClose();
	DECLARE_MESSAGE_MAP()
};

#endif
