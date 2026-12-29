#if !defined(AFX_DLGRETURNCLAIM_H__INCLUDED_)
#define AFX_DLGRETURNCLAIM_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyEdit.h"
#include "DlgListPopup.h"

class CDlgReturnClaim : public CMyDialog
{
public:
	CDlgReturnClaim(CWnd* pParent = NULL);

	virtual BOOL Show();
	virtual void AfterCreate();
	virtual BOOL IsCaptureKey();

	void	BeginClaim		();
	void	ClearClaim		();

public:
	enum { IDD = 661 };
	CMyButton	m_BtnType;
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaType;
	CMyEdit		m_EdtTarget;
	CMyEdit		m_EdtAmount;
	CMyEdit		m_EdtFrom;
	CMyEdit		m_EdtCase;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnSubmit;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnCloseX;
	int		m_nAmount ;
	int		m_nChange ;
	int		m_nType ;
	CDlgListPopup	m_DlgType ;
	DWORD	m_dwOpenTime ;
	DWORD	m_dwCloseDelay ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnSubmit();
	afx_msg void OnBtnHelp();
	afx_msg void OnChangeEdtAmount();
	afx_msg void OnBtnType();
	DECLARE_MESSAGE_MAP()

	friend struct DlgReturnClaimProbe ;
};

#endif
