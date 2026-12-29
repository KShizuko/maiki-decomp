#if !defined(MK_CHAT_DLGEMOTION_H)
#define MK_CHAT_DLGEMOTION_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "resource.h"
#include "ChatButton.h"

class CDib;

class CDlgEmotion : public CDialog
{
public:
	CDlgEmotion(CWnd* pParent = NULL);

	BOOL	Create(UINT nIDTemplate, CWnd* pOwner, CWnd* pParentWnd = NULL);

	enum { IDD = IDD_DIALOG_EMOTION };
	CChatButton	m_btnPrev;
	CChatButton	m_btnNext;

	int		m_setIcon[21];
	int		m_nPage;
	int		m_nPageAmount;
	DWORD	m_dwShowTime;
	CWnd*	m_pOwner;
	CDib*	m_pBkDib;
	int		m_nPosX;
	int		m_nPosY;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	afx_msg void OnPaint();
	afx_msg void OnTimer(UINT nIDEvent);
	afx_msg void OnBtnNextPage();
	afx_msg void OnBtnPrevPage();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	DECLARE_MESSAGE_MAP()
};

#endif
