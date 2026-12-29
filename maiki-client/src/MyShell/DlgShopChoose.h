#if !defined(AFX_DLGSHOPCHOOSE_H__INCLUDED_)
#define AFX_DLGSHOPCHOOSE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyButton.h"

class CDlgShopChoose : public CMyDialog
{
public:
	CDlgShopChoose(CWnd* pParent = NULL);

	virtual BOOL Show();

public:
	enum { IDD = 513 };
	CMyButton	m_BtnClose;
	CMyButton	m_BtnHairstyle;
	CMyButton	m_BtnHead;
	DWORD		m_dwData8CC;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnHead();
	afx_msg void OnBtnHairstyle();
	afx_msg void OnBtnClose();
	DECLARE_MESSAGE_MAP()

	friend struct DlgShopChooseProbe ;
};

#endif
