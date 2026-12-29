#if !defined(AFX_DLGBOOTHADVERTISE_H__INCLUDED_)
#define AFX_DLGBOOTHADVERTISE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyEdit.h"

class CDlgBoothAdvertise : public CMyDialog
{
public:
	CDlgBoothAdvertise(CWnd* pParent = NULL);

	virtual BOOL Show();
	virtual void AfterCreate();

	void	SetMode ( int nMode, int nHours ) ;

	int			m_nMode ;

	enum { IDD = 602 };
	CMyStatic	m_StaResult;
	CMyButton	m_BtnResultOk;
	CMyStatic	m_StaText;
	CMyEdit		m_EdtHours;
	CMyButton	m_BtnOk;
	CMyButton	m_BtnCancel;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnOk();
	afx_msg void OnBtnClose();
	DECLARE_MESSAGE_MAP()

	friend struct DlgBoothAdvertiseProbe ;
};

#endif
