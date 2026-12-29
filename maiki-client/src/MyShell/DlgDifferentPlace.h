#if !defined(AFX_DLGDIFFERENTPLACE_H__INCLUDED_)
#define AFX_DLGDIFFERENTPLACE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"

class CDlgDifferentPlace : public CMyDialog
{
public:
	CDlgDifferentPlace(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	SetLoginIp	();
	void	SetMode		( int nMode );

public:
	enum { IDD = 666 };
	int			m_nMode;
	CMyStatic	m_StaTitle;
	CMyButton	m_BtnUnchain;
	CMyButton	m_BtnConfirm2;
	CMyButton	m_BtnBlockage;
	CMyButton	m_BtnConfirm;
	CMyButton	m_BtnChgcode;
	CMyStatic	m_StaText;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnChgcode();
	afx_msg void OnBtnConfirm();
	afx_msg void OnBtnBlockage();
	afx_msg void OnBtnUnchain();
	afx_msg void OnBtnConfirm2();
	DECLARE_MESSAGE_MAP()

	friend struct DlgDifferentPlaceProbe ;
};

#endif
