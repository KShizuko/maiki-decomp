#if !defined(AFX_DLGTRADERAPPLY_H__INCLUDED_)
#define AFX_DLGTRADERAPPLY_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyImage.h"
#include "MyButton.h"

class CDlgTraderApply : public CMyDialog
{
public:
	CDlgTraderApply(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	SetState	( int nState );

private:
	void	HideDate	();

public:
	enum { IDD = 677 };
	CMyImage	m_ImgDate;
	CMyButton	m_BtnOk;
	CMyButton	m_BtnClose;
	int			m_nState ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnOk();
	afx_msg void OnBtnClose();
	DECLARE_MESSAGE_MAP()

	friend struct DlgTraderApplyProbe ;
};

#endif
