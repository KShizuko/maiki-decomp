#if !defined(AFX_DLGCONVERGE_H__INCLUDED_)
#define AFX_DLGCONVERGE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyButton.h"
#include "MyStatic.h"

class CDlgConverge : public CMyDialog
{
public:
	CDlgConverge(CWnd* pParent = NULL);
	virtual BOOL Show();
private:
	CMyStatic*	m_pStaText[4];

public:
	enum { IDD = 442 };
	CMyButton	m_BtnModify;
	CMyButton	m_BtnOk;
	CMyButton	m_BtnHelp;
	CMyStatic	m_StaText1;
	CMyStatic	m_StaText2;
	CMyStatic	m_StaText3;
	CMyStatic	m_StaText4;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg void OnBtnOk();
	afx_msg void OnBtnModify();
	afx_msg void OnBtnHelp();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgConvergeProbe ;
};

#endif
