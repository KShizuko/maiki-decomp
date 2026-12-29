#if !defined(AFX_DLGACT_H__629F97E1_D69A_4DB7_82E5_28EE20291A05__INCLUDED_)
#define AFX_DLGACT_H__629F97E1_D69A_4DB7_82E5_28EE20291A05__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyDialog.h"
#include "ND_Bitmap.h"

class CDlgAct : public CMyDialog
{
public:
	virtual BOOL Show ();
	CDlgAct(CWnd* pParent = NULL);
	static int GetRowAmount(int nAmount, int nColumn) { int nRow = nAmount / nColumn ; if ( nAmount % nColumn > 0 ) nRow++ ; return nRow ; }
private:
	int			m_nDataE0 ;
	int			m_nCurSel ;
	enum { IDD = 428 };

	protected:
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	virtual BOOL OnInitDialog();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	DECLARE_MESSAGE_MAP()

	friend struct DlgActProbe ;
};

#endif
