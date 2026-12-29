#if !defined(AFX_DLGSEIZEAWARD_H__INCLUDED_)
#define AFX_DLGSEIZEAWARD_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyGrid.h"

const int SEIZE_AWARD_AMOUNT = 12 ;

class CDlgSeizeAward : public CMyDialog
{
public:
	CDlgSeizeAward(CWnd* pParent = NULL);

	virtual BOOL Show();
	void	QueryPage () ;
	void	ClearItem () ;
	void	SetItem () ;

	int			m_nPage ;
	int			m_nPageNum ;
	enum { IDD = 702 };
	CMyButton	m_BtnTitle;
	CMyStatic	m_StaTip;
	CMyStatic	m_StaPage;
	CMyGrid		m_GriAward;
	CMyButton	m_BtnPageL;
	CMyButton	m_BtnPageR;
	CMyButton	m_BtnClose;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnPageL();
	afx_msg void OnBtnPageR();
	DECLARE_MESSAGE_MAP()
};

#endif
