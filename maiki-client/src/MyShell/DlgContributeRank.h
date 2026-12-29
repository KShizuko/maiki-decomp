#if !defined(AFX_DLGCONTRIBUTERANK_H__INCLUDED_)
#define AFX_DLGCONTRIBUTERANK_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"

class CDlgContributeRank : public CMyDialog
{
public:
	CDlgContributeRank(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	SetPage ( int nPage ) ;

	enum { IDD = 506 };
	CMyButton	m_BtnEmoney;
	CMyButton	m_BtnAll;
	CMyButton	m_BtnFinance;
	CMyButton	m_BtnExploit;
	CMyButton	m_BtnEud;
	CMyButton	m_BtnEducate;
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaDesc;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnRedRose;
	CMyButton	m_BtnWhiteRose;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnHelp();
	afx_msg void OnBtnEducate();
	afx_msg void OnBtnEud();
	afx_msg void OnBtnExploit();
	afx_msg void OnBtnFinance();
	afx_msg void OnBtnAll();
	afx_msg void OnBtnRedRose();
	afx_msg void OnBtnWhiteRose();
	afx_msg void OnBtnEmoney();
	DECLARE_MESSAGE_MAP()

	friend struct DlgContributeRankProbe ;
};

#endif
