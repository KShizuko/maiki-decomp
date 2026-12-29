#if !defined(AFX_DLGTOTEMTIPS_H__INCLUDED_)
#define AFX_DLGTOTEMTIPS_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"

class CDlgTotemTips : public CMyDialog
{
public:
	CDlgTotemTips(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	SetPage ( int nPage ) ;

	enum { IDD = 605 };
	CMyButton	m_BtnTutorial;
	CMyStatic	m_StaDesc2;
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaDesc;
	CMyButton	m_BtnClose;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:
	void	Clear () ;

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnTutorial();
	DECLARE_MESSAGE_MAP()

	friend struct DlgTotemTipsProbe ;
};

#endif
