#if !defined(AFX_DLGCONTRIBUTE_H__INCLUDED_)
#define AFX_DLGCONTRIBUTE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"

class CDlgContribute : public CMyDialog
{
public:
	CDlgContribute(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	SetMode ( int nMode ) ;
	int		GetType () { return m_nType ; }
	int		GetMode () { return m_nMode ; }

	enum { IDD = 604 };
	CMyStatic	m_StaData8;
	CMyStatic	m_StaTitle8;
	CMyButton	m_BtnDetail8;
	CMyButton	m_BtnDetail6;
	CMyButton	m_BtnDetail7;
	CMyStatic	m_StaData7;
	CMyStatic	m_StaTitle7;
	CMyStatic	m_StaData6;
	CMyStatic	m_StaTitle6;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnDetail1;
	CMyButton	m_BtnDetail2;
	CMyButton	m_BtnDetail4;
	CMyButton	m_BtnDetail3;
	CMyButton	m_BtnDetail5;
	CMyStatic	m_StaData1;
	CMyStatic	m_StaTitle1;
	CMyStatic	m_StaData2;
	CMyStatic	m_StaTitle2;
	CMyStatic	m_StaData4;
	CMyStatic	m_StaTitle4;
	CMyStatic	m_StaData3;
	CMyStatic	m_StaTitle3;
	CMyStatic	m_StaData5;
	CMyStatic	m_StaTitle5;
	CMyStatic	m_StaTitle;

	int			m_nMode ;
	int			m_nType ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:
	void	ClearTexts () ;
	void	QueryContribute () ;
	afx_msg void OnBtnDetail8() ;

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnDetail5();
	afx_msg void OnBtnDetail3();
	afx_msg void OnBtnDetail4();
	afx_msg void OnBtnDetail2();
	afx_msg void OnBtnDetail1();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnDetail6();
	afx_msg void OnBtnDetail7();
	DECLARE_MESSAGE_MAP()

	friend struct DlgContributeProbe ;
};

#endif
