#if !defined(AFX_DLGDRAGHANDLE_H__INCLUDED_)
#define AFX_DLGDRAGHANDLE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"

class CDlgDragHandle : public CMyDialog
{
public:
	CDlgDragHandle(CWnd* pParent = NULL);

public:
	enum { IDD = 2329 };
	int		m_nMouseX ;
	int		m_nMouseY ;
	HWND	m_hNotifyWnd ;
	BOOL	m_bLButtonDown ;

	protected:
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	DECLARE_MESSAGE_MAP()

	friend struct DlgDragHandleProbe ;
};

#endif
