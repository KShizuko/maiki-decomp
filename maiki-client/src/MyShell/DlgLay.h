#if !defined(AFX_DLGLAY_H__047CB3D8_492F_40E4_80D7_5E268DC3EC56__INCLUDED_)
#define AFX_DLGLAY_H__047CB3D8_492F_40E4_80D7_5E268DC3EC56__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyDialog.h"
#include "MyButton.h"
#include "MyStatic.h"

class CDlgLay : public CMyDialog
{
public:
	CDlgLay(CWnd* pParent = NULL);
private:
	int					m_nDir ;

public:
	virtual BOOL Show();
	void CloseDlg();
	enum { IDD = 242 };
	CMyStatic	m_StaTurnRight;
	CMyStatic	m_StaTurnLeft;
	CMyButton	m_LayRight;
	CMyButton	m_LayLeft;
	CMyButton	m_LayCloseB;
	CMyButton	m_LayBtnCloseS;
	CMyButton	m_BtnOk;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnCancel;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnLayBtnCloses();
	afx_msg void OnBtnHelp();
	afx_msg void OnLayCloseb();
	afx_msg void OnLayLeft();
	afx_msg void OnLayRight();
	afx_msg void OnBtnOk();
	afx_msg void OnBtnCancel();
	DECLARE_MESSAGE_MAP()

	friend struct DlgLayProbe ;
};

#endif
