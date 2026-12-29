#if !defined(AFX_DLGINVEST_H__INCLUDED_)
#define AFX_DLGINVEST_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyDialog.h"
#include "MyButton.h"
#include "MyStatic.h"

class CDlgInvest : public CMyDialog
{
public:
	CDlgInvest(CWnd* pParent = NULL);
	virtual BOOL Show();
	void SetInfo( const unsigned __int64& i64Income, const unsigned __int64& i64Deposit );
	void SetType( int nType );
private:
	unsigned __int64	m_i64Income ;
	int					m_nType ;
	enum { IDD = 453 };
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaPic2;
	CMyStatic	m_StaPic1;
	CMyStatic	m_StaIncome;
	CMyStatic	m_StaIncomeTitle;
	CMyStatic	m_StaDepositTitle;
	CMyStatic	m_StaDeposit;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnFetchDeposit;
	CMyButton	m_BtnFetchIncome;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnCancel;
	CMyButton	m_BtnAddDeposit;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	afx_msg void OnBtnAddDeposit();
	afx_msg void OnBtnCancel();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnFetchIncome();
	afx_msg void OnBtnFetchDeposit();
	afx_msg void OnBtnHelp();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgInvestProbe ;
};

#endif
