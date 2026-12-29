#if !defined(AFX_DLGHAWK_H__21A6B2A7_5659_44D2_A72F_2CA0BB6402C4__INCLUDED_)
#define AFX_DLGHAWK_H__21A6B2A7_5659_44D2_A72F_2CA0BB6402C4__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyDialog.h"
#include "MyButton.h"
#include "MyEdit.h"
#include "MyStatic.h"

class CDlgHawk : public CMyDialog
{
public:
	virtual BOOL Show();
	virtual void	AfterCreate		() ;
	virtual BOOL	IsCaptureKey	() ;
	CDlgHawk(CWnd* pParent = NULL);
private:
	CString				m_strText ;
public:
	enum { IDD = IDD_DIALOG_HAWK };
	CMyStatic	m_StaTitle;
	CMyButton	m_BtnCancel;
	CMyButton	m_BtnHelp;
	CMyEdit	m_EdtData;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnAgree;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnHawkBtnCloses();
	afx_msg void OnHawkBtnAgree();
	afx_msg void OnBtnHelp();
	afx_msg void OnHawkBtnCancel();
	DECLARE_MESSAGE_MAP()

	friend struct DlgHawkProbe ;
};

#endif
