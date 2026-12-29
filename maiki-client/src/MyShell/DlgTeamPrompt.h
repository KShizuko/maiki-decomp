#if !defined(AFX_DLGTEAMPROMPT_H__INCLUDED_)
#define AFX_DLGTEAMPROMPT_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"

class CDlgTeamPrompt : public CMyDialog
{
public:
	CDlgTeamPrompt(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	SetText			();

public:
	enum { IDD = 648 };
	CMyStatic	m_StaText1;
	CMyStatic	m_StaText2;
	CMyButton	m_BtnConfirm;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnCloseX;
	CMyButton	m_BtnCancel;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnCloseX();
	afx_msg void OnBtnCancel();
	afx_msg void OnBtnHelp();
	afx_msg void OnBtnConfirm();
	DECLARE_MESSAGE_MAP()

	friend struct DlgTeamPromptProbe ;
};

#endif
