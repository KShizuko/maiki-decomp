#if !defined(AFX_DLGEMOTION_H__53782E37_68F6_4570_B44B_4C43AB897E03__INCLUDED_)
#define AFX_DLGEMOTION_H__53782E37_68F6_4570_B44B_4C43AB897E03__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"

class CDlgEmotion : public CMyDialog
{
public:
	static int GetRowAmount(int nAmount, int nColumn) { int nRow = nAmount / nColumn ; if ( nAmount % nColumn > 0 ) nRow++ ; return nRow ; }
	virtual BOOL Show();
	CDlgEmotion(CWnd* pParent = NULL);

	enum { IDD = IDD_DIALOG_EMOTION };
	CRect		m_rcDlg;
	int			m_nTarget;

	protected:
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	DECLARE_MESSAGE_MAP()
private:
	int m_nCurSelEmotion;

	friend struct DlgEmotionProbe ;
};

#endif
