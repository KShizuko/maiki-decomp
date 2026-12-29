#if !defined(AFX_DLGCODESUBMIT_H__INCLUDED_)
#define AFX_DLGCODESUBMIT_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyButton.h"
#include "MyEdit.h"

class CDlgCodeSubmit : public CMyDialog
{
public:
	CDlgCodeSubmit(CWnd* pParent = NULL);

	virtual BOOL Show();
	virtual void AfterCreate();
	virtual BOOL IsCaptureKey();

public:
	enum { IDD = 660 };
	CMyEdit		m_EdtCode;
	CMyButton	m_BtnSubmit;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnSubmit();
	DECLARE_MESSAGE_MAP()

	friend struct DlgCodeSubmitProbe ;
};

#endif
