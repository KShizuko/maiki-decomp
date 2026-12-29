#if !defined(AFX_DLGGODBLESS_H__INCLUDED_)
#define AFX_DLGGODBLESS_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyDialog.h"
#include "MyButton.h"
#include "MyStatic.h"

class CDlgGodBless : public CMyDialog
{
public:
	CDlgGodBless(CWnd* pParent = NULL);
	virtual BOOL Show();
	enum { IDD = 443 };
	CMyStatic	m_StaText;
	CMyButton	m_BtnHelp;
	CMyStatic	m_StaTitle;
	CMyButton	m_BtnClose;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg void OnBtnClose();
	afx_msg void OnBtnHelp();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgGodBlessProbe ;
};

#endif
