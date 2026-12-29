#if !defined(AFX_DLGNORMSG_H__6F6E951C_5BB9_4716_9856_FC52BB4892AB__INCLUDED_)
#define AFX_DLGNORMSG_H__6F6E951C_5BB9_4716_9856_FC52BB4892AB__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyDialog.h"
#include "MyPackButton.h"

const int _MSGDLG_SETRECT=25;

class CDlgNorMsg : public CMyDialog
{
public:
	void ResetDlgRect();
	virtual BOOL Show();
	CDlgNorMsg(CWnd* pParent = NULL);
	void SetShowBk ( bool bShow ) ;
	void UpdateThumb () ;
	void LayoutButtons ( BYTE btMode ) ;
private:
	bool	m_bThumbMoved ;
	int		m_nTrackBase ;
	int		m_nTrackLength ;
public:
	bool	m_bChannelShow ;
private:
	int		m_nThumbPos ;
	bool	m_bDrag ;
	bool	m_bThumbSet ;
	int		m_nThumbTime ;
	int		m_nDragOffset ;
	bool	m_bShowBk ;
public:
	int m_nMsgUpDown;
	enum { IDD = IDD_DIALOG_NORMSG };
	CMyButton		m_btnUp;
	CMyButton		m_btnThumb;
	CMyButton		m_btnChannel;
	CMyButton		m_btnDown;
	CMyPackButton	m_btnChange;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnBtnChannel();
	afx_msg void OnBtnUp();
	afx_msg void OnBtnDown();
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	DECLARE_MESSAGE_MAP()

	friend struct DlgNorMsgProbe ;
};

#endif
