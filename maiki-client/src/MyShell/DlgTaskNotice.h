#if !defined(AFX_DLGTASKNOTICE_H__INCLUDED_)
#define AFX_DLGTASKNOTICE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"

class CDlgTaskNotice : public CMyDialog
{
public:
	virtual BOOL Show();
	CDlgTaskNotice(CWnd* pParent = NULL);

	enum { IDD = 641 };
	CMyStatic	m_StaText;
	CMyButton	m_BtnClose;
	int			m_nShowLength ;
	CString		m_strText ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	void BuildText();

	afx_msg void OnBtnClose();
	afx_msg void OnTimer(UINT nIDEvent);
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgTaskNoticeProbe ;
};

#endif
