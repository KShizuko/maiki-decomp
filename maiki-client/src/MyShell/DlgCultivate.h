#if !defined(AFX_DLGCULTIVATE_H__INCLUDED_)
#define AFX_DLGCULTIVATE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyButton.h"

class CDlgCultivate : public CMyDialog
{
public:
	CDlgCultivate(CWnd* pParent = NULL);
	virtual BOOL Show();
	void SetTime(int nSecond);
private:
	int			m_nTime;

public:
	enum { IDD = 440 };
	CMyButton	m_BtnOk;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnCancel;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg void OnBtnCancel();
	afx_msg void OnBtnOk();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgCultivateProbe ;
};

#endif
