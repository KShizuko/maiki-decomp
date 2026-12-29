#if !defined(AFX_DLGCODEPROAWARD_H__INCLUDED_)
#define AFX_DLGCODEPROAWARD_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyImage.h"

class CDlgCodeProAward : public CMyDialog
{
public:
	CDlgCodeProAward(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	Refresh () ;

	enum { IDD = 509 };
	CMyButton	m_BtnRefresh;
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaPwdTip;
	CMyStatic	m_StaPwdInfo;
	CMyStatic	m_StaPhoneTip;
	CMyStatic	m_StaPhoneInfo;
	CMyImage	m_ImgPhonePrize;
	CMyImage	m_ImgPwdPrize;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnApply;
	CMyButton	m_BtnApply2;

	int			m_nState ;
	DWORD		m_dwData17E0 ;
	char		m_szBtnRegister[128] ;
	char		m_szBtnClaim[128] ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	void	Reset () ;

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnApply2();
	afx_msg void OnBtnApply();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnHelp();
	afx_msg void OnBtnRefresh();
	DECLARE_MESSAGE_MAP()

	friend struct DlgCodeProAwardProbe ;
};

#endif
