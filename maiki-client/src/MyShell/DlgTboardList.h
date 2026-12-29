#if !defined(AFX_DLGTBOARDLIST_H__C520B296_5AF2_4907_8DAB_DA908A61F70A__INCLUDED_)
#define AFX_DLGTBOARDLIST_H__C520B296_5AF2_4907_8DAB_DA908A61F70A__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyList.h"
#include "MyButton.h"
#include "MyStatic.h"

class CDlgTboardList : public CMyDialog
{
public:
	void SetTboardList();
	virtual BOOL Show();
	CDlgTboardList(CWnd* pParent = NULL);

	enum { IDD = IDD_DIALOG_TBOARDLIST };
	CMyStatic	m_StaTitle;
	CMyButton	m_BtnHelp;
	CMyList	m_ListTboard;
	CMyButton	m_BtnUppage;
	CMyButton	m_BtnDownPage;
	CMyButton	m_BtnClose;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnDownpage();
	afx_msg void OnBtnUppage();
	afx_msg void OnBtnHelp();
	DECLARE_MESSAGE_MAP()

	friend struct DlgTboardListProbe ;
};

#endif
