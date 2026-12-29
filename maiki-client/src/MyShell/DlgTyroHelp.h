#if !defined(AFX_DLGTYROHELP_H__INCLUDED_)
#define AFX_DLGTYROHELP_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include <deque>
#include "MyButton.h"
#include "MyStatic.h"

class CDlgTyroHelp : public CDialog
{
public:
	CDlgTyroHelp(CWnd* pParent = NULL);
	void Show ();
	void SetTyroHelp ( OBJID idHelp, DWORD dwData, int nCorner, bool bRestart );
public:
	BOOL		m_bShow;
	CPoint		m_Pnt;
	BOOL		m_bPending;
	DWORD		m_dwData;
	int			m_nCorner;
private:
	DWORD		m_dwData78;
	DWORD		m_dwBeginTime;
public:
	OBJID		m_idHelp;
private:
	DWORD		m_dwTime;
	int			m_nTextOffsetX;
	int			m_nOffsetY;
	CRect		m_rcWnd;
	CRect		m_rcClose;
	CRect		m_rcSketch;
	CRect		m_rcText;
	bool		m_bNoShow;
public:
	enum { IDD = 459 };
	CMyButton	m_BtnSketch;
	CMyStatic	m_StaText;
	CMyButton	m_BtnClose;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnBtnClose();
	afx_msg void OnBtnSketch();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgTyroHelpProbe ;
};

class CDlgTyroHelpMgr
{
public:
	CDlgTyroHelpMgr();
	~CDlgTyroHelpMgr();
	void Clear ();
	void AddTyroHelp ( OBJID idHelp, DWORD dwData, int nCorner );
	void Show ();
	CDlgTyroHelp* GetTyroHelp ( OBJID idHelp );
	void HideTyroHelp ( OBJID idHelp );
private:
	std::deque<CDlgTyroHelp*>	m_deqTyroHelp;

	friend struct DlgTyroHelpProbe ;
};

#endif
