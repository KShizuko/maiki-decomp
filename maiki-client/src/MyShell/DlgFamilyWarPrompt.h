#if !defined(AFX_DLGFAMILYWARPROMPT_H__INCLUDED_)
#define AFX_DLGFAMILYWARPROMPT_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"

class CDlgFamilyWarPrompt : public CMyDialog
{
public:
	CDlgFamilyWarPrompt(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	Popup			();

public:
	enum { IDD = 500 };
	CMyStatic	m_StaText;
	CMyButton	m_BtnConfirm;
	CMyButton	m_BtnCancel;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnCancel();
	afx_msg void OnBtnConfirm();
	DECLARE_MESSAGE_MAP()

	friend struct DlgFamilyWarPromptProbe ;
};

#endif
