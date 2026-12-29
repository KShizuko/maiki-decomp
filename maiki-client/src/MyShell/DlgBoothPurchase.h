#if !defined(AFX_DLGBOOTHPURCHASE_H__INCLUDED_)
#define AFX_DLGBOOTHPURCHASE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyButton.h"
#include "MyStatic.h"

class CDlgBoothPurchase : public CMyDialog
{
public:
	CDlgBoothPurchase(CWnd* pParent = NULL);
	virtual BOOL Show();
	void UpdateInfo();
private:
	int			m_nData6C;

public:
	enum { IDD = 451 };
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaText6;
	CMyStatic	m_StaText5;
	CMyStatic	m_StaText4;
	CMyStatic	m_StaText3;
	CMyStatic	m_StaText2;
	CMyStatic	m_StaText1;
	CMyButton	m_BtnUserBuy;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnFactionBuy;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnCancel;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnMove(int x, int y);
	afx_msg void OnBtnCancel();
	afx_msg void OnBtnFactionBuy();
	afx_msg void OnBtnUserBuy();
	afx_msg void OnBtnClose();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgBoothPurchaseProbe ;
};

#endif
