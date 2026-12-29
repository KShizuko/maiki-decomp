#if !defined(AFX_DLGROLERESUMEERR_H__INCLUDED_)
#define AFX_DLGROLERESUMEERR_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"

class CDlgRoleResumeErr : public CMyDialog
{
public:
	CDlgRoleResumeErr(CWnd* pParent = NULL);

	virtual BOOL Show();

	enum { IDD = 693 };
	CMyStatic	m_StaTip;
	CMyButton	m_BtnLink;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnLink();
	DECLARE_MESSAGE_MAP()
};

#endif
