#if !defined(MK_CHAT_BASEDIALOG_H)
#define MK_CHAT_BASEDIALOG_H

#if _MSC_VER > 1000
#pragma once
#endif

class CBaseDialog : public CDialog
{
	DECLARE_DYNAMIC(CBaseDialog)

public:
	CBaseDialog(UINT nIDTemplate, CWnd* pParent = NULL);

	virtual void	GetDragRect(LPRECT lpRect);

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:
	BOOL	m_bDrag;
	int		m_nOffsetX;
	int		m_nOffsetY;
	POINT	m_ptUnused;
	RECT	m_rcFocus;
	RECT	m_rcDrag;

	afx_msg void OnTimer(UINT nIDEvent);
	afx_msg void OnDestroy();
	afx_msg void OnCaptureChanged(CWnd* pWnd);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	DECLARE_MESSAGE_MAP()
};

#endif
