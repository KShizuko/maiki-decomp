#if !defined(AFX_DLGEUDWANTED_H__INCLUDED_)
#define AFX_DLGEUDWANTED_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyButton.h"

class CDlgEudWanted : public CMyDialog
{
public:
	CDlgEudWanted(CWnd* pParent = NULL);

	virtual BOOL Show();

	enum { IDD = 479 };
	CMyButton	m_BtnAuctionDepot;
	CMyButton	m_BtnSellEud;
	CMyButton	m_BtnMyWanted;
	CMyButton	m_BtnSendWanted;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnClose;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnHelp();
	afx_msg void OnBtnSendWanted();
	afx_msg void OnBtnMyWanted();
	afx_msg void OnBtnSellEud();
	afx_msg void OnBtnAuctionDepot();
	DECLARE_MESSAGE_MAP()

	friend struct DlgEudWantedProbe ;
};

#endif
