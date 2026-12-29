#if !defined(AFX_DLGCORPSADAMEND_H__INCLUDED_)
#define AFX_DLGCORPSADAMEND_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyButton.h"
#include "MyEdit.h"

class CDlgCorpsAdAmend : public CMyDialog
{
public:
	CDlgCorpsAdAmend(CWnd* pParent = NULL);

	virtual BOOL Show();
	virtual void AfterCreate();
	virtual BOOL IsCaptureKey();

	void	SetInfo () ;

	enum { IDD = 690 };
	CMyEdit		m_EdtText;
	CMyButton	m_BtnAmend;
	CMyButton	m_BtnClose;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnAmend();
	DECLARE_MESSAGE_MAP()
};

#endif
