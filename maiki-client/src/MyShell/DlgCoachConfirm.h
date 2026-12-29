#if !defined(AFX_DLGCOACHCONFIRM_H__INCLUDED_)
#define AFX_DLGCOACHCONFIRM_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"

class CDlgCoachConfirm : public CMyDialog
{
public:
	CDlgCoachConfirm(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	ClearText		();
	void	Refresh			();
	void	Answer			( int nChoice );

public:
	enum { IDD = 654 };
	CMyStatic	m_StaTip2;
	CMyStatic	m_StaTip1;
	CMyButton	m_BtnReluctant;
	CMyButton	m_BtnWorship;
	CMyButton	m_BtnHandshake;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnReluctant();
	afx_msg void OnBtnHandshake();
	afx_msg void OnBtnWorship();
	DECLARE_MESSAGE_MAP()

	friend struct DlgCoachConfirmProbe ;
};

#endif
