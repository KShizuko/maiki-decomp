#if !defined(AFX_DLGEXITCONFIRM_H__INCLUDED_)
#define AFX_DLGEXITCONFIRM_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyImage.h"

class CDlgExitConfirm : public CMyDialog
{
public:
	CDlgExitConfirm(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	SetType			( int nType );

public:
	enum { IDD = 497 };
	CMyStatic	m_StaTip4;
	CMyImage	m_ImgEgg;
	CMyStatic	m_StaTip3;
	CMyStatic	m_StaTip2;
	CMyStatic	m_StaTip1;
	CMyButton	m_BtnSpecial;
	CMyButton	m_BtnOk;
	CMyButton	m_BtnCancel;
	int			m_nType ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnCancel();
	afx_msg void OnBtnOk();
	afx_msg void OnBtnSpecial();
	DECLARE_MESSAGE_MAP()

	friend struct DlgExitConfirmProbe ;
};

#endif
