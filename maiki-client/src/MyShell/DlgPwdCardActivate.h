#if !defined(AFX_DLGPWDCARDACTIVATE_H__INCLUDED_)
#define AFX_DLGPWDCARDACTIVATE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyEdit.h"

const int	PWDCARD_SERIAL_MAX		= 15 ;

class CDlgPwdCardActivate : public CMyDialog
{
public:
	CDlgPwdCardActivate(CWnd* pParent = NULL);

	virtual BOOL Show();
	virtual void AfterCreate();
	virtual BOOL IsCaptureKey();

	void	Reset			( int nMode = 0 );

public:
	enum { IDD = 491 };
	CMyButton	m_BtnCancel;
	CMyButton	m_BtnDelete;
	CMyStatic	m_StaText;
	CMyEdit		m_EditSerial;
	CMyButton	m_BtnSubmit;
	CMyButton	m_BtnLater;
	int			m_nDataE00;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnSubmit();
	afx_msg void OnBtnLater();
	afx_msg void OnBtnDelete();
	afx_msg void OnBtnCancel();
	DECLARE_MESSAGE_MAP()

	friend struct DlgPwdCardActivateProbe ;
};

#endif
