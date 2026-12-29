#if !defined(AFX_DLGCORPSADINCOME_H__INCLUDED_)
#define AFX_DLGCORPSADINCOME_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"

class CDlgCorpsAdIncome : public CMyDialog
{
public:
	CDlgCorpsAdIncome(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	SetInfo () ;

	enum { IDD = 691 };
	CMyStatic	m_StaInfo;
	CMyButton	m_BtnDistill;
	CMyButton	m_BtnClose;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnDistill();
	DECLARE_MESSAGE_MAP()
};

#endif
