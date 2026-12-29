#if !defined(AFX_DLGTASKKILLER_H__D74E9912_DAA3_482C_B5F1_C44633830F77__INCLUDED_)
#define AFX_DLGTASKKILLER_H__D74E9912_DAA3_482C_B5F1_C44633830F77__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyEdit.h"
#include "MyButton.h"

class CDlgTaskKiller : public CMyDialog
{
public:
	BOOL IsSetOk();
	BOOL m_bSetOk;
	char* GetWantKiller();
	void ReSetDlg();
	virtual BOOL Show();
	CDlgTaskKiller(CWnd* pParent = NULL);

	enum { IDD = IDD_DIALOG_TASKKILLER };
	CMyButton	m_BtnSetOk;
	CMyButton	m_BtnSetCancel;
	CMyEdit	m_EditKillName;
	CMyButton	m_BtnClose;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	public:
	virtual void	AfterCreate		() ;
	virtual BOOL	IsCaptureKey	() ;
	protected:

protected:
	char m_szWantKiller[16];

	afx_msg void OnBtnClose();
	virtual BOOL OnInitDialog();
	afx_msg void OnBtnSetcancel();
	afx_msg void OnBtnSetok();
	DECLARE_MESSAGE_MAP()

	friend struct DlgTaskKillerProbe ;
};

#endif
